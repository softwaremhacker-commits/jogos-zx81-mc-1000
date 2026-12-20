/*
 * THE GAMBLER ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Slay
 * the Spire 2, roguelike deckbuilder
 * da Mega Crit em acesso antecipado
 * no Steam para Windows, macOS e
 * Linux (2026 nas descricoes
 * publicas) -- nao ha edicao ZX81
 * dele. O substituto e THE GAMBLER,
 * jogo de cassino ZX81/TS1000
 * confirmado (Timex Computer
 * Corporation, 1982; listagem
 * publica de jogos do ZX81 e
 * descricao publica da Timex:
 * blackjack com double-down e bonus
 * de seis cartas, mais caca-niquel
 * animado com jackpot). Titulo e
 * slug the-gambler conferidos com
 * grep -i contra todas as pastas do
 * repositorio e contra o
 * CATALOGO-ZX81.md: ausentes dos
 * dois (so o falso positivo
 * broodslayer). Pasta reservada com
 * mkdir na sequencia 101, sem
 * colidir com as demais pastas.
 * Recriacao original: cenario,
 * desenho e codigo proprios, sem
 * ROM, codigo ou arte copiados.
 * Regras adaptadas e declaradas:
 * banca inicial 500, meta por nivel
 * (1500/2000/3000), 24 rodadas,
 * apostas 10/25/50/100, blackjack
 * paga 3:2, double na primeira
 * decisao, seis cartas sem estourar
 * pagam bonus, banca para no 17,
 * caca-niquel de uma linha com par
 * e trincas (777 = jackpot 100x),
 * tres niveis (A no titulo) e dois
 * jogadores alternando a partida
 * inteira (2).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 101, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, painel em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos.
 */
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#define C_WALL    2
#define C_FRIGHT  0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     1
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: mesa verde, texto amarelo,
 * destaque vermelho */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    2
#define C_FRIGHT  2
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
    ld      (hl), 0x00  /* mesa verde CG6 */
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

static void rect_el(int ex, int ey, int ew, int eh, unsigned char c);
#asm
; rect_el em assembly: a versao em C deixava
; a faixa do rio lenta demais na SG6
_rect_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (re_c),a
    rrca
    rrca
    and $C0
    ld (re_col),a
    ld a,(ix+12)
    ld (re_ex),a
    cp 64
    jp nc,re_done
    ld a,(ix+10)
    ld (re_ey),a
    cp 48
    jp nc,re_done
    ld a,(ix+8)
    ld (re_ew),a
    ld a,(ix+6)
    ld (re_eh),a
re_row:
    ld a,(re_eh)
    or a
    jp z,re_done
    dec a
    ld (re_eh),a
    ld a,(re_ey)
    cp 48
    jp nc,re_nextrow
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_row_off
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,(_sg_target)
    add hl,de
    ld a,(re_ex)
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld (re_ptr),hl
    ld a,(re_ey)
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_mask
    add hl,de
    ld (re_mask),hl
    ld a,(re_ew)
    ld (re_i),a
    ld a,(re_ex)
    ld (re_x),a
re_elem:
    ld a,(re_i)
    or a
    jp z,re_nextrow
    dec a
    ld (re_i),a
    ld a,(re_x)
    cp 64
    jp nc,re_nextrow
    and 1
    ld e,a
    ld d,0
    ld hl,(re_mask)
    add hl,de
    ld b,(hl)
    ld hl,(re_ptr)
    ld a,(re_c)
    cp 4
    jp nc,re_clear
    ld a,(hl)
    ld c,a
    ld a,b
    cpl
    and c
    and $3F
    ld c,a
    ld a,(re_col)
    or c
    or b
    ld (hl),a
    jp re_adv
re_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
re_adv:
    ld a,(re_x)
    inc a
    ld (re_x),a
    and 1
    jp nz,re_elem
    ld hl,(re_ptr)
    inc hl
    ld (re_ptr),hl
    jp re_elem
re_nextrow:
    ld a,(re_ey)
    inc a
    ld (re_ey),a
    jp re_row
