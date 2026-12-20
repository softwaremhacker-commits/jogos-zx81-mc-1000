/*
 * RUBIK CUBE ZX81 -> CCE MC-1000
 * ------------------------------
 * TROCA DECLARADA: o titulo pedido foi Halo:
 * Combat Evolved, mas nao se confirmou edicao
 * ZX81 nas descricoes publicas consultadas: Halo:
 * Combat Evolved e o jogo da Bungie para Xbox
 * (2001), depois PC/Mac, sem edicao ZX81.
 * Escolheu-se outro titulo ZX81 confirmado e
 * ainda nao convertido: RUBIK CUBE (CDS
 * Microsystems, 1982, ZX81 16K), simulador do
 * cubo magico: embaralha-se o cubo e o objetivo
 * e girar as faces ate cada face ficar de uma
 * so cor. Recriacao original, escrita do zero em
 * C (z88dk, +mc1000), a partir dessa descricao e
 * das regras publicas do cubo 3x3x3. Nenhuma ROM
 * foi baixada e nenhum codigo, texto, desenho ou
 * som de edicao alguma foi copiado. Adaptacoes
 * declaradas: planificacao em cruz na tela,
 * letras U/D/L/R/F/B nas pecas (o CG6 tem so 4
 * cores para 6 faces), niveis de embaralhamento,
 * contador de giros/tempo, desfazer (Z), pontos
 * e controles sao desta conversao.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 66 do conjunto ZX 81 - MC 1000. Modo
 * de jogo do MC-1000 (-subtype=gaming, TLOAD,
 * pagina de variaveis reinicializada, placar
 * espelhado, IRQ da ROM nao encadeada, tick
 * proprio de 368 Hz), matriz do teclado direto
 * pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so as pecas
 * que mudam de cor sao redesenhadas), quem
 * comeca escolhe teclado/joystick (Q e baixo do
 * joystick 1). Tres versoes: CG6 colorida
 * (128x192, CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, $80=$9E) e
 * blocos SG6 (-DSG6, 64x48, $80=$60; A/S global,
 * sem misturar texto com blocos, placar em
 * letras de bloco; EMU1000 nao renderiza SG6).
 * BSS abaixo de $4000 (16 KB). Sem soma de
 * comparacoes booleanas.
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
#define C_BG     4
#define C_TXT    1
#define C_STAR   1
#define C_PANEL  4
#define C_PTXT   1
#elif defined(MONO)
#define C_BG     1
#define C_TXT    0
#define C_STAR   0
#define C_PANEL  0
#define C_PTXT   1
#define BG_BYTE  0xFF
#else
#define C_BG     2
#define C_TXT    1
#define C_STAR   1
#define C_PANEL  3
#define C_PTXT   1
#define BG_BYTE  0xAA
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

static const unsigned char font[44][5] = {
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
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4}, {4,4,2,1,1},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/\\";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

#ifndef SG6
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
 * Y5 (0xDF): M=02   Y4 (0xEF): espaco=08.
 * Matriz completa p/ teclas de evento: linha r pelo
 * latch ~(1<<r), colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\]^_ ([ = ENTER, \ = espaco) /
 * 01234567 / 89:;,-./ */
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
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0xDF) & 0x02) {         /* M = atira */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = atira */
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

static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* zumbi no poco */
    {128,5,96,5,64,5,48,12},            /* onda limpa */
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
static void txt2(int y, int ysg, const char *s)
{
#ifdef SG6
    char buf[16];
    int i;
    for (i = 0; i < 15 && s[i]; i++)
        buf[i] = s[i];
    buf[i] = 0;
    mini_centered(ysg, buf);
    (void)y;
#else
    draw_small_centered(y, s);
    (void)ysg;
#endif
}
static void big_title(const char *s)
{
#ifdef SG6
    mini_centered(1, s);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, 4, s, C_TXT, 2);
#endif
}
static void num_buf(char *buf, const char *pre, int v,
                    const char *post)
{
    char num[10];
    scopy(buf, pre);
    num_to_str(num, v);
    scat(buf, num);
    scat(buf, post);
}






