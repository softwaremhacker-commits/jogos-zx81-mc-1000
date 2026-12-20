/*
 * AIRLINE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 51 pedia Daley
 * Thompson's Decathlon, mas nenhuma edicao ZX81
 * dele se confirmou em descricoes publicas: o jogo
 * da Ocean (1984) saiu para ZX Spectrum 48K,
 * Commodore 64, Amstrad CPC, Amiga e Atari ST, sem
 * ZX81 (Wikipedia, lista de plataformas; Centre
 * for Computing History, que registra as edicoes
 * Spectrum e C64; V&A, que cataloga a edicao
 * Spectrum). No lugar entra AIRLINE, classico de
 * gestao com edicao ZX81 confirmada e ainda nao
 * convertido (conferido nos slugs do repositorio -
 * so ha air-traffic-control -, nas pastas ja
 * criadas da sequencia 51 - olympiade-zx81 - e sem
 * repetir os demais pedidos da sequencia: Track &
 * Field, Hyper Sports e Combat School): Airline
 * (CCS, 1982), para ZX81 16K, descrito
 * publicamente como a gestao da L-Air, que comeca
 * com 3 milhoes de libras e tem 7 anos para elevar
 * o ativo liquido a 30 milhoes e tomar a British
 * Airways, decidindo quantos avioes operar, comprar
 * ou fretar, niveis de equipe, manutencao e seguro,
 * contrato de combustivel e emprestimos, sob riscos
 * de impostos, combustivel caro, voos cancelados,
 * greves, sequestros, acidentes e sabotagem, com
 * previsao de passageiros, fretamento e balanco
 * (Sinclair Library, edicao ZX81 16K da CCS;
 * resenhas publicas da epoca com as regras).
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes publicas; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som do original
 * copiado - desenhos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 51 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so a linha do
 * campo que muda e o aviao do titulo), quem comeca
 * escolhe teclado/joystick (Q e o baixo do
 * joystick 1). CG6 128x192 CSS=0 $80=$98, fiel
 * RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48 $80=$60
 * (A/S global, sem mistura texto+blocos; placar em
 * letras de bloco; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 *
 * Regras: presidir a L-Air por ate 7 anos. Valores
 * em centenas de milhar de libras: caixa inicial
 * 30 (=3 milhoes), meta de ativo 300 (=30 milhoes),
 * DC10 a 100. A cada ano, com a previsao de demanda
 * e o fretamento na tela, ajustar operar (1-8),
 * comprar, vender, equipe, manutencao, seguro,
 * contrato de combustivel e emprestimo; fogo fecha
 * o ano e sai o balanco com receita, custos, lucro
 * e o imprevisto do ano. Ativo >= 300 vence (tomada
 * da British Airways); ativo negativo liquida a
 * L-Air; 7 anos sem a meta encerra com avaliacao.
 * Dificuldade no titulo (A, 1 a 3): demanda menor e
 * imprevistos mais frequentes. Adaptacoes no README.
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
#define C_SHIP    2
#define C_ENEMY   3
#define C_LASER   3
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
/* CG6: ceu azul, aviao amarelo, pista verde */
#define C_BG      2
#define C_SHIP    1
#define C_ENEMY   3
#define C_LASER   3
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
    ld      (hl), 0xAA  /* ceu azul CG6 */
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

static const unsigned char font[41][5] = {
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
    {1,1,2,4,4},
};

static const unsigned char *glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '/') return font[40];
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
        /* O P M A espaco 5 8 7 6 (7/6 do original) */
        static const unsigned char latch[9] =
            {0x7F, 0xFE, 0xDF, 0xFD, 0xEF,
             0xDF, 0xFE, 0x7F, 0xBF};
        static const unsigned char mask[9] =
            {0x02, 0x04, 0x02, 0x01, 0x08,
             0x10, 0x20, 0x10, 0x10};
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
 * Airline: presidir a L-Air por ate 7 anos (nucleo
 * da descricao publica ZX81). Valores em centenas
 * de milhar de libras. Coordenadas logicas 128x192
 * nas tres versoes; SG6 amostra /2 em x e /4 em y,
 * placar em letras de bloco. Desenho incremental:
 * so a linha do campo alterado e o aviao do titulo
 * sao redesenhados. */

int game_state;   /* 0 titulo 1 ajuda 2 decisoes
                     3 balanco 4 fim */
