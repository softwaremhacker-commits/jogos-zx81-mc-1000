/*
 * CHAMPIONS! ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Ghost
 * of Yotei (Sucker Punch/Sony, 2025,
 * PlayStation 5), sem edicao ZX81. O
 * substituto e CHAMPIONS! (Peaksoft,
 * ZX81): gestao de futebol, treinar o
 * time da 4a divisao ate a 1a e a Copa
 * Europeia. Slug "champions" ausente
 * dos 368 titulos do repositorio e da
 * sequencia 93, reservado aqui.
 * Recriacao original, sem ROM, codigo
 * ou arte copiados.
 * Adaptacoes declaradas: 4 divisoes de
 * 8 times, temporada de 7 rodadas,
 * sobem os 2 primeiros, caem os 2
 * ultimos, campeao da 1a disputa a
 * final europeia; a cada semana uma
 * escolha (treino de ataque/defesa,
 * comprar craque ou descanso), partida
 * animada no campo, tabela, dinheiro
 * de bilheteria e premios, moral,
 * contrato de 6 temporadas, recorde,
 * tres habilidades (forca dos rivais e
 * dinheiro inicial) e dois jogadores
 * alternando as semanas do mesmo clube.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 93, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, desenho incremental,
 * Q=baixo do joystick 1, quem comeca
 * escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, placar em letras de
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
/* CG6: grama verde, faixa amarela,
 * pista azul, carro vermelho */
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
    ld      (hl), 0x00  /* gramado verde CG6 */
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
/* ---------------- o jogo: CHAMPIONS! ----------------
 * CHAMPIONS! (Peaksoft), ZX81. Adaptacoes no cabecalho. */
#if defined(SG6)
#define COL_PITCH  4
#define COL_LINE   0
#define COL_US     1
#define COL_THEM   3
#define COL_BALL   1
#define COL_DARK   4
#define COL_LIGHT  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_PITCH  1
#define COL_LINE   0
#define COL_US     0
#define COL_THEM   0
#define COL_BALL   0
#define COL_DARK   0
#define COL_LIGHT  1
#else
/* CG6: gramado verde, linhas amarelas,
 * nosso time amarelo, rival vermelho,
 * bola amarela */
#define COL_PITCH  0
#define COL_LINE   1
#define COL_US     1
#define COL_THEM   3
#define COL_BALL   1
#define COL_DARK   2
#define COL_LIGHT  1
#endif

#define MAXOPP 4
#define MAXPICK 6
#define TEAMS 8
#define WEEKS 7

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
int treasure_x[MAXPICK], treasure_y[MAXPICK];
int treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
int guard_state[MAXOPP];
int guard_speed[MAXOPP];
unsigned char maze_cells[128];
int money_no, attack_no, defense_no, morale_no;
int division_no, week_no, points_no, position_no;
int opp_idx, opp_str, tactic_no, cursor_no;
int season_no, euro_no, goals_for, goals_against;
int match_us, match_them, match_min, decisions_no;
int team_pts[TEAMS], team_gf[TEAMS], team_ga[TEAMS];
static int header_cache, header2_cache, msg_cache;
static int tone_timer, noise_on;
static int prev_held;
static unsigned int rng_state;
static int match_frame, ball_vx, ball_vy;
static int prev_bx, prev_by;
static int champ_flag;

