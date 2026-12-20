/*
 * CASTLE COLDITZ ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o pedido era World Games, mas as
 * descricoes publicas NAO confirmam edicao ZX81 dele
 * (Epyx/U.S. Gold, 1986: C64, ZX Spectrum 48K/128K,
 * Amstrad CPC, MSX, NES, Master System e outras, sem
 * ZX81). Substituto escolhido: Castle Colditz, jogo
 * ZX81 confirmado na lista publica de jogos do ZX81
 * (Felix Software, 1983), slug castle-colditz livre
 * no repositorio e na sequencia 50 (sem repetir
 * Summer Games, Winter Games e California Games).
 * Regras do tema nas descricoes publicas: prisioneiro
 * aliado escapa do castelo-prisao de Colditz coletando
 * equipamento - cordas, passes/passaportes, chaves e
 * alicates de arame abrem os obstaculos correspondentes
 * (muros, postos de inspecao, portas e arame farpado)
 * e os guardas capturam quem encontram. Recriacao
 * original em C (z88dk, +mc1000) a partir dessas
 * descricoes; nenhuma ROM baixada, nenhum codigo,
 * desenho ou som copiado.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 50 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * proprio), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (so jogador, guardas
 * e casas atingidas), quem comeca escolhe teclado/
 * joystick (Q e o baixo do joystick 1). CG6 128x192
 * CSS=0 $80=$98, fiel RG6/HGR -DMONO $80=$9E, SG6
 * -DSG6 64x48 $80=$60 (A/S global, sem mistura
 * texto+blocos; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 * Cores logicas: C_GHOST=muralha, C_SUIT=fugitivo,
 * C_PACK=guarda, C_BEAM=item, C_TRAP=saida aberta.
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
#define C_GHOST   0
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
 * Castle Colditz (ZX81, Felix Software, 1983, na lista
 * publica de jogos do ZX81): prisioneiro aliado tenta
 * escapar do castelo-prisao coletando equipamento
 * (chave, alicate, corda, passe e mapa - nas descricoes
 * publicas do tema Colditz: cordas, passaportes/passes,
 * chaves e alicates abrem os obstaculos correspondentes
 * e os guardas capturam quem encontram). Recriacao
 * arcade original: labirinto do castelo, 5 itens do kit
 * de fuga, portas/arame/muro/posto abertos com o item
 * certo, 3 guardas em patrulha, relogio, 3 vidas e
 * 3 fugas vencem. Adaptacoes no README. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 5 fim */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, escapes, caught, skill_mode;
int kit_count, kit_mask, opened_mask, items_taken;
int player_x, player_y, timer_frames, actions;
int guard1_x, guard1_y, guard2_x, guard2_y;
int guard3_x, guard3_y, end_reason, rounds_done;
int freeze_timer, freeze_kind;
static int msg_timer, prev_input, pending_after;
static unsigned int rng_state;
static int header_cache, footer_code;
static int move_timer, guard_timer;
static int g1_dir, g2_dir, g3_dir;
static int old_px, old_py, old_g1x, old_g1y;
static int old_g2x, old_g2y, old_g3x, old_g3y;
static int drawn_once;

#define COLS 14
#define ROWS 16
#define OX 8
#define OY 28
#define CELL 8

static const char *const MAP[ROWS] = {
    "##############",
    "#S..K.#......#",
    "#.....D...C..#",
    "#..##.#..##..#",
    "#.....#......#",
    "#######W######",
    "#.......#..R.#",
    "#..##...#....#",
    "#..#...###.#.#",
    "#..#.......#.#",
    "#####H########",
    "#....P.#.....#",
    "#.##...#..##.#",
    "#......G..M.E#",
    "#......#.....#",
    "##############"
};

/* itens: 0 chave K, 1 alicate C, 2 corda R, 3 passe P, 4 mapa M */
static const int item_x[5] = {4, 11, 11, 5, 10};
static const int item_y[5] = {1, 2, 6, 11, 13};
static const char item_ch[5] = {'K', 'C', 'R', 'P', 'M'};
/* obstaculos: 0 porta D(chave) 1 arame W(alicate)
 * 2 muro H(corda) 3 posto G(passe) */
