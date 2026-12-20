/*
 * NIFTY LIFTY ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: a sequencia 57 pedia Wonder Boy,
 * mas nenhuma edicao ZX81 dele se confirmou em
 * descricoes publicas: Wonder Boy (Sega/Escape,
 * 1986; conversao Activision, 1987) saiu para
 * arcade, SG-1000, Master System, Game Gear,
 * Commodore 64, Amstrad CPC e ZX Spectrum - sem
 * ZX81 (listas de plataformas e catalogo Spectrum
 * 48K/128K). Entra NIFTY LIFTY, classico com edicao
 * ZX81 confirmada e ainda nao convertido (conferido
 * nos 224 slugs do repositorio e nas pastas da
 * sequencia 57, ainda vazia): Nifty Lifty (Currys,
 * 1983, ZX81, de K. J. Bezant): correr de uma borda
 * da tela a outra subindo de andar, evitando um
 * numero crescente de elevadores que sobem e descem
 * no meio, coletando itens; contato com elevador
 * tira vida e terminar depressa rende bonus de
 * tempo (descricao de catalogo do Centre for
 * Computing History e de remake autorizado).
 * Recriacao original em C (z88dk, +mc1000) a partir
 * dessas descricoes publicas; nenhuma ROM baixada,
 * nenhum codigo, desenho ou texto do original
 * copiado - desenhos, textos e sons sao proprios.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 57 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so atores, cabos e
 * cabecalho quando muda), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1).
 * CG6 128x192 CSS=0 $80=$98, fiel RG6/HGR -DMONO
 * $80=$9E, SG6 -DSG6 64x48 $80=$60 (A/S global, sem
 * mistura texto+blocos; placar em letras de bloco;
 * EMU1000 nao renderiza SG6). BSS < $4000. Sem soma
 * de comparacoes booleanas.
 *
 * Regras: corra ate a seta da borda para subir de
 * andar (8 andares por nivel), pegue o item de cada
 * andar, desvie dos elevadores do meio (mais e mais
 * rapidos a cada nivel) e chegue ao topo antes do
 * tempo acabar. 3 vidas. Adaptacoes no README.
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
#define C_FLOOR   2
#define C_PLAYER  1
#define C_LIFT    3
#define C_ITEM    0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#elif defined(MONO)
#define C_BG      1
#define C_FLOOR   0
#define C_PLAYER  0
#define C_LIFT    0
#define C_ITEM    0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#else
/* CG6: fundo azul, andares verdes, jogador amarelo,
 * elevadores vermelhos */
#define C_BG      2
#define C_FLOOR   0
#define C_PLAYER  1
#define C_LIFT    3
#define C_ITEM    1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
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
    ld      (hl), 0x00  /* SG6: preto */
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
static unsigned int ev_prev; /* 10 teclas: nao cabe em byte */
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A S Z X na matriz */
    static const unsigned char latch[10] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xF7,
         0xFB, 0xFE};  /* Z linha2, X linha0, col3 */
    static const unsigned char mask[10] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x04,
         0x08, 0x08};
    static const char chars[10] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'S',
         'Z', 'X'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 10; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 10; i++)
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
 * Nifty Lifty: 8 andares por nivel; corra ate a seta
 * da borda para subir, pegue 1 item por andar e
 * desvie dos elevadores que sobem e descem no meio
 * (mais numerosos e rapidos a cada nivel). Contato
 * com elevador ou tempo esgotado tira vida; chegar
 * ao topo rende bonus pelo tempo restante.
 * Coordenadas logicas 64x48 (unidade = elemento SG6;
 * CG6/RG6 desenham 2x4 por unidade). Desenho
 * incremental: apaga/redesenha so atores e cabos,
 * andares/itens/seta por cima do rastro, cabecalho
 * quando muda. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 4 fim */
