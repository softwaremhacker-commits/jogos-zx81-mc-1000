/*
 * AUTOCHEF ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 49 pedia Raid over
 * Moscow, mas nenhuma edicao ZX81 dele se confirmou
 * em descricoes publicas: as plataformas confirmadas
 * sao Amiga, Amstrad CPC, Apple II, Atari 8-bit, BBC
 * Micro, Commodore 64, Plus/4 e ZX Spectrum 48K
 * (Wikipedia; Sinclair Library/ZXDB, U.S. Gold 1985),
 * sem ZX81. No lugar entra AUTOCHEF, classico ZX81
 * confirmado (CCS, 1982, ZX81 16K; Sinclair Library,
 * resenhas da epoca dizendo que Airline e Autochef
 * rodam no ZX81 16K e lista de jogos do ZX81) e ainda
 * nao convertido (conferido nos slugs do repositorio,
 * nas pastas ja criadas da sequencia 49 - inclusive
 * Airline, reservada por outro agente da sequencia -
 * e sem repetir os demais pedidos da sequencia:
 * Beach Head, Ghostbusters e Impossible Mission): a
 * descricao publica diz que o jogador e o diretor de
 * uma rede de restaurantes, comeca com 1 milhao e
 * deve elevar o ativo liquido a 25 milhoes para
 * assumir a Trust House Forte no menor tempo,
 * decidindo o tipo de casa (viagem, fast food,
 * cafeteria, restaurante - margem bruta maior em
 * cafeterias e restaurantes, ate 9 unidades),
 * aluguel/franquia, preco do cardapio, compra de
 * lotes de comida e vinho com desconto, publicidade,
 * salarios, emprestimos e dividendos, com pesquisa
 * de habitos dos clientes, inflacao anual, greves,
 * economia fraca e acionistas que podem forcar a
 * renuncia se resultados e dividendos nao bastarem.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessa descricao publica; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som do original
 * copiado - desenhos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 49 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (cliente do titulo
 * e linha do menu que muda), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1).
 * CG6 128x192 CSS=0 $80=$98, fiel RG6/HGR -DMONO
 * $80=$9E, SG6 -DSG6 64x48 $80=$60 (A/S global, sem
 * mistura texto+blocos; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 *
 * Regras: valores em unidades de 100 mil libras
 * (ativo 10 = 1 milhao, meta 250 = 25 milhoes).
 * A cada ano, pesquisa indica o tipo da moda e a
 * inflacao; ajustar tipo de casa, unidades (ate 9),
 * preco, publicidade, salarios e lote de comida,
 * pagar divida e fechar o ano, que apura vendas,
 * custos, imposto e incidente e mexe na paciencia
 * dos acionistas. Meta em ate 10 anos vence; ativo
 * negativo, paciencia zerada ou prazo esgotado
 * perde. Dificuldade no titulo (A, 1 a 3).
 * Adaptacoes declaradas no README.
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
#define C_SHIP    1
#define C_ENEMY   3
#define C_LASER   1
#define C_PLANET  0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_SHIP    0
#define C_ENEMY   0
#define C_LASER   0
#define C_PLANET  0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#define C_BORDER  0
#else
/* CG6: espaco azul, planeta verde, nave amarela */
#define C_BG      2
#define C_SHIP    1
#define C_ENEMY   3
#define C_LASER   1
#define C_PLANET  0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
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