unsigned int score, hi_score;
int year, games, frame_no, wins, skill_mode;
int cash, debt, owned, fleet_value, assets;
int field_cursor, operar, comprar, vender;
int equipe, manut, seguro, combust, emprestimo;
int demand, charter_rate, revenue, costs, profit;
int event_code, end_reason, years_played;
    /* evento: 0 nenhum 1 greve 2 sequestro
       3 acidente 4 sabotagem 5 imposto extra
       6 combustivel caro 7 cancelamentos
       fim: 1 tomada 2 liquidacao 3 prazo */
static int prev_input, confirm_lock, walker_x, walker_px;
static unsigned int rng_state;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
    score = assets > 0 ? (unsigned int)assets : 0;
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

/* aviao de perfil, desenho proprio */
static void draw_plane(int x, int y)
{
    rect_log(x, y + 4, 20, 3, C_SHIP);      /* fuselagem */
    rect_log(x + 20, y + 5, 4, 2, C_SHIP);  /* nariz */
    rect_log(x + 2, y, 3, 4, C_DANGER);     /* cauda */
    rect_log(x + 9, y + 7, 8, 2, C_DANGER); /* asa */
    rect_log(x + 6, y + 5, 2, 1, C_BG);     /* janelas */
    rect_log(x + 10, y + 5, 2, 1, C_BG);
    rect_log(x + 14, y + 5, 2, 1, C_BG);
}

static void draw_scene(void)
{
    int i;
    rect_log(104, 4, 10, 10, C_DANGER);     /* sol */
    for (i = 0; i < 4; i++)                 /* nuvens */
        rect_log(6 + i * 30, 8 + (i & 1) * 8, 16, 4,
                 C_SHIP);
    rect_log(0, 52, 128, 3, C_PLANET);      /* pista */
    for (i = 0; i < 8; i++)
        rect_log(4 + i * 16, 53, 8, 1, C_SHIP);
    draw_plane(walker_x, 40);
    walker_px = walker_x;
}

static void animate_title(void)
{
    if (frame_no & 3)
        return;
    walker_x += 2;
    if (walker_x > 100)
        walker_x = 2;
    rect_log(walker_px, 40, 25, 10, C_BG);
    if (walker_px < 20)
        rect_log(6, 16, 16, 4, C_SHIP);
    draw_plane(walker_x, 40);
    walker_px = walker_x;
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "AIRLINE", "PRESIDA A L-AIR",
        "7 ANOS P/ META", "A DIFICULDADE H",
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
        "AJUDA", "META ATIVO 300",
        "EM 7 ANOS", "CIMA BAIXO CAMPO",
        "ESQ DIR AJUSTA", "FOGO FECHA ANO",
        "EQUIPE MANUT", "E SEGURO EVITAM",
        "IMPREVISTOS", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

/* campos de decisao do ano */
static const char *const field_name[8] = {
    "OPERAR", "COMPRAR", "VENDER", "EQUIPE",
    "MANUT", "SEGURO", "COMBUST", "EMPREST"};

static int field_value(int f)
{
    switch (f) {
    case 0: return operar;
    case 1: return comprar;
    case 2: return vender;
    case 3: return equipe;
    case 4: return manut;
    case 5: return seguro;
    case 6: return combust;
    default: return emprestimo;
    }
}

static void draw_field(int f)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, f == field_cursor ? ">" : " ");
    scat(buf, field_name[f]);
    pair(buf, " ", field_value(f));
    if (f == 6)
        scat(buf, combust ? " FIXO" : " LIVRE");
    panel_line(2 + f, buf,
               f == field_cursor ? C_DANGER : C_TXT);
}

static void draw_decisions(void)
{
    char buf[24];
    int f;
    clear_screen();
    buf[0] = 0;
    pair(buf, "ANO ", year);
    scat(buf, "/7 CX");
    pair(buf, "", cash);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ATIVO ", assets);
    scat(buf, "/300");
    panel_line(1, buf, C_ACC);
    for (f = 0; f < 8; f++)
        draw_field(f);
    buf[0] = 0;
    pair(buf, "DEMANDA ", demand);
    pair(buf, " FRETE ", charter_rate);
    panel_line(10, buf, C_ACC);
    panel_line(11, "FOGO FECHA ANO", C_TXT);
}

static const char *event_text(void)
{
    switch (event_code) {
    case 1: return "GREVE!";
    case 2: return "SEQUESTRO!";
    case 3: return "ACIDENTE!";
    case 4: return "SABOTAGEM!";
    case 5: return "IMPOSTO EXTRA!";
    case 6: return "COMBUST CARO!";
    case 7: return "CANCELAMENTOS!";
    default: return "ANO TRANQUILO";
    }
}