/* ---------------- o jogo ----------------------------------------
 * RUBIK CUBE (CDS Microsystems, ZX81 16K, 1982):
 * simulador do cubo 3x3x3. O cubo aparece
 * planificado em cruz (U em cima, L F R B no
 * meio, D embaixo); cada peca leva a letra da
 * face de origem. Embaralhado conforme o nivel,
 * o jogador gira faces (horario/antihorario) ate
 * cada face ficar de uma so letra/cor. Contam-se
 * giros e tempo; Z desfaz o ultimo giro. Tabelas
 * de ciclo conferidas: giro x4 e (R U R' U')x6
 * voltam a identidade. Sem soma de comparacoes
 * booleanas. */
#define F_U 0
#define F_D 1
#define F_L 2
#define F_R 3
#define F_F 4
#define F_B 5
int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int moves, frame_no, selected, dir_cw, solved_flag;
int history_len, hud_dirty, sfx_timer, seed_counter;
unsigned char cube[54];
static unsigned char prev_cube[54];
static unsigned char history[512];
static int prev_input;
static unsigned int rng_state;
static const int scramble_moves[5] = {0, 6, 12, 25, 50};
static const char face_letter[7] = "UDLRFB";
static const int face_gx[6] = {1, 1, 0, 2, 1, 3};
static const int face_gy[6] = {0, 2, 1, 1, 1, 1};
/* ciclo das bordas: pecas vao do grupo k ao k+1 */
static const unsigned char cyc_face[6][4] = {
    {4, 2, 5, 3}, {4, 3, 5, 2}, {0, 5, 1, 4},
    {0, 4, 1, 5}, {0, 3, 1, 2}, {0, 2, 1, 3}
};
static const unsigned char cyc_pos[6][4][3] = {
    {{0,1,2},{0,1,2},{0,1,2},{0,1,2}},       /* U */
    {{6,7,8},{6,7,8},{6,7,8},{6,7,8}},       /* D */
    {{0,3,6},{8,5,2},{0,3,6},{0,3,6}},       /* L */
    {{2,5,8},{2,5,8},{2,5,8},{6,3,0}},       /* R */
    {{6,7,8},{0,3,6},{2,1,0},{8,5,2}},       /* F */
    {{0,1,2},{6,3,0},{8,7,6},{2,5,8}}        /* B */
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}
static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}

static void cube_solved_state(void)
{
    int i;
    for (i = 0; i < 54; i++)
        cube[i] = (unsigned char)(i / 9);
}
static int cube_is_solved(void)
{
    int f, i;
    for (f = 0; f < 6; f++)
        for (i = 1; i < 9; i++)
            if (cube[f * 9 + i] != cube[f * 9])
                return 0;
    return 1;
}
static void rotate_cw(int face)
{
    unsigned char old[54];
    static const unsigned char perm[9] =
        {6, 3, 0, 7, 4, 1, 8, 5, 2};
    int i, k, j, sf, df;
    for (i = 0; i < 54; i++)
        old[i] = cube[i];
    for (i = 0; i < 9; i++)
        cube[face * 9 + i] = old[face * 9 + perm[i]];
    for (k = 0; k < 4; k++) {
        sf = cyc_face[face][k];
        df = cyc_face[face][(k + 1) & 3];
        for (j = 0; j < 3; j++)
            cube[df * 9 + cyc_pos[face][(k + 1) & 3][j]] =
                old[sf * 9 + cyc_pos[face][k][j]];
    }
}
static void rotate_face(int face, int cw)
{
    if (cw) {
        rotate_cw(face);
    } else {
        rotate_cw(face);
        rotate_cw(face);
        rotate_cw(face);
    }
}

/* cores das pecas: 6 faces, 4 cores no CG6/SG6;
 * F e B levam cantos marcados e todas levam a
 * letra da face de origem. MONO alterna preto/
 * branco. */
static unsigned char sticker_fill(int v)
{
#ifdef MONO
    return (v & 1) ? 0 : 1;
#else
    static const unsigned char fill[6] = {1, 3, 0, 2, 1, 0};
    return fill[v];
#endif
}
static unsigned char sticker_ink(int v)
{
#ifdef MONO
    return (v & 1) ? 1 : 0;
#else
    static const unsigned char ink[6] = {2, 1, 2, 1, 3, 3};
    return ink[v];
#endif
}