int score, hi_score, games, frame_no;
int lives, level, time_left, lift_count;
int px, floor_no, target_dir, facing, last_dir;
int lift_x[5], lift_y[5], lift_dir[5];
int item_x[8], item_on[8];
int items_got, floors_climbed, deaths, levels_done;
int pause_timer, end_reason;
static int header_dirty;
static int lift_acc;
static unsigned int rng_state;

#define FLOORS 8
#define LIFT_TOP 5
#define LIFT_BOT 40

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    header_dirty = 1;
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void box(int x, int y, int w, int h, unsigned char c)
{
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x * 2, y * 4, w * 2, h * 4, c);
#endif
}

static int plat_y(int f)
{
    return 44 - f * 5;
}

static int near_erased(int x, int w)
{
    int i;
    if (x + w > px - 3 && x < px + 6)
        return 1;
    for (i = 0; i < lift_count; i++)
        if (x + w > lift_x[i] - 3 && x < lift_x[i] + 9)
            return 1;
    return 0;
}

/* full=1: cena inteira; full=0: so o que os atores
 * apagaram (trechos de andar e itens alcancados) */
static void draw_static_ex(int full)
{
    int f, i;
    if (full) {
        box(1, 5, 1, 40, C_FLOOR);
        box(62, 5, 1, 40, C_FLOOR);
    }
    for (f = 0; f < FLOORS; f++) {
        int py = plat_y(f);
        if (full) {
            box(2, py, 60, 1, C_FLOOR);
        } else {
            if (f == floor_no)
                box(px - 1, py, 5, 1, C_FLOOR);
            for (i = 0; i < lift_count; i++)
                if (py >= lift_y[i] - 3
                    && py <= lift_y[i] + 5)
                    box(lift_x[i] - 1, py, 8, 1, C_FLOOR);
        }
        if (item_on[f] && (full || near_erased(item_x[f] - 1, 4))) {
            box(item_x[f], py - 3, 2, 1, C_ITEM);
            box(item_x[f] - 1, py - 2, 4, 1, C_ITEM);
            box(item_x[f], py - 1, 2, 1, C_ITEM);
        }
    }
    /* seta piscante na borda-alvo do andar atual */
    if ((frame_no & 16) == 0) {
        int py = plat_y(floor_no);
        if (target_dir > 0) {
            box(58, py - 3, 3, 1, C_TXT);
            box(59, py - 2, 2, 1, C_TXT);
            box(58, py - 1, 3, 1, C_TXT);
        } else {
            box(3, py - 3, 3, 1, C_TXT);
            box(3, py - 2, 2, 1, C_TXT);
            box(3, py - 1, 3, 1, C_TXT);
        }
    }
}

static void draw_lift(int i)
{
    int x = lift_x[i], y = lift_y[i];
    box(x + 2, y - 2, 1, 2, C_TXT);        /* cabo */
    box(x, y, 6, 1, C_LIFT);
    box(x, y + 4, 6, 1, C_LIFT);
    box(x, y + 1, 1, 3, C_LIFT);
    box(x + 5, y + 1, 1, 3, C_LIFT);
    box(x + 2, y + 1, 2, 2, C_TXT);        /* janela */
    box(x + 2, y + 3, 2, 1, C_LIFT);
}

static void draw_player(void)
{
    int py = plat_y(floor_no);
    int step = (frame_no >> 1) & 1;
    box(px + 1, py - 4, 1, 1, C_PLAYER);    /* cabeca */
    box(px + 1, py - 3, 1, 2, C_PLAYER);    /* tronco */
    box(px, py - 3, 1, 1, C_PLAYER);        /* bracos */
    box(px + 2, py - 3, 1, 1, C_PLAYER);
    if (step) {
        box(px, py - 1, 1, 1, C_PLAYER);
        box(px + 2, py - 1, 1, 1, C_PLAYER);
    } else {
        box(px + 1, py - 1, 1, 1, C_PLAYER);
    }
    if (facing > 0)
        box(px + 2, py - 4, 1, 1, C_DANGER); /* bone */
    else
        box(px, py - 4, 1, 1, C_DANGER);
}

