/*
 * STAR DEFENCE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 48 pedia Congo
 * Bongo, mas nenhuma edicao ZX81 dele se confirmou
 * em descricoes publicas: as plataformas
 * confirmadas sao arcade (Sega, 1983), Apple II,
 * Atari 8-bit/2600/5200, ColecoVision, Commodore
 * 64, IBM PC, Intellivision, MSX, SG-1000,
 * TI-99/4A e VIC-20 (Wikipedia e listas de
 * plataformas), sem ZX81. No lugar entra STAR
 * DEFENCE, classico ZX81 confirmado (JRS Software,
 * 1983, ZX81 16K; Spectrum Computing e Sinclair
 * Library) e ainda nao convertido (conferido nos
 * slugs do repositorio, nas pastas ja criadas da
 * sequencia 48 e sem repetir os demais pedidos da
 * sequencia - Zaxxon, Tapper e Spy Hunter): a
 * descricao publica diz que o jogador defende a
 * nave e o planeta de alienigenas que voam em
 * rasante, com o planeta embaixo, a nave podendo
 * subir e descer, tela de radar com placar, vidas
 * e posicao dos alienigenas, canhao laser e bombas
 * inteligentes, antes que destruam a nave ou o
 * campo de forca do planeta entregando 20 bombas;
 * sao tres vidas, destruir 20 alienigenas traz uma
 * onda mais dificil e cada alienigena vale 10
 * pontos.
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessa descricao publica; nenhuma ROM baixada,
 * nenhum codigo, desenho ou som do original
 * copiado - desenhos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 48 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so os objetos que
 * mudam), quem comeca escolhe teclado/joystick (Q e o
 * baixo do joystick 1). CG6 128x192 CSS=0 $80=$98,
 * fiel RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48
 * $80=$60 (A/S global, sem mistura texto+blocos;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas.
 *
 * Regras: a nave, a esquerda, sobe/desce (e avanca
 * um pouco) sobre o planeta; alienigenas vem da
 * direita em voo rasante largando bombas. Toque de
 * fogo = laser; segurar o fogo = bomba inteligente
 * (limpa a tela, estoque limitado). Bomba no campo
 * de forca enfraquece o escudo (20 impactos =
 * planeta destruido); bomba ou alienigena na nave
 * custa uma vida (3 vidas). Cada alienigena vale
 * 10 pontos; 20 destruidos = onda nova mais
 * dificil, com reparo parcial do escudo. Nivel de
 * habilidade no titulo (A, 1 a 3). Adaptacoes
 * declaradas no README (estoque, reparo, vida
 * extra, avancar/recuar).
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
 * Star Defence: nave a esquerda sobre o planeta,
 * alienigenas em rasante da direita largando bombas
 * no campo de forca (20 impactos destroem o
 * planeta). Coordenadas logicas 128x192 nas tres
 * versoes; SG6 amostra /2 em x e /4 em y. */

