/*
 * TROCA DECLARADA: o titulo pedido para a sequencia 57
 * era AFTER BURNER, mas nao se confirmou edicao ZX81
 * dele em descricoes publicas: After Burner (Sega,
 * 1987, arcade) consta para ZX Spectrum 48K/128K
 * (Activision, 1988) e outras maquinas, sem ZX81 nas
 * listas de plataformas. Por isso esta conversao e de
 * outro classico ZX81 confirmado e ainda nao
 * convertido no conjunto (conferido contra os 224
 * slugs do repositorio e as pastas ja criadas da
 * sequencia 57): GALAXY INVADERS.
 *
 * GALAXY INVADERS ZX81 -> CCE MC-1000
 * -----------------------------------
 * Edicao ZX81 confirmada em descricoes publicas:
 * Galaxy Invaders, jogo em codigo de maquina para
 * ZX81 16K (cassete de jogos da epoca, anunciado na
 * Sinclair User de 1982), em que frotas de naves
 * alienigenas em voo rasante e mergulho ("swooping
 * and diving alien craft") devem ser repelidas pela
 * nave do jogador na base da tela, atirando para
 * cima. Recriacao original, escrita do zero em C
 * (z88dk, +mc1000), a partir dessa descricao. Nenhuma
 * ROM foi baixada e nenhum codigo, texto, desenho ou
 * som de edicao alguma foi copiado. Pontuacao, vidas,
 * niveis, habilidade, bombas alienigenas e nave-mae
 * dourada sao adaptacoes declaradas desta conversao
 * (a descricao publica e curta).
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 57 do conjunto ZX 81 - MC 1000. Modo de
 * jogo do MC-1000 (-subtype=gaming, TLOAD, pagina de
 * variaveis reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz
 * do teclado direto pelo AY-3-8910 com reg7 reescrito
 * a cada varredura, desenho incremental (nave,
 * alienigenas, tiros, bombas e HUD so redesenham
 * quando mudam), quem comeca escolhe teclado/joystick
 * (Q e baixo do joystick 1). Tres versoes: CG6
 * colorida (128x192, CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, $80=$9E) e blocos
 * SG6 (-DSG6, 64x48, $80=$60; A/S global, sem misturar
 * texto com blocos, placar em letras de bloco;
 * EMU1000 nao renderiza SG6). BSS abaixo de $4000
 * (16 KB). Sem soma de comparacoes booleanas.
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
#define C_BRICK   3
#define C_BOMB    0
#define C_BRICK2    1
#define C_BAT   1
#define C_BAT2    3
#define C_GOLD   1
#define C_GROUND  0
#define C_CRACK 3
#define C_MORTAR    4
#define C_PANEL  4
#define C_PTXT   1
#define C_DARK  4
#elif defined(MONO)
#define C_BG     1
#define C_TXT    0
#define C_STAR   0
#define C_BRICK   0
#define C_BOMB    0
#define C_BRICK2    1
#define C_BAT   0
#define C_BAT2    0
#define C_GOLD   0
#define C_GROUND  0
#define C_CRACK 0
#define C_MORTAR    1
#define C_PANEL  0
#define C_PTXT   1
#define C_DARK  1
#define BG_BYTE  0xFF
#else
#define C_BG     2
#define C_TXT    1
#define C_STAR   1
#define C_BRICK   3
#define C_BOMB    0
#define C_BRICK2    1
#define C_BAT   1
#define C_BAT2    3
#define C_GOLD   1
#define C_GROUND  0
#define C_CRACK 3
#define C_MORTAR    2
#define C_PANEL  3
#define C_PTXT   1
#define C_DARK  2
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
static void txt3(int y, int ysg, const char *s, const char *curto)
{
#ifdef SG6
    mini_centered(ysg, curto);
    (void)y; (void)s;
#else
    draw_small_centered(y, s);
    (void)ysg; (void)curto;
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
 * GALAXY INVADERS: frotas alienigenas em voo rasante
 * e mergulho descem sobre a nave do jogador na base;
 * atire para cima e destrua a meta do nivel antes
 * que pousem ou acertem a nave. Adaptacoes declaradas
 * (descricao publica curta): tres vidas, habilidade
 * 1 a 5 (D no titulo) acelera os alienigenas e
 * multiplica os pontos, niveis com frotas mais
 * rapidas e numerosas, bombas alienigenas que caem
 * sobre a nave, mergulhadores que miram o jogador e
 * nave-mae dourada rara cruzando o topo valendo
 * cinco alienigenas. Alienigena que pousa ou acerta
 * a nave custa uma vida. */
