/*
 * MILLIPEDE ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: o
 * pacote Toddy Forth (kmurta, 2011) para o ZX81 traz
 * um Millipede (UDG, placa de som compativel com
 * ZONX-81) entre seus programas de exemplo - edicao
 * distinta do Centipede ja convertido neste conjunto.
 * Regras confirmadas nas descricoes publicas do
 * Millipede (sequencia do Centipede): arqueiro na
 * faixa inferior atira para cima num jardim de
 * cogumelos; a centopeia desce serpenteando, desce
 * uma fileira e inverte ao bater em cogumelo/parede;
 * segmento atingido vira cogumelo e parte a cadeia
 * (o seguinte vira cabeca); aranha ziguezagueia na
 * faixa do jogador comendo cogumelos; abelha desce
 * semeando cogumelos e leva dois tiros; libelula
 * desce em ziguezague semeando; mosquito desce na
 * diagonal rebatendo nas paredes e, ao morrer, sobe
 * os cogumelos uma fileira; tesourinha envenena
 * cogumelos e a cabeca que toca um mergulha reto
 * ate embaixo; besouro transforma cogumelos em
 * flores indestrutiveis e, ao morrer, desce os
 * cogumelos uma fileira; lagarta atravessa a tela e,
 * atingida, retarda os inimigos; bombas de DDT (ate
 * 4) explodem ao tiro destruindo insetos e
 * cogumelos/flores na nuvem, com pontos triplicados;
 * ondas de enxame substituem a centopeia de tempos
 * em tempos; ao limpar a onda os cogumelos descem
 * uma fileira e entra bomba nova no alto.
 * Recriacao original em C (z88dk, +mc1000); nenhuma
 * ROM baixada, nenhum codigo, desenho ou som do
 * original copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 44 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so as casas que
 * mudam; rolagem dos cogumelos redesenha o jardim),
 * quem comeca escolhe teclado/joystick (Q e o baixo
 * do joystick 1). CG6 128x192 CSS=0 $80=$98, fiel
 * RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48 $80=$60
 * (A/S global, sem mistura texto+blocos; EMU1000 nao
 * renderiza SG6). BSS < $4000. Sem soma de
 * comparacoes booleanas.
 *
 * Adaptacoes declaradas: jardim proprio 20x19 casas,
 * faixa do jogador nas 5 fileiras de baixo; um
 * inseto especial por vez (alem da cadeia), na ordem
 * aranha, abelha, tesourinha, libelula, besouro,
 * mosquito, lagarta, liberados com as ondas; enxame
 * a cada 4a onda com 8 insetos em fila; nuvem do DDT
 * de 9x3 casas; valores de pontos dos classicos
 * (cabeca 100, corpo 10, cogumelo 1, aranha
 * 300/600/900 pela distancia, abelha 200, libelula
 * 500, mosquito 400, tesourinha 1000, besouro 300,
 * lagarta 100, DDT 800 e triplo na nuvem); 3 vidas,
 * vida extra a cada 10000; placar com teto de 30000.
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
#define C_MIRA    1
#define C_ENEMY   3
#define C_LASER  1
#define C_PLANET  0
#define C_STAR    1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#define C_BORDER  2
#elif defined(MONO)
#define C_BG      1
#define C_MIRA    0
#define C_ENEMY   0
#define C_LASER  0
#define C_PLANET  0
#define C_STAR    0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#define C_BORDER  0
#else
#define C_BG      2
#define C_MIRA    1
#define C_ENEMY   3
#define C_LASER  1
#define C_PLANET  0
#define C_STAR    1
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
static unsigned char ev_prev;
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER na matriz */
    static const unsigned char latch[6] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7};
    static const unsigned char mask[6] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08};
    static const char chars[6] =
        {'H', 'M', '9', 'T', '\\', '['};
    unsigned char cur = 0;
    int i;
    for (i = 0; i < 6; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned char)(1 << i);
    ev_char = 0;
    for (i = 0; i < 6; i++)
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

/* ---------------- o jogo ----------------------------------------
 * Millipede: arqueiro, jardim de cogumelos, cadeia que
 * desce e se parte, insetos especiais e bombas de DDT. */

#define AW 20
#define AH 19
#define PZ 14              /* primeira fileira do jogador */
#define MAXSEG 12

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int wave, games, frame_no, msg_id;
int player_x, player_y;
int lives, kills, seg_left, shots_fired;
int special_type;  /* 0 nenhum 1 aranha 2 abelha 3 libelula
                      4 mosquito 5 tesourinha 6 besouro
                      7 lagarta */