re_done:
    pop ix
    ret
re_c: db 0
re_col: db 0
re_ex: db 0
re_ey: db 0
re_ew: db 0
re_eh: db 0
re_i: db 0
re_x: db 0
re_ptr: dw 0
re_mask: dw 0
#endasm

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 511
    ld      (hl), 0x00  /* fundo preto SG6 */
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

static const unsigned int font[45] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38
};

static unsigned int glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '+') return font[40];
    if (ch == '/') return font[41];
    if (ch == ':') return font[42];
    if (ch == '.') return font[43];
    if (ch == '=') return font[44];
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
    unsigned int g;
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 3)) & 7) & (4 >> col)) {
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
        unsigned int g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 6)) & 7) & (4 >> col))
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
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de erajada:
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
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[9] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFE, 0xFB};
    static const unsigned char mask[9] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08, 0x10};
    static const char chars[9] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z', '2'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 9; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 9; i++)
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
int held_z, held_m;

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
    held_z = held_m = 0;
    if (!control_joystick_mode) {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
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
/* ---------------- o jogo: THE GAMBLER ----------------
 * Cassino em dois jogos: blackjack
 * (pedir/parar/dobrar, bonus de seis
 * cartas) e caca-niquel de tres
 * rolos. Banca inicial 500, meta por
 * nivel, 24 rodadas; vence quem
 * atingir a meta, perde quem quebrar.
 * Cenario, desenho e codigo originais. */
#if defined(SG6)
#define COL_FELT   4
#define COL_CARD   1
#define COL_CARD2  3
#define COL_INK    4
#define COL_RED    3
#define COL_GOLD   1
#define COL_BLUE   2
#define COL_DARK   4
#define COL_LIGHT  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_FELT   1
#define COL_CARD   1
#define COL_CARD2  1
#define COL_INK    0
#define COL_RED    0
#define COL_GOLD   0
#define COL_BLUE   0
#define COL_DARK   0
#define COL_LIGHT  1
#else
/* CG6: mesa verde, cartas amarelas,
 * naipes vermelhos/azuis, fichas */
#define COL_FELT   0
#define COL_CARD   1
#define COL_CARD2  1
#define COL_INK    2
#define COL_RED    3
#define COL_GOLD   1
#define COL_BLUE   2
#define COL_DARK   2
#define COL_LIGHT  1
#endif

#define MAXROUNDS 24

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode, cur_player;
int timer_no, cross_no, exit_open;
int phase_no, kills_no, quota_no;
int cell_x, cell_y, treasure_got, clues_no;
int enemy_no, exit_x, exit_y, treasure_left, facing_no;
int guard_no, reveal_no, lamp_left;
int speed_no, dist_no, scroll_no;
int treasure_x[3], treasure_y[3];
int treasure_state[3];
int guard_x[4], guard_y[4];
int guard_state[4];
int guard_speed[4];
unsigned char maze_cells[221];
/* estado da partida (legivel no smoke) */
int curve_no, curve_target, seg_no;
int spawn_no, invuln_no, boost_no;
int ball_vx, ball_vy, swing_no, pause_no;
int runs_last, stance_no, advance_no;
int bet_no, bet_idx, bank_no, meta_no;
int p_rank[6], p_suit[6], d_rank[6], d_suit[6];
int p_cards, d_cards, p_total, d_total;
int reels[3], spin_no, doubled_no, last_pay;
static int header_cache, header2_cache, msg_cache;
static int tone_timer, noise_on;
static int prev_held;
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;
static const int bet_table[4] = {10, 25, 50, 100};
static const unsigned char reel_map[16] =
    {0, 1, 1, 2, 2, 3, 3, 3, 4, 4, 4, 5, 5, 5, 6, 6};
static const int reel_pay[7] = {100, 50, 20, 12, 8, 5, 3};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
    if (x < 0) { w += x; x = 0; }
    if (x + w > 128) w = 128 - x;
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    {
        int ew, eh;
        ew = (w + 1) >> 1;
        if (ew < 1) ew = 1;
        eh = (h + 3) >> 2;
        if (eh < 1) eh = 1;
        rect_el(x >> 1, y >> 2, ew, eh, c);
    }
#else
    rect(x, y, w, h, c);
#endif
}