#define MAXAL 8
#define MAXSH 4
#define GROUND_Y 184

int game_state;                 /* 0 titulo 1 ajuda 2 jogo 3 fim */
unsigned int score;
int skill, start_skill;
int lives, level, kills, deaths;
int shots_fired, bombs_dropped, divers, spawned;
int gold_kills, landed;
int player_x, player_y;
int aliens_active, goal;
int paused, frame_no, invuln;
static int alien_x[MAXAL], alien_y[MAXAL];   /* y em 1/16 px */
static int alien_vx[MAXAL], alien_vy[MAXAL];
static int alien_type[MAXAL];   /* 0 normal 1 dourada */
static int alien_state[MAXAL];  /* 0 rasante 1 mergulho */
static int alien_on[MAXAL];
static int alien_prev_x[MAXAL], alien_prev_y[MAXAL];
static int shot_x[MAXSH], shot_y[MAXSH], shot_on[MAXSH];
static int shot_prev_x[MAXSH], shot_prev_y[MAXSH];
static int bomb_x[MAXSH], bomb_y[MAXSH], bomb_on[MAXSH];
static int bomb_prev_x[MAXSH], bomb_prev_y[MAXSH];
static int spawn_timer, caught_level, fire_cd;
static int prev_px, prev_py;
static int sfx_timer, msg_timer, hud_dirty, anim;
static int fire_prev_u, seed_counter;
static unsigned int rng_state;
static char msg[32];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}
static int iabs(int v) { return v < 0 ? -v : v; }
static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(score >> 8);
}
static void add_score(int n)
{
    if (n > 0) {
        score += (unsigned int)n;
        if (score > 65000U) score = 65000U;
    }
    mirror_score();
    hud_dirty = 1;
}
static void blip(int period)
{
    ay_tone(0, period, 9);
    sfx_timer = 3;
}
static void set_msg(const char *s)
{
    scopy(msg, s);
    msg_timer = 150;
    hud_dirty = 1;
}

#ifndef SG6
static void fast_text(int x, int y, const char *s,
                      unsigned char c)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++) {
            col = 0;
            while (col < 3) {
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
                    int start = col;
                    while (col < 3
                           && (g[r] & (col == 0 ? 4
                                       : col == 1 ? 2 : 1)))
                        col++;
                    rect(x + start, y + r, col - start, 1, c);
                } else {
                    col++;
                }
            }
        }
        x += 4;
    }
}
#endif

static void draw_hud(void)
{
    char buf[40];
    char num[10];
    rect(0, 0, 128, 16, C_PANEL);
#ifdef SG6
    num_buf(buf, "PTS", (int)score, " V");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " N");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " H");
    num_to_str(num, skill); scat(buf, num);
    mini_text(0, 0, buf, C_PTXT);
#else
    num_buf(buf, "PTS ", (int)score, " VIDAS ");
    num_to_str(num, lives); scat(buf, num);
    scat(buf, " NIVEL ");
    num_to_str(num, level); scat(buf, num);
    fast_text(2, 3, buf, C_PTXT);
    if (msg_timer > 0) {
        fast_text(2, 10, msg, C_PTXT);
    } else {
        num_buf(buf, "HAB ", skill, " ABATIDOS ");
        num_to_str(num, caught_level); scat(buf, num);
        scat(buf, "/");
        num_to_str(num, goal); scat(buf, num);
        fast_text(2, 10, buf, C_PTXT);
    }
