/*
 * SQUASH ZX81 -> MC-1000
 * TROCA DECLARADA: o pedido era
 * CLOCKWORK REVOLUTION, RPG steampunk
 * da inXile/Xbox Game Studios para
 * Xbox Series X|S e PC, previsto para
 * 2027, sem edicao ZX81 nas descricoes
 * publicas. O substituto e SQUASH, com
 * edicao ZX81 confirmada nas descricoes
 * publicas (Games Pack 1 para ZX81 1K,
 * anunciado em Popular Computing
 * Weekly, 25/11/1982, com Invaders,
 * Breakout e Squash; versoes BASIC e
 * codigo de maquina catalogadas para
 * Timex/Sinclair): um jogador, raquete
 * embaixo da quadra fechada, a bola
 * rebate nas paredes, acertar pontua
 * para o jogador e errar pontua para
 * o Sinclair, primeiro a 10 vence.
 * Titulo e slug "squash" conferidos com
 * grep -i contra as pastas do
 * repositorio (418 titulos) e contra o
 * catalogo: ausentes. Pasta reservada
 * na sequencia 106, sem colisao com as
 * demais pastas da sequencia.
 * Recriacao original, sem ROM, codigo,
 * arte ou texto copiados; quadra,
 * alvos da parede frontal, rally de 4
 * rebatidas valendo ponto, profundidade
 * da raquete e habilidade 1-10 sao
 * adaptacoes desta versao.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 106, conjunto ZX 81 - MC 1000.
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
/* CG6: obra azul, heroi amarelo,
 * macaco e vigas vermelhos */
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
    ld      (hl), 0xAA  /* espaco azul CG6 */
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

/* ---------------- o jogo: SQUASH ----------------
 * Quadra fechada: rebata a bola com a
 * raquete. Cada rebatida vale 10 pts;
 * 4 rebatidas seguidas ou acertar um
 * alvo da parede frontal valem 1 ponto
 * seu; deixar a bola passar vale 1
 * ponto do Sinclair. Primeiro a 10
 * vence a partida. O/P lados, A/Z
 * sobe/desce (profundidade); joystick 1
 * com I/Q/Y/1 e fogo (Q = baixo). No
 * titulo, A sobe e 2 desce a habilidade
 * 1-10, H ajuda, M comeca no teclado e
 * o fogo comeca no joystick. T volta
 * ao titulo. */
#if defined(SG6)
#define COL_BG     4
#define COL_WALL   2
#define COL_LINE   3
#define COL_TARGET 0
#define COL_BALL   1
#define COL_BAT    3
#elif defined(MONO)
#define COL_BG     1
#define COL_WALL   0
#define COL_LINE   0
#define COL_TARGET 0
#define COL_BALL   0
#define COL_BAT    0
#else
#define COL_BG     2
#define COL_WALL   0
#define COL_LINE   3
#define COL_TARGET 1
#define COL_BALL   1
#define COL_BAT    3
#endif

int game_state, score, hi_score, round_no, games;
int frame_no, level_no, skill_mode;
int player_score, cpu_score, rally_no, best_rally;
int hits_no, misses_no, serves_no, wins_no;
int ball_x, ball_y, ball_dx, ball_dy;
int bat_x, bat_y, bat_w;
int phase_no, phase_timer, end_reason, msg_id;
static int ball_cd, tone_timer, hud_dirty;
unsigned int rng_no;

static void pair(char *buf, const char *label, int value)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, value);
    scat(buf, num);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

/* caixa em coordenadas logicas 64x48 */
static void box(int lx, int ly, int lw, int lh,
                unsigned char c)
{
#ifdef SG6
    rect_el(lx, ly - 1, lw, lh, c); /* sobe 1: msg embaixo */
#else
    rect(lx * 2, ly * 4, lw * 2, lh * 4, c);
#endif
}