#define MAXENEMY 6
#define MAXLASER 3
#define MAXBOMB  6
#define PLAY_TOP 28
#define PLAY_BOT 142
#define PLANET_Y 156

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int player_x, player_y;
int lives, deaths, rounds_done;
int kills, kills_wave, kills_total;
int shield, shield_hits, smart_bombs, smart_used;
int shots, hits, bombs_dropped, bombs_on_planet;
int skill_mode, end_reason; /* 1 nave 2 planeta */
int enemy_count, enemy_x[MAXENEMY], enemy_y[MAXENEMY];
int enemy_alive[MAXENEMY];
int freeze_timer, freeze_kind; /* 1 pronto 2 onda 3 morte 4 planeta */
static int enemy_vy[MAXENEMY], enemy_flip[MAXENEMY];
static int enemy_px[MAXENEMY], enemy_py[MAXENEMY];
static int laser_x[MAXLASER], laser_y[MAXLASER];
static int laser_alive[MAXLASER];
static int laser_px[MAXLASER], laser_py[MAXLASER];
static int bomb_x[MAXBOMB], bomb_y[MAXBOMB];
static int bomb_alive[MAXBOMB];
static int bomb_px[MAXBOMB], bomb_py[MAXBOMB];
static int ship_px, ship_py, ship_drawn;
static int spawn_timer, drop_timer, fire_cool;
static int fire_held, smart_armed, invuln_timer;
static int msg_timer, prev_input, tone_timer, radar_timer;
static unsigned int next_extra;
static unsigned int rng_state;
static int header_code, footer_code, shield_cache;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void sync_score(void)
{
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

/* desenhos proprios por retangulos (rapido) */
static void draw_ship_sprite(int x, int y)
{
    rect_log(x + 3, y, 4, 6, C_SHIP);
    rect_log(x, y + 2, 10, 2, C_SHIP);
#ifndef SG6
    rect_log(x + 4, y + 2, 3, 2, C_DANGER);
#endif
}
static void draw_alien_sprite(int x, int y)
{
    rect_log(x + 2, y, 6, 2, C_ENEMY);
    rect_log(x, y + 2, 10, 2, C_ENEMY);
#ifndef SG6
    rect_log(x + 3, y + 2, 4, 1, C_TXT);
#endif
    rect_log(x + 1, y + 4, 2, 2, C_ENEMY);
    rect_log(x + 7, y + 4, 2, 2, C_ENEMY);
}
static void draw_boom_sprite(int x, int y)
{
    rect_log(x + 4, y, 2, 6, C_DANGER);
    rect_log(x, y + 2, 10, 2, C_DANGER);
    rect_log(x + 2, y + 1, 6, 4, C_DANGER);
}

static void erase_box(int x, int y, int w, int h)
{
    rect_log(x, y, w, h, C_BG);
}

static void draw_ship(void)
{
    if (ship_drawn && (ship_px != player_x
                       || ship_py != player_y))
        erase_box(ship_px, ship_py, 10, 6);
    if (freeze_kind == 3 || freeze_kind == 4)
        draw_boom_sprite(player_x, player_y);
    else
        draw_ship_sprite(player_x, player_y);
    ship_px = player_x;
    ship_py = player_y;
    ship_drawn = 1;
}

static void draw_enemy(int i)
{
    if (enemy_alive[i] && enemy_px[i] == enemy_x[i]
        && enemy_py[i] == enemy_y[i])
        return;
    if (enemy_px[i] >= 0)
        erase_box(enemy_px[i], enemy_py[i], 10, 6);
    if (enemy_alive[i])
draw_alien_sprite(enemy_x[i], enemy_y[i]);
    enemy_px[i] = enemy_x[i];
    enemy_py[i] = enemy_y[i];
}

static void draw_laser(int i)
{
    if (laser_px[i] >= 0
        && (laser_px[i] != laser_x[i]
            || laser_py[i] != laser_y[i]))
        erase_box(laser_px[i], laser_py[i], 5, 2);
    if (laser_alive[i])
        rect_log(laser_x[i], laser_y[i], 5, 2, C_LASER);
    laser_px[i] = laser_x[i];
    laser_py[i] = laser_y[i];
}

static void draw_bomb(int i)
{
    if (bomb_px[i] >= 0
        && (bomb_px[i] != bomb_x[i]
            || bomb_py[i] != bomb_y[i]))
        erase_box(bomb_px[i], bomb_py[i], 3, 4);
    if (bomb_alive[i])
        rect_log(bomb_x[i], bomb_y[i], 3, 4, C_DANGER);
    bomb_px[i] = bomb_x[i];
    bomb_py[i] = bomb_y[i];
}

static void draw_header(void)
{
    char buf[36];
    int code = (int)score * 1000 + lives * 100
        + round_no * 10 + smart_bombs;
    if (code == header_code)
        return;
    header_code = code;
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " VIDAS ", lives);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ONDA ", round_no);
    pair(buf, " ALIEN ", kills_wave);
    pair(buf, "/20 SMART ", smart_bombs);
    small_text_at(12, buf, C_ACC);
#endif
}

/* campo de forca + planeta embaixo */
static void draw_shield(void)
{
    int w;
    if (shield == shield_cache)
        return;
    shield_cache = shield;
    erase_box(0, PLANET_Y - 6, 128, 6);
    w = shield * 6;
    if (w > 120) w = 120;
    if (w > 0)
        rect_log(4, PLANET_Y - 4, w, 3,
                 shield <= 5 ? C_DANGER : C_ACC);
}

static void draw_planet(void)
{
    int i;
    rect_log(0, PLANET_Y, 128, 8, C_PLANET);
    for (i = 0; i < 8; i++)
        rect_log(6 + i * 16, PLANET_Y + 3, 6, 2, C_BG);
    shield_cache = -1;
    draw_shield();
}

