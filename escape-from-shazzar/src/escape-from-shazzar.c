/*
 * ESCAPE FROM SHAZZAR ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o titulo pedido era
 * Hogwarts Legacy, mas nao ha edicao ZX81.
 * O substituto anterior, Gobbleman, ja
 * estava convertido neste conjunto e foi
 * descartado. Substituto final: Escape from
 * Shazzar (1982/83), aventura confirmada
 * para o ZX81 16K e ainda nao convertida
 * neste conjunto (slug conferido na lista
 * do repositorio). Regras publicas: o
 * propulsor da nave esta no Templo de
 * Shazzar; tesouro de pelo menos 500 para
 * entrar, no maximo 6 itens carregados,
 * lutas com monstros (CHUTE/FACA/PAU/SOCO
 * contra a defesa certa), 6 niveis.
 * Recriacao original, sem ROM, codigo ou
 * arte copiados; grade por toques e lutas
 * por turnos sao adaptacoes declaradas.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 77, conjunto ZX 81 - MC 1000. Modo
 * de jogo, IRQ propria sem encadear a da ROM,
 * matriz AY reg7 reescrito a cada varredura,
 * desenho incremental, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E, SG6 -DSG6 $60
 * (A/S global, placar em letras de bloco,
 * EMU1000 nao renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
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
/* CG6: fundo azul, nave/laser amarelos,
 * inimigos vermelhos, solo verde */
#define C_BG      2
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

static const unsigned char font[45][5] = {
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
    {4,2,1,2,4}, {0,2,7,2,0}, {1,1,2,4,4},
    {0,2,0,2,0}, {0,0,0,0,2}, {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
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
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[14] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD};
    static const unsigned char mask[14] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01,
         0x08, 0x02, 0x04, 0x02, 0x04, 0x08, 0x10};
    static const char chars[14] =
        {'H', 'M', '9', 'T', '\\', '[', 'A',
         'Z', 'O', 'P', 'I', 'Q', 'Y', '1'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 14; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 14; i++)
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
        /* A sobe, Z desce, M fogo (seguradas) */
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






/* ---------------- o jogo: Escape from Shazzar ----------------
 * Aventura ZX81 16K (1982/83): o propulsor da
 * nave foi levado ao Templo de Shazzar; e
 * preciso tesouro de pelo menos 500 para
 * entrar, carregar no maximo 6 itens, lutar
 * com monstros (CHUTE/FACA/PAU/SOCO contra
 * defesa certa) e voltar vivo. Adaptacoes
 * declaradas: exploracao em grade por toques
 * e lutas por turnos no lugar do parser de
 * texto e do tempo real; tesouro vale 100
 * por peca, chave abre a porta do cofre,
 * comida restaura forca, poco fere. */
#if defined(SG6)
#define COL_TREE   2
#define COL_TRUNK  3
#define COL_GOLD   1
#define COL_DOOR   3
#define COL_MON    3
#define COL_HERO   1
#define COL_SHIP   1
#define COL_ROCKET 3
#define COL_PIT    4
#define COL_FOOD   2
#define COL_DARK   4
#elif defined(MONO)
#define COL_TREE   0
#define COL_TRUNK  0
#define COL_GOLD   0
#define COL_DOOR   0
#define COL_MON    0
#define COL_HERO   0
#define COL_SHIP   0
#define COL_ROCKET 0
#define COL_PIT    0
#define COL_FOOD   0
#define COL_DARK   1
#else
#define COL_TREE   0
#define COL_TRUNK  3
#define COL_GOLD   1
#define COL_DOOR   3
#define COL_MON    3
#define COL_HERO   1
#define COL_SHIP   1
#define COL_ROCKET 3
#define COL_PIT    2
#define COL_FOOD   0
#define COL_DARK   2
#endif