static void draw_court(void)
{
    int i;
    box(3, 6, 58, 39, COL_BG);
    box(2, 5, 60, 1, COL_WALL);       /* parede frontal */
    box(12, 5, 8, 1, COL_TARGET);     /* alvos */
    box(44, 5, 8, 1, COL_TARGET);
    box(2, 5, 1, 41, COL_WALL);       /* laterais */
    box(61, 5, 1, 41, COL_WALL);
    box(2, 45, 60, 1, COL_WALL);      /* fundo */
    box(3, 9, 58, 1, COL_LINE);       /* linha do tin */
    box(3, 24, 58, 1, COL_LINE);      /* linha de saque */
    for (i = 0; i < 5; i++)           /* linha central */
        box(32, 26 + i * 4, 1, 2, COL_LINE);
    /* raquete e bola */
    box(bat_x - bat_w / 2, bat_y, bat_w, 1, COL_BAT);
    box(bat_x, bat_y, 1, 1, COL_BG);
    box(ball_x - 1, ball_y, 2, 1, COL_BALL);
}

static void sync_score(void)
{
    char buf[36];
    if (score > hi_score)
        hi_score = score;
#ifdef SG6
    buf[0] = 0;
    pair(buf, "V", player_score);
    pair(buf, " S", cpu_score);
    pair(buf, " R", rally_no);
    pair(buf, " P", score);
    small_text_at(0, buf, C_TXT);
    buf[0] = 0;
    if (phase_no == 3)
        scat(buf, "PREPARE-SE");
    else if (msg_id == 1)
        scat(buf, "PONTO SEU");
    else if (msg_id == 2)
        scat(buf, "PONTO SINCLAIR");
    else if (msg_id == 3)
        scat(buf, "ALVO! +50");
    else
        pair(buf, "HAB ", skill_mode);
    small_text_at(45, buf, C_ACC);
#else
    buf[0] = 0;
    pair(buf, "VOCE ", player_score);
    pair(buf, " SINCLAIR ", cpu_score);
    small_text_at(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS ", score);
    pair(buf, " RALLY ", rally_no);
    pair(buf, " HAB ", skill_mode);
    small_text_at(11, buf, C_ACC);
    buf[0] = 0;
    if (phase_no == 3)
        scat(buf, "PREPARE-SE");
    else if (msg_id == 1)
        scat(buf, "PONTO SEU");
    else if (msg_id == 2)
        scat(buf, "PONTO DO SINCLAIR");
    else if (msg_id == 3)
        scat(buf, "ALVO! +50 PTS");
    else
        scat(buf, "OP LADOS AZ SOBE DESCE");
    small_text_at(184, buf, C_TXT);
#endif
    hud_dirty = 0;
}

/* ---------- telas ---------- */
static void draw_title_art(void)
{
    box(14, 10, 36, 1, COL_WALL);
    box(20, 10, 6, 1, COL_TARGET);
    box(38, 10, 6, 1, COL_TARGET);
    box(14, 10, 1, 12, COL_WALL);
    box(49, 10, 1, 12, COL_WALL);
    box(14, 21, 36, 1, COL_WALL);
    box(15, 13, 34, 1, COL_LINE);
    box(30, 16, 2, 1, COL_BALL);
    box(26, 19, 12, 1, COL_BAT);
    box(32, 19, 1, 1, COL_BG);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "HABILIDADE ", skill_mode);
    panel_line(9, buf, C_ACC);
}