int sp_x, sp_y;
int ddt_count, mushroom_count, ddt_used;
int slow_timer, swarm_left, end_reason;
int freeze_timer, freeze_kind; /* 1 pronto 2 onda 3 morte */
int bullet_active, bullet_x, bullet_y;
int seg_x[MAXSEG], seg_y[MAXSEG], seg_alive[MAXSEG];
static signed char seg_dir[MAXSEG], seg_head[MAXSEG];
static signed char seg_vdir[MAXSEG], seg_plunge[MAXSEG];
static unsigned char field[AH][AW];
static signed char sp_dx, sp_dy, sp_hp, sp_phase, sp_fast;
static int seg_timer, sp_timer, spawn_timer, spawn_idx;
static int move_timer, prev_input, ignore_fire;
static int exp_x, exp_y, exp_timer;
static unsigned int next_extra;
static unsigned int rng_state;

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

static void add_score(unsigned int v)
{
    score += v;
    if (score > 30000U) score = 30000U;
    if (score >= next_extra) {
        lives++;
        next_extra += 10000U;
        msg_id = 40;
    }
    sync_score();
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}



static void recount(void)
{
    unsigned char *p = &field[0][0];
    int i;
    ddt_count = 0;
    mushroom_count = 0;
    for (i = 0; i < AH * AW; i++, p++) {
        if (*p == 7)
            ddt_count++;
        else if (*p != 0)
            mushroom_count++;
    }
}

static int seg_at(int cx, int cy)
{
    int i;
    for (i = 0; i < MAXSEG; i++)
        if (seg_alive[i] && seg_x[i] == cx
            && seg_y[i] == cy)
            return i;
    return -1;
}


/* desenhos proprios 6x6 em tabela (1..4 = cores) */
static const char *spr_mush[4] = {
 ".1111." "111111" "112211" "..33.." "..33.." ".4444.",
 ".1111." "111111" ".1221." "..33.." "..33.." ".4444.",
 "..11.." ".1111." ".1221." "..33.." "..33.." ".4444.",
 "......" "..11.." ".1111." "..33.." "..33.." ".4444."};
static const unsigned char col_mush[4] =
    {C_ENEMY, C_TXT, C_TXT, C_PLANET};
static const char spr_poison[] =
 ".1111." "121121" "111111" "..33.." "..33.." ".4444.";
static const unsigned char col_poison[4] =
    {C_DANGER, C_TXT, C_TXT, C_PLANET};
static const char spr_flower[] =
 "..11.." ".1221." "112211" ".1221." "..33.." "..33..";
static const unsigned char col_flower[4] =
    {C_STAR, C_DANGER, C_PLANET, C_PLANET};
static const char spr_ddt[] =
 ".1111." ".1111." ".2222." ".2332." ".2222." ".1111.";
static const unsigned char col_ddt[4] =
    {C_STAR, C_DANGER, C_TXT, C_TXT};
static const char spr_head[] =
 "1....1" ".2222." ".2323." ".2222." "..22.." "......";
static const unsigned char col_head[4] =
    {C_MIRA, C_MIRA, C_BG, C_BG};
static const char spr_body[] =
 "......" ".1111." ".1221." ".1221." ".1111." "1....1";
static const unsigned char col_body[4] =
    {C_ENEMY, C_MIRA, C_MIRA, C_MIRA};
static const char spr_player[] =
 "..11.3" "..11.3" ".222.3" ".22233" ".222.3" ".2.2.3";
static const unsigned char col_player[4] =
    {C_MIRA, C_PLANET, C_TXT, C_TXT};
/* especiais: aranha abelha libelula mosquito
 * tesourinha besouro lagarta */
static const char *spr_sp[7] = {
 "1....1" ".1..1." "..22.." "..22.." ".1..1." "1....1",
 "33..33" "331133" ".1221." ".1111." ".1221." "..11..",
 "3.11.3" ".1111." "333333" "..11.." ".3..3." "..11..",
 "33..33" "331133" "..22.." "..22.." "..11.." "..11..",
 "......" ".....1" "222221" "22222." ".....1" "......",
 ".1111." "112211" "111111" "111111" ".1111." "1....1",
 "......" "......" ".11.22" "111111" "111111" "......"};