/* radar: faixa embaixo com nave e alienigenas */
static void draw_radar(void)
{
    int i;
    erase_box(4, 168, 120, 12);
    rect_log(4, 168, 120, 1, C_BORDER);
    rect_log(4, 179, 120, 1, C_BORDER);
    rect_log(4 + player_x * 15 / 16, 173, 3, 3, C_SHIP);
    for (i = 0; i < MAXENEMY; i++)
        if (enemy_alive[i])
            rect_log(4 + enemy_x[i] * 15 / 16,
                     170 + (enemy_y[i] - PLAY_TOP) / 16,
                     2, 2, C_ENEMY);
}

static void draw_footer(void)
{
    char buf[28];
    int code;
    if (msg_timer > 0)
        code = 100 + msg_id;
    else if (freeze_kind != 0)
        code = freeze_kind * 10 + round_no;
    else if (shield <= 5)
        code = 3;
    else
        code = 1;
    if (code == footer_code)
        return;
    footer_code = code;
    buf[0] = 0;
    if (code == 140)
        scopy(buf, "VIDA EXTRA!");
    else if (code == 141)
        scopy(buf, "BOMBA INTELIGENTE!");
    else if (code == 142)
        scopy(buf, "CAMPO ATINGIDO");
    else if (code == 143)
        scopy(buf, "SEM BOMBAS SMART");
    else if (freeze_kind == 1)
        pair(buf, "ONDA ", round_no);
    else if (freeze_kind == 2)
        scopy(buf, "ONDA LIMPA!");
    else if (freeze_kind == 3)
        scopy(buf, "NAVE DESTRUIDA");
    else if (freeze_kind == 4)
        scopy(buf, "PLANETA DESTRUIDO");
    else if (code == 3)
        scopy(buf, "ESCUDO FRACO!");
    else
        pair(buf, "ESCUDO ", shield);
#ifdef SG6
    text_at(45, buf, C_TXT);
#else
    small_text_at(183, buf, C_TXT);
#endif
}

static void draw_board(void)
{
    int i;
    clear_screen();
    header_code = -1;
    draw_header();
    rect_log(0, 24, 128, 2, C_BORDER);
    draw_planet();
    draw_radar();
    ship_drawn = 0;
    draw_ship();
    for (i = 0; i < MAXENEMY; i++) {
        enemy_px[i] = enemy_x[i];
        enemy_py[i] = enemy_y[i];
        if (enemy_alive[i])
            draw_enemy(i);
    }
    footer_code = -1;
    draw_footer();
}

static void draw_scene(void)
{
    int i;
    for (i = 0; i < 14; i++)
        plot_log(6 + (i * 37) % 116, 4 + (i * 23) % 40,
                 C_TXT);
    draw_ship_sprite(14, 22);
    draw_alien_sprite(92, 10);
    draw_alien_sprite(104, 30);
    rect_log(0, 48, 128, 8, C_PLANET);
    rect_log(4, 44, 120, 3, C_ACC);
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "STAR DEFENCE", "DEFENDA PLANETA",
        "20 BOMBAS MATA", "A HABILIDADE H",
        "M COMECA", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    buf[0] = 0;
    pair(buf, "HABILIDADE ", skill_mode);
    if (hi_score > 0)
        pair(buf, " REC ", (int)hi_score);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P I A MOVE",
        "TOQUE FOGO", "LASER",
        "SEGURE FOGO", "BOMBA SMART",
        "ALIEN 10 PTS", "20 ONDA NOVA",
        "ESCUDO 20", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    static const char *const ls[3] = {
        "FIM DE JOGO", "DEFESA CAIU",
        "M TITULO"};
    char buf[24];
    clear_screen();
    panel_lines(ls, 3, 2);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ALIEN ", kills_total);
    pair(buf, " ONDAS ", rounds_done);
    panel_line(7, buf, C_TXT);
}

/* ---------------- montagem -------------------------------------- */

static void clear_entities(void)
{
    int i;
    for (i = 0; i < MAXENEMY; i++) {
        enemy_alive[i] = 0;
        enemy_x[i] = 118;
        enemy_y[i] = 40;
        enemy_px[i] = 118;
        enemy_py[i] = 40;
    }
    for (i = 0; i < MAXLASER; i++) {
        laser_alive[i] = 0;
        laser_x[i] = 0;
        laser_y[i] = 0;
        laser_px[i] = 0;
        laser_py[i] = 0;
    }
    for (i = 0; i < MAXBOMB; i++) {
        bomb_alive[i] = 0;
        bomb_x[i] = 0;
        bomb_y[i] = 0;
        bomb_px[i] = 0;
        bomb_py[i] = 0;
    }
    enemy_count = 0;
}