static void draw_title(void)
{
    clear_screen();
    panel_line(0, "SQUASH", C_TXT);
    panel_line(1, "ZX81", C_ACC);
    draw_title_art();
    panel_line(6, "REBATA A BOLA", C_TXT);
    panel_line(7, "PRIMEIRO A 10", C_ACC);
    panel_line(8, "ALVO VALE PONTO", C_TXT);
    draw_title_status();
    panel_line(10, "M JOGA H AJUDA", C_TXT);
    panel_line(11, "FOGO JOYSTICK", C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[11] = {"AJUDA",
        "OP LADOS", "AZ SOBE DESCE",
        "JOYSTICK 1", "Q E BAIXO",
        "REBATIDA 10 PTS", "4 SEGUIDAS PONTO",
        "ALVO +50 E PONTO", "ERRAR PONTO DELE",
        "PRIMEIRO A 10", "T TITULO"};
    clear_screen();
    panel_lines(ls, 11, 0);
    panel_line(11, "M VOLTA", C_TXT);
}

static void draw_end(void)
{
    char buf[36];
    clear_screen();
    panel_line(1, end_reason == 1 ? "VOCE VENCEU"
                                  : "SINCLAIR VENCEU",
               C_TXT);
    draw_title_art();
    buf[0] = 0;
    pair(buf, "VOCE ", player_score);
    pair(buf, " X ", cpu_score);
    panel_line(7, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", score);
    pair(buf, " REC ", hi_score);
    panel_line(8, buf, C_TXT);
#ifndef SG6
    buf[0] = 0;
    pair(buf, "MELHOR RALLY ", best_rally);
    panel_line(9, buf, C_ACC);
#endif
#ifdef SG6
    text_at(36, "M NOVO T TITULO", C_TXT);
    text_at(39, "PREPARADO POR", C_TXT);
    text_at(42, "MARCELO COELHO", C_TXT);
    text_at(45, "SILVA", C_TXT);
#else
    panel_line(10, "M NOVO  T TITULO", C_TXT);
    small_text_at(176, "PREPARADO POR", C_TXT);
    small_text_at(184, "MARCELO COELHO SILVA", C_TXT);
#endif
}

/* ---------- preparacao ---------- */
static int ball_speed(void)
{
    if (skill_mode >= 6)
        return 3;
    return 2;
}

static int ball_every(void)
{
    int e = 3 - skill_mode / 5 - rally_no / 8;
    if (e < 1)
        e = 1;
    return e;
}

static void serve(void)
{
    serves_no++;
    ball_x = 32;
    ball_y = 20;
    ball_dy = ball_speed();
    rng_no = rng_no * 251U + 11U;
    if (rng_no & 0x100U)
        ball_dx = 1;
    else
        ball_dx = -1;
    rally_no = 0;
    ball_cd = ball_every();
    phase_no = 3;
    phase_timer = 25;
    hud_dirty = 1;
}

static void draw_field(void)
{
    clear_screen();
    draw_court();
    sync_score();
}

static void setup_game(void)
{
    games++;
    score = 0;
    player_score = 0;
    cpu_score = 0;
    hits_no = 0;
    misses_no = 0;
    best_rally = 0;
    end_reason = 0;
    msg_id = 0;
    bat_x = 32;
    bat_y = 40;
    bat_w = 11 - skill_mode / 3;
    game_state = 2;
    serve();
    draw_field();
}

static void end_match(int reason)
{
    end_reason = reason;
    if (reason == 1)
        wins_no++;
    level_no = 1 + wins_no;
    game_state = 3;
    tone_set(reason == 1 ? 60 : 420, 12, 24);
    draw_end();
}

static void check_match_end(void)
{
    if (player_score >= 10)
        end_match(1);
    else if (cpu_score >= 10)
        end_match(2);
}

/* ---------- movimento ---------- */
static void move_bat(int input)
{
    if (control_joystick_mode) {
        if (input & MOVE_LEFT)
            bat_x--;
        if (input & MOVE_RIGHT)
            bat_x++;
        if (input & MOVE_UP)
            bat_y--;
        if (input & MOVE_DOWN)
            bat_y++;
    } else {
        if (held_o)
            bat_x--;
        if (held_p)
            bat_x++;
        if (held_a)
            bat_y--;
        if (held_z)
            bat_y++;
    }
    if (bat_x < 3 + bat_w / 2)
        bat_x = 3 + bat_w / 2;
    if (bat_x > 60 - bat_w / 2)
        bat_x = 60 - bat_w / 2;
    if (bat_y < 34)
        bat_y = 34;
    if (bat_y > 43)
        bat_y = 43;
}

static void ball_step(void)
{
    int prev_y, off;
    prev_y = ball_y;
    ball_x += ball_dx;
    ball_y += ball_dy;
    if (ball_x < 4) {
        ball_x = 4;
        ball_dx = -ball_dx;
        tone_set(300, 6, 2);
    }
    if (ball_x > 59) {
        ball_x = 59;
        ball_dx = -ball_dx;
        tone_set(300, 6, 2);
    }
    if (ball_dy < 0 && ball_y <= 6) {
        /* parede frontal */
        ball_y = 6;
        ball_dy = -ball_dy;
        tone_set(200, 8, 3);
        if ((ball_x >= 12 && ball_x <= 19)
            || (ball_x >= 44 && ball_x <= 51)) {
            score += 50;
            player_score++;
            msg_id = 3;
            tone_set(80, 12, 14);
            hud_dirty = 1;
            check_match_end();
        }
        return;
    }
    if (ball_dy > 0 && prev_y < bat_y && ball_y >= bat_y) {
        off = ball_x - bat_x;
        if (off >= -bat_w / 2 && off <= bat_w / 2) {
            /* rebatida */
            ball_y = bat_y - 1;
            ball_dy = -ball_speed();
            if (off <= -3)
                ball_dx = -2;
            else if (off < 0)
                ball_dx = -1;
            else if (off == 0)
                ball_dx = 0;
            else if (off < 3)
                ball_dx = 1;
            else
                ball_dx = 2;
            hits_no++;
            rally_no++;
            if (rally_no > best_rally)
                best_rally = rally_no;
            score += 10;
            msg_id = 0;
            tone_set(140, 10, 3);
            if (rally_no % 4 == 0) {
                player_score++;
                msg_id = 1;
                tone_set(90, 12, 12);
                check_match_end();
            }
            hud_dirty = 1;
            return;
        }
    }
    if (ball_y >= 44) {
        /* deixou passar: ponto do Sinclair */
        misses_no++;
        cpu_score++;
        msg_id = 2;
        tone_set(500, 12, 16);
        hud_dirty = 1;
        if (cpu_score >= 10) {
            check_match_end();
            return;
        }
        phase_no = 1;
        phase_timer = 30;
    }
}

static void play_frame(int input)
{
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0) {
            ay_tone(0, 0, 0);
            ay_noise(16, 0);
        }
    }
    move_bat(input);
    if (phase_no != 0) {
        phase_timer--;
        if (phase_timer <= 0) {
            if (phase_no == 1)
                serve();
            else
                phase_no = 0;
            hud_dirty = 1;
        }
        draw_court();
        if (hud_dirty)
            sync_score();
        return;
    }
    ball_cd--;
    if (ball_cd <= 0) {
        ball_cd = ball_every();
        ball_step();
        if (game_state != 2)
            return;
    }
    draw_court();
    if (hud_dirty)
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
    round_no = 10601;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 3;
    level_no = 1;
    wins_no = 0;
    score = 0;
    player_score = 0;
    cpu_score = 0;
    rally_no = 0;
    best_rally = 0;
    hits_no = 0;
    misses_no = 0;
    serves_no = 0;
    phase_no = 0;
    msg_id = 0;
    end_reason = 0;
    bat_x = 32;
    bat_y = 40;
    bat_w = 10;
    ball_x = 32;
    ball_y = 20;
    ball_dx = 1;
    ball_dy = 1;
    rng_no = 12345U;
    game_state = 0;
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
                if (skill_mode > 10) skill_mode = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                skill_mode--;
                if (skill_mode < 1) skill_mode = 10;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\' || ev_char == '[')
                setup_game();
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