static const unsigned char col_sp[7][4] = {
 {C_ACC, C_ACC, C_ACC, C_ACC},
 {C_MIRA, C_BG, C_TXT, C_TXT},
 {C_ACC, C_ACC, C_TXT, C_TXT},
 {C_DANGER, C_TXT, C_ACC, C_ACC},
 {C_DANGER, C_DANGER, C_DANGER, C_DANGER},
 {C_ACC, C_TXT, C_ACC, C_ACC},
 {C_PLANET, C_MIRA, C_PLANET, C_PLANET}};

static void draw_pat(int cx, int cy, const char *pat,
                     const unsigned char *cols)
{
    int r, c;
    char ch;
#ifdef SG6
    int x = 12 + cx * 2, y = 4 + cy * 2;
    for (r = 0; r < 2; r++)
        for (c = 0; c < 2; c++) {
            ch = pat[(r * 3 + 1) * 6 + c * 3 + 1];
            if (ch != '.')
                sg_plot_el(x + c, y + r, cols[ch - '1']);
        }
#else
    int x = 4 + cx * 6, y = 26 + cy * 6;
    for (r = 0; r < 6; r++)
        for (c = 0; c < 6; c++) {
            ch = pat[r * 6 + c];
            if (ch != '.') {
                unsigned char cc = cols[ch - '1'];
#ifdef MONO
                cc = cc ? 3 : 0;
#endif
                plot_raw(x + c, y + r, cc);
            }
        }
#endif
}

/* desenho de uma casa (incremental: so ela muda) */
static void draw_cell(int cx, int cy)
{
    int si, f;
    if (cx < 0 || cy < 0 || cx >= AW || cy >= AH)
        return;
    si = seg_at(cx, cy);
    f = field[cy][cx];
#ifdef SG6
    rect_el(12 + cx * 2, 4 + cy * 2, 2, 2, C_BG);
#else
    rect(4 + cx * 6, 26 + cy * 6, 6, 6, C_BG);
    if (cy == PZ)
        rect(4 + cx * 6, 26 + cy * 6, 6, 1, C_BORDER);
#endif
    if (f >= 1 && f <= 4)
        draw_pat(cx, cy, spr_mush[4 - f], col_mush);
    else if (f >= 5) {
        static const char *const spr_f[3] =
            {spr_poison, spr_flower, spr_ddt};
        static const unsigned char *const col_f[3] =
            {col_poison, col_flower, col_ddt};
        draw_pat(cx, cy, spr_f[f - 5], col_f[f - 5]);
    }
    if (exp_timer > 0 && cx >= exp_x - 4
        && cx <= exp_x + 4 && cy >= exp_y - 1
        && cy <= exp_y + 1) {
#ifdef SG6
        rect_el(12 + cx * 2, 4 + cy * 2, 2, 2, C_STAR);
#else
        rect(4 + cx * 6, 27 + cy * 6, 6, 4, C_STAR);
        rect(5 + cx * 6, 26 + cy * 6, 4, 6, C_TXT);
#endif
    }
    if (si >= 0)
        draw_pat(cx, cy, seg_head[si] ? spr_head
                 : spr_body,
                 seg_head[si] ? col_head : col_body);
    if (special_type != 0 && cx == sp_x && cy == sp_y)
        draw_pat(cx, cy, spr_sp[special_type - 1],
                 col_sp[special_type - 1]);
    if (bullet_active && cx == bullet_x
        && cy == bullet_y) {
#ifdef SG6
        rect_el(12 + cx * 2, 4 + cy * 2, 1, 2, C_LASER);
#else
        rect(6 + cx * 6, 26 + cy * 6, 2, 5, C_LASER);
#endif
    }
    if (cx == player_x && cy == player_y) {
        draw_pat(cx, cy, spr_player, col_player);
#ifdef SG6
        rect_el(12 + cx * 2, 4 + cy * 2, 2, 2, C_MIRA);
        sg_plot_el(12 + cx * 2, 4 + cy * 2, C_BG);
#endif
    }
}

static void redraw_around(int cx, int cy)
{
    draw_cell(cx, cy - 1);
    draw_cell(cx, cy + 1);
    draw_cell(cx, cy);
}

static void draw_all_cells(void)
{
    int x, y;
    for (y = 0; y < AH; y++)
        for (x = 0; x < AW; x++)
            draw_cell(x, y);
}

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

static void draw_header(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " VIDAS ", lives);
#ifdef SG6
    text_at(0, buf, C_TXT);
#else
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", (int)hi_score);
    pair(buf, " ONDA ", wave);
    pair(buf, " SEG ", seg_left);
    small_text_at(14, buf, C_ACC);
#endif
}

static const char *footer_cache;