static void label_log(int x, int y, const char *s,
                      unsigned char c, int scale)
{
#ifdef SG6
    (void)scale;
    mini_text(x >> 1, y >> 2, s, c);
#else
    draw_text_xy(x, y, s, c, scale);
#endif
}

static int hand_total(int *rank, int n)
{
    int i, total, aces;
    total = 0;
    aces = 0;
    for (i = 0; i < n; i++) {
        if (rank[i] == 1) {
            total += 11;
            aces++;
        } else if (rank[i] > 10)
            total += 10;
        else
            total += rank[i];
    }
    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }
    return total;
}

static void sync_score(void)
{
    score = (unsigned int)bank_no;
    if (score > hi_score)
        hi_score = score;
    round_no = 10100 + dist_no;
    level_no = 1 + dist_no / 8;
    lives = MAXROUNDS - dist_no;
    if (lives < 0)
        lives = 0;
    time_left = lives;
    timer_no = lives;
    quota_no = meta_no;
    treasure_left = meta_no - bank_no;
    if (treasure_left < 0)
        treasure_left = 0;
    exit_open = bank_no >= meta_no ? 1 : 0;
    p_total = hand_total(p_rank, p_cards);
    d_total = hand_total(d_rank, d_cards);
    target_x = p_total;
    target_y = d_total;
    enemy_no = d_cards;
    guard_no = p_cards;
    cell_x = player_x;
    cell_y = phase_no;
    kills_no = hits_no;
    seg_no = dist_no;
    stance_no = bet_no;
    boost_no = last_pay;
    reveal_no = reels[0] * 49 + reels[1] * 7 + reels[2];
    lamp_left = spin_no;
    speed_no = skill_mode;
    curve_no = doubled_no;
    ball_vx = p_cards;
    ball_vy = d_cards;
    exit_x = bet_idx;
    exit_y = msg_id;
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
        num_to_str(num, -v);
    } else
        num_to_str(num, v);
    scat(buf, num);
}

static void clamp_bet(void)
{
    bet_no = bet_table[bet_idx];
    if (bet_no > bank_no)
        bet_no = bank_no;
    if (bet_no < 1)
        bet_no = 1;
}

/* ------------- desenho ------------- */
static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "BANCA ", bank_no);
    pair(buf, "/", meta_no);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "APOSTA ", bet_no);
    pair(buf, " R", dist_no);
    pair(buf, "/", MAXROUNDS);
    panel_line(1, buf, C_ACC);
}

static void rank_str(char *buf, int rank)
{
    buf[0] = 0;
    if (rank == 1)
        scopy(buf, "A");
    else if (rank == 11)
        scopy(buf, "J");
    else if (rank == 12)
        scopy(buf, "Q");
    else if (rank == 13)
        scopy(buf, "K");
    else
        num_to_str(buf, rank);
}