#endif
    hud_dirty = 0;
}

static void draw_alien_at(int x, int y, int type, int state)
{
    unsigned char body = type == 1 ? C_GOLD : C_BRICK;
    rect(x - 7, y - 3, 15, 5, body);
    rect(x - 4, y - 6, 9, 3, body);
    rect(x - 2, y - 5, 2, 2, C_MORTAR);
    rect(x + 1, y - 5, 2, 2, C_MORTAR);
    rect(x - 9, y + 1, 3, 2, C_BAT2);
    rect(x + 7, y + 1, 3, 2, C_BAT2);
    if (state == 1)
        rect(x - 1, y + 2, 3, 4, C_CRACK);
}

static void erase_alien_at(int x, int y)
{
    rect(x - 10, y - 7, 21, 14, C_BG);
}

static void draw_ship_at(int x, int y)
{
    rect(x - 1, y - 7, 3, 6, C_BAT2);
    rect(x - 4, y - 2, 9, 4, C_BAT);
    rect(x - 9, y + 1, 19, 3, C_BAT);
    rect(x - 9, y + 4, 4, 2, C_BAT2);
    rect(x + 6, y + 4, 4, 2, C_BAT2);
    rect(x - 1, y + 4, 3, 3, C_CRACK);
}

static void draw_ground(void)
{
    int x;
    rect(0, GROUND_Y, 128, 8, C_GROUND);
    for (x = 4; x < 128; x += 12)
        rect(x, GROUND_Y + 2, 5, 2, C_MORTAR);
}

static void draw_sky(void)
{
    int i;
    unsigned int s = 0x51A7U;
    for (i = 0; i < 30; i++) {
        int x, y;
        s = s * 25173U + 13849U;
        x = (int)((s >> 8) % 124) + 2;
        s = s * 25173U + 13849U;
        y = 20 + (int)((s >> 8) % 130);
        rect(x, y, 2, 2, C_STAR);
    }
}

static void draw_entities(void)
{
    int i;
    if (player_x != prev_px || player_y != prev_py) {
        if (prev_px > -30)
            rect(prev_px - 11, prev_py - 8, 23, 16, C_BG);
        if (invuln == 0 || (anim & 4) == 0)
            draw_ship_at(player_x, player_y);
        prev_px = player_x;
        prev_py = player_y;
    }
    for (i = 0; i < MAXAL; i++) {
        int ay;
        if (!alien_on[i])
            continue;
        ay = alien_y[i] >> 4;
        if (alien_prev_x[i] > -30
            && (alien_prev_x[i] != alien_x[i]
                || alien_prev_y[i] != ay))
            erase_alien_at(alien_prev_x[i], alien_prev_y[i]);
        draw_alien_at(alien_x[i], ay, alien_type[i],
                      alien_state[i]);
        alien_prev_x[i] = alien_x[i];
        alien_prev_y[i] = ay;
    }
    for (i = 0; i < MAXSH; i++) {
        if (shot_prev_x[i] > -30
            && (!shot_on[i] || shot_prev_x[i] != shot_x[i]
                || shot_prev_y[i] != shot_y[i]))
            rect(shot_prev_x[i] - 1, shot_prev_y[i] - 4,
                 3, 7, C_BG);
        if (shot_on[i]) {
            rect(shot_x[i] - 1, shot_y[i] - 4, 3, 6, C_GOLD);
            shot_prev_x[i] = shot_x[i];
            shot_prev_y[i] = shot_y[i];
        } else {
            shot_prev_x[i] = -40;
        }
        if (bomb_prev_x[i] > -30
            && (!bomb_on[i] || bomb_prev_x[i] != bomb_x[i]
                || bomb_prev_y[i] != bomb_y[i]))
            rect(bomb_prev_x[i] - 2, bomb_prev_y[i] - 2,
                 5, 7, C_BG);
        if (bomb_on[i]) {
            rect(bomb_x[i] - 2, bomb_y[i] - 2, 5, 5, C_BOMB);
            rect(bomb_x[i] - 1, bomb_y[i] - 4, 2, 2, C_CRACK);
            bomb_prev_x[i] = bomb_x[i];
            bomb_prev_y[i] = bomb_y[i];
        } else {
            bomb_prev_x[i] = -40;
        }
    }
    /* repinta por cima dos rastros de tiro/bomba */
    for (i = 0; i < MAXAL; i++)
        if (alien_on[i])
            draw_alien_at(alien_x[i], alien_y[i] >> 4,
                          alien_type[i], alien_state[i]);
    if (invuln == 0 || (anim & 4) == 0)
        draw_ship_at(player_x, player_y);
}