static void draw_footer(void)
{
    const char *status;
    if (freeze_kind == 1)
        status = "PRONTO!";
    else if (freeze_kind == 2)
        status = "ONDA LIMPA!";
    else if (freeze_kind == 3)
        status = "ATINGIDO! -1";
    else if (msg_id == 10)
        status = "DDT! NUVEM";
    else if (msg_id == 11)
        status = "VENENO MERGULHA";
    else if (msg_id == 12)
        status = "LAGARTA: LENTOS";
    else if (msg_id == 13)
        status = "ENXAME!";
    else if (msg_id == 40)
        status = "VIDA EXTRA!";
    else
        status = "DESTRUA CADEIA";
    if (status == footer_cache)
        return;
    footer_cache = status;
#ifdef SG6
    text_at(44, status, C_TXT);
#else
    text_at(144, status, C_TXT);
    text_at(166, control_joystick_mode
            ? "JOYSTICK E FOGO" : "O P I A M TIRO", C_ACC);
#endif
}

static void draw_board(void)
{
    clear_screen();
    draw_header();
#ifdef SG6
    rect_el(11, 3, 1, 40, C_BORDER);
    rect_el(52, 3, 1, 40, C_BORDER);
    rect_el(11, 43, 42, 1, C_BORDER);
#else
    rect(2, 24, 124, 2, C_BORDER);
    rect(2, 140, 124, 2, C_BORDER);
    rect(2, 24, 2, 118, C_BORDER);
    rect(124, 24, 2, 118, C_BORDER);
#endif
    draw_all_cells();
    footer_cache = 0;
    draw_footer();
}

