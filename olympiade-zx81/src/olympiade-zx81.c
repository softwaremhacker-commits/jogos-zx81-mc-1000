/*
 * OLYMPIADE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o pedido era Track & Field, mas as
 * descricoes publicas NAO confirmam edicao ZX81 dele
 * (arcade Konami 1983; computadores: Commodore 64,
 * ZX Spectrum 48K em 1988, MSX, Apple II - sem ZX81;
 * a Sinclair Library lista Track and Field como
 * ZX-Spectrum 48K). Substituto escolhido: Olympiade,
 * jogo ZX81 16K de 1984 confirmado na lista publica
 * Sinclair Library, slug olympiade-zx81 livre no
 * repositorio e na sequencia 51 (sem repetir Daley
 * Thompson's Decathlon, Hyper Sports e Combat School).
 * Regras do genero nas descricoes publicas de atletismo
 * da epoca: correr alternando duas teclas ou balancando
 * o joystick o mais rapido possivel, botao de acao no
 * momento certo nas provas de campo, indice de
 * classificacao por prova e vidas perdidas ao falhar.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes; nenhuma ROM baixada, nenhum
 * codigo, desenho ou som copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 51 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * proprio), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (atleta, rival,
 * barreira e projetil), quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1). CG6 128x192
 * CSS=0 $80=$98, fiel RG6/HGR -DMONO $80=$9E, SG6
 * -DSG6 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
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
#define C_ACC     3
#define C_GHOST   0
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   1
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#else
/* CG6: noite azul, fantasma verde, feixes vermelhos */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_EYE     2
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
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

static void rect(int x, int y, int w, int h,
                 unsigned char c)
{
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01}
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

static const unsigned char font[39][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2},
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    return font[0];
}

#ifndef SG6
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,(ix+4)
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
    ld b,a
    ld l,(ix+6)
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
                if (g[r] & (4 >> col)) {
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

#ifdef SG6
/* letras de bloco 3x3 (placar/painel SG6) */
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (g[r * 2] & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

/* linha de texto: apaga a faixa e escreve centrado.
 * row 0..11 nas telas de painel; no jogo, pos e o y
 * (pixels CG6/RG6, elementos SG6). */
static void text_at(int pos, const char *s, unsigned char c)
{
    int x;
#ifdef SG6
    rect_el(0, pos, 64, 3, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row * 4, s, c);
#else
    text_at(row * 16, s, c);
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
static unsigned int ev_prev;
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE};
    static const unsigned char mask[8] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08};
    static const char chars[8] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 8; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 8; i++)
        if ((cur & (1 << i)) && !(ev_prev & (1 << i))) {
            ev_char = chars[i];
            break;
        }
    ev_prev = cur;
}

static void input_reset(void)
{
    ev_prev = 0;
    ev_char = 0;
}

int held_p, held_o, held_a, held_s, held_k, held_l;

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
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    if (!control_joystick_mode) {
        /* P O A S K L seguradas (cerco e ajuste) */
        static const unsigned char latch[6] =
            {0xFE, 0x7F, 0xFD, 0xF7, 0xF7, 0xEF};
        static const unsigned char mask[6] =
            {0x04, 0x02, 0x01, 0x04, 0x02, 0x02};
        int *held[6];
        int i;
        held[0] = &held_p;
        held[1] = &held_o;
        held[2] = &held_a;
        held[3] = &held_s;
        held[4] = &held_k;
        held[5] = &held_l;
        for (i = 0; i < 6; i++)
            if (scan_line(latch[i]) & mask[i])
                *held[i] = 1;
        if (scan_line(0xDF) & 0x02)
            input_fire_key = 1;           /* M */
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
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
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

static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    if (kind == 4)
        ay_noise(12, 8);
    beep(per[kind], 10, kind == 3 ? 6 : 3);
    if (kind == 4)
        ay_noise(16, 0);
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)
static void small_text_at(int pos, const char *s,
                          unsigned char c)
{
#ifdef SG6
    text_at(pos, s, c);
#else
    int x;
    rect(0, pos, 128, 8, C_BG);
    x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 1, s, c, 1);
#endif
}

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}