static void draw_field(void)
{
    int i;
    clear_screen();
    draw_sky();
    draw_hud();
    draw_ground();
    prev_px = -40;
    prev_py = -40;
    for (i = 0; i < MAXAL; i++) {
        alien_prev_x[i] = -40;
        alien_prev_y[i] = -40;
    }
    for (i = 0; i < MAXSH; i++) {
        shot_prev_x[i] = -40;
        bomb_prev_x[i] = -40;
    }
    draw_entities();
}

static void draw_title_scene(void)
{
#ifdef SG6
    draw_alien_at(24, 116, 0, 0);
    draw_alien_at(58, 110, 1, 0);
    draw_alien_at(92, 120, 0, 1);
    draw_alien_at(112, 108, 0, 0);
    draw_ship_at(58, 134);
#else
    draw_alien_at(24, 128, 0, 0);
    draw_alien_at(58, 120, 1, 0);
    draw_alien_at(92, 132, 0, 1);
    draw_alien_at(112, 118, 0, 0);
    draw_ship_at(58, 148);
#endif
    draw_ground();
}

static void draw_title(void)
{
    char buf[40];
    char buf2[20];
    clear_screen();
#ifdef SG6
    mini_centered(1, "GALAXY");
    mini_centered(5, "INVADERS");
#else
    big_title("GALAXY");
    draw_text_xy(32, 20, "INVADERS", C_TXT, 2);
#endif
    txt3(40, 9, "FROTAS EM MERGULHO", "MERGULHAM");
    txt3(52, 13, "ATIRE E REPELE A INVASAO", "ATIRE P CIMA");
    txt3(64, 17, "NAO DEIXE POUSAREM", "SEM POUSO");
    num_buf(buf, "HABILIDADE ", start_skill, " - D MUDA");
    num_buf(buf2, "HAB ", start_skill, " D MUDA");
    txt3(76, 21, buf, buf2);
    txt3(88, 25, "M COMECA NO TECLADO", "M TECLADO");
#ifndef SG6
    txt2(98, 28, "FOGO COMECA NO JOYSTICK");
    txt2(108, 32, "H AJUDA");
#endif
    draw_title_scene();
#ifdef SG6
    mini_centered(38, "PREPARADO POR");
    mini_centered(42, "MARCELO C SILVA");
    sg_plot_el(62, 44, C_TXT);
#elif defined(MONO)
    rect(0, 192 - 38, 128, 38, C_BG);
    draw_ground();
    draw_text_xy(38, 160, "PREPARADO POR", 0, 1);
    draw_text_xy(22, 170, "MARCELO COELHO SILVA", 0, 1);
    rect(103, 174, 2, 2, 0);
#else
    rect(0, 192 - 38, 128, 38, 3);
    draw_ground();
    txt2(160, 40, "PREPARADO POR");
    txt3(170, 44, "MARCELO COELHO SILVA", "MARCELO C SILVA");
    rect(103, 174, 2, 2, C_TXT);
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    txt3(40, 8, "5 8 MOVEM A NAVE", "5 8 MOVEM");
    txt3(56, 12, "7 6 SOBE E DESCE", "7 6 SOBE DESCE");
    txt3(72, 16, "M OU FOGO ATIRA", "FOGO ATIRA");
    txt3(88, 20, "ABATA A META DO NIVEL", "ABATA A META");
    txt3(104, 24, "POUSO CUSTA VIDA", "POUSO CUSTA VIDA");
    txt3(120, 28, "DESVIE DAS BOMBAS", "DESVIE BOMBAS");
    txt3(136, 32, "3 VIDAS HAB 1 A 5", "3 VIDAS HAB 1-5");
    txt3(156, 38, "ENTER PAUSA X SAI", "ENTER PAUSA");
}