static void draw_card(int x, int y, int rank, int suit,
                      int face_up)
{
    char buf[4];
#ifdef SG6
    {
        int ex = x >> 1, ey = y >> 2;
        rect_el(ex, ey, 10, 8, COL_BLUE);
        rect_el(ex + 1, ey + 1, 8, 6,
                face_up ? COL_CARD : COL_RED);
        if (!face_up) {
            rect_el(ex + 4, ey + 3, 2, 2, COL_GOLD);
            return;
        }
        rank_str(buf, rank);
        mini_text(ex + 1, ey + 1, buf,
                  (suit & 1) ? COL_RED : COL_INK);
        rect_el(ex + 4, ey + 5, 2, 2,
                (suit & 1) ? COL_RED : COL_INK);
        return;
    }
#endif
    box_log(x, y, 20, 30, COL_DARK);
    box_log(x + 1, y + 1, 18, 28,
            face_up ? COL_CARD : COL_BLUE);
    if (!face_up) {
        box_log(x + 4, y + 4, 12, 22, COL_RED);
        box_log(x + 7, y + 10, 6, 10, COL_GOLD);
        return;
    }
    rank_str(buf, rank);
    label_log(x + 3, y + 3, buf,
              (suit & 1) ? COL_RED : COL_INK, 1);
    /* naipe desenhado em blocos */
    if (suit == 0) {          /* ouros */
        box_log(x + 8, y + 12, 4, 4, COL_RED);
        box_log(x + 6, y + 16, 8, 4, COL_RED);
        box_log(x + 8, y + 20, 4, 4, COL_RED);
    } else if (suit == 1) {   /* copas */
        box_log(x + 5, y + 13, 4, 4, COL_RED);
        box_log(x + 11, y + 13, 4, 4, COL_RED);
        box_log(x + 5, y + 17, 10, 4, COL_RED);
        box_log(x + 8, y + 21, 4, 4, COL_RED);
    } else if (suit == 2) {   /* espadas */
        box_log(x + 8, y + 12, 4, 4, COL_INK);
        box_log(x + 5, y + 16, 10, 5, COL_INK);
        box_log(x + 9, y + 21, 2, 4, COL_INK);
    } else {                  /* paus */
        box_log(x + 8, y + 12, 4, 4, COL_INK);
        box_log(x + 5, y + 16, 4, 4, COL_INK);
        box_log(x + 11, y + 16, 4, 4, COL_INK);
        box_log(x + 9, y + 20, 2, 5, COL_INK);
    }
}

static void draw_chips(int x, int y)
{
    int i;
    for (i = 0; i < 4; i++) {
        box_log(x + i * 14, y, 12, 6,
                (i & 1) ? COL_RED : COL_BLUE);
        box_log(x + i * 14 + 4, y + 2, 4, 2, COL_GOLD);
    }
}

static const char *msg_text(void)
{
    switch (msg_id) {
    case 1: return "BLACKJACK! 3:2";
    case 2: return "VOCE VENCEU";
    case 3: return "BANCA VENCEU";
    case 4: return "EMPATE";
    case 5: return "ESTOUROU";
    case 6: return "BANCA ESTOUROU";
    case 7: return "6 CARTAS BONUS";
    case 8: return "JACKPOT 777";
    case 9: return "TRINCA PREMIADA";
    case 10: return "PAR PREMIADO";
    case 11: return "SEM PREMIO";
    case 12: return "DOBROU A APOSTA";
    default: return "BOA SORTE";
    }
}

static void draw_menu(void)
{
    char buf[40];
    clear_screen();
    draw_header();
    panel_line(3, "ESCOLHA O JOGO", C_TXT);
    buf[0] = 0;
    scat(buf, player_x == 0 ? "> BLACKJACK" : "  BLACKJACK");
    panel_line(5, buf, player_x == 0 ? C_ACC : C_TXT);
    buf[0] = 0;
    scat(buf, player_x == 1 ? "> CACA-NIQUEL" : "  CACA-NIQUEL");
    panel_line(6, buf, player_x == 1 ? C_ACC : C_TXT);
    draw_chips(36, 122);
    panel_line(9, "A/Z ESCOLHE O/P", C_TXT);
    panel_line(10, "M OU FOGO JOGA", C_ACC);
    buf[0] = 0;
    pair(buf, "VIT ", hits_no);
    pair(buf, " DER ", deaths);
    panel_line(11, buf, C_TXT);
}