/* ---------------- o jogo ----------------------------------------
 * Olympiade (ZX81 16K, 1984, na lista publica Sinclair
 * Library): atletismo de estadio no espirito das
 * descricoes publicas do genero - correr alternando
 * duas teclas (ou balancando o joystick) o mais rapido
 * possivel e usar o botao de acao no momento certo nas
 * provas de campo. Recriacao arcade original com
 * 4 provas: 100 metros, salto em distancia, lancamento
 * de dardo e 60 metros com barreiras. Classificar na
 * prova avanca; falhar custa uma vida e repete a prova;
 * 3 vidas; completar 2 voltas (8 provas, indices mais
 * duros na segunda) vence. Adaptacoes no README. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int event_no, events_done, qualified, attempts;
int speed, pos_dm, rival_dm, timer_frames, actions;
int result_value, hurdles_hit, fouls, end_reason;
int rounds_done, freeze_timer, freeze_kind;
int phase, air_timer, next_hurdle_dm;
static int msg_timer, prev_input, pending_after;
static unsigned int rng_state;
static int header_cache, footer_code;
static int last_side, decay_timer, leg_phase;
static int proj_x, proj_y, proj_vy, drawn_once;
static int old_ax, old_ay, old_rx, old_px, old_py;
static int old_hx, result_ok;

#define EV_100M 0
#define EV_JUMP 1
#define EV_JAV  2
#define EV_HURD 3

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    if (game_state == 2 || game_state == 5) {
        if (score > hi_score) hi_score = score;
    }
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    if (v < 0) {
        scat(buf, label);
        scat(buf, "-");
        num_to_str(num, -v);
        scat(buf, num);
        return;
    }
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void rect_log(int x, int y, int w, int h,
                     unsigned char c)
{
#ifdef SG6
    int ew = (w + 1) / 2;
    int eh = (h + 3) / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

static void plot_log(int x, int y, unsigned char c)
{
    if (x < 0 || y < 0 || x >= 128 || y >= 192)
        return;
#ifdef SG6
    sg_plot_el(x / 2, y / 4, c);
#else
#ifdef MONO
    plot_raw(x, y, c ? 3 : 0);
#else
    plot_raw(x, y, c);
#endif
#endif
}

static const char *event_name(int e)
{
    if (e == EV_100M) return "100 METROS";
    if (e == EV_JUMP) return "SALTO DISTANCIA";
    if (e == EV_JAV) return "DARDO";
    return "60M BARREIRAS";
}

/* indice de classificacao da prova (tempo em
 * centesimos nas corridas, cm nas de campo) */
static int qualify_mark(int e)
{
    int hard = (level_no - 1) + (skill_mode - 1);
    if (e == EV_100M) return 1400 - hard * 80;
    if (e == EV_JUMP) return 540 + hard * 40;
    if (e == EV_JAV) return 4300 + hard * 400;
    return 700 - hard * 50;
}

static int event_goal_dm(int e)
{
    if (e == EV_100M) return 1000;
    if (e == EV_HURD) return 600;
    return 400;                 /* corrida de impulso */
}

/* ---------------- desenho -------------------------------------- */

#define GROUND_Y 132

static void draw_athlete(int x, int y, unsigned char body,
                         int leg)
{
    rect_log(x + 2, y, 4, 4, C_SKIN);       /* cabeca */
    rect_log(x + 2, y + 4, 4, 7, body);     /* tronco */
    if (leg & 1) {
        rect_log(x, y + 11, 3, 7, body);
        rect_log(x + 5, y + 11, 3, 5, body);
        rect_log(x - 2, y + 5, 3, 3, body);
        rect_log(x + 6, y + 6, 3, 3, body);
    } else {
        rect_log(x + 5, y + 11, 3, 7, body);
        rect_log(x, y + 11, 3, 5, body);
        rect_log(x + 6, y + 5, 3, 3, body);
        rect_log(x - 2, y + 6, 3, 3, body);
    }
}

static void erase_box(int x, int y, int w, int h)
{
    /* apaga sobre ceu/grama/pista conforme a faixa */
    int yy;
    for (yy = y; yy < y + h; yy += 4) {
        unsigned char c = C_BG;
        if (yy >= GROUND_Y + 18) c = C_GHOST;
        else if (yy >= GROUND_Y) c = C_ACC;
        else if (yy >= GROUND_Y - 14) c = C_GHOST;
        rect_log(x, yy, w, 4, c);
    }
}