/* cena do titulo: cadeia, cogumelos e barril de DDT */
static void draw_scene(void)
{
    int i;
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    for (i = 0; i < 6; i++)
        rect_el(4 + i * 8, 2 + (i & 1) * 3, 6, 5,
                i == 5 ? C_MIRA : C_ENEMY);
    rect_el(6, 10, 6, 2, C_ENEMY);
    rect_el(28, 10, 6, 2, C_PLANET);
    rect_el(50, 9, 6, 5, C_STAR);
    rect_el(0, 14, 64, 1, C_BORDER);
#else
    rect(0, 0, 128, 64, C_BG);
    for (i = 0; i < 6; i++) {
        rect(6 + i * 16, 8 + (i & 1) * 8, 13, 11,
             i == 5 ? C_MIRA : C_ENEMY);
        rect(10 + i * 16, 12 + (i & 1) * 8, 3, 3, C_BG);
    }
    rect(10, 42, 12, 6, C_ENEMY);
    rect(52, 42, 12, 6, C_PLANET);
    rect(94, 38, 14, 16, C_STAR);
    rect(94, 44, 14, 5, C_DANGER);
    rect(0, 56, 128, 8, C_BORDER);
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

static void draw_title(void)
{
    static const char *const ls[6] = {
        "MILLIPEDE", "JARDIM COGUMELO",
        "DDT E INSETOS", "ARQUEIRO ABAIXO",
        "M OU FOGO H", "FOGO JOYSTICK"};
    char buf[24];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 4);
    if (hi_score > 0) {
        buf[0] = 0;
        pair(buf, "RECORDE ", (int)hi_score);
        panel_line(10, buf, C_ACC);
    } else
        panel_line(10, "CABECA VALE 100", C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {
        "AJUDA", "O P I A M TIRO",
        "VIRA COGUMELO", "DDT EXPLODE X3",
        "TESOURA VENENO", "BESOURO FLOR",
        "LAGARTA RETARDA", "ABELHA 2 TIROS",
        "ENXAME 4 ONDAS", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

/* ---------------- regras --------------------------------------- */

static void scatter(int n, int y0, int y1,
                    unsigned char v)
{
    int x, y;
    while (n > 0) {
        x = rng() % AW;
        y = y0 + rng() % (y1 - y0 + 1);
        if (field[y][x] == 0 && !(x == 10 && y >= 16)) {
            field[y][x] = v;
            n--;
        }
    }
}

static void place_garden(void)
{
    memset(field, 0, sizeof(field));
    scatter(38, 1, 13, 4);
    scatter(6, PZ, PZ + 2, 4);
    scatter(4, 2, 11, 7);
    recount();
}

static void add_ddt_top(void)
{
    int x, tries;
    recount();
    if (ddt_count >= 4)
        return;
    for (tries = 0; tries < 40; tries++) {
        x = rng() % AW;
        if (field[0][x] == 0) {
            field[0][x] = 7;
            recount();
            return;
        }
    }
}

/* rolagem do jardim: dir +1 desce, -1 sobe */
static void scroll_garden(int dir)
{
    int x;
    if (dir > 0) {
        memmove(field[1], field[0], (AH - 1) * AW);
        for (x = 0; x < AW; x++)
            field[0][x] = 0;
    } else {
        memmove(field[0], field[1], (AH - 1) * AW);
        for (x = 0; x < AW; x++)
            field[AH - 1][x] = 0;
    }
    field[player_y][player_x] = 0;
    recount();
    if (dir > 0)
        add_ddt_top();
    draw_all_cells();
}

static void setup_wave(void)
{
    int i, chain, heads, idx;
    bullet_active = 0;
    special_type = 0;
    exp_timer = 0;
    seg_timer = 0;
    sp_timer = 0;
    spawn_timer = 240;
    player_x = 10;
    player_y = 17;
    move_timer = 0;
    prev_input = 0;
    for (i = 0; i < MAXSEG; i++)
        seg_alive[i] = 0;
    seg_left = 0;
    if (wave % 4 == 0) {
        swarm_left = 8;
        msg_id = 13;
        spawn_timer = 40;
    } else {
        swarm_left = 0;
        chain = 12 - ((wave - 1) % 6);
        heads = (wave - 1) % 6;
        for (idx = 0; idx < chain + heads; idx++) {
            seg_alive[idx] = 1;
            seg_vdir[idx] = 1;
            seg_plunge[idx] = 0;
            if (idx < chain) {
                seg_x[idx] = 2 + idx;
                seg_y[idx] = 0;
                seg_dir[idx] = 1;
                seg_head[idx] = (idx == chain - 1);
            } else {
                i = idx - chain;
                seg_x[idx] = (i & 1) ? AW - 1 - i : i;
                seg_y[idx] = 1 + (i % 3);
                seg_dir[idx] = (i & 1) ? -1 : 1;
                seg_head[idx] = 1;
            }
        }
        seg_left = chain + heads;
        msg_id = 0;
    }
    freeze_kind = 1;
    freeze_timer = 40;
}

static void setup_game(void)
{
    games++;
    score = 0;
    wave = 1;
    lives = 3;
    kills = 0;
    shots_fired = 0;
    ddt_used = 0;
    slow_timer = 0;
    spawn_idx = 0;
    end_reason = 0;
    next_extra = 10000U;
    ignore_fire = 1;
    game_state = 2;
    rng_state = (unsigned int)(ticks + frame_no * 7 + 97531U);
    place_garden();
    setup_wave();
    sync_score();
    draw_board();
}

static void game_over(void)
{
    char buf[28];
    game_state = 5;
    msg_id = 90;
    freeze_kind = 0;
    freeze_timer = 0;
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DE JOGO", C_DANGER);
    panel_line(5, "SEM VIDAS", C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ABATES ", kills);
    pair(buf, " ONDA ", wave);
    panel_line(8, buf, C_TXT);
    panel_line(9, "M TITULO", C_TXT);
    sfx_boom();
}

static void check_wave_end(void)
{
    if (game_state != 2 || freeze_timer > 0)
        return;
    if ((wave % 4 == 0 && (swarm_left > 0
                           || special_type != 0))
        || (wave % 4 != 0 && seg_left > 0))
        return;
    special_type = 0;
    bullet_active = 0;
    freeze_kind = 2;
    freeze_timer = 60;
    footer_cache = 0;
    draw_footer();
    sfx_fanfare();
}

static void player_dies(void)
{
    lives--;
    bullet_active = 0;
    special_type = 0;
    msg_id = 20;
    freeze_kind = 3;
    freeze_timer = 60;
    /* limpa a faixa do jogador para o retorno */
    memset(field[PZ], 0, (AH - PZ) * AW);
    recount();
    player_x = 10;
    player_y = 17;
    spawn_timer = 240;
    draw_all_cells();
    footer_cache = 0;
    draw_footer();
    draw_header();
    sfx_boom();
}

static void kill_segment(int i, int mult)
{
    int ox = seg_x[i], oy = seg_y[i], j;
    add_score((unsigned int)(seg_head[i] ? 100 : 10)
              * (unsigned int)mult);
    seg_alive[i] = 0;
    seg_left--;
    kills++;
    /* segmento vira cogumelo; o seguinte vira cabeca */
    if (field[oy][ox] == 0)
        field[oy][ox] = 4;
    for (j = i - 1; j >= 0; j--)
        if (seg_alive[j]) {
            seg_head[j] = 1;
            redraw_around(seg_x[j], seg_y[j]);
            break;
        }
    recount();
    redraw_around(ox, oy);
    draw_header();
}

static int special_value(int type)
{
    static const int vals[8] =
        {0, 300, 200, 500, 400, 1000, 300, 100};
    if (type == 1) {
        int d = sp_y - player_y;
        if (d < 0) d = -d;
        if (d <= 1) return 900;
        if (d <= 3) return 600;
    }
    return vals[type];
}

static void kill_special(int mult)
{
    int type = special_type, ox = sp_x, oy = sp_y;
    add_score((unsigned int)special_value(type)
              * (unsigned int)mult);
    kills++;
    special_type = 0;
    spawn_timer = 210;
    if (wave % 4 == 0 && swarm_left > 0)
        swarm_left--;
    redraw_around(ox, oy);
    draw_header();
    if (type == 7) {
        slow_timer = 300;
        msg_id = 12;
        footer_cache = 0;
        draw_footer();
    } else if (type == 6 && mult == 1) {
        scroll_garden(1);           /* besouro: desce */
    } else if (type == 4 && mult == 1) {
        scroll_garden(-1);          /* mosquito: sobe */
    }
    check_wave_end();
}

static void explode_ddt(int cx, int cy)
{
    int x, y, i;
    field[cy][cx] = 0;
    ddt_used++;
    add_score(800U);
    msg_id = 10;
    exp_x = cx;
    exp_y = cy;
    exp_timer = 18;
    for (y = cy - 1; y <= cy + 1; y++)
        for (x = cx - 4; x <= cx + 4; x++) {
            if (x < 0 || y < 0 || x >= AW || y >= AH)
                continue;
            if (field[y][x] != 0 && !(x == cx && y == cy))
                field[y][x] = 0;
        }
    for (i = 0; i < MAXSEG; i++)
        if (seg_alive[i] && seg_x[i] >= cx - 4
            && seg_x[i] <= cx + 4 && seg_y[i] >= cy - 1
            && seg_y[i] <= cy + 1)
            kill_segment(i, 3);
    if (special_type != 0 && sp_x >= cx - 4
        && sp_x <= cx + 4 && sp_y >= cy - 1
        && sp_y <= cy + 1)
        kill_special(3);
    recount();
    draw_all_cells();
    footer_cache = 0;
    draw_footer();
    draw_header();
    sfx_boom();
    check_wave_end();
}

/* tiro sobe casa a casa; devolve 1 se consumiu */
static int bullet_step(void)
{
    int f, si;
    bullet_y--;
    if (bullet_y < 0) {
        bullet_active = 0;
        return 1;
    }
    si = seg_at(bullet_x, bullet_y);
    if (si >= 0) {
        bullet_active = 0;
        kill_segment(si, 1);
        sfx_flag();
        check_wave_end();
        return 1;
    }
    if (special_type != 0 && sp_x == bullet_x
        && sp_y == bullet_y) {
        bullet_active = 0;
        if (special_type == 2 && sp_hp > 1) {
            sp_hp--;
            sp_fast = 1;            /* abelha furiosa */
            add_score(100U);
            redraw_around(sp_x, sp_y);
            draw_header();
            sfx_ok();
        } else {
            kill_special(1);
            sfx_flag();
        }
        return 1;
    }
    f = field[bullet_y][bullet_x];
    if (f == 0)
        return 0;
    bullet_active = 0;
    if (f == 7) {
        explode_ddt(bullet_x, bullet_y);
        return 1;
    }
    if (f <= 4) {
        field[bullet_y][bullet_x] = (unsigned char)(f - 1);
        if (f == 1)
            add_score(1U);
        sfx_ok();
    } else if (f == 5) {
        field[bullet_y][bullet_x] = 0;
        add_score(5U);
        sfx_ok();
    } else
        sfx_bad();                  /* flor: nao fura */
    recount();
    redraw_around(bullet_x, bullet_y);
    draw_header();
    return 1;
}

static void move_segments(void)
{
    int i, ox, oy, nx, ny;
    for (i = 0; i < MAXSEG; i++) {
        if (!seg_alive[i])
            continue;
        ox = seg_x[i];
        oy = seg_y[i];
        if (seg_plunge[i]) {
            ny = oy + 1;
            if (ny >= AH - 1) {
                ny = AH - 1;
                seg_plunge[i] = 0;
                seg_vdir[i] = -1;
                seg_dir[i] = -seg_dir[i];
            }
            seg_y[i] = ny;
        } else {
            nx = ox + seg_dir[i];
            if (nx >= 0 && nx < AW
                && field[oy][nx] == 5 && seg_head[i]) {
                /* veneno: mergulha reto ate embaixo */
                seg_plunge[i] = 1;
                msg_id = 11;
                footer_cache = 0;
                draw_footer();
                seg_y[i] = oy + 1 < AH ? oy + 1 : oy;
            } else if (nx < 0 || nx >= AW || field[oy][nx] != 0) {
                seg_dir[i] = -seg_dir[i];
                ny = oy + seg_vdir[i];
                if (ny >= AH) {
                    seg_vdir[i] = -1;
                    ny = oy - 1;
                } else if (ny < PZ && seg_vdir[i] < 0) {
                    seg_vdir[i] = 1;
                    ny = oy + 1;
                }
                if (ny >= AH - 1)
                    seg_vdir[i] = -1;
                seg_y[i] = ny;
            } else
                seg_x[i] = nx;
        }
        redraw_around(ox, oy);
        redraw_around(seg_x[i], seg_y[i]);
        if (seg_x[i] == player_x && seg_y[i] == player_y) {
            player_dies();
            return;
        }
    }
}

static void spawn_special(void)
{
    static const int order[7] = {1, 2, 5, 3, 6, 4, 7};
    int type, guard = 0;
    if (wave % 4 == 0) {
        static const int swarm_types[3] = {2, 3, 4};
        type = swarm_types[(8 - swarm_left) % 3];
    } else {
        do {                        /* libera com as ondas */
            type = order[spawn_idx % 7];
            spawn_idx++;
            guard++;
        } while (guard < 8
                 && ((type == 5 && wave < 2)
                     || (type == 3 && wave < 2)
                     || (type == 6 && wave < 3)
                     || (type == 4 && wave < 3)
                     || (type == 7 && wave < 2)));
    }
    special_type = type;
    sp_hp = (type == 2) ? 2 : 1;
    sp_fast = 0;
    sp_phase = 0;
    sp_dy = 1;
    sp_dx = (rng() & 1) ? 1 : -1;
    if (type == 1 || type == 5 || type == 6
        || type == 7) {
        sp_x = sp_dx > 0 ? 0 : AW - 1;
        sp_y = type == 1 ? PZ + 1 + rng() % 3
            : type == 6 ? PZ : 2 + rng() % 5;
    } else {
        sp_x = 1 + rng() % (AW - 2);
        sp_y = 0;
    }
    redraw_around(sp_x, sp_y);
}

static void special_leaves(void)
{
    int ox = sp_x, oy = sp_y;
    special_type = 0;
    spawn_timer = 180;
    if (wave % 4 == 0 && swarm_left > 0)
        swarm_left--;
    redraw_around(ox, oy);
    check_wave_end();
}

static void move_special(void)
{
    int ox = sp_x, oy = sp_y, nx = ox, ny = oy;
    if (special_type == 1) {        /* aranha */
        nx = ox + sp_dx;
        ny = oy + sp_dy;
        if (nx < 0 || nx >= AW) {
            sp_dx = -sp_dx;
            nx = ox + sp_dx;
        }
        if (ny < PZ || ny >= AH) {
            sp_dy = -sp_dy;
            ny = oy + sp_dy;
        }
        if ((rng() & 7) == 0)
            sp_dx = -sp_dx;
        if (field[ny][nx] != 7)
            field[ny][nx] = 0;      /* come cogumelo/flor */
    } else if (special_type == 6) { /* besouro: U */
        nx = ox + sp_dx;
        if (sp_phase == 0) {
            ny = oy + 1;
            if (ny >= AH - 1) {
                ny = AH - 1;
                sp_phase = 1;
            }
        } else if (sp_phase == 1) {
            if (nx <= 2 || nx >= AW - 3)
                sp_phase = 2;
        } else {
            ny = oy - 1;
            if (ny < PZ - 2) {
                special_leaves();
                return;
            }
        }
        if (nx < 0) nx = 0;
        if (nx >= AW) nx = AW - 1;
        if (field[ny][nx] >= 1 && field[ny][nx] <= 5)
            field[ny][nx] = 6;      /* vira flor */
    } else if (special_type == 5 || special_type == 7) {
        nx = ox + sp_dx;            /* tesourinha/lagarta */
        if (special_type == 5
            && field[oy][ox] >= 1 && field[oy][ox] <= 4)
            field[oy][ox] = 5;      /* envenena */
    } else {                        /* desce do alto */
        ny = oy + 1;
        if (special_type != 2) {    /* libelula/mosquito */
            if (special_type == 3 && (++sp_phase & 1) == 0)
                sp_dx = -sp_dx;
            nx = ox + sp_dx;
            if (nx < 0 || nx >= AW) {
                sp_dx = -sp_dx;
                nx = ox + sp_dx;
            }
        }
        if (ny < AH && field[ny][nx] == 0
            && special_type != 4
            && (special_type == 3 || (ny & 1) == 0))
            field[ny][nx] = 4;      /* semeia cogumelo */
    }
    if (nx < 0 || nx >= AW || ny >= AH) {
        special_leaves();
        return;
    }
    sp_x = nx;
    sp_y = ny;
    recount();
    redraw_around(ox, oy);
    redraw_around(sp_x, sp_y);
    if (sp_x == player_x && sp_y == player_y)
        player_dies();
}

static void move_player(int dx, int dy)
{
    int ox = player_x, oy = player_y;
    int nx = ox + dx, ny = oy + dy;
    if (nx < 0) nx = 0;
    if (nx >= AW) nx = AW - 1;
    if (ny < PZ) ny = PZ;
    if (ny >= AH) ny = AH - 1;
    if (field[ny][nx] != 0)
        return;                     /* cogumelo barra */
    if (nx == ox && ny == oy)
        return;
    player_x = nx;
    player_y = ny;
    redraw_around(ox, oy);
    redraw_around(nx, ny);
    if (seg_at(nx, ny) >= 0
        || (special_type != 0 && sp_x == nx && sp_y == ny))
        player_dies();
}

static void play_frame(int input)
{
    int edge = input & ~prev_input;
    int dx, dy, period, steps;
    prev_input = input;

    if (freeze_timer > 0) {
        freeze_timer--;
        if (freeze_timer == 0) {
            if (freeze_kind == 2) {
                wave++;
                scroll_garden(1);
                setup_wave();
                draw_board();
            } else if (freeze_kind == 3 && lives <= 0) {
                end_reason = 1;
                game_over();
            } else {
                freeze_kind = 0;
                footer_cache = 0;
                draw_footer();
            }
        }
        return;
    }

    if (slow_timer > 0)
        slow_timer--;
    if (exp_timer > 0 && --exp_timer == 0)
        draw_all_cells();

    dx = 0; dy = 0;
    if (input & MOVE_RIGHT) dx = 1;
    if (input & MOVE_LEFT) dx = -1;
    if (input & MOVE_DOWN) dy = 1;
    if (input & MOVE_UP) dy = -1;
    if (edge & (MOVE_LEFT | MOVE_RIGHT
                | MOVE_UP | MOVE_DOWN)) {
        move_player(dx, dy);
        move_timer = 5;
        if (game_state != 2 || freeze_timer > 0)
            return;
    } else if (dx != 0 || dy != 0) {
        if (--move_timer <= 0) {
            move_player(dx, dy);
            move_timer = 4;
            if (game_state != 2 || freeze_timer > 0)
                return;
        }
    }

    if ((input & MOVE_FIRE) && !bullet_active) {
        shots_fired++;
        bullet_active = 1;
        bullet_x = player_x;
        bullet_y = player_y;
        sfx_ok();
    }
    if (bullet_active) {
        int ox = bullet_x, oy = bullet_y;
        for (steps = 0; steps < 2 && bullet_active;
             steps++)
            bullet_step();
        redraw_around(ox, oy);
        if (bullet_active)
            redraw_around(bullet_x, bullet_y);
        if (game_state != 2 || freeze_timer > 0)
            return;
    }

    period = 13 - wave;
    if (period < 6) period = 6;
    if (slow_timer > 0) period *= 2;
    if (++seg_timer >= period) {
        seg_timer = 0;
        move_segments();
        if (game_state != 2 || freeze_timer > 0)
            return;
    }

    if (special_type == 0) {
        if (--spawn_timer <= 0)
            spawn_special();
    } else {
        period = sp_fast ? 3 : 6;
        if (slow_timer > 0) period *= 2;
        if (++sp_timer >= period) {
            sp_timer = 0;
            move_special();
        }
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
    int prev_fire = 0;
    wave = 1;
    lives = 3;
    rng_state = 24680;
    place_garden(); setup_wave();
    freeze_timer = 0;
    freeze_kind = 0;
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
        if (ignore_fire) {
            if (fire_held)
                fire_edge = 0;
            else
                ignore_fire = 0;
        }
        (void)fire_edge;
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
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
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