static const int obs_x[4] = {6, 7, 5, 7};
static const int obs_y[4] = {2, 5, 10, 13};
static const int obs_item[4] = {0, 1, 2, 3};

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

static char tile_at(int x, int y)
{
    if (x < 0 || y < 0 || x >= COLS || y >= ROWS)
        return '#';
    return MAP[y][x];
}

static int item_at(int x, int y)
{
    int i;
    for (i = 0; i < 5; i++)
        if (item_x[i] == x && item_y[i] == y
            && !(kit_mask & (1 << i)))
            return i;
    return -1;
}

static int obs_at(int x, int y)
{
    int i;
    for (i = 0; i < 4; i++)
        if (obs_x[i] == x && obs_y[i] == y
            && !(opened_mask & (1 << i)))
            return i;
    return -1;
}

static void draw_tile(int x, int y)
{
    int px = OX + x * CELL, py = OY + y * CELL;
    char t = tile_at(x, y);
    int it = item_at(x, y);
    int ob = obs_at(x, y);
    rect_log(px, py, CELL, CELL, C_BG);
    if (t == '#') {
        rect_log(px, py, CELL, CELL, C_GHOST);
        plot_log(px + 1, py + 3, C_EYE);
        plot_log(px + 5, py + 3, C_EYE);
        plot_log(px + 3, py + 6, C_EYE);
        return;
    }
    if (t == 'E') {
        rect_log(px + 1, py, 6, 8,
                 kit_count >= 5 ? C_TRAP : C_PACK);
        plot_log(px + 3, py + 3, C_WIN);
        plot_log(px + 4, py + 3, C_WIN);
        return;
    }
    if (ob >= 0) {
        rect_log(px + 1, py + 1, 6, 6, C_ACC);
        plot_log(px + 2, py + 2, C_WIN);
        plot_log(px + 5, py + 5, C_WIN);
        plot_log(px + 5, py + 2, C_WIN);
        plot_log(px + 2, py + 5, C_WIN);
        return;
    }
    if (it >= 0) {
        char s[2];
        rect_log(px + 1, py + 1, 6, 6, C_BEAM);
        s[0] = item_ch[it];
        s[1] = 0;
#ifndef SG6
        draw_text_xy(px + 2, py + 2, s, C_WIN, 1);
#else
        plot_log(px + 3, py + 3, C_WIN);
        plot_log(px + 4, py + 4, C_WIN);
#endif
    }
}

static void draw_person(int x, int y, int guard)
{
    int px = OX + x * CELL, py = OY + y * CELL;
    unsigned char body = guard ? C_PACK : C_SUIT;
    rect_log(px + 2, py, 4, 3, C_SKIN);
    rect_log(px + 1, py + 3, 6, 3, body);
    rect_log(px + 1, py + 6, 2, 2, body);
    rect_log(px + 5, py + 6, 2, 2, body);
    if (guard)
        plot_log(px + 6, py + 3, C_WIN);
}

static void draw_dynamic(void)
{
    if (drawn_once) {
        draw_tile(old_px, old_py);
        draw_tile(old_g1x, old_g1y);
        draw_tile(old_g2x, old_g2y);
        draw_tile(old_g3x, old_g3y);
    }
    draw_person(guard1_x, guard1_y, 1);
    draw_person(guard2_x, guard2_y, 1);
    draw_person(guard3_x, guard3_y, 1);
    draw_person(player_x, player_y, 0);
    old_px = player_x; old_py = player_y;
    old_g1x = guard1_x; old_g1y = guard1_y;
    old_g2x = guard2_x; old_g2y = guard2_y;
    old_g3x = guard3_x; old_g3y = guard3_y;
    drawn_once = 1;
}