static void draw_track(void)
{
    int i;
    rect_log(0, GROUND_Y - 14, 128, 14, C_GHOST);  /* grama */
    rect_log(0, GROUND_Y, 128, 18, C_ACC);          /* pista */
    rect_log(0, GROUND_Y + 18, 128, 22, C_GHOST);
    for (i = 0; i < 8; i++)
        rect_log(i * 16 + 4, GROUND_Y + 8, 8, 1, C_WIN);
    /* arquibancada */
    rect_log(0, 34, 128, 26, C_BORDER);
    for (i = 0; i < 32; i++) {
        plot_log(i * 4 + (i & 1) * 2, 40 + (i % 3) * 6,
                 (i & 1) ? C_TXT : C_ACC);
        plot_log(i * 4 + 1, 46 + (i % 2) * 8, C_WIN);
    }
    rect_log(0, 60, 128, 3, C_TXT);
}

static int athlete_y(void)
{
    if (phase == 2 && event_no == EV_JUMP) {
        int t = 24 - air_timer;         /* 0..24 */
        return GROUND_Y - 18 - (t * (24 - t)) / 4;
    }
    if (air_timer > 0 && event_no == EV_HURD) {
        int t = 14 - air_timer;
        return GROUND_Y - 18 - (t * (14 - t)) / 2;
    }
    return GROUND_Y - 18;
}

static void draw_dynamic(void)
{
    int ax = 30, ay = athlete_y();
    int rx = 30 + (rival_dm - pos_dm) / 4;
    int hx = -40;
    if (event_no == EV_HURD && next_hurdle_dm > 0)
        hx = 34 + (next_hurdle_dm - pos_dm) / 4;
    if (drawn_once) {
        erase_box(old_ax - 3, old_ay, 14, 19);
        if (old_rx > 4 && old_rx < 120)
            erase_box(old_rx - 3, GROUND_Y - 32, 14, 19);
        if (old_hx > 0 && old_hx < 120)
            erase_box(old_hx, GROUND_Y - 12, 6, 13);
        if (old_px > 4 && old_px < 116)
            erase_box(old_px - 4, old_py - 2, 12, 5);
        /* repara marcas da pista */
        rect_log(0, GROUND_Y + 8, 128, 1, C_ACC);
    }
    if (hx > -6 && hx < 126) {          /* barreira */
        rect_log(hx, GROUND_Y - 11, 5, 3, C_WIN);
        rect_log(hx, GROUND_Y - 8, 2, 8, C_TXT);
        rect_log(hx + 3, GROUND_Y - 8, 2, 8, C_TXT);
    }
    if (event_no == EV_JUMP || event_no == EV_JAV) {
        int bx = 34 + (400 - pos_dm) / 4;   /* tabua/linha */
        if (bx > 0 && bx < 126)
            rect_log(bx, GROUND_Y - 2, 3, 20, C_WIN);
        if (event_no == EV_JUMP && bx + 6 < 128)
            rect_log(bx + 6, GROUND_Y + 2, 40, 12, C_TXT);
    }
    if (rx > -10 && rx < 118
        && (event_no == EV_100M || event_no == EV_HURD))
        draw_athlete(rx, GROUND_Y - 32, C_PACK, leg_phase + 1);
    draw_athlete(ax, ay, C_SUIT, leg_phase);
    if (phase == 2 && event_no == EV_JAV && proj_x >= 0) {
        rect_log(proj_x, proj_y, 9, 2, C_WIN);
        plot_log(proj_x + 9, proj_y, C_TXT);
    }
    old_ax = ax; old_ay = ay; old_rx = rx; old_hx = hx;
    old_px = (phase == 2 && event_no == EV_JAV) ? proj_x : -1;
    old_py = proj_y;
    drawn_once = 1;
}