static void clear_aliens(void)
{
    int i;
    for (i = 0; i < MAXAL; i++) {
        alien_on[i] = 0;
        alien_prev_x[i] = -40;
    }
    for (i = 0; i < MAXSH; i++) {
        shot_on[i] = 0;
        bomb_on[i] = 0;
        shot_prev_x[i] = -40;
        bomb_prev_x[i] = -40;
    }
    aliens_active = 0;
}

static void setup_level(void)
{
    goal = 10 + level * 2;
    caught_level = 0;
    player_x = 64;
    player_y = 172;
    clear_aliens();
    spawn_timer = 15;
    fire_cd = 0;
    invuln = 45;
    fire_prev_u = 1;
    hud_dirty = 1;
    draw_field();
}

static void start_game(void)
{
    seed_counter++;
    rng_state = (unsigned int)(0xACE1U
                + (unsigned int)seed_counter * 0x1F3BU);
    score = 0;
    mirror_score();
    skill = start_skill;
    lives = 3;
    level = 1;
    kills = 0;
    deaths = 0;
    shots_fired = 0;
    bombs_dropped = 0;
    divers = 0;
    gold_kills = 0;
    landed = 0;
    spawned = 0;
    paused = 0;
    anim = 0;
    set_msg("REPELE A INVASAO");
    game_state = 2;
    setup_level();
}

static void end_game(const char *why)
{
    char buf[40];
    char num[10];
    game_state = 3;
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    txt2(44, 10, why);
    num_buf(buf, "PTS ", (int)score, " NIVEL ");
    num_to_str(num, level); scat(buf, num);
    txt2(64, 16, buf);
    num_buf(buf, "ABATIDOS ", kills, " POUSOS ");
    num_to_str(num, landed); scat(buf, num);
    txt2(80, 21, buf);
    txt3(104, 27, "M OU FOGO JOGA DE NOVO", "M JOGA DE NOVO");
    txt3(120, 32, "X VOLTA AO TITULO", "X TITULO");
    sfx_doom();
}

static void to_title(void)
{
    game_state = 0;
    paused = 0;
    clear_aliens();
    draw_title();
}

static void lose_life(const char *why)
{
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        end_game(why);
        return;
    }
    set_msg(why);
    invuln = 120;
    player_x = 64;
    player_y = 172;
    prev_px = -40;
    hud_dirty = 1;
}

static void spawn_alien(void)
{
    int i, r, maxact;
    maxact = 3 + level / 2 + skill / 2;
    if (maxact > MAXAL) maxact = MAXAL;
    if (aliens_active >= maxact)
        return;
    for (i = 0; i < MAXAL; i++)
        if (!alien_on[i])
            break;
    if (i >= MAXAL)
        return;
    alien_on[i] = 1;
    alien_x[i] = 14 + (int)(rnd() % 100);
    alien_y[i] = 26 << 4;
    alien_vx[i] = (rnd() & 1) ? 1 : -1;
    if (skill > 3)
        alien_vx[i] *= 2;
    alien_vy[i] = 6 + skill * 2 + level * 2
        + (int)(rnd() % 6);
    if (alien_vy[i] > 34) alien_vy[i] = 34;
    r = (int)(rnd() % 16);
    alien_type[i] = (r == 0) ? 1 : 0;
    alien_state[i] = 0;
    if (alien_type[i] == 1) {
        alien_y[i] = 24 << 4;
        alien_vy[i] = 2;
        alien_vx[i] = alien_x[i] < 64 ? 2 : -2;
    }
    alien_prev_x[i] = -40;
    aliens_active++;
    spawned++;
}