static void draw_header(void)
{
    char buf[36];
    int code = (int)score * 3 + lives * 1009
        + level_no * 131 + kit_count * 17
        + timer_frames / 30;
    if (code == header_cache)
        return;
    header_cache = code;
    buf[0] = 0;
#ifdef SG6
    pair(buf, "PTS ", (int)score);
    pair(buf, " VIDAS ", lives);
    text_at(0, buf, C_TXT);
#else
    pair(buf, "PONTOS ", (int)score);
    pair(buf, " VIDAS ", lives);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "KIT ", kit_count);
    scat(buf, "-5 TEMPO ");
    {
        char num[10];
        num_to_str(num, timer_frames / 30);
        scat(buf, num);
    }
    pair(buf, " NIVEL ", level_no);
    small_text_at(13, buf, C_ACC);
#endif
}

static const char *msg_text(int id)
{
    if (id == 1) return "PEGOU ITEM!";
    if (id == 2) return "ABRIU CAMINHO!";
    if (id == 3) return "FALTA O ITEM";
    if (id == 4) return "CAPTURADO!";
    if (id == 5) return "FUGA COMPLETA!";
    if (id == 6) return "KIT COMPLETO: SAIA";
    if (id == 7) return "TEMPO ESGOTADO";
    if (id == 8) return "COLETE O KIT 5";
    return "CASTLE COLDITZ";
}

static void draw_footer(void)
{
    char buf[32];
    int code;
    if (msg_timer > 0)
        code = 100 + msg_id;
    else if (freeze_kind != 0)
        code = freeze_kind * 10 + level_no;
    else
        code = 1 + kit_count;
    if (code == footer_code)
        return;
    footer_code = code;
    buf[0] = 0;
    if (code >= 100)
        scopy(buf, msg_text(msg_id));
    else if (freeze_kind == 1)
        pair(buf, "FUGA ", level_no);
    else if (freeze_kind == 2)
        scopy(buf, "FUGA COMPLETA!");
    else if (freeze_kind == 3)
        scopy(buf, "CAPTURADO!");
    else if (freeze_kind == 4)
        scopy(buf, "LIBERDADE!");
    else if (freeze_kind == 5)
        scopy(buf, "O CASTELO VENCEU");
    else
        pair(buf, "KIT ", kit_count);
#ifdef SG6
    text_at(44, buf, C_TXT);
#else
    small_text_at(160, buf, C_TXT);
    small_text_at(171, control_joystick_mode
            ? "SETAS ANDAM FOGO KIT"
            : "A L K S ANDAM M KIT", C_ACC);
    small_text_at(182, "K C R P M ITENS", C_TXT);
#endif
}

static void draw_board(void)
{
    int x, y;
    clear_screen();
    header_cache = -30000;
    draw_header();
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            draw_tile(x, y);
    drawn_once = 0;
    draw_dynamic();
    footer_code = -1;
    draw_footer();
}

static void draw_scene(void)
{
#ifdef SG6
    rect_el(0, 0, 64, 14, C_BG);
    rect_el(29, 0, 6, 3, C_TXT);          /* lua */
    rect_el(8, 4, 10, 10, C_GHOST);       /* torre */
    rect_el(46, 4, 10, 10, C_GHOST);
    rect_el(18, 7, 28, 7, C_GHOST);       /* muralha */
    rect_el(29, 9, 6, 5, C_BG);           /* portao */
    rect_el(28, 8, 8, 1, C_ACC);
    rect_el(11, 2, 2, 2, C_ACC);
    rect_el(49, 2, 2, 2, C_ACC);
#else
    int i;
    rect(0, 0, 128, 64, C_BG);
    rect(58, 2, 12, 12, C_TXT);           /* lua */
    rect(14, 16, 20, 48, C_GHOST);        /* torres */
    rect(94, 16, 20, 48, C_GHOST);
    rect(34, 30, 60, 34, C_GHOST);        /* muralha */
    for (i = 0; i < 4; i++) {
        rect(14 + i * 6, 10, 4, 6, C_GHOST);
        rect(94 + i * 6, 10, 4, 6, C_GHOST);
        rect(36 + i * 16, 24, 8, 6, C_GHOST);
    }
    rect(58, 42, 12, 22, C_BG);           /* portao */
    rect(56, 40, 16, 3, C_ACC);
    rect(22, 24, 4, 6, C_WIN);            /* janelas */
    rect(102, 24, 4, 6, C_WIN);
    rect(44, 36, 4, 6, C_WIN);
    rect(80, 36, 4, 6, C_WIN);
    draw_person(7, 7, 0);                 /* fugitivo */
#endif
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "CASTLE COLDITZ", "FUJA DO CASTELO",
        "COLETE O KIT 5", "A NIVEL H AJUDA",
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
        "AJUDA", "A L K S ANDAM",
        "M MOSTRA O KIT", "K CHAVE ABRE D",
        "C ALICATE ARAME", "R CORDA O MURO",
        "P PASSE POSTO", "M MAPA COMPLETA",
        "KIT 5 E SAIA E", "T TITULO"};
    clear_screen();
    panel_lines(ls, 10, 0);
}