static void draw_header(void)
{
    char buf[36];
    int code = (int)score * 3 + lives * 1009
        + event_no * 131 + level_no * 17 + speed / 10;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
#ifdef SG6
    pair(buf, "PTS ", (int)score);
    pair(buf, " VIDAS ", lives);
    text_at(1, buf, C_TXT);
#else
    pair(buf, "PTS ", (int)score);
    pair(buf, " VIDAS ", lives);
    pair(buf, " V", level_no);
    small_text_at(2, buf, C_TXT);
    small_text_at(13, event_name(event_no), C_ACC);
#endif
    /* barra de velocidade */
#ifdef SG6
    rect_el(8, 5, 48, 1, C_BORDER);
    rect_el(8, 5, speed * 48 / 100, 1, C_ACC);
#else
    rect_log(14, 24, 100, 5, C_BORDER);
    rect_log(14, 24, speed, 5, C_ACC);
#endif
}

static const char *msg_text(int id)
{
    if (id == 1) return "CLASSIFICOU!";
    if (id == 2) return "NAO CLASSIFICOU";
    if (id == 3) return "QUEIMOU A TABUA";
    if (id == 4) return "BARREIRA!";
    if (id == 5) return "PREPARE-SE";
    if (id == 6) return "VAI!";
    if (id == 7) return "VOLTA COMPLETA!";
    if (id == 8) return "ALTERNAR A L";
    return "OLYMPIADE";
}

static void draw_footer(void)
{
    char buf[32];
    int code;
    if (msg_timer > 0)
        code = 100 + msg_id;
    else if (freeze_kind != 0)
        code = freeze_kind * 10 + event_no;
    else
        code = 1 + event_no;
    if (code == footer_code)
        return;
    footer_code = code;
    buf[0] = 0;
    if (code >= 100)
        scopy(buf, msg_text(msg_id));
    else if (freeze_kind == 1)
        scopy(buf, event_name(event_no));
    else if (freeze_kind == 2)
        scopy(buf, result_ok ? "CLASSIFICOU!"
                             : "NAO CLASSIFICOU");
    else if (freeze_kind == 4)
        scopy(buf, "CAMPEAO!");
    else if (freeze_kind == 5)
        scopy(buf, "FIM DA COMPETICAO");
    else
        scopy(buf, event_name(event_no));
#ifdef SG6
    text_at(44, buf, C_TXT);
#else
    small_text_at(160, buf, C_TXT);
    small_text_at(171, control_joystick_mode
            ? "BALANCE ESQ DIR FOGO ACAO"
            : "ALTERNE A L M ACAO", C_ACC);
    {
        char b2[32];
        b2[0] = 0;
        pair(b2, "INDICE ", qualify_mark(event_no));
        if (event_no == EV_100M || event_no == EV_HURD)
            scat(b2, " CENT");
        else
            scat(b2, " CM");
        small_text_at(182, b2, C_TXT);
    }
#endif
}

static void draw_board(void)
{
    clear_screen();
    header_cache = -30000;
    draw_header();
    draw_track();
    drawn_once = 0;
    draw_dynamic();
    footer_code = -1;
    draw_footer();
}

static void draw_scene(void)
{
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    rect_el(27, 0, 10, 3, C_TXT);         /* sol */
    rect_el(4, 6, 56, 6, C_BORDER);       /* estadio */
    rect_el(4, 12, 56, 2, C_ACC);         /* pista */
    rect_el(10, 4, 2, 2, C_TXT);
    rect_el(52, 4, 2, 2, C_TXT);
#else
    int i;
    rect(0, 0, 128, 64, C_BG);
    rect(54, 2, 20, 12, C_TXT);           /* sol */
    rect(8, 26, 112, 26, C_BORDER);       /* arquibancada */
    for (i = 0; i < 28; i++) {
        plot_log(12 + i * 4, 32 + (i % 3) * 6,
                 (i & 1) ? C_TXT : C_ACC);
        plot_log(14 + i * 4, 38 + (i % 2) * 8, C_WIN);
    }
    rect(0, 52, 128, 12, C_ACC);          /* pista */
    rect(0, 57, 128, 1, C_WIN);
    draw_athlete(56, 34, C_SUIT, 1);
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "OLYMPIADE", "ATLETISMO ZX81",
        "4 PROVAS", "A NIVEL H AJUDA",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "ALTERNE A E L",
        "PRA CORRER", "M SALTA ARREMESSA",
        "100M E BARREIRAS", "SALTO E DARDO",
        "CLASSIFIQUE", "FALHAR CUSTA VIDA",
        "3 VIDAS 2 VOLTAS", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    if (end_reason == 1) {
        panel_line(2, "CAMPEAO!", C_ACC);
        panel_line(3, "2 VOLTAS FEITAS", C_TXT);
    } else {
        panel_line(2, "FIM DE JOGO", C_ACC);
        panel_line(3, "SEM CLASSIFICAR", C_TXT);
    }
    panel_line(4, "M TITULO", C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "PROVAS ", events_done);
    pair(buf, " FALTAS ", fouls);
    panel_line(7, buf, C_TXT);
}