static void draw_sticker(int idx)
{
    int face = idx / 9, pos = idx % 9;
    int col = pos % 3, row = pos / 3;
    int v = cube[idx];
    char buf[2];
    buf[0] = face_letter[v];
    buf[1] = 0;
#ifdef SG6
    {
        /* peca = 2 celulas SG6 solidas alinhadas a
         * grade (2x3 elementos por celula); sem letra
         * dentro, para nao haver clash: as 6 faces
         * sao pares de cores. */
        static const unsigned char pair[6][2] = {
            {1,1},{3,3},{0,0},{2,2},{1,3},{0,2}
        };
        int ex = 4 + face_gx[face] * 14 + col * 4;
        int ey = 6 + face_gy[face] * 12 + row * 3;
        rect_el(ex, ey, 2, 3, pair[v][0]);
        rect_el(ex + 2, ey, 2, 3, pair[v][1]);
        (void)buf;
    }
#else
    {
        int x = 4 + (face_gx[face] * 3 + col) * 10;
        int y = 28 + (face_gy[face] * 3 + row) * 14;
        rect(x + 1, y + 1, 8, 12, sticker_fill(v));
        if (v >= 4) {
            rect(x + 1, y + 1, 2, 2, sticker_ink(v));
            rect(x + 7, y + 11, 2, 2, sticker_ink(v));
        }
#ifdef MONO
        if (sticker_fill(v) == 1) {
            rect(x + 1, y + 1, 8, 1, 0);
            rect(x + 1, y + 12, 8, 1, 0);
            rect(x + 1, y + 1, 1, 12, 0);
            rect(x + 8, y + 1, 1, 12, 0);
        }
#else
        if (v == F_R) {
            rect(x + 1, y + 1, 8, 1, sticker_ink(v));
            rect(x + 1, y + 12, 8, 1, sticker_ink(v));
            rect(x + 1, y + 1, 1, 12, sticker_ink(v));
            rect(x + 8, y + 1, 1, 12, sticker_ink(v));
        }
#endif
        draw_text_xy(x + 3, y + 4, buf, sticker_ink(v), 1);
    }
#endif
    prev_cube[idx] = cube[idx];
}

static void draw_net(int force)
{
    int i;
    for (i = 0; i < 54; i++)
        if (force || cube[i] != prev_cube[i])
            draw_sticker(i);
}
static void draw_face_stickers(int face)
{
    int i;
    for (i = 0; i < 9; i++)
        draw_sticker(face * 9 + i);
}
static void draw_cursor(void)
{
#ifdef SG6
    int ex = 4 + face_gx[selected] * 14;
    int ey = 6 + face_gy[selected] * 12;
    rect_el(ex - 2, ey - 2, 16, 1, C_TXT);
    rect_el(ex - 2, ey + 10, 16, 1, C_TXT);
    rect_el(ex - 2, ey - 2, 1, 13, C_TXT);
    rect_el(ex + 13, ey - 2, 1, 13, C_TXT);
#else
    int x = 4 + face_gx[selected] * 30;
    int y = 28 + face_gy[selected] * 42;
    rect(x, y, 30, 2, C_TXT);
    rect(x, y + 40, 30, 2, C_TXT);
    rect(x, y, 2, 42, C_TXT);
    rect(x + 28, y, 2, 42, C_TXT);
#endif
}

static void erase_cursor(int face)
{
#ifdef SG6
    int ex = 4 + face_gx[face] * 14;
    int ey = 6 + face_gy[face] * 12;
    rect_el(ex - 2, ey - 2, 16, 1, C_BG);
    rect_el(ex - 2, ey + 10, 16, 1, C_BG);
    rect_el(ex - 2, ey - 2, 1, 13, C_BG);
    rect_el(ex + 13, ey - 2, 1, 13, C_BG);
#else
    draw_face_stickers(face);
#endif
}

static void draw_hud(void)
{
    char buf[48];
    char num[10];
    rect(0, 0, 128, 24, C_PANEL);
#ifdef SG6
    num_buf(buf, "N", skill, " G");
    num_to_str(num, moves); scat(buf, num);
    scat(buf, " T");
    num_to_str(num, frame_no / 30); scat(buf, num);
    scat(buf, " ");
    {
        int n = slen(buf);
        buf[n] = face_letter[selected];
        buf[n + 1] = 0;
    }
    scat(buf, dir_cw ? ">" : "<");
    mini_text(1, 0, buf, C_PTXT);
#else
    num_buf(buf, "NIVEL ", skill, " GIROS ");
    num_to_str(num, moves); scat(buf, num);
    scat(buf, " TEMPO ");
    num_to_str(num, frame_no / 30); scat(buf, num);
    draw_text_xy(2, 3, buf, C_PTXT, 1);
    scopy(buf, "FACE ");
    buf[5] = face_letter[selected];
    buf[6] = 0;
    scat(buf, dir_cw ? " HORARIO" : " ANTIHORARIO");
    draw_text_xy(2, 13, buf, C_PTXT, 1);
#endif
    hud_dirty = 0;
}