static void draw_blackjack(void)
{
    char buf[40];
    int i, show_dealer;
    show_dealer = phase_no == 2 ? 1 : 0;
    clear_screen();
    draw_header();
    buf[0] = 0;
    scat(buf, "BANCA ");
    if (show_dealer)
        pair(buf, "", d_total);
    else
        scat(buf, "?");
    panel_line(2, buf, C_TXT);
    for (i = 0; i < d_cards; i++)
        draw_card(4 + i * 21, 50, d_rank[i], d_suit[i],
                  i == 0 || show_dealer);
    buf[0] = 0;
    pair(buf, "VOCE ", p_total);
    if (doubled_no)
        scat(buf, " DOBROU");
    panel_line(5, buf, C_ACC);
    for (i = 0; i < p_cards; i++)
        draw_card(4 + i * 21, 98, p_rank[i], p_suit[i], 1);
    if (phase_no == 1) {
        panel_line(9, player_y == 0 ? "> PEDIR" : "  PEDIR",
                   player_y == 0 ? C_ACC : C_TXT);
        panel_line(10, player_y == 1 ? "> PARAR" : "  PARAR",
                   player_y == 1 ? C_ACC : C_TXT);
        panel_line(11, player_y == 2 ? "> DOBRAR" : "  DOBRAR",
                   player_y == 2 ? C_ACC : C_TXT);
    } else {
        panel_line(9, msg_text(), C_ACC);
        buf[0] = 0;
        pair(buf, "RET ", last_pay);
        pair(buf, " BANCA ", bank_no);
        panel_line(10, buf, C_TXT);
        panel_line(11, "M CONTINUA", C_TXT);
    }
}

static const char *reel_name(int s)
{
#ifdef SG6
    switch (s) {
    case 0: return "7";
    case 1: return "BAR";
    case 2: return "SIN";
    case 3: return "SOL";
    case 4: return "TRE";
    case 5: return "CER";
    default: return "LIM";
    }
#endif
    switch (s) {
    case 0: return "7";
    case 1: return "BAR";
    case 2: return "SINO";
    case 3: return "SOL";
    case 4: return "TREVO";
    case 5: return "CEREJA";
    default: return "LIMAO";
    }
}

static void draw_reel(int x, int sym)
{
    box_log(x, 58, 34, 52, COL_DARK);
    box_log(x + 2, 60, 30, 48, COL_CARD);
    if (sym == 0) {
        label_log(x + 12, 70, "7", COL_RED, 3);
    } else if (sym == 1) {
        box_log(x + 5, 76, 24, 14, COL_INK);
        label_log(x + 8, 80, "BAR", COL_GOLD, 1);
    } else if (sym == 2) {
        box_log(x + 12, 68, 10, 6, COL_GOLD);
        box_log(x + 8, 74, 18, 14, COL_GOLD);
        box_log(x + 14, 90, 6, 6, COL_RED);
    } else if (sym == 3) {
        box_log(x + 10, 70, 14, 14, COL_GOLD);
        box_log(x + 15, 64, 4, 26, COL_GOLD);
        box_log(x + 4, 75, 26, 4, COL_GOLD);
    } else if (sym == 4) {
        box_log(x + 13, 68, 8, 8, COL_FELT);
        box_log(x + 7, 76, 8, 8, COL_FELT);
        box_log(x + 19, 76, 8, 8, COL_FELT);
        box_log(x + 15, 84, 3, 10, COL_FELT);
#ifdef MONO
        box_log(x + 13, 68, 8, 8, COL_INK);
        box_log(x + 7, 76, 8, 8, COL_INK);
        box_log(x + 19, 76, 8, 8, COL_INK);
        box_log(x + 15, 84, 3, 10, COL_INK);
#endif
    } else if (sym == 5) {
        box_log(x + 7, 82, 10, 10, COL_RED);
        box_log(x + 18, 86, 10, 10, COL_RED);
        box_log(x + 12, 68, 3, 14, COL_INK);
        box_log(x + 20, 68, 3, 18, COL_INK);
    } else {
        box_log(x + 8, 74, 18, 14, COL_GOLD);
        box_log(x + 5, 78, 24, 6, COL_GOLD);
    }
    label_log(x + 4, 98, reel_name(sym), COL_INK, 1);
}