static void erase_actors(void)
{
    int i, py = plat_y(floor_no);
    box(px, py - 4, 3, 4, C_BG);
    for (i = 0; i < lift_count; i++)
        box(lift_x[i], lift_y[i] - 2, 6, 7, C_BG);
}

static void draw_actors(void)
{
    int i;
    for (i = 0; i < lift_count; i++)
        draw_lift(i);
    draw_player();
}

static void draw_header(void)
{
    char buf[28];
    buf[0] = 0;
#ifdef SG6
    pair(buf, "", score);
    pair(buf, " V", lives);
    pair(buf, " N", level);
    pair(buf, " T", time_left);
    text_at(0, buf, C_TXT);
#else
    pair(buf, "PTS ", score);
    pair(buf, " VID ", lives);
    pair(buf, " NIV ", level);
    small_text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", hi_score);
    pair(buf, " TEMPO ", time_left);
    small_text_at(8, buf, C_ACC);
#endif
    header_dirty = 0;
}

static void draw_scene(void)
{
    clear_screen();
    draw_header();
    draw_static_ex(1);
    draw_actors();
}

static void banner(const char *s)
{
#ifdef SG6
    text_at(22, s, C_TXT);
#else
    text_at(88, s, C_TXT);
#endif
}

static void setup_level(void)
{
    static const int cols[5] = {13, 29, 45, 21, 37};
    int i, f;
    lift_count = 2 + level - 1;
    if (lift_count > 5) lift_count = 5;
    for (i = 0; i < 5; i++) {
        lift_x[i] = cols[i];
        lift_y[i] = LIFT_TOP + ((i * 11 + level * 5) % 30);
        lift_dir[i] = (i & 1) ? -1 : 1;
    }
    for (f = 0; f < FLOORS; f++) {
        item_on[f] = 1;
        item_x[f] = 6 + rnd(48);
    }
    floor_no = 0;
    target_dir = 1;
    px = 3;
    facing = 1;
    last_dir = 0;
    time_left = 80 - (level - 1) * 5;
    if (time_left < 40) time_left = 40;
    pause_timer = 30;
    header_dirty = 1;
    draw_scene();
    banner("PRONTO");
    game_state = 2;
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    level = 1;
    games++;
    items_got = 0;
    floors_climbed = 0;
    deaths = 0;
    levels_done = 0;
    end_reason = 0;
    rng_state = (unsigned int)(frame_no * 97 + 54321);
    sync_score();
    setup_level();
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "NIFTY LIFTY", "CORRA E SUBA", "ANDAR A ANDAR",
        "EVITE OS LIFTS", "H AJUDA", "M TECLADO 9 JOY"
    };
    clear_screen();
    panel_lines(ls, 6, 1);
#ifdef SG6
    text_at(32, "PREPARADO POR", C_ACC);
    text_at(36, "MARCELO COELHO", C_ACC);
    text_at(40, "SILVA", C_ACC);
    text_at(44, "ZX81 1983", C_TXT);
#else
    small_text_at(120, "PREPARADO POR", C_ACC);
    small_text_at(130, "MARCELO COELHO SILVA", C_ACC);
    small_text_at(144, "ORIGINAL ZX81 1983", C_TXT);
    small_text_at(160, "ANDAR 100 ITEM 50", C_TXT);
    small_text_at(172, "TOPO BONUS TEMPO", C_TXT);
#endif
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "AJUDA", "O P ESQ DIR", "CHEGUE NA SETA",
        "PARA SUBIR", "PEGUE ITENS 50", "LIFT TIRA VIDA",
        "M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 7, 1);
    game_state = 1;
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    panel_line(2, "FIM DE JOGO", C_DANGER);
    buf[0] = 0;
    pair(buf, "PTS ", score);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RECORDE ", hi_score);
    panel_line(5, buf, C_ACC);
    panel_line(7, "M VOLTA", C_TXT);
    game_state = 4;
}