static void setup_wave(void)
{
    clear_entities();
    kills_wave = 0;
    player_x = 12;
    player_y = 84;
    spawn_timer = 20;
    drop_timer = 90;
    fire_cool = 0;
    fire_held = 0;
    smart_armed = 0;
    invuln_timer = 60;
    freeze_timer = 40;
    freeze_kind = 1;
    msg_timer = 0;
    header_code = -1;
    footer_code = -1;
    shield_cache = -1;
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    round_no = 1;
    kills = 0;
    kills_total = 0;
    deaths = 0;
    rounds_done = 0;
    shield = 20;
    shield_hits = 0;
    smart_bombs = 3;
    smart_used = 0;
    shots = 0;
    hits = 0;
    bombs_dropped = 0;
    bombs_on_planet = 0;
    end_reason = 0;
    next_extra = 500U;
    games++;
    rng_state = (unsigned int)(24680 + games * 131
                               + skill_mode * 17);
    sync_score();
    setup_wave();
    game_state = 2;
    draw_board();
}

static void game_over(void)
{
    game_state = 5;
    freeze_timer = 0;
    freeze_kind = 0;
    draw_game_over();
}

static void show_msg(int id)
{
    msg_id = id;
    msg_timer = 60;
    footer_code = -1;
    draw_footer();
}

static void add_score(unsigned int v)
{
    score += v;
    if (score > 60000U) score = 60000U;
    if (score >= next_extra) {
        lives++;
        next_extra += 500U;
        show_msg(40);
        sfx_flag();
    }
    sync_score();
    draw_header();
}

static void player_dies(void)
{
    deaths++;
    lives--;
    end_reason = 1;
    freeze_timer = 45;
    freeze_kind = 3;
    draw_header();
    footer_code = -1;
    draw_footer();
    draw_ship();
    sfx_boom();
}

static void planet_dies(void)
{
    end_reason = 2;
    freeze_timer = 60;
    freeze_kind = 4;
    footer_code = -1;
    draw_footer();
    sfx_boom();
}

static void wave_clear(void)
{
    rounds_done++;
    freeze_timer = 60;
    freeze_kind = 2;
    footer_code = -1;
    draw_footer();
    sfx_fanfare();
}

static void kill_alien(int i, int by_smart)
{
    enemy_alive[i] = 0;
    erase_box(enemy_x[i], enemy_y[i], 10, 6);
    enemy_px[i] = enemy_x[i];
    enemy_py[i] = enemy_y[i];
    kills++;
    kills_wave++;
    kills_total++;
    hits++;
    add_score(10);
    if (!by_smart) {
        ay_tone(0, 90, 10);
        tone_timer = 3;
    }
    if (kills_wave >= 20 && freeze_kind == 0)
        wave_clear();
}

static void smart_bomb(void)
{
    int i, any = 0;
    if (smart_bombs <= 0) {
        show_msg(43);
        sfx_bad();
        return;
    }
    smart_bombs--;
    smart_used++;
    draw_header();
    show_msg(41);
    sfx_boom();
    for (i = 0; i < MAXENEMY; i++)
        if (enemy_alive[i]) {
            any = 1;
            kill_alien(i, 1);
            if (freeze_kind == 2)
                break;
        }
    for (i = 0; i < MAXBOMB; i++)
        if (bomb_alive[i]) {
            bomb_alive[i] = 0;
            erase_box(bomb_x[i], bomb_y[i], 3, 4);
            bomb_px[i] = bomb_x[i];
            bomb_py[i] = bomb_y[i];
        }
    if (!any)
        draw_radar();
}

static void fire_laser(void)
{
    int i;
    if (fire_cool > 0)
        return;
    for (i = 0; i < MAXLASER; i++)
        if (!laser_alive[i]) {
            laser_alive[i] = 1;
            laser_x[i] = player_x + 10;
            laser_y[i] = player_y + 2;
            laser_px[i] = -20;
            laser_py[i] = laser_y[i];
            draw_laser(i);
            shots++;
            fire_cool = 7;
            ay_tone(0, 220, 8);
            tone_timer = 2;
            return;
        }
}