/* ---------------- fluxo ---------------------------------------- */

static void setup_event(void)
{
    speed = 0;
    pos_dm = 0;
    rival_dm = 0;
    timer_frames = 0;
    phase = 0;
    air_timer = 0;
    last_side = 0;
    decay_timer = 0;
    proj_x = -1;
    proj_y = 0;
    proj_vy = 0;
    result_value = 0;
    result_ok = 0;
    next_hurdle_dm = (event_no == EV_HURD) ? 150 : 0;
    msg_timer = 0;
    msg_id = 5;
    prev_input = 0;
    pending_after = 0;
}

static void setup_round(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    round_no = 1;
    event_no = 0;
    events_done = 0;
    qualified = 0;
    attempts = 0;
    hurdles_hit = 0;
    fouls = 0;
    actions = 0;
    end_reason = 0;
    setup_event();
    sync_score();
}

static void setup_game(void)
{
    games++;
    setup_round();
    game_state = 2;
    freeze_kind = 1;
    freeze_timer = 40;
    draw_board();
    sfx_flag();
}

static void show_msg(int id)
{
    msg_id = id;
    msg_timer = 80;
    footer_code = -1;
    draw_footer();
}

static void finish_event(int value, int ok)
{
    result_value = value;
    result_ok = ok;
    attempts++;
    phase = 3;
    freeze_kind = 2;
    freeze_timer = 60;
    if (ok) {
        int pts;
        qualified++;
        events_done++;
        if (event_no == EV_100M || event_no == EV_HURD)
            pts = 300 + (qualify_mark(event_no) - value) / 2;
        else
            pts = 300 + (value - qualify_mark(event_no)) / 4;
        if (pts < 300) pts = 300;
        score += (unsigned int)pts;
        show_msg(1);
        sfx_fanfare();
        if (event_no == 3 && level_no >= 2) {
            end_reason = 1;
            rounds_done++;
            pending_after = 4;
        } else
            pending_after = 2;
    } else {
        lives--;
        show_msg(2);
        sfx_boom();
        pending_after = lives <= 0 ? 5 : 3;
    }
    sync_score();
    header_cache = -30000;
    draw_header();
    draw_dynamic();
}

static void do_action(void)
{
    actions++;
    if (event_no == EV_HURD) {
        if (air_timer == 0) {
            air_timer = 14;
            sfx_ok();
        }
        return;
    }
    if (event_no == EV_JUMP && phase == 1) {
        int gap = 400 - pos_dm;
        if (gap < 0) gap = 0;
        result_value = 280 + speed * 5 - gap * 2;
        if (result_value < 100) result_value = 100;
        phase = 2;
        air_timer = 24;
        sfx_flag();
        return;
    }
    if (event_no == EV_JAV && phase == 1) {
        int gap = 400 - pos_dm;
        if (gap < 0) gap = 0;
        result_value = 1500 + speed * 62 - gap * 8;
        if (result_value < 500) result_value = 500;
        phase = 2;
        air_timer = 30;
        proj_x = 40;
        proj_y = GROUND_Y - 24;
        proj_vy = -3;
        sfx_flag();
        return;
    }
}