static void remove_alien(int i)
{
    if (alien_prev_x[i] > -30)
        erase_alien_at(alien_prev_x[i], alien_prev_y[i]);
    alien_on[i] = 0;
    alien_prev_x[i] = -40;
    aliens_active--;
    draw_ground();
    prev_px = -40;
}

static void drop_bomb(int x, int y)
{
    int i;
    for (i = 0; i < MAXSH; i++)
        if (!bomb_on[i])
            break;
    if (i >= MAXSH)
        return;
    bomb_on[i] = 1;
    bomb_x[i] = x;
    bomb_y[i] = y + 6;
    bomb_prev_x[i] = -40;
    bombs_dropped++;
}

static void fire_shot(void)
{
    int i;
    for (i = 0; i < MAXSH; i++)
        if (!shot_on[i])
            break;
    if (i >= MAXSH)
        return;
    shot_on[i] = 1;
    shot_x[i] = player_x;
    shot_y[i] = player_y - 10;
    shot_prev_x[i] = -40;
    shots_fired++;
    fire_cd = 11;
    blip(64);
}

static void update_game(int input, int fire_held)
{
    int i, j;
    anim++;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            hud_dirty = 1;
    }
    if (invuln > 0)
        invuln--;

    if (input & MOVE_LEFT) player_x -= 3;
    if (input & MOVE_RIGHT) player_x += 3;
    if (input & MOVE_UP) player_y -= 2;
    if (input & MOVE_DOWN) player_y += 2;
    player_x = clampi(player_x, 12, 116);
    player_y = clampi(player_y, 148, 176);
    if (fire_cd > 0)
        fire_cd--;
    if (fire_held && fire_cd == 0)
        fire_shot();
    fire_prev_u = fire_held;

    if (--spawn_timer <= 0) {
        int period = 72 - skill * 7 - level * 5;
        if (period < 24) period = 24;
        spawn_timer = period + (int)(rnd() % 24);
        spawn_alien();
    }

    /* tiros sobem e acertam */
    for (i = 0; i < MAXSH; i++) {
        if (!shot_on[i])
            continue;
        shot_y[i] -= 6;
        if (shot_y[i] < 18) {
            shot_on[i] = 0;
            continue;
        }
        for (j = 0; j < MAXAL; j++) {
            int ay;
            if (!alien_on[j])
                continue;
            ay = alien_y[j] >> 4;
            if (iabs(shot_x[i] - alien_x[j]) <= 8
                && shot_y[i] <= ay + 4
                && shot_y[i] >= ay - 8) {
                int type = alien_type[j];
                shot_on[i] = 0;
                remove_alien(j);
                kills++;
                caught_level++;
                if (type == 1) {
                    gold_kills++;
                    add_score(50 * skill);
                    set_msg("NAVE-MAE ABATIDA");
                    sfx_enc();
                } else {
                    add_score(10 * skill);
                    blip(96);
                    hud_dirty = 1;
                }
                break;
            }
        }
    }

    /* alienigenas em voo rasante e mergulho */
    for (i = 0; i < MAXAL; i++) {
        int ay;
        if (!alien_on[i])
            continue;
        ay = alien_y[i] >> 4;
        if (alien_state[i] == 0 && alien_type[i] == 0
            && ay > 60 && (rnd() % 240) == 0) {
            alien_state[i] = 1;
            alien_vy[i] = 30 + skill * 4;
            divers++;
            set_msg("MERGULHO");
        }
        if (alien_state[i] == 1) {
            if (alien_x[i] < player_x)
                alien_x[i]++;
            else if (alien_x[i] > player_x)
                alien_x[i]--;
        } else {
            alien_x[i] += alien_vx[i];
            if (alien_x[i] < 12) {
                alien_x[i] = 12;
                alien_vx[i] = -alien_vx[i];
            }
            if (alien_x[i] > 116) {
                alien_x[i] = 116;
                alien_vx[i] = -alien_vx[i];
            }
            if ((anim & 31) == 0 && alien_type[i] == 0)
                alien_vx[i] = -alien_vx[i];
        }
        alien_y[i] += alien_vy[i];
        ay = alien_y[i] >> 4;
        if (alien_type[i] == 0 && ay > 44 && ay < 150
            && (rnd() % 300) == 0)
            drop_bomb(alien_x[i], ay);
        /* colisao com a nave */
        if (invuln == 0
            && iabs(alien_x[i] - player_x) <= 10
            && ay + 4 >= player_y - 7
            && ay - 6 <= player_y + 6) {
            remove_alien(i);
            lose_life("NAVE ATINGIDA");
            if (game_state != 2)
                return;
            continue;
        }
        /* pouso */
        if (ay + 4 >= GROUND_Y) {
            remove_alien(i);
            landed++;
            if (invuln > 0) {
                hud_dirty = 1;
            } else {
                lose_life("ALIENIGENA POUSOU");
                if (game_state != 2)
                    return;
            }
            continue;
        }
    }

    /* bombas caem */
    for (i = 0; i < MAXSH; i++) {
        if (!bomb_on[i])
            continue;
        bomb_y[i] += 4;
        if (bomb_y[i] >= GROUND_Y) {
            bomb_on[i] = 0;
            continue;
        }
        if (invuln == 0
            && iabs(bomb_x[i] - player_x) <= 8
            && bomb_y[i] >= player_y - 8
            && bomb_y[i] <= player_y + 6) {
            bomb_on[i] = 0;
            lose_life("BOMBA NA NAVE");
            if (game_state != 2)
                return;
        }
    }

    if (caught_level >= goal) {
        level++;
        add_score(100 * skill);
        sfx_fanfare();
        set_msg("NIVEL SEGUINTE");
        setup_level();
        return;
    }

    draw_entities();
    if (hud_dirty)
        draw_hud();
}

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
    game_state = 0;
    score = 0;
    skill = 1;
    start_skill = 1;
    lives = 3;
    level = 1;
    kills = 0;
    shots_fired = 0;
    deaths = 0;
    bombs_dropped = 0;
    divers = 0;
    gold_kills = 0;
    landed = 0;
    spawned = 0;
    player_x = 64;
    player_y = 172;
    aliens_active = 0;
    goal = 12;
    paused = 0;
    frame_no = 0;
    invuln = 0;
    spawn_timer = 15;
    caught_level = 0;
    fire_cd = 0;
    clear_aliens();
    prev_px = -40;
    prev_py = -40;
    sfx_timer = 0;
    msg_timer = 0;
    hud_dirty = 0;
    anim = 0;
    fire_prev_u = 0;
    seed_counter = 0;
    rng_state = 0xACE1U;
    scopy(msg, "");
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
        int input, fire_held, fire_edge;
        static int fire_prev_g;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        fire_edge = 0;
        if (fire_held && !fire_prev_g)
            fire_edge = 1;
        fire_prev_g = fire_held;
        if (!paused)
            frame_no++;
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
                if (start_skill > 5)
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
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused)
                    txt2(60, 14, "PAUSA");
                else
                    draw_field();
            } else if (!paused) {
                update_game(input, fire_held);
            }
        } else if (game_state == 3) {
            if (ev_char == 'X' && !control_joystick_mode) {
                to_title();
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