#define GRID_W 16
#define GRID_H 16
#define TILE_Y 24
#define MAX_MON 3
#define TREASURE_NEED 500
#define MAX_ITEMS 6

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x;
static int strength, treasure, items, has_key;
static int has_thruster, header_cache, header2_cache;
static int msg_cache, death_timer, tone_timer, noise_on;
static int combat_mon, combat_attack, combat_round;
static char grid[GRID_H][GRID_W + 1];
static int mon_x[MAX_MON], mon_y[MAX_MON];
static int mon_hp[MAX_MON], mon_alive[MAX_MON];

static const char *const map_rows[GRID_H] = {
    "################",
    "#..$...#...#R..#",
    "#......#...##V##",
    "#.##...#.$.D...#",
    "#..#...###.#####",
    "#..#.K.....#.$.#",
    "#......##..#...#",
    "#.$....#...##.##",
    "#....M.....#o..#",
    "#.####.###.#.#.#",
    "#....#...#...#.#",
    "#.$..#.$.#.M..E#",
    "#....###.#.###.#",
    "#.M......#.....#",
    "#S...$...#..$..#",
    "################"
};

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

static int mon_at(int x, int y)
{
    int i;
    for (i = 0; i < MAX_MON; i++)
        if (mon_alive[i] && mon_x[i] == x && mon_y[i] == y)
            return i;
    return -1;
}

static void draw_tile(int gx, int gy)
{
    int x = gx * 8;
    int y = TILE_Y + gy * 8;
    char t = grid[gy][gx];
    int mi;
    box_log(x, y, 8, 8, C_BG);
    if (t == '#') {                           /* arvore/parede */
        box_log(x + 1, y, 6, 6, COL_TREE);
        box_log(x + 3, y + 6, 2, 2, COL_TRUNK);
        box_log(x + 2, y + 1, 2, 2, COL_DARK);
    } else if (t == '$') {                    /* tesouro */
        box_log(x + 1, y + 4, 6, 3, COL_GOLD);
        box_log(x + 2, y + 2, 4, 2, COL_GOLD);
        box_log(x + 3, y + 3, 2, 2, COL_DARK);
    } else if (t == 'K') {                    /* chave */
        box_log(x + 1, y + 2, 3, 3, COL_GOLD);
        box_log(x + 4, y + 3, 3, 1, COL_GOLD);
        box_log(x + 6, y + 4, 1, 2, COL_GOLD);
    } else if (t == 'D' || t == 'V') {        /* portas */
        box_log(x + 1, y, 6, 8, COL_DOOR);
        box_log(x + 2, y + 1, 1, 6, COL_DARK);
        box_log(x + 5, y + 1, 1, 6, COL_DARK);
        if (t == 'V')
            box_log(x + 3, y + 3, 2, 2, COL_GOLD);
    } else if (t == 'R') {                    /* propulsor */
        box_log(x + 3, y, 2, 5, COL_ROCKET);
        box_log(x + 2, y + 5, 4, 2, COL_GOLD);
        box_log(x + 3, y + 7, 2, 1, COL_ROCKET);
    } else if (t == 'S') {                    /* nave */
        box_log(x, y + 4, 8, 3, COL_SHIP);
        box_log(x + 2, y + 1, 4, 3, COL_SHIP);
        box_log(x + 3, y + 2, 2, 2, COL_DARK);
    } else if (t == 'o') {                    /* poco */
        box_log(x + 1, y + 2, 6, 5, COL_PIT);
        box_log(x + 2, y + 3, 4, 3, COL_DARK);
    } else if (t == 'E') {                    /* comida */
        box_log(x + 2, y + 3, 4, 4, COL_FOOD);
        box_log(x + 3, y + 1, 2, 2, COL_GOLD);
    } else {                                  /* chao */
        if (((gx + gy) & 3) == 0)
            box_log(x + 3, y + 3, 2, 2, COL_TREE);
    }
    mi = mon_at(gx, gy);
    if (mi >= 0 && !(gx == player_x && gy == player_y)) {
        box_log(x + 1, y + 1, 6, 6, COL_MON);
        box_log(x + 2, y + 2, 1, 2, COL_DARK);
        box_log(x + 5, y + 2, 1, 2, COL_DARK);
        box_log(x + 2, y + 5, 4, 1, COL_DARK);
    }
    if (gx == player_x && gy == player_y) {   /* heroi */
        box_log(x + 2, y, 4, 3, COL_HERO);
        box_log(x + 3, y + 1, 2, 1, COL_DARK);
        box_log(x + 2, y + 3, 4, 3, COL_ROCKET);
        box_log(x + 1, y + 6, 2, 2, COL_HERO);
        box_log(x + 5, y + 6, 2, 2, COL_HERO);
    }
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = level_no;
    lives = strength;
    time_left = treasure;
    target_x = (game_state == 3) ? combat_attack : -1;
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

static void draw_header(void)
{
    char buf[48];
    int code = (int)score * 3 + (int)hi_score * 11;
    int code2 = strength * 101 + treasure * 7 + items * 17
              + has_key * 1000 + has_thruster * 2000;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "PONTOS ", (int)score);
        pair(buf, " RECORDE ", (int)hi_score);
        small_text_at(2, buf, C_TXT);
#endif
    }
    if (code2 != header2_cache) {
        header2_cache = code2;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "F", strength);
        pair(buf, " T", treasure);
        pair(buf, " I", items);
        if (has_key) scat(buf, " K");
        if (has_thruster) scat(buf, " R");
        text_at(4, buf, C_ACC);