static const unsigned char font[40][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {4,2,1,2,4},
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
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
        for (r = 0; r < 5; r++) {
#ifdef SG6
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
#else
            /* trechos horizontais do glifo */
            col = 0;
            while (col < 3) {
                if (g[r] & (4 >> col)) {
                    int start = col;
                    while (col < 3
                           && (g[r] & (4 >> col)))
                        col++;
                    rect(x + start * scale,
                         y + r * scale,
                         (col - start) * scale,
                         scale, c);
                } else
                    col++;
            }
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
static unsigned char ev_prev;
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A na matriz */
    static const unsigned char latch[7] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD};
    static const unsigned char mask[7] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01};
    static const char chars[7] =
        {'H', 'M', '9', 'T', '\\', '[', 'A'};
    unsigned char cur = 0;
    int i;
    for (i = 0; i < 7; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned char)(1 << i);
    ev_char = 0;
    for (i = 0; i < 7; i++)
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
    if (!control_joystick_mode) {
        /* O P M A espaco 5 8 7 6 */
        static const unsigned char latch[9] =
            {0x7F, 0xFE, 0xDF, 0xFD, 0xEF,
             0xDF, 0xFE, 0xFE, 0xDF};
        static const unsigned char mask[9] =
            {0x02, 0x04, 0x02, 0x01, 0x08,
             0x10, 0x20, 0x10, 0x20};
        static const unsigned char move[9] =
            {MOVE_LEFT, MOVE_RIGHT, MOVE_FIRE,
             MOVE_DOWN, MOVE_FIRE, MOVE_LEFT,
             MOVE_RIGHT, MOVE_UP, MOVE_DOWN};
        int i;
        for (i = 0; i < 9; i++)
            if (scan_line(latch[i]) & mask[i]) {
                input |= move[i];
                if (move[i] == MOVE_FIRE)
                    input_fire_key = 1;
            }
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
 * Autochef: dirigir uma rede de restaurantes.
 * Valores em unidades de 100 mil libras: capital
 * inicial 10 (1 milhao), meta 250 (25 milhoes).
 * Coordenadas logicas 128x192 nas tres versoes;
 * SG6 amostra /2 em x e /4 em y, placar em letras
 * de bloco. Desenho incremental: no titulo o cliente
 * anda redesenhando so a sua caixa; nas decisoes so
 * a linha do cursor/valor que muda e redesenhada. */

int game_state;   /* 0 titulo 1 ajuda 2 decisoes 3 relatorio 5 fim */
unsigned int score, hi_score;
int year_no, games, frame_no, wins;
int cash, loan, units, rest_type, price, ads, wages, bulk;
int fav_type, inflation, patience;
int revenue, costs, profit, tax_paid, event_id, event_loss;
int cursor, skill_mode, end_reason;
    /* 1 meta 2 falencia 3 prazo 4 renuncia */
int years_done, units_opened, type_changes, loans_repaid;
static int prev_input, walker_x, walker_px;
static unsigned int rng_state;

static const char *const type_names[4] = {
    "VIAGEM", "FASTFOOD", "CAFE", "RESTAURANTE"
};
static const char *const type_short[4] = {
    "VIAG", "FAST", "CAFE", "REST"
};

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int net_assets(void)
{
    return cash + units * 8 - loan;
}

static void sync_score(void)
{
    int n = net_assets();
    score = (unsigned int)(n < 0 ? 0 : n);
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) {
        scat(buf, "-");
        v = -v;
    }
    num_to_str(num, v);
    scat(buf, num);
}

/* desenho em coordenadas logicas 128x192 */
static void plot_log(int x, int y, unsigned char c)
{
    if (x < 0 || x > 127 || y < 0 || y > 191)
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

static void rect_log(int x, int y, int w, int h,
                     unsigned char c)
{
    if (w <= 0 || h <= 0)
        return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    {
        int ew = (x + w - 1) / 2 - x / 2 + 1;
        int eh = (y + h - 1) / 4 - y / 4 + 1;
        rect_el(x / 2, y / 4, ew, eh, c);
    }
#else
    rect(x, y, w, h, c);
#endif
}

/* restaurante proprio por retangulos */
static void draw_walker(int x, int y)
{
    rect_log(x + 2, y, 4, 4, C_TXT);         /* cabeca */
    rect_log(x + 1, y + 4, 6, 6, C_DANGER);  /* corpo */
    rect_log(x + 1, y + 10, 2, 4, C_TXT);    /* pernas */
    rect_log(x + 5, y + 10, 2, 4, C_TXT);
}

static void draw_scene(void)
{
    int i;
    rect_log(28, 14, 72, 34, C_SHIP);        /* predio */
    rect_log(24, 10, 80, 6, C_DANGER);       /* toldo */
    for (i = 0; i < 5; i++)
        rect_log(32 + i * 14, 22, 8, 10, C_BG); /* janelas */
    rect_log(58, 34, 12, 14, C_BG);          /* porta */
    rect_log(52, 2, 24, 6, C_TXT);           /* letreiro */
    rect_log(0, 48, 128, 4, C_PLANET);       /* calcada */
    draw_walker(walker_x, 34);
    walker_px = walker_x;
}

static void animate_title(void)
{
    if (frame_no & 3)
        return;
    walker_x += 2;
    if (walker_x > 116)
        walker_x = 2;
    rect_log(walker_px, 34, 8, 14, C_BG);
    if (walker_px > 20 && walker_px < 104)
        rect_log(0, 48, 128, 4, C_PLANET);
    draw_walker(walker_x, 34);
    walker_px = walker_x;
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "AUTOCHEF", "REDE DE CASAS",
        "ATIVO10 META250", "A DIFICULDADE H",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    walker_x = 8;
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "DIFICULDADE ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "I A CURSOR",
        "O P AJUSTA", "FOGO CONFIRMA",
        "RESTAURANTE", "MARGEM MAIOR",
        "PRECO ALTO", "ESPANTA CLIENTE",
        "10 ANOS META250", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_header(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "ANO", year_no);
    pair(buf, " ATIVO ", net_assets());
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "META250 CAIXA", cash);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    scat(buf, "MODA ");
    scat(buf, type_short[fav_type]);
    pair(buf, " IN", inflation);
    panel_line(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "UNID", units);
    pair(buf, " DIV", loan);
    pair(buf, " PC", patience);
    panel_line(3, buf, C_ACC);
}