static void draw_game_over(void)
{
    char buf[28];
    clear_screen();
    if (end_reason == 1) {
        panel_line(2, "LIBERDADE!", C_ACC);
        panel_line(3, "3 FUGAS FEITAS", C_TXT);
    } else {
        panel_line(2, "FIM DE JOGO", C_ACC);
        panel_line(3, "O CASTELO VENCEU", C_TXT);
    }
    panel_line(4, "M TITULO", C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "FUGAS ", escapes);
    pair(buf, " PRESO ", caught);
    panel_line(7, buf, C_TXT);
}

static void setup_level(void)
{
    player_x = 1; player_y = 1;
    guard1_x = 8; guard1_y = 4; g1_dir = 1;
    guard2_x = 8; guard2_y = 11; g2_dir = 1;
    guard3_x = 8; guard3_y = 14; g3_dir = 1;
    kit_count = 0;
    kit_mask = 0;
    opened_mask = 0;
    timer_frames = 3600 - (skill_mode - 1) * 600
        - (level_no - 1) * 300;
    if (timer_frames < 1800) timer_frames = 1800;
    msg_timer = 0;
    msg_id = 0;
    prev_input = 0;
    pending_after = 0;
    move_timer = 0;
    guard_timer = 0;
}

static void setup_round(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    escapes = 0;
    caught = 0;
    items_taken = 0;
    actions = 0;
    end_reason = 0;
    setup_level();
    sync_score();
}

static void setup_game(void)
{
    games++;
    round_no = 1;
    setup_round();
    game_state = 2;
    freeze_kind = 1;
    freeze_timer = 30;
    draw_board();
    sfx_flag();
}

static void show_msg(int id)
{
    msg_id = id;
    msg_timer = 90;
    footer_code = -1;
    draw_footer();
}

static void lose_life(int reason)
{
    /* reason: 4 capturado, 7 tempo */
    lives--;
    if (reason == 4) caught++;
    freeze_kind = 3;
    freeze_timer = 55;
    pending_after = lives <= 0 ? 5 : 3;
    show_msg(reason);
    sfx_boom();
    draw_dynamic();
}

static void escape_done(void)
{
    escapes++;
    score += (unsigned int)(500 + timer_frames / 6);
    sync_score();
    freeze_kind = 2;
    freeze_timer = 50;
    pending_after = escapes >= 3 ? 4 : 2;
    if (pending_after == 4) {
        end_reason = 1;
        rounds_done++;
    }
    show_msg(5);
    sfx_fanfare();
    draw_dynamic();
    header_cache = -30000;
    draw_header();
}

static void try_move(int dx, int dy)
{
    int nx = player_x + dx, ny = player_y + dy;
    char t = tile_at(nx, ny);
    int ob, it;
    actions++;
    if (t == '#') {
        sfx_bad();
        return;
    }
    ob = obs_at(nx, ny);
    if (ob >= 0) {
        if (kit_mask & (1 << obs_item[ob])) {
            opened_mask |= (1 << ob);
            score += 50;
            sync_score();
            show_msg(2);
            sfx_ok();
        } else {
            show_msg(3);
            sfx_bad();
            return;
        }
    }
    if (t == 'E') {
        if (kit_count < 5) {
            show_msg(8);
            sfx_bad();
            return;
        }
        player_x = nx; player_y = ny;
        draw_dynamic();
        escape_done();
        return;
    }
    player_x = nx; player_y = ny;
    it = item_at(nx, ny);
    if (it >= 0) {
        kit_mask |= (1 << it);
        kit_count++;
        items_taken++;
        score += 100;
        sync_score();
        show_msg(kit_count >= 5 ? 6 : 1);
        sfx_flag();
        header_cache = -30000;
        draw_header();
        /* repinta a saida (muda de cor com o kit) */
        draw_tile(12, 13);
    }
    draw_dynamic();
}