static void draw_report(void)
{
    char buf[24];
    int bar;
    clear_screen();
    buf[0] = 0;
    pair(buf, "BALANCO ANO ", year);
    panel_line(1, buf, C_TXT);
    panel_line(2, event_text(),
               event_code ? C_DANGER : C_ACC);
    buf[0] = 0;
    pair(buf, "RECEITA ", revenue);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "CUSTOS ", costs);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "LUCRO ", profit);
    panel_line(6, buf, profit >= 0 ? C_ACC : C_DANGER);
    buf[0] = 0;
    pair(buf, "CAIXA ", cash);
    pair(buf, " DIV ", debt);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ATIVO ", assets);
    scat(buf, "/300");
    panel_line(8, buf, C_ACC);
    /* barra de progresso ate a meta */
    bar = assets;
    if (bar < 0) bar = 0;
    if (bar > 300) bar = 300;
    rect_log(14, 150, 100, 6, C_TXT);
    rect_log(15, 151, 98, 4, C_BG);
    rect_log(15, 151, bar * 98 / 300, 4, C_PLANET);
    panel_line(11, "FOGO CONTINUA", C_TXT);
}

static void draw_game_over(void)
{
    char buf[24];
    clear_screen();
    panel_line(2, "FIM DE JOGO", C_TXT);
    if (end_reason == 1) {
        panel_line(3, "TOMOU A BRITISH", C_ACC);
        panel_line(4, "AIRWAYS!", C_ACC);
    } else if (end_reason == 2)
        panel_line(3, "L-AIR LIQUIDADA", C_DANGER);
    else
        panel_line(3, "PRAZO ESGOTADO", C_DANGER);
    buf[0] = 0;
    pair(buf, "ATIVO ", assets);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ANOS ", years_played);
    pair(buf, " FROTA ", owned);
    panel_line(7, buf, C_TXT);
    panel_line(9, "M TITULO", C_TXT);
}

/* ---------------- montagem e economia --------------------------- */

static void forecast(void)
{
    demand = 235 + (int)(rng() % 85)
        - (skill_mode - 1) * 25;
    charter_rate = 10 + (int)(rng() % 7)
        + (skill_mode - 1);
}

static void setup_game(void)
{
    year = 1;
    cash = 30;
    debt = 0;
    owned = 0;
    fleet_value = 0;
    assets = 30;
    operar = 4;
    comprar = 0;
    vender = 0;
    equipe = 2;
    manut = 2;
    seguro = 2;
    combust = 1;
    emprestimo = 0;
    field_cursor = 0;
    revenue = 0;
    costs = 0;
    profit = 0;
    event_code = 0;
    end_reason = 0;
    years_played = 0;
    games++;
    rng_state = (unsigned int)(19381 + games * 977
                               + skill_mode * 389);
    forecast();
    sync_score();
    confirm_lock = 1;
    game_state = 2;
    draw_decisions();
}

static void adjust_field(int delta)
{
    int v;
    switch (field_cursor) {
    case 0:
        operar += delta;
        if (operar < 1) operar = 1;
        if (operar > 8) operar = 8;
        break;
    case 1:
        comprar += delta;
        if (comprar < 0) comprar = 0;
        if (comprar > 2) comprar = 2;
        break;
    case 2:
        vender += delta;
        if (vender < 0) vender = 0;
        if (vender > owned) vender = owned;
        break;
    case 3:
        equipe += delta;
        if (equipe < 1) equipe = 1;
        if (equipe > 3) equipe = 3;
        break;
    case 4:
        manut += delta;
        if (manut < 1) manut = 1;
        if (manut > 3) manut = 3;
        break;
    case 5:
        seguro += delta;
        if (seguro < 0) seguro = 0;
        if (seguro > 3) seguro = 3;
        break;
    case 6:
        combust = combust ? 0 : 1;
        break;
    default:
        emprestimo += delta;
        if (emprestimo < 0) emprestimo = 0;
        if (emprestimo > 3) emprestimo = 3;
        break;
    }
    v = field_value(field_cursor);
    (void)v;
    draw_field(field_cursor);
    sfx_ok();
}