static const char *const team_names[TEAMS] = {
    "NOS", "ALF", "BRA", "CHA",
    "DEL", "EST", "FAR", "GOL"
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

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

static int buy_cost(void)
{
    return 40 + clues_no * 20;
}

static int opp_strength(int idx)
{
    int base = 6 + level_no * 2 + (idx % 3);
    if (euro_no)
        base = 15;
    if (skill_mode == 1)
        base -= 2;
    else if (skill_mode == 3)
        base += 2;
    if (base < 3)
        base = 3;
    return base;
}

static void compute_position(void)
{
    int i, pos = 1;
    for (i = 1; i < TEAMS; i++) {
        if (team_pts[i] > team_pts[0])
            pos++;
        else if (team_pts[i] == team_pts[0]
                 && team_gf[i] - team_ga[i]
                    > team_gf[0] - team_ga[0])
            pos++;
    }
    position_no = pos;
    quota_no = 0;
    for (i = 1; i < TEAMS; i++)
        if (team_pts[i] > quota_no)
            quota_no = team_pts[i];
}

static void sync_score(void)
{
    int i;
    if (score > 9999) score = 9999;
    if (score > hi_score)
        hi_score = score;
    division_no = level_no >= 5 ? 1 : 5 - level_no;
    round_no = 9300 + level_no;
    phase_no = game_state;
    time_left = timer_no;
    treasure_got = money_no;
    treasure_left = buy_cost();
    lamp_left = morale_no;
    exit_open = euro_no;
    exit_x = 112;
    exit_y = 60;
    enemy_no = opp_str;
    guard_no = opp_str;
    facing_no = tactic_no;
    speed_no = skill_mode;
    dist_no = position_no;
    scroll_no = week_no;
    cell_x = cursor_no;
    cell_y = cursor_no;
    for (i = 0; i < TEAMS; i++)
        maze_cells[i] = (unsigned char)team_pts[i];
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
    int code = (int)score * 3 + (int)hi_score * 11
        + money_no;
    int code2 = level_no * 101 + lives * 17
        + week_no * 7 + cur_player * 1000
        + points_no * 131 + position_no;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " $", money_no);
        pair(buf, " P", points_no);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
        pair(buf, " $", money_no);
        small_text_at(2, buf, C_TXT);
#endif
    }
    if (code2 != header2_cache) {
        header2_cache = code2;
        buf[0] = 0;
#ifdef SG6
        header_cache = -30000;
        draw_header();
        return;
#else
        if (euro_no)
            scat(buf, "COPA EUROPEIA");
        else {
            pair(buf, "DIV", division_no);
            pair(buf, " SEM", week_no);
            pair(buf, " POS", position_no);
            pair(buf, " LIGA", points_no);
        }
        pair(buf, " J", cur_player + 1);
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static void draw_msg(void)
{
    char buf[40];
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
    buf[0] = 0;
    if (msg_id == 1)
        scat(buf, "GOOOL NOSSO!");
    else if (msg_id == 2)
        scat(buf, "GOL DO RIVAL!");
    else if (msg_id == 3)
        scat(buf, "SEM DINHEIRO!");
    else if (msg_id == 4)
        scat(buf, "CRAQUE CONTRATADO!");
    else if (msg_id == 5)
        scat(buf, "VITORIA!");
    else if (msg_id == 6)
        scat(buf, "DERROTA...");
    else if (msg_id == 7)
        scat(buf, "EMPATE");
    else
        scat(buf, "ESCOLHA A SEMANA");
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

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void tick_tone(void)
{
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
}

/* campo: linhas, circulo central, areas */
static void draw_pitch(void)
{
    int i;
    box_log(8, 24, 112, 2, COL_LINE);
    box_log(8, 102, 112, 2, COL_LINE);
    box_log(8, 24, 2, 80, COL_LINE);
    box_log(118, 24, 2, 80, COL_LINE);
    box_log(63, 24, 2, 80, COL_LINE);
    for (i = 0; i < 12; i++) {
        int a = i * 30;
        int cx = 64 + (a % 90 < 45 ? (a % 45) / 3 - 7
                                   : 7 - (a % 45) / 3);
        int cy = 64 + (a < 180 ? (a % 90) / 6 - 7
                               : 7 - (a % 90) / 6);
        box_log(cx, cy, 3, 3, COL_LINE);
    }
    box_log(8, 44, 16, 2, COL_LINE);
    box_log(8, 84, 16, 2, COL_LINE);
    box_log(22, 44, 2, 42, COL_LINE);
    box_log(104, 44, 16, 2, COL_LINE);
    box_log(104, 84, 16, 2, COL_LINE);
    box_log(104, 44, 2, 42, COL_LINE);
    box_log(2, 56, 6, 18, COL_LINE);
    box_log(120, 56, 6, 18, COL_LINE);
}

static void draw_player_dot(int x, int y, unsigned char c)
{
    box_log(x, y, 5, 5, c);
}

static void draw_us_dot(int x, int y)
{
    draw_player_dot(x, y, COL_US);
}

static void draw_them_dot(int x, int y)
{
    draw_player_dot(x, y, COL_THEM);
#ifdef MONO
    /* RG6: rival vazado, nosso time
     * cheio, ambos pretos sobre branco */
    box_log(x + 1, y + 1, 3, 3, COL_LIGHT);
#endif
}

static void place_players(void)
{
    int i;
    static const int ux[4] = {20, 40, 48, 56};
    static const int uy[4] = {60, 36, 84, 58};
    static const int tx[4] = {102, 84, 76, 68};
    static const int ty[4] = {60, 84, 36, 66};
    for (i = 0; i < MAXPICK; i++)
        treasure_state[i] = 0;
    for (i = 0; i < 4; i++) {
        treasure_x[i] = ux[i];
        treasure_y[i] = uy[i];
        treasure_state[i] = 1;
        guard_x[i] = tx[i];
        guard_y[i] = ty[i];
        guard_state[i] = 1;
        guard_speed[i] = 1;
    }
    player_x = 62;
    player_y = 62;
    prev_bx = player_x;
    prev_by = player_y;
    target_x = 120;
    target_y = 62;
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        draw_us_dot(treasure_x[i], treasure_y[i]);
        draw_them_dot(guard_x[i], guard_y[i]);
    }
    box_log(player_x, player_y, 4, 4, COL_BALL);
#ifdef MONO
    box_log(player_x + 1, player_y + 1, 2, 2, COL_LIGHT);
#endif
}

static void draw_scene(void)
{
    draw_pitch();
    place_players();
    draw_entities();
    /* taca */
    box_log(58, 8, 12, 8, COL_US);
    box_log(62, 16, 4, 4, COL_US);
    box_log(56, 20, 16, 2, COL_US);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"CHAMPIONS!",
        "ZX81 PEAKSOFT", "DA 4A DIVISAO",
        "ATE A EUROPA", "TREINE E COMPRE",
        "M OU FOGO"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 3);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "O P A Z ESCOLHE", "M CONFIRMA",
        "SOBEM OS 2 1OS", "CAEM OS 2 ULTIMOS",
        "CAMPEAO DA 1A", "JOGA A EUROPA",
        "CONTRATO 6 ANOS"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static const char *const opt_names[4] = {
    "TREINO ATAQUE", "TREINO DEFESA",
    "COMPRAR CRAQUE", "DESCANSO"
};

static void draw_options(void)
{
    char buf[40];
    int i;
    for (i = 0; i < 4; i++) {
        buf[0] = 0;
        scat(buf, i == cursor_no ? ">" : " ");
        scat(buf, opt_names[i]);
        if (i == 2)
            pair(buf, " $", buy_cost());
#ifdef SG6
        text_at(20 + i * 4, buf,
                i == cursor_no ? C_ACC : C_TXT);
#else
        small_text_at(112 + i * 12, buf,
                      i == cursor_no ? C_ACC : C_TXT);
#endif
    }
}

static void draw_menu(void)
{
    char buf[40];
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    compute_position();
    sync_score();
    draw_header();
#ifdef SG6
    buf[0] = 0;
    if (euro_no)
        scat(buf, "FINAL EUROPEIA");
    else {
        pair(buf, "DIV", division_no);
        pair(buf, " SEM", week_no);
        pair(buf, " POS", position_no);
    }
    text_at(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "$", money_no);
    pair(buf, " ATA", attack_no);
    pair(buf, " DEF", defense_no);
    text_at(8, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "MOR", morale_no);
    scat(buf, " ADV ");
    scat(buf, euro_no ? "EUR" : team_names[opp_idx]);
    pair(buf, " F", opp_str);
    text_at(12, buf, C_TXT);
    draw_options();
#else
    buf[0] = 0;
    pair(buf, "DINHEIRO $", money_no);
    pair(buf, " MORAL ", morale_no);
    small_text_at(24, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ATAQUE ", attack_no);
    pair(buf, " DEFESA ", defense_no);
    pair(buf, " CRAQUES ", clues_no);
    small_text_at(34, buf, C_ACC);
    buf[0] = 0;
    scat(buf, "PROXIMO: ");
    scat(buf, euro_no ? "EUROPA" : team_names[opp_idx]);
    pair(buf, " FORCA ", opp_str);
    small_text_at(44, buf, C_TXT);
    draw_pitch();
    place_players();
    draw_entities();
    draw_options();
    buf[0] = 0;
    pair(buf, "TEMPORADA ", season_no);
    pair(buf, " CONTRATO ", lives);
    pair(buf, " JOGADOR ", cur_player + 1);
    small_text_at(164, buf, C_TXT);
#endif
    draw_msg();
}

static void draw_match(void)
{
    char buf[40];
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    sync_score();
    draw_header();
    draw_pitch();
    draw_entities();
    buf[0] = 0;
    scat(buf, "NOS ");
    pair(buf, "", match_us);
    scat(buf, " X ");
    pair(buf, "", match_them);
    scat(buf, " ");
    scat(buf, euro_no ? "EUR" : team_names[opp_idx]);
    pair(buf, " ", match_min);
    scat(buf, "MIN");
#ifdef SG6
    text_at(36, buf, C_TXT);
#else
    small_text_at(112, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ATAQUE ", attack_no
         + (tactic_no == 0 ? 2 : 0));
    pair(buf, " DEFESA ", defense_no
         + (tactic_no == 1 ? 2 : 0));
    pair(buf, " RIVAL ", opp_str);
    small_text_at(124, buf, C_ACC);
#endif
    draw_msg();
}

static void draw_match_score(void)
{
    char buf[40];
    buf[0] = 0;
    scat(buf, "NOS ");
    pair(buf, "", match_us);
    scat(buf, " X ");
    pair(buf, "", match_them);
    scat(buf, " ");
    scat(buf, euro_no ? "EUR" : team_names[opp_idx]);
    pair(buf, " ", match_min);
    scat(buf, "MIN");
#ifdef SG6
    text_at(36, buf, C_TXT);
#else
    small_text_at(112, buf, C_TXT);
#endif
}

static void sorted_order(int *ord)
{
    int i, j, t;
    for (i = 0; i < TEAMS; i++)
        ord[i] = i;
    for (i = 0; i < TEAMS; i++)
        for (j = i + 1; j < TEAMS; j++) {
            int a = ord[i], b = ord[j];
            int swap = 0;
            if (team_pts[b] > team_pts[a])
                swap = 1;
            else if (team_pts[b] == team_pts[a]
                     && team_gf[b] - team_ga[b]
                        > team_gf[a] - team_ga[a])
                swap = 1;
            if (swap) {
                t = ord[i];
                ord[i] = ord[j];
                ord[j] = t;
            }
        }
}

static void draw_table(int row0)
{
    int ord[TEAMS];
    int i;
    char buf[40];
    sorted_order(ord);
    for (i = 0; i < TEAMS; i++) {
        int t = ord[i];
        buf[0] = 0;
        pair(buf, "", i + 1);
        scat(buf, " ");
        scat(buf, team_names[t]);
        pair(buf, " ", team_pts[t]);
        pair(buf, " G", team_gf[t]);
        pair(buf, "-", team_ga[t]);
#ifdef SG6
        panel_line(row0 + i, buf,
                   t == 0 ? C_ACC : C_TXT);
#else
        small_text_at(28 + (row0 + i) * 12, buf,
                      t == 0 ? C_ACC : C_TXT);
#endif
    }
}

static void draw_result(void)
{
    char buf[40];
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    sync_score();
    draw_header();
    buf[0] = 0;
    scat(buf, "NOS ");
    pair(buf, "", match_us);
    scat(buf, " X ");
    pair(buf, "", match_them);
    scat(buf, " ");
    scat(buf, euro_no ? "EUR" : team_names[opp_idx]);
    panel_line(1, buf, C_ACC);
    if (euro_no)
        panel_line(2, match_us > match_them
                   ? "CAMPEAO EUROPEU!" : "VICE EUROPEU",
                   C_TXT);
    else
        draw_table(2);
    panel_line(10, "M CONTINUA", C_TXT);
}

static void draw_season_end(void)
{
    char buf[40];
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    sync_score();
    draw_header();
    buf[0] = 0;
    pair(buf, "FIM DIV", division_no);
    pair(buf, " POS", position_no);
    panel_line(1, buf, C_ACC);
    draw_table(2);
    panel_line(10, "M CONTINUA", C_TXT);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene();
    panel_line(4, champ_flag ? "CAMPEAO EUROPEU!"
                             : "FIM DO CONTRATO!",
               C_ACC);
    buf[0] = 0;
    pair(buf, "SUBIDAS ", cross_no);
    pair(buf, " GOLS ", goals_for);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (champ_flag)
        scat(buf, "LENDA DO CLUBE!");
    else if (level_no >= 4)
        scat(buf, "QUASE LA!");
    else if (cross_no >= 1)
        scat(buf, "BOM TRABALHO");
    else
        scat(buf, "TREINE MAIS");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void reset_table(void)
{
    int i;
    for (i = 0; i < TEAMS; i++) {
        team_pts[i] = 0;
        team_gf[i] = 0;
        team_ga[i] = 0;
    }
    points_no = 0;
    position_no = 1;
}

static void setup_week(void)
{
    opp_idx = euro_no ? 0 : week_no;
    opp_str = opp_strength(opp_idx);
    cursor_no = 0;
    tactic_no = 3;
    msg_id = 0;
    game_state = 2;
    sync_score();
    draw_menu();
    sync_score();
}

static void setup_season(void)
{
    reset_table();
    week_no = 1;
    setup_week();
}

static void setup_game(void)
{
    int i;
    games++;
    rng_state = (unsigned int)(93082 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    reveal_no = 0;
    decisions_no = 0;
    clues_no = 0;
    goals_for = 0;
    goals_against = 0;
    kills_no = 0;
    lives = 6;
    season_no = 1;
    level_no = 1;
    euro_no = 0;
    champ_flag = 0;
    cur_player = 0;
    attack_no = 8;
    defense_no = 8;
    morale_no = 5;
    money_no = skill_mode == 1 ? 120
             : skill_mode == 3 ? 80 : 100;
    for (i = 0; i < MAXOPP; i++) {
        guard_state[i] = 0;
        guard_speed[i] = 1;
    }
    setup_season();
    sfx_flag();
}

static void game_over(int champ)
{
    champ_flag = champ;
    end_reason = champ ? 1 : 2;
    game_state = 5;
    if (champ)
        score += 1000;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void start_match(void)
{
    match_us = 0;
    match_them = 0;
    match_min = 0;
    timer_no = 90;
    match_frame = 0;
    ball_vx = 1;
    ball_vy = 1;
    place_players();
    game_state = 3;
    msg_id = 0;
    sync_score();
    draw_match();
}

static void finish_match(void)
{
    int i;
    goals_for += match_us;
    goals_against += match_them;
    hits_no = goals_for;
    kills_no = goals_against;
    score += (unsigned int)(match_us * 5);
    money_no += 10 + level_no * 5;
    if (match_us > match_them) {
        money_no += 15;
        morale_no++;
        score += 30;
        set_msg(5);
    } else if (match_us == match_them) {
        money_no += 7;
        score += 10;
        set_msg(7);
    } else {
        morale_no--;
        set_msg(6);
    }
    if (morale_no > 10) morale_no = 10;
    if (morale_no < 0) morale_no = 0;
    if (!euro_no) {
        team_gf[0] += match_us;
        team_ga[0] += match_them;
        team_gf[opp_idx] += match_them;
        team_ga[opp_idx] += match_us;
        if (match_us > match_them)
            team_pts[0] += 3;
        else if (match_us == match_them) {
            team_pts[0] += 1;
            team_pts[opp_idx] += 1;
        } else
            team_pts[opp_idx] += 3;
        /* outros jogos da rodada */
        for (i = 1; i < TEAMS; i++) {
            int r;
            if (i == opp_idx)
                continue;
            r = (int)(rnd() % 10);
            if (r < 4) {
                team_pts[i] += 3;
                team_gf[i] += 2;
                team_ga[i] += 1;
            } else if (r < 7) {
                team_pts[i] += 1;
                team_gf[i] += 1;
                team_ga[i] += 1;
            } else {
                team_gf[i] += 1;
                team_ga[i] += 2;
            }
        }
        points_no = team_pts[0];
        score += (unsigned int)(match_us > match_them
                                ? 20
                                : match_us == match_them
                                  ? 7 : 0);
    }
    compute_position();
    game_state = 4;
    sync_score();
    draw_result();
    tone_set(match_us >= match_them ? 128 : 500, 9, 6);
}

static void after_result(void)
{
    if (euro_no) {
        if (match_us > match_them) {
            game_over(1);
            return;
        }
        euro_no = 0;
        level_no = 4;
        season_no++;
        lives--;
        if (lives <= 0) {
            game_over(0);
            return;
        }
        setup_season();
        return;
    }
    if (players_mode == 2)
        cur_player = 1 - cur_player;
    week_no++;
    if (week_no > WEEKS) {
        compute_position();
        game_state = 6;
        sync_score();
        draw_season_end();
        return;
    }
    setup_week();
}

static void after_season(void)
{
    compute_position();
    if (level_no == 4 && position_no == 1) {
        /* campeao da 1a: final europeia */
        euro_no = 1;
        level_no = 5;
        money_no += 100;
        score += 300;
        setup_week();
        set_msg(5);
        return;
    }
    if (position_no <= 2 && level_no < 4) {
        level_no++;
        cross_no++;
        money_no += 80;
        score += 200;
        attack_no++;
        defense_no++;
    } else if (position_no >= 7 && level_no > 1) {
        level_no--;
        deaths++;
        morale_no = 3;
    }
    season_no++;
    lives--;
    if (lives <= 0) {
        game_over(0);
        return;
    }
    setup_season();
}

static void choose_option(void)
{
    decisions_no++;
    reveal_no = decisions_no;
    tactic_no = cursor_no;
    if (cursor_no == 2) {
        if (money_no < buy_cost()) {
            set_msg(3);
            tone_set(500, 9, 5);
            return;
        }
        money_no -= buy_cost();
        clues_no++;
        if (clues_no & 1)
            attack_no++;
        else
            defense_no++;
        if (attack_no > 20) attack_no = 20;
        if (defense_no > 20) defense_no = 20;
        set_msg(4);
        tone_set(128, 9, 5);
    } else if (cursor_no == 3) {
        morale_no += 2;
        if (morale_no > 10) morale_no = 10;
    }
    start_match();
}

static void menu_frame(int input)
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
    edge = held & ~prev_held;
    prev_held = held;
    if (edge & 12) {
        if (edge & 4)
            cursor_no--;
        if (edge & 8)
            cursor_no++;
        if (cursor_no < 0) cursor_no = 3;
        if (cursor_no > 3) cursor_no = 0;
        sync_score();
        draw_options();
        tone_set(300, 6, 2);
    } else if (edge & 3) {
        if (edge & 1)
            cursor_no--;
        if (edge & 2)
            cursor_no++;
        if (cursor_no < 0) cursor_no = 3;
        if (cursor_no > 3) cursor_no = 0;
        sync_score();
        draw_options();
        tone_set(300, 6, 2);
    }
    if (edge & 16)
        choose_option();
    tick_tone();
    sync_score();
}

static void match_period(void)
{
    int att = attack_no + (tactic_no == 0 ? 2 : 0)
        + (morale_no - 5) / 2;
    int def = defense_no + (tactic_no == 1 ? 2 : 0)
        + (morale_no - 5) / 2;
    int roll;
    shots_no++;
    roll = (int)(rnd() % 20);
    if (roll < 3 + att - opp_str) {
        match_us++;
        set_msg(1);
        ay_noise(10, 8);
        noise_on = 1;
        tone_set(90, 10, 8);
        player_x = 116;
        return;
    }
    roll = (int)(rnd() % 20);
    if (roll < 3 + opp_str - def) {
        match_them++;
        set_msg(2);
        tone_set(500, 10, 8);
        player_x = 12;
        return;
    }
    tone_set(220, 5, 2);
}

static void match_frame_fn(void)
{
    int i;
    match_frame++;
    /* bola anda e rebate; jogadores
     * acompanham de leve (incremental) */
    box_log(prev_bx, prev_by, 4, 4, COL_PITCH);
    if (prev_bx >= 60 && prev_bx <= 68)
        box_log(63, 24, 2, 80, COL_LINE);
    player_x += ball_vx * 2;
    player_y += ball_vy;
    if (player_x < 14 || player_x > 112)
        ball_vx = -ball_vx;
    if (player_y < 30 || player_y > 96)
        ball_vy = -ball_vy;
    if (player_x < 12) player_x = 12;
    if (player_x > 114) player_x = 114;
    if (player_y < 28) player_y = 28;
    if (player_y > 98) player_y = 98;
    for (i = 0; i < 4; i++) {
        if ((match_frame + i * 7) % 24 == 0) {
            draw_player_dot(treasure_x[i],
                            treasure_y[i], COL_PITCH);
            treasure_y[i] += (i & 1) ? 3 : -3;
            if (treasure_y[i] < 30) treasure_y[i] = 30;
            if (treasure_y[i] > 94) treasure_y[i] = 94;
            draw_us_dot(treasure_x[i], treasure_y[i]);
            draw_player_dot(guard_x[i], guard_y[i],
                            COL_PITCH);
            guard_y[i] += (i & 1) ? -3 : 3;
            if (guard_y[i] < 30) guard_y[i] = 30;
            if (guard_y[i] > 94) guard_y[i] = 94;
            draw_them_dot(guard_x[i], guard_y[i]);
        }
    }
    box_log(player_x, player_y, 4, 4, COL_BALL);
#ifdef MONO
    box_log(player_x + 1, player_y + 1, 2, 2, COL_LIGHT);
#endif
    prev_bx = player_x;
    prev_by = player_y;
    if (match_frame % 12 == 0) {
        match_min += 9;
        timer_no = 90 - match_min;
        if (timer_no < 0) timer_no = 0;
        match_period();
        draw_match_score();
        draw_header();
    }
    tick_tone();
    sync_score();
    if (match_frame >= 120)
        finish_match();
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
    round_no = 9301;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 6;
    level_no = 1;
    division_no = 4;
    week_no = 1;
    season_no = 1;
    timer_no = 90;
    money_no = 100;
    attack_no = 8;
    defense_no = 8;
    morale_no = 5;
    opp_idx = 1;
    opp_str = 6;
    position_no = 1;
    reveal_no = 0;
    lamp_left = 5;
    phase_no = 0;
    kills_no = 0;
    quota_no = 0;
    treasure_left = 40;
    treasure_got = 100;
    dist_no = 1;
    scroll_no = 1;
    player_x = 62;
    player_y = 62;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = 84;
        guard_y[i] = 60;
        guard_speed[i] = 1;
        guard_state[i] = 0;
    }
    treasure_x[0] = 40;
    treasure_y[0] = 60;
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
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode = 3 - players_mode;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                prev_held = 16;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                prev_held = 16;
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
                menu_frame(input);
        } else if (game_state == 3) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else
                match_frame_fn();
        } else if (game_state == 4) {
            tick_tone();
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else if (ev_char == 'M' || ev_char == '9'
                     || ev_char == '\\'
                     || ev_char == '[') {
                prev_held = 16;
                after_result();
            }
        } else if (game_state == 6) {
            tick_tone();
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else if (ev_char == 'M' || ev_char == '9'
                     || ev_char == '\\'
                     || ev_char == '[') {
                prev_held = 16;
                after_season();
            }
        }
        frame_wait();
    }
    return 0;
}