static void draw_slot(void)
{
    char buf[40];
    int i;
    clear_screen();
    draw_header();
    panel_line(2, "CACA-NIQUEL", C_TXT);
    for (i = 0; i < 3; i++)
        draw_reel(8 + i * 40, reels[i]);
    if (phase_no == 3) {
        panel_line(9, "GIRANDO...", C_ACC);
    } else {
        panel_line(9, msg_text(), C_ACC);
        buf[0] = 0;
        pair(buf, "RET ", last_pay);
        pair(buf, " BANCA ", bank_no);
        panel_line(10, buf, C_TXT);
        panel_line(11, "M CONTINUA", C_TXT);
    }
}

static void draw_field(void)
{
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    if (phase_no == 0)
        draw_menu();
    else if (phase_no == 3 || phase_no == 4)
        draw_slot();
    else
        draw_blackjack();
    sync_score();
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "THE GAMBLER", "ZX81 1982",
        "BLACKJACK E", "CACA-NIQUEL",
        "BANCA 500", "M OU FOGO"};
    char buf[36];
    ay_tone(1, 0, 0);
    clear_screen();
    draw_card(18, 118, 1, 2, 1);
    draw_card(44, 118, 13, 1, 1);
    draw_card(70, 118, 7, 0, 1);
    draw_chips(36, 156);
    panel_lines(ls, 6, 2);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "A/Z ESCOLHE",
        "O/P APOSTA M OK",
        "BLACKJACK 3:2",
        "DOBRA NA 1A VEZ",
        "6 CARTAS BONUS",
        "777 JACKPOT 100X",
        "META EM 24 ROD"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_card(18, 118, 1, 2, 1);
    draw_card(44, 118, 13, 1, 1);
    draw_chips(36, 156);
    panel_line(3, bank_no >= meta_no ? "META BATIDA"
               : bank_no <= 0 ? "QUEBROU A BANCA"
               : "FIM DAS RODADAS", C_ACC);
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", p_score[0]);
        pair(buf, " J2 ", p_score[1]);
    } else {
        pair(buf, "BANCA ", bank_no);
        pair(buf, " META ", meta_no);
    }
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VIT ", hits_no);
    pair(buf, " PREMIOS ", treasure_got);
    panel_line(6, buf, C_TXT);
    panel_line(7, bank_no >= meta_no ? "REI DO CASSINO" :
               bank_no > 500 ? "SAIU NO LUCRO" :
               "A CASA VENCEU", C_ACC);
    panel_line(9, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

/* ------------- regras ------------- */
static void deal_card(int *rank, int *suit, int *n)
{
    if (*n >= 6)
        return;
    rank[*n] = 1 + (int)(rnd() % 13U);
    suit[*n] = (int)(rnd() & 3U);
    (*n)++;
    shots_no++;
}

static void settle(int pay, int msg)
{
    last_pay = pay;
    bank_no += pay;
    if (bank_no > 9999)
        bank_no = 9999;
    if (bank_no < 0)
        bank_no = 0;
    msg_id = msg;
    if (pay > bet_no)
        hits_no++;
    else if (pay < bet_no)
        deaths++;
    runs_last = pay - bet_no;
    dist_no++;
    phase_no = phase_no == 3 ? 4 : 2;
    clamp_bet();
    sync_score();
    draw_field();
    if (pay > bet_no)
        sfx_fanfare();
    else if (pay == bet_no)
        sfx_ok();
    else
        sfx_bad();
}

static void dealer_play(void)
{
    while (hand_total(d_rank, d_cards) < 17
           && d_cards < 6)
        deal_card(d_rank, d_suit, &d_cards);
    p_total = hand_total(p_rank, p_cards);
    d_total = hand_total(d_rank, d_cards);
    if (d_total > 21)
        settle(bet_no * 2, 6);
    else if (p_total > d_total)
        settle(bet_no * 2, 2);
    else if (p_total < d_total)
        settle(0, 3);
    else
        settle(bet_no, 4);
}

static void start_blackjack(void)
{
    clamp_bet();
    bank_no -= bet_no;
    p_cards = 0;
    d_cards = 0;
    doubled_no = 0;
    player_y = 0;
    deal_card(p_rank, p_suit, &p_cards);
    deal_card(d_rank, d_suit, &d_cards);
    deal_card(p_rank, p_suit, &p_cards);
    deal_card(d_rank, d_suit, &d_cards);
    phase_no = 1;
    msg_id = 0;
    last_pay = 0;
    p_total = hand_total(p_rank, p_cards);
    d_total = hand_total(d_rank, d_cards);
    sync_score();
    if (p_total == 21 && d_total == 21)
        settle(bet_no, 4);
    else if (p_total == 21) {
        treasure_got++;
        settle(bet_no + bet_no * 3 / 2, 1);
    } else if (d_total == 21)
        settle(0, 3);
    else {
        draw_field();
        sfx_flag();
    }
}

static void blackjack_action(void)
{
    if (player_y == 0) {           /* pedir */
        deal_card(p_rank, p_suit, &p_cards);
        p_total = hand_total(p_rank, p_cards);
        tone_set(170, 8, 3);
        if (p_total > 21)
            settle(0, 5);
        else if (p_cards >= 6) {
            treasure_got++;
            settle(bet_no * 3, 7);
        } else if (p_total == 21)
            dealer_play();
        else {
            sync_score();
            draw_field();
        }
    } else if (player_y == 1) {    /* parar */
        dealer_play();
    } else {                       /* dobrar */
        if (p_cards != 2 || bank_no < bet_no) {
            sfx_bad();
            msg_id = 0;
            draw_field();
            return;
        }
        bank_no -= bet_no;
        bet_no *= 2;
        doubled_no = 1;
        deal_card(p_rank, p_suit, &p_cards);
        p_total = hand_total(p_rank, p_cards);
        if (p_total > 21)
            settle(0, 5);
        else
            dealer_play();
    }
}

static void start_slot(void)
{
    int i;
    clamp_bet();
    bank_no -= bet_no;
    for (i = 0; i < 3; i++)
        reels[i] = reel_map[rnd() & 15U];
    spin_no = 55;
    phase_no = 3;
    msg_id = 0;
    last_pay = 0;
    sync_score();
    draw_field();
    tone_set(90, 8, 4);
}

static void finish_slot(void)
{
    int pay;
    if (reels[0] == reels[1] && reels[1] == reels[2]) {
        pay = bet_no * reel_pay[reels[0]];
        if (reels[0] == 0) {
            treasure_got++;
            settle(pay, 8);
        } else {
            treasure_got++;
            settle(pay, 9);
        }
    } else if (reels[0] == reels[1] || reels[1] == reels[2]
               || reels[0] == reels[2]) {
        settle(bet_no * 2, 10);
    } else
        settle(0, 11);
}

static void start_run(void)
{
    bank_no = 500;
    meta_no = skill_mode == 1 ? 1500
              : skill_mode == 3 ? 3000 : 2000;
    bet_idx = 1;
    clamp_bet();
    level_no = 1;
    score = 500;
    dist_no = 0;
    hits_no = 0;
    deaths = 0;
    shots_no = 0;
    cross_no = 0;
    clues_no = 0;
    treasure_got = 0;
    end_reason = 0;
    runs_last = 0;
    stance_no = bet_no;
    advance_no = 0;
    pause_no = 0;
    phase_no = 0;
    player_x = 0;
    player_y = 0;
    p_cards = 0;
    d_cards = 0;
    msg_id = 0;
    last_pay = 0;
    doubled_no = 0;
    prev_held = 16;  /* fogo de partida nao joga */
    game_state = 2;
    sync_score();
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(101082 + frame_no * 97 +
                               games * 7919);
    (void)rnd();
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 0; p_lives[1] = 0;
    p_level[0] = 0; p_level[1] = 0;
    p_treas[0] = 0; p_treas[1] = 0;
    start_run();
    sfx_flag();
}

static void game_over(void)
{
    int other = 1 - cur_player;
    ay_tone(1, 0, 0);
    if (noise_on) {
        ay_noise(16, 0);
        noise_on = 0;
    }
    sync_score();
    p_score[cur_player] = bank_no;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_treas[cur_player] = 1;
    if (players_mode == 2 && !p_treas[other]) {
        cur_player = other;
        start_run();
        return;
    }
    game_state = 5;
    end_reason = bank_no >= meta_no ? 2
                 : bank_no <= 0 ? 3 : 1;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void after_round(void)
{
    if (bank_no >= meta_no || bank_no <= 0
        || dist_no >= MAXROUNDS) {
        game_over();
        return;
    }
    phase_no = 0;
    msg_id = 0;
    clamp_bet();
    sync_score();
    draw_field();
}

static void play_frame(int input)
{
    int held, edge;
    held = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) held |= 1;
        if (input & MOVE_RIGHT) held |= 2;
        if (input & MOVE_UP) held |= 4;
        if (input & MOVE_DOWN) held |= 8;
        if (input_fire_joy) held |= 16;
    } else {
        if (held_o) held |= 1;
        if (held_p) held |= 2;
        if (held_a) held |= 4;
        if (held_z) held |= 8;
        if (held_m) held |= 16;
    }
    advance_no = held ? 1 : 0;
    swing_no++;
    spawn_no++;
    scroll_no++;
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0) {
            ay_tone(0, 0, 0);
            if (noise_on) {
                ay_noise(16, 0);
                noise_on = 0;
            }
        }
    }
    edge = held & ~prev_held;
    prev_held = held;
    if (phase_no == 3) {           /* rolos girando */
        if (spin_no > 0) {
            spin_no--;
            if ((spin_no % 5) == 0) {
                int i;
                for (i = 0; i < 3; i++)
                    if (spin_no > i * 14)
                        reels[i] = reel_map[rnd() & 15U];
                tone_set(300 - spin_no * 2, 6, 2);
                sync_score();
                draw_field();
            }
        }
        if (spin_no == 0)
            finish_slot();
        sync_score();
        return;
    }
    if (edge == 0) {
        sync_score();
        return;
    }
    if (phase_no == 0) {           /* menu */
        if (edge & 4) {
            player_x = 1 - player_x;
            tone_set(170, 7, 2);
            draw_field();
        } else if (edge & 8) {
            player_x = 1 - player_x;
            tone_set(170, 7, 2);
            draw_field();
        } else if (edge & 1) {
            bet_idx--;
            if (bet_idx < 0)
                bet_idx = 3;
            clamp_bet();
            tone_set(220, 7, 2);
            draw_field();
        } else if (edge & 2) {
            bet_idx++;
            if (bet_idx > 3)
                bet_idx = 0;
            clamp_bet();
            tone_set(140, 7, 2);
            draw_field();
        } else if (edge & 16) {
            if (player_x == 0)
                start_blackjack();
            else
                start_slot();
        }
    } else if (phase_no == 1) {    /* blackjack */
        if (edge & 4) {
            player_y--;
            if (player_y < 0)
                player_y = 2;
            tone_set(170, 7, 2);
            draw_field();
        } else if (edge & 8) {
            player_y++;
            if (player_y > 2)
                player_y = 0;
            tone_set(170, 7, 2);
            draw_field();
        } else if (edge & 16) {
            blackjack_action();
        }
    } else if (phase_no == 2 || phase_no == 4) {
        if (edge & 16)
            after_round();
    }
    sync_score();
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
    int i;
    round_no = 10100;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 24;
    level_no = 1;
    quota_no = 2000;
    player_x = 0;
    player_y = 0;
    target_x = 0;
    target_y = 0;
    bank_no = 500;
    meta_no = 2000;
    bet_idx = 1;
    bet_no = 25;
    score = 500;
    speed_no = 0;
    dist_no = 0;
    scroll_no = 0;
    curve_no = 0;
    boost_no = 0;
    clues_no = 0;
    hits_no = 0;
    shots_no = 0;
    phase_no = 0;
    clamp_bet();
    (void)i;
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
    sync_score();
    draw_title();
    for (;;) {
        int input;
        if (game_state != 2 || (frame_no & 3) == 0)
            poll_input();
        else
            ev_char = 0;
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 3) skill_mode = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode = 3 - players_mode;
                draw_title_status();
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
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