static void menu_text(int i, char *buf)
{
    buf[0] = 0;
    scat(buf, i == cursor ? "> " : "  ");
    if (i == 0)
        scat(buf, type_names[rest_type]);
    else if (i == 1)
        pair(buf, "UNIDADES ", units);
    else if (i == 2)
        pair(buf, "PRECO MENU ", price);
    else if (i == 3)
        pair(buf, "PUBLICIDADE ", ads);
    else if (i == 4)
        pair(buf, "SALARIOS ", wages);
    else if (i == 5)
        scat(buf, bulk ? "LOTE SIM"
                        : "LOTE NAO");
    else if (i == 6)
        scat(buf, "PAGAR DIVIDA");
    else
        scat(buf, "FECHAR ANO");
}

static void draw_menu_line(int i)
{
    char buf[24];
    menu_text(i, buf);
    panel_line(4 + i, buf,
               i == cursor ? C_DANGER : C_TXT);
}

static void draw_decisions(void)
{
    int i;
    clear_screen();
    draw_header();
    for (i = 0; i < 8; i++)
        draw_menu_line(i);
}

static const char *event_text(void)
{
    if (event_id == 1) return "GREVE!";
    if (event_id == 2) return "ECONOMIA FRACA";
    if (event_id == 3) return "ACIONISTA!";
    return "SEM INCIDENTES";
}

static void draw_report(void)
{
    char buf[24];
    clear_screen();
    buf[0] = 0;
    pair(buf, "ANO ", year_no);
    scat(buf, " FECHADO");
    panel_line(1, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VENDAS ", revenue);
    panel_line(3, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "CUSTOS ", costs);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "IMPOSTO ", tax_paid);
    panel_line(5, buf, C_ACC);
    panel_line(6, event_text(), C_DANGER);
    buf[0] = 0;
    pair(buf, "LUCRO ", profit);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ATIVO ", net_assets());
    pair(buf, " PAC", patience);
    panel_line(8, buf, C_ACC);
    panel_line(10, "M CONTINUA", C_TXT);
}