static void close_year(void)
{
    int chartered, cancel_pct, fuel, roll, hazard;
    int tax, repay;
    years_played = year;
    /* emprestimo, compra e venda de DC10 a 100 */
    debt += emprestimo * 50;
    cash += emprestimo * 50;
    if (vender > owned) vender = owned;
    owned -= vender;
    fleet_value -= vender * 90;
    cash += vender * 90;
    owned += comprar;
    fleet_value += comprar * 100;
    cash -= comprar * 100;
    chartered = operar - owned;
    if (chartered < 0) chartered = 0;
    /* receita pela demanda prevista, com teto
     * por aviao e perda por cancelamentos */
    revenue = operar * 34;
    if (revenue > demand) revenue = demand;
    cancel_pct = (3 - equipe) * 7 + (3 - manut) * 6;
    revenue = revenue * (100 - cancel_pct) / 100;
    fuel = combust ? 3 : 2 + (int)(rng() % 7);
    costs = chartered * charter_rate
        + operar * (equipe + manut + seguro + fuel)
        + 18 + debt * 12 / 100;
    event_code = 0;
    /* imprevistos: niveis baixos aumentam o risco,
     * seguro amortece o prejuizo */
    hazard = 18 + (skill_mode - 1) * 8
        + (3 - equipe) * 6 + (3 - manut) * 8
        - seguro * 4;
    roll = (int)(rng() % 100);
    if (roll < hazard) {
        event_code = 1 + (int)(rng() % 7);
        if (event_code == 3 && owned > 0) {
            owned--;
            fleet_value -= 90;
            if (fleet_value < 0) fleet_value = 0;
            costs += 40 - seguro * 10;
        } else if (event_code == 6 && combust) {
            event_code = 0;   /* contrato protege */
        } else {
            costs += 26 - seguro * 6;
            if (event_code == 7)
                revenue = revenue * 3 / 4;
        }
    }
    profit = revenue - costs;
    tax = profit > 0 ? profit / 5 : 0;
    profit -= tax;
    costs += tax;
    cash += profit;
    /* depreciacao da frota e amortizacao automatica */
    fleet_value -= owned * 3;
    if (fleet_value < 0) fleet_value = 0;
    if (cash > 80 && debt > 0) {
        repay = cash - 60;
        if (repay > debt) repay = debt;
        cash -= repay;
        debt -= repay;
    }
    assets = cash + fleet_value - debt;
    sync_score();
    /* decisoes do ano seguinte recomecam limpas */
    comprar = 0;
    vender = 0;
    emprestimo = 0;
    confirm_lock = 1;
    game_state = 3;
    draw_report();
    if (event_code)
        sfx_boom();
    else if (profit >= 0)
        sfx_flag();
    else
        sfx_bad();
}

static void after_report(void)
{
    if (assets >= 300) {
        end_reason = 1;
        wins++;
        game_state = 4;
        draw_game_over();
        sfx_fanfare();
        return;
    }
    if (assets < 0) {
        end_reason = 2;
        game_state = 4;
        draw_game_over();
        sfx_bad();
        return;
    }
    if (year >= 7) {
        end_reason = 3;
        game_state = 4;
        draw_game_over();
        sfx_bad();
        return;
    }
    year++;
    forecast();
    confirm_lock = 1;
    game_state = 2;
    draw_decisions();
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
    year = 1;
    skill_mode = 1;
    assets = 30;
    rng_state = 19381;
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
    confirm_lock = 0;
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        int input, pressed;
        poll_input();
        input = read_input();
        pressed = input & ~prev_input;
        frame_no++;
        if (!(input & MOVE_FIRE))
            confirm_lock = 0;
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
        } else if (game_state == 1 || game_state == 4) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else {
                int old = field_cursor;
                if (pressed & MOVE_UP) {
                    field_cursor--;
                    if (field_cursor < 0)
                        field_cursor = 7;
                }
                if (pressed & MOVE_DOWN) {
                    field_cursor++;
                    if (field_cursor > 7)
                        field_cursor = 0;
                }
                if (field_cursor != old) {
                    draw_field(old);
                    draw_field(field_cursor);
                }
                if (pressed & MOVE_LEFT)
                    adjust_field(-1);
                if (pressed & MOVE_RIGHT)
                    adjust_field(1);
                if ((pressed & MOVE_FIRE)
                    && !confirm_lock)
                    close_year();
            }
        } else if (game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if ((pressed & MOVE_FIRE)
                       && !confirm_lock)
                after_report();
        }
        prev_input = input;
        frame_wait();
    }
    return 0;
}