static void play_frame(int input)
{
    int side = 0;
    int fire_edge = 0;
    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (pending_after == 4
                || pending_after == 5) {
                if (pending_after == 5)
                    end_reason = 2;
                freeze_kind = 0;
                pending_after = 0;
                game_state = 5;
                draw_game_over();
                prev_input = input;
                return;
            }
            if (pending_after == 2) {
                event_no++;
                if (event_no > 3) {
                    event_no = 0;
                    level_no++;
                    round_no = level_no;
                    show_msg(7);
                }
                setup_event();
                freeze_kind = 1;
                freeze_timer = 40;
                draw_board();
            } else if (pending_after == 3) {
                setup_event();      /* repete a prova */
                freeze_kind = 1;
                freeze_timer = 40;
                draw_board();
            } else {
                freeze_kind = 0;
                phase = 1;
                show_msg(6);
                sfx_ok();
            }
            pending_after = 0;
        }
        if (freeze_kind == 2) {
            prev_input = input;
            return;
        }
        if (freeze_kind == 1) {
            prev_input = input;
            return;
        }
    }
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) {
            footer_code = -1;
            draw_footer();
        }
    }
    /* waggle: alternar esquerda/direita */
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) side = 1;
        else if (input & MOVE_RIGHT) side = 2;
        if ((input & MOVE_FIRE) && !(prev_input & MOVE_FIRE))
            fire_edge = 1;
    } else {
        if (held_a || held_o) side = 1;
        else if (held_l || held_p) side = 2;
        if (ev_char == 'M' || ev_char == '\\'
            || ev_char == 'Z')
            fire_edge = 1;
    }
    if (side != 0 && side != last_side && phase == 1) {
        last_side = side;
        speed += 9;
        if (speed > 100) speed = 100;
        actions++;
    }
    if (fire_edge && phase == 1)
        do_action();
    decay_timer++;
    if (decay_timer >= 4) {
        decay_timer = 0;
        if (speed > 0) speed--;
    }
    if (phase == 1 || phase == 2) {
        timer_frames++;
        if (phase == 1) {
            pos_dm += speed / 15;
            rival_dm += 3 + level_no
                + (skill_mode - 1);
            if (rival_dm > event_goal_dm(event_no))
                rival_dm = event_goal_dm(event_no);
            if (speed > 10 && (timer_frames & 3) == 0)
                leg_phase++;
        }
        if (air_timer > 0) {
            air_timer--;
            if (phase == 2 && event_no == EV_JAV) {
                proj_x += 3;
                proj_y += proj_vy;
                if ((timer_frames & 3) == 0) proj_vy++;
                if (proj_x > 120) proj_x = 120;
            }
            if (air_timer == 0 && phase == 2) {
                finish_event(result_value,
                    result_value >= qualify_mark(event_no));
                prev_input = input;
                return;
            }
        }
        /* barreiras */
        if (event_no == EV_HURD && next_hurdle_dm > 0
            && pos_dm >= next_hurdle_dm) {
            if (air_timer == 0) {
                hurdles_hit++;
                speed = speed / 2;
                show_msg(4);
                sfx_bad();
            } else
                score += 25;
            next_hurdle_dm += 100;
            if (next_hurdle_dm > 550) next_hurdle_dm = 0;
            sync_score();
        }
        /* chegadas e faltas */
        if (phase == 1 && pos_dm >= event_goal_dm(event_no)) {
            if (event_no == EV_100M || event_no == EV_HURD) {
                int cent = timer_frames * 100 / 30;
                finish_event(cent,
                    cent <= qualify_mark(event_no));
                prev_input = input;
                return;
            }
            fouls++;
            show_msg(3);
            finish_event(0, 0);
            prev_input = input;
            return;
        }
        if (phase == 1 && timer_frames > 1800) {
            finish_event(9999, 0);  /* desistiu parado */
            prev_input = input;
            return;
        }
    }
    draw_header();
    draw_dynamic();
    prev_input = input;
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
    volatile unsigned char *page =
        (volatile unsigned char *)0x0100;
    memset((void *)page, 0xFF, 256);
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    memset((void *)MC_RECORD, 0, 16);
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
    round_no = 1;
    rounds_done = 0;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    rng_state = 24680;
    setup_round();
    freeze_timer = 0;
    freeze_kind = 0;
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
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 3) skill_mode = 1;
                setup_round();
                freeze_timer = 0;
                freeze_kind = 0;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                freeze_timer = 0;
                freeze_kind = 0;
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