#else
        pair(buf, "FORCA ", strength);
        pair(buf, " TES ", treasure);
        pair(buf, " IT ", items);
        if (has_key) scat(buf, " CHAVE");
        if (has_thruster) scat(buf, " PROP");
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static const char *const attack_names[4] = {
    "CHUTE", "FACA", "PAU", "SOCO"
};
static const char *const defend_names[4] = {
    "ESQUERDA", "DIREITA", "CIMA", "BAIXO"
};
/* ataque 0..3 -> direcao de defesa 0 cima
 * 1 baixo 2 esquerda 3 direita:
 * CHUTE->encolher(esq) FACA->aparar(dir)
 * PAU->bloquear(cima) SOCO->abaixar(baixo) */
static const int defend_dir[4] = {2, 3, 0, 1};

static void draw_msg(void)
{
    char buf[48];
    int code = msg_id * 10 + combat_attack;
    if (code == msg_cache)
        return;
    msg_cache = code;
    buf[0] = 0;
    if (game_state == 3) {
        scat(buf, "MONSTRO: ");
        scat(buf, attack_names[combat_attack]);
        scat(buf, "!");
    } else if (msg_id == 1)
        scat(buf, "ACHE 500 TESOURO");
    else if (msg_id == 2)
        scat(buf, "TESOURO +100");
    else if (msg_id == 3)
        scat(buf, "PEGUEI A CHAVE");
    else if (msg_id == 4)
        scat(buf, "FALTA TESOURO");
    else if (msg_id == 5)
        scat(buf, "COFRE ABERTO!");
    else if (msg_id == 6)
        scat(buf, "VOLTE A NAVE!");
    else if (msg_id == 7)
        scat(buf, "BOLSA CHEIA: 6");
    else if (msg_id == 8)
        scat(buf, "CAI NO POCO!");
    else if (msg_id == 9)
        scat(buf, "COMI: FORCA +25");
    else if (msg_id == 10)
        scat(buf, "MONSTRO MORTO!");
    else if (msg_id == 11)
        scat(buf, "DEFESA CERTA!");
    else if (msg_id == 12)
        scat(buf, "DEFESA ERRADA!");
    else if (msg_id == 13)
        scat(buf, "LARGUEI TESOURO");
    else if (msg_id == 14)
        scat(buf, "FALTA A CHAVE");
    else
        scat(buf, "FUJA DE SHAZZAR!");
#ifdef SG6
    text_at(44, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_field(void)
{
    int gx, gy;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    for (gy = 0; gy < GRID_H; gy++)
        for (gx = 0; gx < GRID_W; gx++)
            draw_tile(gx, gy);
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int gx;
    for (gx = 0; gx < GRID_W; gx++) {
        box_log(gx * 8 + 1, 8, 6, 6, COL_TREE);
        box_log(gx * 8 + 3, 14, 2, 2, COL_TRUNK);
    }
    box_log(16, 34, 14, 5, COL_SHIP);         /* nave */
    box_log(20, 28, 6, 6, COL_SHIP);
    box_log(52, 36, 10, 6, COL_GOLD);         /* tesouro */
    box_log(55, 31, 4, 5, COL_GOLD);
    box_log(84, 24, 16, 20, COL_DOOR);        /* templo */
    box_log(88, 16, 8, 8, COL_DOOR);
    box_log(90, 32, 4, 12, COL_DARK);
    box_log(108, 32, 10, 10, COL_MON);        /* monstro */
    box_log(110, 35, 2, 3, COL_DARK);
    box_log(114, 35, 2, 3, COL_DARK);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"ESCAPE FROM",
        "SHAZZAR", "ZX81 1982",
        "TESOURO 500", "A NIVEL H AJUDA",
        "M OU FOGO"};
    char buf[36];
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
    static const char *const ls[12] = {"AJUDA",
        "A/Z/O/P ANDA", "JOYSTICK ANDA",
        "TESOURO 100 CADA", "500 ABRE TEMPLO",
        "CHAVE ABRE COFRE", "MAXIMO 6 ITENS",
        "M/FOGO LARGA/BATE", "CHUTE: ESQUERDA",
        "FACA: DIREITA", "PAU CIMA SOCO BAIXO",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene();
    panel_line(4, end_reason == 1 ? "VOCE FUGIU!"
                                  : "SHAZZAR VENCEU",
               C_ACC);
    buf[0] = 0;
    pair(buf, "TES ", treasure);
    pair(buf, " MONSTROS ", hits_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (end_reason == 1)
        scat(buf, "PROPULSOR OK!");
    else if (treasure >= TREASURE_NEED)
        scat(buf, "QUASE LA...");
    else
        scat(buf, "O TEMPLO ESPERA");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void setup_game(void)
{
    int gx, gy, mi;
    games++;
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    level_no = 1;
    strength = 100;
    treasure = 0;
    items = 0;
    has_key = 0;
    has_thruster = 0;
    combat_mon = -1;
    combat_attack = 0;
    combat_round = 0;
    mi = 0;
    for (gy = 0; gy < GRID_H; gy++)
        for (gx = 0; gx < GRID_W; gx++) {
            char t = map_rows[gy][gx];
            if (t == 'M') {
                mon_x[mi] = gx;
                mon_y[mi] = gy;
                mon_hp[mi] = 2 + skill_mode / 3;
                mon_alive[mi] = 1;
                mi++;
                t = '.';
            }
            if (t == 'S') {
                player_x = gx;
                player_y = gy;
            }
            grid[gy][gx] = t;
        }
    for (; mi < MAX_MON; mi++)
        mon_alive[mi] = 0;
    msg_id = 1;
    game_state = 2;
    draw_field();
    sync_score();
    sfx_flag();
}

static void game_over(int reason)
{
    end_reason = reason;
    if (reason == 1)
        score += strength;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(void)
{
    deaths++;
    game_state = 4;
    death_timer = 45;
    box_log(player_x * 8 + 1, TILE_Y + player_y * 8 + 1,
            6, 6, COL_MON);
    sync_score();
    header2_cache = -30000;
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 20);
}

static void hurt(int dmg)
{
    strength -= dmg;
    if (strength < 0)
        strength = 0;
    sync_score();
    header2_cache = -30000;
    draw_header();
}

static void start_combat(int mi)
{
    combat_mon = mi;
    combat_round = 0;
    combat_attack = mi % 4;
    game_state = 3;
    msg_cache = -1;
    draw_tile(mon_x[mi], mon_y[mi]);
    draw_tile(player_x, player_y);
    sync_score();
    draw_msg();
    tone_set(300, 9, 6);
}

static void end_combat_kill(void)
{
    int mi = combat_mon;
    mon_alive[mi] = 0;
    hits_no++;
    score += 50;
    game_state = 2;
    combat_mon = -1;
    draw_tile(mon_x[mi], mon_y[mi]);
    draw_tile(player_x, player_y);
    set_msg(10);
    sync_score();
    draw_header();
    ay_noise(14, 7);
    noise_on = 1;
    tone_set(90, 9, 6);
}

static void next_attack(void)
{
    combat_round++;
    combat_attack = (combat_mon + combat_round) % 4;
    msg_cache = -1;
    sync_score();
    draw_msg();
}

/* dir: 0 cima 1 baixo 2 esquerda 3 direita */
static void combat_defend(int dir)
{
    int mi = combat_mon;
    if (dir == defend_dir[combat_attack]) {
        mon_hp[mi]--;
        score += 25;
        set_msg(11);
        tone_set(128, 9, 5);
        if (mon_hp[mi] <= 0) {
            end_combat_kill();
            return;
        }
    } else {
        hurt(6 + skill_mode * 2);
        set_msg(12);
        tone_set(420, 9, 6);
        if (strength <= 0) {
            game_state = 2;
            die();
            return;
        }
    }
    sync_score();
    draw_header();
    next_attack();
    draw_msg();
}

static void combat_hit(void)
{
    int mi = combat_mon;
    mon_hp[mi]--;
    score += 25;
    hurt(4 + skill_mode);
    tone_set(170, 9, 5);
    if (mon_hp[mi] <= 0) {
        if (strength <= 0) {
            game_state = 2;
            die();
            return;
        }
        end_combat_kill();
        return;
    }
    if (strength <= 0) {
        game_state = 2;
        die();
        return;
    }
    sync_score();
    draw_header();
    next_attack();
}

static void monsters_move(void)
{
    int i, dx, dy, nx, ny, dist;
    for (i = 0; i < MAX_MON; i++) {
        if (!mon_alive[i])
            continue;
        dx = player_x - mon_x[i];
        dy = player_y - mon_y[i];
        dist = (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
        if (dist > 6 || dist == 0)
            continue;
        nx = mon_x[i];
        ny = mon_y[i];
        if ((dx < 0 ? -dx : dx) >= (dy < 0 ? -dy : dy))
            nx += (dx > 0) ? 1 : -1;
        else
            ny += (dy > 0) ? 1 : -1;
        if (grid[ny][nx] != '.' || mon_at(nx, ny) >= 0) {
            nx = mon_x[i];
            ny = mon_y[i];
            if ((dx < 0 ? -dx : dx) >= (dy < 0 ? -dy : dy))
                ny += (dy > 0) ? 1 : (dy < 0) ? -1 : 0;
            else
                nx += (dx > 0) ? 1 : (dx < 0) ? -1 : 0;
            if (grid[ny][nx] != '.' || mon_at(nx, ny) >= 0)
                continue;
        }
        {
            int ox = mon_x[i], oy = mon_y[i];
            mon_x[i] = nx;
            mon_y[i] = ny;
            draw_tile(ox, oy);
            draw_tile(nx, ny);
        }
        if (nx == player_x && ny == player_y) {
            start_combat(i);
            return;
        }
    }
}

static void player_step(int dir)
{
    int nx = player_x, ny = player_y, ox, oy, mi;
    char t;
    if (dir == 0) ny--;
    else if (dir == 1) ny++;
    else if (dir == 2) nx--;
    else nx++;
    if (nx < 0 || nx >= GRID_W || ny < 0 || ny >= GRID_H)
        return;
    mi = mon_at(nx, ny);
    if (mi >= 0) {
        start_combat(mi);
        return;
    }
    t = grid[ny][nx];
    if (t == '#')
        return;
    if (t == 'D' && treasure < TREASURE_NEED) {
        set_msg(4);
        tone_set(420, 8, 5);
        return;
    }
    if (t == 'V' && !has_key) {
        set_msg(14);
        tone_set(420, 8, 5);
        return;
    }
    if ((t == '$' || t == 'K' || t == 'R')
        && items >= MAX_ITEMS) {
        set_msg(7);
        tone_set(420, 8, 5);
        return;
    }
    ox = player_x;
    oy = player_y;
    player_x = nx;
    player_y = ny;
    shots_no++;
    if (t == '$') {
        grid[ny][nx] = '.';
        treasure += 100;
        score += 100;
        items++;
        set_msg(2);
        tone_set(128, 9, 5);
    } else if (t == 'K') {
        grid[ny][nx] = '.';
        has_key = 1;
        items++;
        set_msg(3);
        tone_set(170, 9, 5);
    } else if (t == 'D') {
        grid[ny][nx] = '.';
        level_no = 2;
        set_msg(5);
        tone_set(90, 9, 6);
    } else if (t == 'V') {
        grid[ny][nx] = '.';
        has_key = 0;
        items--;
        level_no = 3;
        set_msg(5);
        tone_set(90, 9, 6);
    } else if (t == 'R') {
        grid[ny][nx] = '.';
        has_thruster = 1;
        items++;
        set_msg(6);
        tone_set(90, 10, 8);
    } else if (t == 'o') {
        set_msg(8);
        hurt(10);
        tone_set(500, 9, 6);
    } else if (t == 'E') {
        grid[ny][nx] = '.';
        strength += 25;
        if (strength > 100)
            strength = 100;
        set_msg(9);
        tone_set(128, 9, 5);
    }
    draw_tile(ox, oy);
    draw_tile(nx, ny);
    sync_score();
    draw_header();
    if (t == 'S' && has_thruster) {
        game_over(1);
        return;
    }
    if (strength <= 0) {
        die();
        return;
    }
    monsters_move();
    sync_score();
    draw_header();
}

static void drop_treasure(void)
{
    if (treasure >= 100 && items > 0) {
        treasure -= 100;
        score -= 100;
        items--;
        set_msg(13);
        tone_set(300, 8, 5);
        sync_score();
        draw_header();
    }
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

/* direcao do toque conforme quem comecou;
 * -1 se nao e direcao valida do modo */
static int dir_of(char ev)
{
    if (control_joystick_mode) {
        if (ev == 'I') return 0;
        if (ev == 'Q') return 1;
        if (ev == 'Y') return 2;
        if (ev == '1') return 3;
    } else {
        if (ev == 'A') return 0;
        if (ev == 'Z') return 1;
        if (ev == 'O') return 2;
        if (ev == 'P') return 3;
    }
    return -1;
}

int main(void)
{
    round_no = 7703;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    lives = 100;
    level_no = 1;
    player_x = 1;
    player_y = 14;
    strength = 100;
    treasure = 0;
    items = 0;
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
        int input, dir;
        poll_input();
        input = read_input();
        (void)input;
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > 6) skill_mode = 1;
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
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else {
                dir = dir_of(ev_char);
                if (dir >= 0)
                    player_step(dir);
                else if ((!control_joystick_mode
                          && ev_char == 'M')
                         || (control_joystick_mode
                             && ev_char == '9'))
                    drop_treasure();
            }
        } else if (game_state == 3) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else {
                dir = dir_of(ev_char);
                if (dir >= 0)
                    combat_defend(dir);
                else if ((!control_joystick_mode
                          && ev_char == 'M')
                         || (control_joystick_mode
                             && ev_char == '9'))
                    combat_hit();
            }
        } else if (game_state == 4) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else {
                death_timer--;
                if (death_timer <= 0)
                    game_over(2);
            }
        }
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
        frame_wait();
    }
    return 0;
}