static void add_score(int v)
{
    score += v;
    sync_score();
}

static void player_dies(int reason)
{
    deaths++;
    lives--;
    end_reason = reason;
    sync_score();
    sfx_boom();
    if (lives <= 0) {
        draw_game_over();
        return;
    }
    /* renasce na borda de partida do andar atual */
    px = target_dir > 0 ? 3 : 58;
    pause_timer = 45;
    draw_scene();
    banner(reason == 2 ? "TEMPO ESGOTADO" : "LIFT PEGOU");
}

static int lift_hits_player(void)
{
    int i, py = plat_y(floor_no);
    for (i = 0; i < lift_count; i++) {
        if (px + 2 < lift_x[i] || px > lift_x[i] + 5)
            continue;
        if (py - 1 < lift_y[i] || py - 4 > lift_y[i] + 4)
            continue;
        return 1;
    }
    return 0;
}

static void climb(void)
{
    floors_climbed++;
    add_score(100);
    sfx_flag();
    if (floor_no >= FLOORS - 1) {
        levels_done++;
        add_score(500 + time_left * 5);
        sfx_fanfare();
        level++;
        setup_level();
        banner("NIVEL NOVO");
        return;
    }
    floor_no++;
    target_dir = -target_dir;
    header_dirty = 1;
}

static void update_game(int input)
{
    int i, lift_period;
    if (pause_timer > 0) {
        if (header_dirty)
            draw_header();
        pause_timer--;
        if (pause_timer == 0)
            draw_scene();
        return;
    }
    if ((frame_no % 30) == 0) {
        time_left--;
        header_dirty = 1;
        if (time_left <= 0) {
            player_dies(2);
            return;
        }
    }
    if ((frame_no & 1) != 0) {
        if (header_dirty && (frame_no % 30) == 1)
            draw_header();
        return;
    }
    erase_actors();
    /* jogador: so esquerda/direita, como no original */
    last_dir = 0;
    if (input & MOVE_LEFT) {
#ifdef SG6
        px -= 3;
#else
        px -= 2;
#endif
        if (px < 3) px = 3;
        facing = -1;
        last_dir = -1;
    } else if (input & MOVE_RIGHT) {
#ifdef SG6
        px += 3;
#else
        px += 2;
#endif
        if (px > 58) px = 58;
        facing = 1;
        last_dir = 1;
    }
    /* item do andar */
    if (item_on[floor_no]
        && px + 2 >= item_x[floor_no]
        && px <= item_x[floor_no] + 1) {
        item_on[floor_no] = 0;
        box(item_x[floor_no] - 1, plat_y(floor_no) - 3,
            4, 3, C_BG);
        items_got++;
        add_score(50);
        sfx_ok();
    }
    /* elevadores: acumulador, mais rapidos por nivel */
    lift_period = level;
    if (lift_period > 7) lift_period = 7;
    lift_acc += 3 + lift_period;
    if (lift_acc >= 10) {
        lift_acc -= 10;
        for (i = 0; i < lift_count; i++) {
            lift_y[i] += lift_dir[i];
            if (lift_y[i] >= LIFT_BOT) {
                lift_y[i] = LIFT_BOT;
                lift_dir[i] = -1;
            } else if (lift_y[i] <= LIFT_TOP) {
                lift_y[i] = LIFT_TOP;
                lift_dir[i] = 1;
            }
        }
    }
    draw_static_ex(1);
    draw_actors();
    if (header_dirty && (frame_no % 30) == 0)
        draw_header();
    if (lift_hits_player()) {
        player_dies(1);
        return;
    }
    if (target_dir > 0 && px >= 58)
        climb();
    else if (target_dir < 0 && px <= 3)
        climb();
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
    score = 0;
    hi_score = 0;
    games = 0;
    lives = 3;
    level = 1;
    frame_no = 0;
    end_reason = 0;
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
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
            } else {
                update_game(input);
            }
        }
        frame_wait();
    }
    return 0;
}