static void spawn_alien(void)
{
    int i, active = 0, cap;
    cap = 3 + skill_mode + round_no;
    if (cap > MAXENEMY) cap = MAXENEMY;
    for (i = 0; i < MAXENEMY; i++)
        if (enemy_alive[i])
            active++;
    enemy_count = active;
    if (active >= cap)
        return;
    for (i = 0; i < MAXENEMY; i++)
        if (!enemy_alive[i]) {
            enemy_alive[i] = 1;
            enemy_x[i] = 116;
            enemy_y[i] = PLAY_TOP + (int)(rng() % 100);
            enemy_vy[i] = (rng() & 1) ? 1 : -1;
            enemy_flip[i] = 30 + (int)(rng() % 50);
            enemy_px[i] = -20;
            enemy_py[i] = enemy_y[i];
            draw_enemy(i);
            enemy_count = active + 1;
            return;
        }
}

static void drop_bomb(int i)
{
    int j;
    for (j = 0; j < MAXBOMB; j++)
        if (!bomb_alive[j]) {
            bomb_alive[j] = 1;
            bomb_x[j] = enemy_x[i] + 4;
            bomb_y[j] = enemy_y[i] + 6;
            bomb_px[j] = -20;
            bomb_py[j] = bomb_y[j];
            draw_bomb(j);
            bombs_dropped++;
            return;
        }
}

static int overlap(int ax, int ay, int aw, int ah,
                   int bx, int by, int bw, int bh)
{
    if (ax + aw <= bx) return 0;
    if (bx + bw <= ax) return 0;
    if (ay + ah <= by) return 0;
    if (by + bh <= ay) return 0;
    return 1;
}

static void move_ship(int input)
{
    int dx = 0, dy = 0;
    if (input & MOVE_LEFT) dx = -2;
    if (input & MOVE_RIGHT) dx = 2;
    if (input & MOVE_UP) dy = -2;
    if (input & MOVE_DOWN) dy = 2;
    if (dx == 0 && dy == 0)
        return;
    player_x += dx;
    player_y += dy;
    if (player_x < 4) player_x = 4;
    if (player_x > 44) player_x = 44;
    if (player_y < PLAY_TOP) player_y = PLAY_TOP;
    if (player_y > PLAY_BOT) player_y = PLAY_BOT;
    draw_ship();
}

static void move_entities(void)
{
    int i, j, interval;
    /* alienigenas em rasante */
    interval = 46 - skill_mode * 6 - round_no * 2;
    if (interval < 20) interval = 20;
    spawn_timer--;
    if (spawn_timer <= 0) {
        spawn_timer = interval;
        spawn_alien();
    }
    drop_timer--;
    for (i = 0; i < MAXENEMY; i++) {
        if (!enemy_alive[i])
            continue;
        if (frame_no & 1)
            enemy_x[i]--;
        if (round_no + skill_mode >= 6)
            enemy_x[i]--;
        if (frame_no % 3 == 0)
            enemy_y[i] += enemy_vy[i];
        enemy_flip[i]--;
        if (enemy_flip[i] <= 0) {
            enemy_flip[i] = 30 + (int)(rng() % 50);
            enemy_vy[i] = -enemy_vy[i];
        }
        if (enemy_y[i] < PLAY_TOP) {
            enemy_y[i] = PLAY_TOP;
            enemy_vy[i] = 1;
        }
        if (enemy_y[i] > PLAY_BOT) {
            enemy_y[i] = PLAY_BOT;
            enemy_vy[i] = -1;
        }
        if (enemy_x[i] < 2) {
            /* passou pela nave: volta pela direita */
            erase_box(enemy_x[i], enemy_y[i], 10, 6);
            enemy_x[i] = 116;
            enemy_y[i] = PLAY_TOP + (int)(rng() % 100);
            enemy_px[i] = enemy_x[i];
            enemy_py[i] = enemy_y[i];
        }
        draw_enemy(i);
        if (drop_timer <= 0 && enemy_x[i] > 30
            && enemy_x[i] < 110) {
            drop_timer = 110 - skill_mode * 10
                - round_no * 4;
            if (drop_timer < 45) drop_timer = 45;
            drop_bomb(i);
        }
        if (invuln_timer == 0
            && overlap(player_x, player_y, 10, 6,
                       enemy_x[i], enemy_y[i], 10, 6)) {
            enemy_alive[i] = 0;
            erase_box(enemy_x[i], enemy_y[i], 10, 6);
            player_dies();
            return;
        }
    }
    /* lasers */
    for (i = 0; i < MAXLASER; i++) {
        if (!laser_alive[i])
            continue;
        laser_x[i] += 5;
        if (laser_x[i] > 122) {
            laser_alive[i] = 0;
            erase_box(laser_px[i], laser_py[i], 5, 2);
            laser_px[i] = laser_x[i];
            continue;
        }
        draw_laser(i);
        for (j = 0; j < MAXENEMY; j++) {
            if (!enemy_alive[j])
                continue;
            if (overlap(laser_x[i], laser_y[i], 5, 2,
                        enemy_x[j], enemy_y[j], 10, 6)) {
                laser_alive[i] = 0;
                erase_box(laser_x[i], laser_y[i], 5, 2);
                laser_px[i] = laser_x[i];
                kill_alien(j, 0);
                break;
            }
        }
        if (freeze_kind != 0)
            return;
    }
    /* bombas alienigenas */
    for (i = 0; i < MAXBOMB; i++) {
        if (!bomb_alive[i])
            continue;
        bomb_y[i] += 2;
        if (frame_no & 1)
            bomb_x[i]--;
        if (bomb_y[i] >= PLANET_Y - 6) {
            bomb_alive[i] = 0;
            erase_box(bomb_px[i], bomb_py[i], 3, 4);
            bomb_px[i] = bomb_x[i];
            bombs_on_planet++;
            shield_hits++;
            if (shield > 0)
                shield--;
            draw_shield();
            show_msg(42);
            sfx_bad();
            if (shield <= 0) {
                planet_dies();
                return;
            }
            continue;
        }
        draw_bomb(i);
        if (invuln_timer == 0
            && overlap(player_x, player_y, 10, 6,
                       bomb_x[i], bomb_y[i], 3, 4)) {
            bomb_alive[i] = 0;
            erase_box(bomb_x[i], bomb_y[i], 3, 4);
            player_dies();
            return;
        }
    }
}