static void move_guards(void)
{
    /* patrulhas fixas, vaivem; mais rapidas por nivel */
    guard1_x += g1_dir;
    if (guard1_x >= 12) { guard1_x = 12; g1_dir = -1; }
    if (guard1_x <= 8) { guard1_x = 8; g1_dir = 1; }
    guard2_x += g2_dir;
    if (guard2_x >= 12) { guard2_x = 12; g2_dir = -1; }
    if (guard2_x <= 8) { guard2_x = 8; g2_dir = 1; }
    guard3_x += g3_dir;
    if (guard3_x >= 12) { guard3_x = 12; g3_dir = -1; }
    if (guard3_x <= 8) { guard3_x = 8; g3_dir = 1; }
    if ((guard1_x == player_x && guard1_y == player_y)
        || (guard2_x == player_x && guard2_y == player_y)
        || (guard3_x == player_x && guard3_y == player_y))
        lose_life(4);
}

static void play_frame(int input)
{
    int dx = 0, dy = 0;
    int guard_period;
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
                level_no++;
                round_no = level_no;
                setup_level();
                freeze_kind = 1;
                freeze_timer = 25;
                draw_board();
            } else if (pending_after == 3) {
                /* capturado: volta ao inicio, kit fica */
                player_x = 1; player_y = 1;
                guard1_x = 8; guard2_x = 8; guard3_x = 8;
                if (timer_frames < 900)
                    timer_frames = 900;
                freeze_kind = 1;
                freeze_timer = 25;
                draw_board();
            } else {
                freeze_kind = 0;
                footer_code = -1;
                draw_footer();
            }
            pending_after = 0;
        }
        if (freeze_kind == 2 || freeze_kind == 3) {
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
    /* fogo: mostra o kit (M, espaco, Z ou joystick) */
    if (ev_char == 'M' || ev_char == '\\'
        || ev_char == 'Z')
        show_msg(kit_count >= 5 ? 6 : 8);
    else if (control_joystick_mode
             && (input & MOVE_FIRE)
             && !(prev_input & MOVE_FIRE))
        show_msg(kit_count >= 5 ? 6 : 8);
    if (move_timer > 0) move_timer--;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) dx = -1;
        else if (input & MOVE_RIGHT) dx = 1;
        else if (input & MOVE_UP) dy = -1;
        else if (input & MOVE_DOWN) dy = 1;
    } else {
        if (held_a || held_o) dx = -1;
        else if (held_l || held_p) dx = 1;
        else if (held_k) dy = -1;
        else if (held_s) dy = 1;
    }
    if ((dx != 0 || dy != 0) && move_timer == 0) {
        move_timer = 5;
        try_move(dx, dy);
        if (freeze_kind == 2 || freeze_kind == 3) {
            prev_input = input;
            return;
        }
    }
    guard_period = 26 - level_no * 3
        - (skill_mode - 1) * 3;
    if (guard_period < 10) guard_period = 10;
    guard_timer++;
    if (guard_timer >= guard_period) {
        guard_timer = 0;
        move_guards();
        if (freeze_kind == 3) {
            prev_input = input;
            return;
        }
        draw_dynamic();
    }
    /* guarda encosta no jogador parado */
    if ((guard1_x == player_x && guard1_y == player_y)
        || (guard2_x == player_x && guard2_y == player_y)
        || (guard3_x == player_x && guard3_y == player_y)) {
        lose_life(4);
        prev_input = input;
        return;
    }
    if (timer_frames > 0) {
        timer_frames--;
        if (timer_frames == 0) {
            lose_life(7);
            prev_input = input;
            return;
        }
        if (timer_frames % 30 == 0)
            draw_header();
    }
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