static void draw_field(void)
{
    clear_screen();
    draw_hud();
    draw_net(1);
    draw_cursor();
#ifdef SG6
    mini_centered(40, "M GIRA Z DESFAZ");
    mini_centered(44, "SETAS ESCOLHEM");
#else
    draw_small_centered(160, "5 6 7 8 ESCOLHEM A FACE");
    draw_small_centered(170, "M HORARIO N ANTIHORARIO");
    draw_small_centered(180, "Z DESFAZ S EMBARALHA X SAI");
#endif
}

static void draw_title(void)
{
    char buf[40];
    clear_screen();
#ifdef SG6
    mini_centered(0, "RUBIK CUBE");
    mini_centered(3, "MARCELO C SILVA");
#else
    big_title("RUBIK CUBE");
#endif
    cube_solved_state();
    draw_net(1);
#ifdef SG6
    mini_centered(39, "MONTE CADA FACE");
    num_buf(buf, "NIVEL ", start_skill, " D MUDA");
    mini_centered(42, buf);
    mini_centered(45, "M COMECA H AJUDA");
#else
    num_buf(buf, "MONTE CADA FACE - NIVEL ", start_skill, "");
    txt2(156, 39, buf);
    txt2(164, 42, "D MUDA M COMECA H AJUDA");
    draw_small_centered(172, "PREPARADO POR");
    draw_small_centered(180, "MARCELO COELHO SILVA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt2(36, 7, "O CUBO VEM EMBARALHADO");
    txt2(48, 11, "GIRE AS FACES ATE CADA");
    txt2(60, 15, "FACE FICAR DE UMA LETRA");
    txt2(72, 19, "5 6 7 8 ESCOLHEM A FACE");
    txt2(84, 23, "M GIRA HORARIO");
    txt2(96, 27, "N GIRA ANTIHORARIO");
    txt2(108, 31, "U D L R F B GIRAM DIRETO");
    txt2(120, 35, "A INVERTE O SENTIDO");
    txt2(132, 39, "Z DESFAZ S EMBARALHA");
    txt2(144, 43, "M VOLTA");
}

static void draw_win(void)
{
    char buf[48];
    char num[10];
    clear_screen();
#ifdef SG6
    mini_centered(0, "CUBO MONTADO");
#else
    big_title("CUBO MONTADO");
#endif
    draw_net(1);
    num_buf(buf, "GIROS ", moves, " TEMPO ");
    num_to_str(num, frame_no / 30); scat(buf, num);
    txt2(158, 39, buf);
    num_buf(buf, "PONTOS ", (int)score, "");
    txt2(168, 42, buf);
    txt2(178, 45, "M DE NOVO X TITULO");
}

static void scramble(void)
{
    int i, face, last, n;
    cube_solved_state();
    n = scramble_moves[skill];
    last = -1;
    for (i = 0; i < n; i++) {
        face = (int)(rnd() % 6);
        if (face == last)
            face = (face + 1) % 6;
        last = face;
        rotate_face(face, (int)(rnd() & 1));
    }
    if (cube_is_solved())
        rotate_face(F_R, 1);
}

static void start_game(void)
{
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    (void)rnd();
    skill = start_skill;
    score = 0;
    moves = 0;
    frame_no = 0;
    history_len = 0;
    selected = F_F;
    dir_cw = 1;
    solved_flag = 0;
    prev_input = 0;
    game_state = 2;
    mirror_score();
    scramble();
    draw_field();
}

static void check_win(void)
{
    int pts;
    if (!cube_is_solved() || moves == 0)
        return;
    solved_flag = 1;
    pts = skill * 1000 - moves * 5 - (frame_no / 30) * 2;
    if (pts < 100)
        pts = 100;
    score = (unsigned int)pts;
    mirror_score();
    game_state = 3;
    draw_win();
    sfx_fanfare();
}

static void player_rotate(int face, int cw)
{
    if (history_len < 512)
        history[history_len++] =
            (unsigned char)(face * 2 + cw);
    rotate_face(face, cw);
    moves++;
    blip(120 + face * 30);
    draw_net(0);
    draw_cursor();
    hud_dirty = 1;
    check_win();
}

static void player_undo(void)
{
    int code, face, cw;
    if (history_len == 0) {
        blip(320);
        return;
    }
    code = history[--history_len];
    face = code / 2;
    cw = code & 1;
    rotate_face(face, cw ? 0 : 1);
    if (moves > 0)
        moves--;
    blip(240);
    draw_net(0);
    draw_cursor();
    hud_dirty = 1;
    check_win();
}

static void move_cursor(int dx, int dy)
{
    int gx = face_gx[selected] + dx;
    int gy = face_gy[selected] + dy;
    int f, old;
    if (gy == 1) {
        if (gx < 0) gx = 3;
        if (gx > 3) gx = 0;
    }
    for (f = 0; f < 6; f++) {
        if (face_gx[f] == gx && face_gy[f] == gy) {
            old = selected;
            erase_cursor(old);
            selected = f;
            draw_cursor();
            hud_dirty = 1;
            blip(400);
            return;
        }
    }
}

static void gaming_mode_init(void);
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
    int i;
    game_state = 0;
    score = 0;
    skill = 1;
    start_skill = 1;
    moves = 0;
    frame_no = 0;
    selected = F_F;
    dir_cw = 1;
    solved_flag = 0;
    history_len = 0;
    hud_dirty = 0;
    sfx_timer = 0;
    seed_counter = 0;
    prev_input = 0;
    rng_state = 0xACE1U;
    cube_solved_state();
    for (i = 0; i < 54; i++)
        prev_cube[i] = 255;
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
        int input, fire_held, fire_edge, edge;
        static int fire_prev_g;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        edge = input & ~prev_input;
        prev_input = input;
        if (sfx_timer > 0) {
            sfx_timer--;
            if (sfx_timer == 0) {
                ay_tone(0, 0, 0);
                ay_noise(16, 0);
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'D') {
                start_skill++;
                if (start_skill > 4)
                    start_skill = 1;
                draw_title();
                blip(192);
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                start_game();
                fire_prev_g = 1;
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_game();
                fire_prev_g = 1;
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            frame_no++;
            if ((frame_no % 30) == 0)
                hud_dirty = 1;
            if (control_joystick_mode) {
                if (edge & MOVE_LEFT) move_cursor(-1, 0);
                if (edge & MOVE_RIGHT) move_cursor(1, 0);
                if (edge & MOVE_UP) move_cursor(0, -1);
                if (edge & MOVE_DOWN) move_cursor(0, 1);
                if (fire_edge)
                    player_rotate(selected,
                        (input & MOVE_DOWN) ? 0 : 1);
            } else if (ev_char == '5') {
                move_cursor(-1, 0);
            } else if (ev_char == '8') {
                move_cursor(1, 0);
            } else if (ev_char == '7') {
                move_cursor(0, -1);
            } else if (ev_char == '6') {
                move_cursor(0, 1);
            } else if (ev_char == 'M' || ev_char == '\\') {
                player_rotate(selected, 1);
            } else if (ev_char == 'N') {
                player_rotate(selected, 0);
            } else if (ev_char == 'A') {
                dir_cw = dir_cw ? 0 : 1;
                hud_dirty = 1;
                blip(180);
            } else if (ev_char == 'Z') {
                player_undo();
            } else if (ev_char == 'S') {
                start_game();
                fire_prev_g = 1;
            } else if (ev_char == 'X') {
                game_state = 0;
                draw_title();
            } else if (ev_char == 'U' || ev_char == 'D'
                       || ev_char == 'L' || ev_char == 'R'
                       || ev_char == 'F' || ev_char == 'B') {
                int f;
                for (f = 0; f < 6; f++)
                    if (face_letter[f] == ev_char)
                        break;
                if (f < 6 && f != selected) {
                    int old = selected;
                    erase_cursor(old);
                    selected = f;
                }
                if (f < 6)
                    player_rotate(f, dir_cw);
            }
            if (game_state == 2 && hud_dirty)
                draw_hud();
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                game_state = 0;
                draw_title();
            } else if ((control_joystick_mode && fire_edge)
                       || (!control_joystick_mode
                           && (ev_char == 'M'
                               || ev_char == '\\'))) {
                start_game();
                fire_prev_g = 1;
            }
        }
        frame_wait();
    }
    return 0;
}