static void play_frame(int input)
{
    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (freeze_kind == 3) {
                if (lives <= 0) {
                    game_over();
                    return;
                }
                player_x = 12;
                player_y = 84;
                invuln_timer = 90;
                freeze_kind = 0;
                draw_board();
            } else if (freeze_kind == 4) {
                game_over();
                return;
            } else if (freeze_kind == 2) {
                round_no++;
                if (shield < 16) shield += 4;
                else shield = 20;
                if (smart_bombs < 3) smart_bombs++;
                setup_wave();
                draw_board();
            } else {
                freeze_kind = 0;
                footer_code = -1;
                draw_footer();
            }
        }
        prev_input = input;
        return;
    }
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0) {
            footer_code = -1;
            draw_footer();
        }
    }
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0)
            ay_tone(0, 0, 0);
    }
    if (fire_cool > 0)
        fire_cool--;
    if (invuln_timer > 0) {
        invuln_timer--;
        if ((frame_no & 7) == 0)
            draw_ship();
    }
    move_ship(input);
    /* fogo: toque = laser, segurar = bomba inteligente */
    if (input & MOVE_FIRE) {
        if (!(prev_input & MOVE_FIRE)) {
            fire_laser();
            fire_held = 0;
            smart_armed = 1;
        } else {
            fire_held++;
            if (smart_armed && fire_held >= 18) {
                smart_armed = 0;
                smart_bomb();
            }
        }
    } else {
        fire_held = 0;
        smart_armed = 0;
    }
    if (freeze_kind == 0)
        move_entities();
    if (freeze_kind == 0 && (frame_no & 31) == 0) {
        /* redesenho periodico: apaga artefatos de
         * objetos que se cruzaram */
        int i;
        ship_drawn = 0;
        draw_ship();
        for (i = 0; i < MAXENEMY; i++)
            if (enemy_alive[i]) {
                enemy_px[i] = -20;
                draw_enemy(i);
            }
        for (i = 0; i < MAXLASER; i++)
            if (laser_alive[i]) {
                laser_px[i] = -20;
                draw_laser(i);
            }
        for (i = 0; i < MAXBOMB; i++)
            if (bomb_alive[i]) {
                bomb_px[i] = -20;
                draw_bomb(i);
            }
    }
    radar_timer--;
    if (radar_timer <= 0) {
        radar_timer = 12;
        if (freeze_kind == 0)
            draw_radar();
    }
    draw_footer();
    prev_input = input;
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
    round_no = 1;
    lives = 3;
    skill_mode = 1;
    shield = 20;
    smart_bombs = 3;
    rng_state = 24680;
    setup_wave();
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