static void draw_game_over(void)
{
    char buf[24];
    clear_screen();
    panel_line(2, "FIM DE JOGO", C_TXT);
    if (end_reason == 1)
        panel_line(3, "META ATINGIDA!", C_ACC);
    else if (end_reason == 2)
        panel_line(3, "FALENCIA!", C_DANGER);
    else if (end_reason == 4)
        panel_line(3, "RENUNCIA!", C_DANGER);
    else
        panel_line(3, "PRAZO ESGOTADO", C_DANGER);
    buf[0] = 0;
    pair(buf, "ATIVO ", net_assets());
    panel_line(5, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ANOS ", years_done);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    panel_line(8, "M TITULO", C_TXT);
}

/* ---------------- montagem -------------------------------------- */

static void new_forecast(void)
{
    fav_type = (int)(rng() & 3);
    inflation = 3 + (int)(rng() % 10);
}

static void setup_game(void)
{
    cash = 2;
    loan = 0;
    units = 1;
    rest_type = 1;
    price = 5;
    ads = 1;
    wages = 1;
    bulk = 0;
    patience = 3;
    year_no = 1;
    years_done = 0;
    units_opened = 0;
    type_changes = 0;
    loans_repaid = 0;
    revenue = 0;
    costs = 0;
    profit = 0;
    tax_paid = 0;
    event_id = 0;
    event_loss = 0;
    end_reason = 0;
    cursor = 0;
    games++;
    rng_state = (unsigned int)(31995 + games * 613
                               + skill_mode * 271);
    new_forecast();
    sync_score();
    game_state = 2;
    draw_decisions();
}

static void close_year(void)
{
    static const int base_sales[4] = {25, 30, 28, 35};
    static const int margin[4] = {9, 11, 20, 30};
    int sales_unit, gross, expenses, pre, dist, roll;
    sales_unit = base_sales[rest_type];
    if (rest_type == fav_type)
        sales_unit += 8;
    dist = price - 5;
    if (dist < 0) dist = -dist;
    sales_unit += (price - 5) * 2 - dist * dist;
    sales_unit += ads * 2;
    if (wages == 2) sales_unit += 2;
    if (wages == 0) sales_unit -= 2;
    sales_unit -= (skill_mode - 1) * 2;
    sales_unit += (int)(rng() % 5) - 2;
    if (sales_unit < 0) sales_unit = 0;
    revenue = units * sales_unit;
    gross = revenue * margin[rest_type] / 100;
    if (bulk)
        gross += units * 2;
    expenses = units * 3 + ads * 5
        + (wages - 1) * units * 2
        + loan / 10 + (bulk ? units : 0);
    expenses = expenses * (100 + inflation) / 100;
    pre = gross - expenses;
    costs = revenue - gross + expenses;
    tax_paid = pre > 0 ? pre / 5 : 0;
    event_id = 0;
    event_loss = 0;
    roll = (int)(rng() % 100);
    if (wages == 0 && roll < 30) {
        event_id = 1;
        event_loss = 8 + units;
    } else if (roll < 38 + skill_mode * 3) {
        event_id = 2;
        event_loss = 6 + units;
    }
    profit = pre - tax_paid - event_loss;
    cash += profit;
    if (profit <= 0) {
        patience--;
        if (event_id == 0)
            event_id = 3;
    } else if (profit > 20 && patience < 3) {
        patience++;
    }
    years_done++;
    sync_score();
    game_state = 3;
    draw_report();
    if (event_id == 1 || event_id == 2)
        sfx_bad();
    else if (profit > 0)
        sfx_flag();
    else
        sfx_ok();
}

static void after_report(void)
{
    if (net_assets() >= 250) {
        end_reason = 1;
        wins++;
        game_state = 5;
        draw_game_over();
        sfx_fanfare();
    } else if (patience <= 0) {
        end_reason = 4;
        game_state = 5;
        draw_game_over();
        sfx_bad();
    } else if (net_assets() < -20) {
        end_reason = 2;
        game_state = 5;
        draw_game_over();
        sfx_boom();
    } else if (year_no >= 10) {
        end_reason = 3;
        game_state = 5;
        draw_game_over();
        sfx_bad();
    } else {
        year_no++;
        new_forecast();
        cursor = 0;
        game_state = 2;
        draw_decisions();
    }
}

static void confirm_item(void)
{
    if (cursor == 6) {
        int pay = loan;
        if (pay > cash) pay = cash;
        if (pay > 10) pay = 10;
        if (pay > 0) {
            loan -= pay;
            cash -= pay;
            loans_repaid += pay;
            sfx_ok();
        } else
            sfx_bad();
    } else if (cursor == 7) {
        close_year();
        return;
    } else {
        sfx_ok();
        return;
    }
    sync_score();
    draw_header();
    draw_menu_line(cursor);
}

static void adjust_item(int dir)
{
    if (cursor == 0) {
        int old = rest_type;
        rest_type += dir;
        if (rest_type < 0) rest_type = 3;
        if (rest_type > 3) rest_type = 0;
        if (rest_type != old) {
            /* reforma da rede ao trocar de tipo */
            cash -= units * 2;
            type_changes++;
            draw_header();
        }
    } else if (cursor == 1) {
        if (dir > 0 && units < 9) {
            units++;
            units_opened++;
            if (cash >= 10)
                cash -= 10;
            else {
                loan += 10 - cash;
                cash = 0;
            }
            draw_header();
        } else if (dir < 0 && units > 0) {
            units--;
            cash += 6;
            draw_header();
        } else
            return;
    } else if (cursor == 2) {
        price += dir;
        if (price < 3) price = 3;
        if (price > 9) price = 9;
    } else if (cursor == 3) {
        ads += dir;
        if (ads < 0) ads = 0;
        if (ads > 2) ads = 2;
    } else if (cursor == 4) {
        wages += dir;
        if (wages < 0) wages = 0;
        if (wages > 2) wages = 2;
    } else if (cursor == 5) {
        bulk = bulk ? 0 : 1;
    } else {
        return;
    }
    sync_score();
    sfx_ok();
    draw_menu_line(cursor);
}

static void play_frame(int input)
{
    int edge = input & ~prev_input;
    if (edge & MOVE_UP) {
        int old = cursor;
        cursor--;
        if (cursor < 0) cursor = 7;
        draw_menu_line(old);
        draw_menu_line(cursor);
        sfx_ok();
    } else if (edge & MOVE_DOWN) {
        int old = cursor;
        cursor++;
        if (cursor > 7) cursor = 0;
        draw_menu_line(old);
        draw_menu_line(cursor);
        sfx_ok();
    } else if (edge & MOVE_LEFT) {
        adjust_item(-1);
    } else if (edge & MOVE_RIGHT) {
        adjust_item(1);
    } else if (edge & MOVE_FIRE) {
        confirm_item();
    }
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
    year_no = 1;
    cash = 2;
    units = 1;
    rest_type = 1;
    price = 5;
    ads = 1;
    wages = 1;
    patience = 3;
        skill_mode = 1;
    rng_state = 31995;
    new_forecast();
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
    prev_input = 0;
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            animate_title();
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 3) skill_mode = 1;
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
        } else if (game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[')
                after_report();
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
