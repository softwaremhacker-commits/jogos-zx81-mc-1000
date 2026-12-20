/*
 * GULP 2 ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * R.E.P.O. (semiwork, Windows/Steam
 * em 2025), sem edicao ZX81. O
 * substituto e GULP 2 (Campbell
 * Systems, 1982), confirmado para o
 * ZX81: clone de Pac-Man sem
 * power-ups. Slug "gulp-2" ausente
 * dos 356 titulos do repositorio
 * (gulp e gulpman sao outros) e
 * reservado na sequencia 90.
 * Recriacao original, sem ROM,
 * codigo ou arte copiados.
 * Adaptacoes declaradas: labirinto
 * proprio espelhado a cada nivel,
 * pontos de 10, fruta bonus aos 30
 * pontos, fantasmas que perseguem
 * direto e dispersam em ciclo,
 * freio na tecla
 * de fogo, bonus de tempo, vida
 * extra aos 2000, 3 vidas, recorde,
 * tres habilidades e dois jogadores
 * alternando a cada vida perdida.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 90, conjunto ZX 81 - MC 1000.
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
/* CG6: agua azul, gelo amarelo,
 * pinguim vermelho, focas verdes */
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
    ld      (hl), 0xAA  /* agua azul CG6 */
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
    ld      (hl), 0x00  /* agua preta SG6 */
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

/* ---------------- o jogo: GULP 2 ----------------
 * GULP 2 (Campbell Systems, 1982), ZX81:
 * clone de Pac-Man sem power-ups.
 * Adaptacoes declaradas no cabecalho. */
#if defined(SG6)
#define COL_WALL2 2
#define COL_FLOOR 1
#define COL_PLAYER 3
#define COL_GUARD 0
#define COL_TREAS 3
#define COL_DOOR  2
#define COL_TRAIL 2
#define COL_SKIN  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (C_BG=1), como no ZX81 */
#define COL_WALL2 0
#define COL_FLOOR 1
#define COL_PLAYER 0
#define COL_GUARD 0
#define COL_TREAS 0
#define COL_DOOR  0
#define COL_TRAIL 0
#define COL_SKIN  1
#else
#define COL_WALL2 0
#define COL_FLOOR 1
#define COL_PLAYER 3
#define COL_GUARD 0
#define COL_TREAS 3
#define COL_DOOR  0
#define COL_TRAIL 3
#define COL_SKIN  1
#endif

#define MAXGUARD 4
#define MAXTREAS 1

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
int treasure_x[MAXTREAS], treasure_y[MAXTREAS];
int treasure_state[MAXTREAS];
int guard_x[MAXGUARD], guard_y[MAXGUARD];
int guard_state[MAXGUARD];
unsigned char visited_bits[22]; /* pontos restantes */
static unsigned char wall_bits[22];
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held, start_x, start_y;
static int face_dx, face_dy, layout_no;
static int want_dx, want_dy, cur_dx, cur_dy;
static int fruit_done, extra_done, ghost_limit;
static int target_dirty;
static unsigned int timer_deadline, guard_deadline;
static unsigned int move_deadline, fruit_deadline;
static unsigned int spawn_at[MAXGUARD];
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;
static int guard_px[MAXGUARD], guard_py[MAXGUARD];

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

static int bit_get(unsigned char *bits, int cx, int cy)
{
    int i = cy * 16 + cx;
    return (bits[i >> 3] >> (i & 7)) & 1;
}

static void bit_set(unsigned char *bits, int cx, int cy,
                    int v)
{
    int i = cy * 16 + cx;
    if (v)
        bits[i >> 3] |= (unsigned char)(1 << (i & 7));
    else
        bits[i >> 3] &= (unsigned char)~(1 << (i & 7));
}

static int base_wall(int cx, int cy)
{
    if (cx <= 0 || cx >= 15 || cy <= 0 || cy >= 10)
        return 1;
    if (cy == 2 && cx >= 3 && cx <= 4)
        return 1;
    if (cy == 2 && cx >= 7 && cx <= 8)
        return 1;
    if (cy == 2 && cx >= 11 && cx <= 12)
        return 1;
    if (cy == 4 && cx == 2)
        return 1;
    if (cy == 4 && cx >= 5 && cx <= 6)
        return 1;
    if (cy == 4 && cx >= 9 && cx <= 10)
        return 1;
    if (cy == 4 && cx == 13)
        return 1;
    if (cy == 5 && cx >= 7 && cx <= 8)
        return 1;
    if (cy == 6 && cx == 2)
        return 1;
    if (cy == 6 && cx >= 5 && cx <= 6)
        return 1;
    if (cy == 6 && cx >= 9 && cx <= 10)
        return 1;
    if (cy == 6 && cx == 13)
        return 1;
    if (cy == 8 && cx >= 3 && cx <= 4)
        return 1;
    if (cy == 8 && cx >= 7 && cx <= 8)
        return 1;
    if (cy == 8 && cx >= 11 && cx <= 12)
        return 1;
    return 0;
}

static int is_wall(int cx, int cy)
{
    if (cx < 0 || cx > 15 || cy < 0 || cy > 10)
        return 1;
    return bit_get(wall_bits, cx, cy);
}

static void fill_walls(void)
{
    int cx, cy, bx, by;
    for (cy = 0; cy < 11; cy++)
        for (cx = 0; cx < 16; cx++) {
            if (layout_no == 1) {
                bx = 15 - cx; by = cy;
            } else if (layout_no == 2) {
                bx = cx; by = 10 - cy;
            } else {
                bx = cx; by = cy;
            }
            bit_set(wall_bits, cx, cy,
                    base_wall(bx, by));
        }
}

static void xform(int bx, int by, int *x, int *y)
{
    if (layout_no == 1) {
        *x = 15 - bx;
        *y = by;
    } else if (layout_no == 2) {
        *x = bx;
        *y = 10 - by;
    } else {
        *x = bx;
        *y = by;
    }
}

static int cell_px(int cx) { return cx * 8; }
static int cell_py(int cy) { return 24 + cy * 12; }

static void sync_score(void)
{
    int cx, cy, best, d;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9000 + level_no;
    time_left = timer_no;
    clues_no = reveal_no;
    treasure_left = quota_no - treasure_got;
    if (treasure_left < 0) treasure_left = 0;
    kills_no = treasure_got;
    /* alvo: ponto restante mais perto
     * (so revarre quando um ponto some,
     * para nao atrasar a leitura das teclas) */
    if (!target_dirty) {
        guard_no = 0;
        for (cx = 0; cx < MAXGUARD; cx++)
            if (guard_state[cx]) guard_no++;
        enemy_no = guard_no;
        *(volatile unsigned char *)0x0123 =
            (unsigned char)(score & 0xFF);
        *(volatile unsigned char *)0x0124 =
            (unsigned char)((score >> 8) & 0xFF);
        return;
    }
    target_dirty = 0;
    best = 999;
    target_x = cell_x;
    target_y = cell_y;
    for (cy = 0; cy < 11; cy++)
        for (cx = 0; cx < 16; cx++)
            if (bit_get(visited_bits, cx, cy)) {
                d = cx - cell_x;
                if (d < 0) d = -d;
                d += cy > cell_y ? cy - cell_y
                                 : cell_y - cy;
                if (d < best) {
                    best = d;
                    target_x = cx;
                    target_y = cy;
                }
            }
    guard_no = 0;
    for (cx = 0; cx < MAXGUARD; cx++)
        if (guard_state[cx]) guard_no++;
    enemy_no = guard_no;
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
    int code2 = level_no * 101 + lives * 17
        + timer_no * 7 + cur_player * 1000
        + treasure_got * 131 + quota_no * 13
        + guard_no * 1009;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " P", treasure_left);
        text_at(0, buf, C_TXT);
#else
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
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
        pair(buf, "N", level_no);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " PONTOS ", treasure_left);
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
        scat(buf, "FANTASMA PEGOU!");
    else if (msg_id == 2)
        scat(buf, "FRUTA! BONUS");
    else if (msg_id == 3)
        scat(buf, "FRUTA APARECEU!");
    else if (msg_id == 4)
        scat(buf, "VIDA EXTRA!");
    else if (msg_id == 5)
        scat(buf, "FREIO!");
    else if (msg_id == 6)
        scat(buf, "DISPERSAO!");
    else if (msg_id == 7)
        scat(buf, "NOVO LABIRINTO!");
    else if (msg_id == 8)
        scat(buf, "PERSEGUICAO!");
    else
        scat(buf, "COMA OS PONTOS");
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

static void erase_box(int x, int y, int w, int h)
{
    box_log(x, y, w, h, C_BG);
}

static void draw_fruit_at(int x, int y)
{
    /* cereja: duas frutas e cabinho */
    box_log(x + 1, y + 7, 3, 3, COL_TREAS);
    box_log(x + 5, y + 6, 3, 3, COL_TREAS);
    box_log(x + 4, y + 2, 1, 5, COL_DOOR);
    box_log(x + 5, y + 1, 3, 1, COL_DOOR);
}

static void cell_fill(int cx, int cy, unsigned char c)
{
#ifdef SG6
    rect_el(cx * 4, 6 + cy * 3, 4, 3, c);
#else
    unsigned char *ptr =
        (unsigned char *)(0x8000 + (24 + cy * 12) * 32
                          + cx * 2);
    unsigned char pat;
    int r;
#ifdef MONO
    pat = c ? 0xFF : 0x00;
#else
    pat = (unsigned char)((c << 6) | (c << 4)
                          | (c << 2) | c);
#endif
    for (r = 0; r < 12; r++) {
        ptr[0] = pat;
        ptr[1] = pat;
        ptr += 32;
    }
#endif
}

static void draw_cell(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    cell_fill(cx, cy, C_BG);
    if (is_wall(cx, cy)) {
        cell_fill(cx, cy, COL_WALL2);
#ifndef SG6
#ifndef MONO
        box_log(x + 1, y + 3, 2, 1, COL_FLOOR);
        box_log(x + 5, y + 7, 2, 1, COL_FLOOR);
#endif
#endif
        return;
    }
#ifdef MONO
    {
        /* chao branco com borda preta, direto
         * na VRAM (entidades pretas sobre
         * fundo branco, como no ZX81) */
        unsigned char *ptr =
            (unsigned char *)(0x8000
                              + (24 + cy * 12) * 32
                              + cx * 2);
        int r;
        for (r = 0; r < 12; r++) {
            if (r == 1 || r == 10) {
                ptr[0] = 0x00;
                ptr[1] = 0x00;
            } else if (r > 1 && r < 10) {
                ptr[0] = 0x3F;
                ptr[1] = 0xFC;
            }
            ptr += 32;
        }
    }
#else
    cell_fill(cx, cy, COL_FLOOR);
#endif
    if (bit_get(visited_bits, cx, cy))
        box_log(x + 3, y + 5, 2, 2, COL_TRAIL);
    if (exit_open && cx == exit_x && cy == exit_y)
        draw_fruit_at(x, y);
}

static void draw_sector(void)
{
    int cx, cy;
    for (cy = 0; cy < 11; cy++)
        for (cx = 0; cx < 16; cx++)
            draw_cell(cx, cy);
}

static void draw_player_at(int x, int y)
{
    /* comilao redondo com boca na direcao */
    box_log(x + 2, y + 1, 4, 10, COL_PLAYER);
    box_log(x + 1, y + 3, 6, 6, COL_PLAYER);
    box_log(x + 3, y + 3, 1, 1, COL_SKIN);
    if (face_dx > 0)
        box_log(x + 5, y + 5, 3, 2, COL_FLOOR);
    else if (face_dx < 0)
        box_log(x, y + 5, 3, 2, COL_FLOOR);
    else if (face_dy < 0)
        box_log(x + 3, y, 2, 4, COL_FLOOR);
    else if (face_dy > 0)
        box_log(x + 3, y + 8, 2, 4, COL_FLOOR);
}

static void draw_guard_at(int x, int y)
{
    /* fantasma: cupula, olhos, saia dentada */
    box_log(x + 2, y + 1, 4, 9, COL_GUARD);
    box_log(x + 1, y + 3, 6, 7, COL_GUARD);
    box_log(x + 2, y + 4, 1, 2, COL_SKIN);
    box_log(x + 5, y + 4, 1, 2, COL_SKIN);
    box_log(x + 1, y + 10, 1, 1, COL_FLOOR);
    box_log(x + 4, y + 10, 1, 1, COL_FLOOR);
    box_log(x + 6, y + 10, 1, 1, COL_FLOOR);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAXGUARD; i++)
        if (guard_state[i])
            draw_guard_at(cell_px(guard_x[i]),
                          cell_py(guard_y[i]));
    draw_player_at(player_x, player_y);
}

static void draw_field(void)
{
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_sector();
    draw_entities();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    face_dx = 1; face_dy = 0;
    draw_player_at(8, 8);
    draw_guard_at(40, 8);
    draw_fruit_at(72, 8);
    box_log(104, 13, 3, 3, COL_TRAIL);
    box_log(112, 13, 3, 3, COL_TRAIL);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"GULP 2",
        "CAMPBELL ZX81 82", "COMA OS PONTOS",
        "SEM POWER-UPS", "FUJA FANTASMAS",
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
        "O P A Z ANDAM", "M FREIA",
        "PONTO 10 FRUTA", "FANTASMA MATA",
        "SEM POWER-UPS", "LIMPE O LABIRINTO",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "ENGOLIDO!", C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " LIMPOS ", cross_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", p_score[0]);
        pair(buf, " J2 ", p_score[1]);
    } else {
        pair(buf, "PTS ", (int)score);
        pair(buf, " REC ", (int)hi_score);
    }
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    if (score >= 2500)
        scat(buf, "MESTRE DO LABIRINTO");
    else if (score >= 1000)
        scat(buf, "BOM COMILAO");
    else
        scat(buf, "FANTASMAS VENCERAM");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void reset_dots(void)
{
    int cx, cy;
    quota_no = 0;
    for (cy = 0; cy < 11; cy++)
        for (cx = 0; cx < 16; cx++) {
            if (is_wall(cx, cy))
                bit_set(visited_bits, cx, cy, 0);
            else {
                bit_set(visited_bits, cx, cy, 1);
                quota_no++;
            }
        }
}

static void place_positions(void)
{
    int i;
    static const int bx[MAXGUARD] = {1, 14, 1, 14};
    static const int by[MAXGUARD] = {1, 1, 9, 9};
    xform(7, 9, &start_x, &start_y);
    xform(7, 6, &exit_x, &exit_y);
    treasure_x[0] = exit_x;
    treasure_y[0] = exit_y;
    cell_x = start_x;
    cell_y = start_y;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    face_dx = layout_no == 1 ? -1 : 1;
    face_dy = 0;
    want_dx = 0;
    want_dy = 0;
    cur_dx = 0;
    cur_dy = 0;
    facing_no = 0;
    for (i = 0; i < MAXGUARD; i++) {
        xform(bx[i], by[i], &guard_x[i], &guard_y[i]);
        guard_state[i] = 0;
        spawn_at[i] = ticks + 500U
            + (unsigned int)i * 1100U;
    }
    move_deadline = ticks + 200U;
    guard_deadline = ticks + 700U;
}

static void start_sector(int fresh)
{
    phase_no = 1;
    target_dirty = 1;
    layout_no = (level_no - 1) % 3;
    fill_walls();
    ghost_limit = 1 + skill_mode;
    if (level_no >= 3 && ghost_limit < MAXGUARD)
        ghost_limit++;
    if (ghost_limit > MAXGUARD)
        ghost_limit = MAXGUARD;
    if (fresh) {
        reset_dots();
        treasure_got = 0;
        fruit_done = 0;
        exit_open = 0;
        treasure_state[0] = 0;
        timer_no = 99;
    }
    timer_deadline = ticks + 368U;
    prev_held = 0;
    place_positions();
    msg_id = 0;
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void respawn(void)
{
    prev_held = 0;
    place_positions();
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(90031 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    reveal_no = 0;
    extra_done = 0;
    lamp_left = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 3; p_lives[1] = 3;
    p_level[0] = 1; p_level[1] = 1;
    p_treas[0] = 0; p_treas[1] = 0;
    start_sector(1);
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_treas[cur_player] = treasure_got;
}

static void load_player(int p)
{
    int cx, cy, left;
    cur_player = p;
    score = (unsigned int)p_score[p];
    lives = p_lives[p];
    level_no = p_level[p];
    layout_no = (level_no - 1) % 3;
    fill_walls();
    reset_dots();
    /* retoma com a mesma contagem de pontos:
     * retira os primeiros ja comidos */
    left = p_treas[p];
    treasure_got = left;
    for (cy = 0; cy < 11 && left > 0; cy++)
        for (cx = 0; cx < 16 && left > 0; cx++)
            if (bit_get(visited_bits, cx, cy)) {
                bit_set(visited_bits, cx, cy, 0);
                left--;
            }
    fruit_done = treasure_got >= 30 ? 1 : 0;
    exit_open = 0;
    treasure_state[0] = 0;
    timer_no = 99;
    start_sector(0);
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    save_player();
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(int reason)
{
    lives--;
    deaths++;
    save_player();
    game_state = 4;
    death_timer = 24;
    erase_box(player_x, player_y, 8, 12);
    box_log(player_x, player_y + 2, 8, 2, COL_TREAS);
    box_log(player_x, player_y + 7, 8, 2, COL_TREAS);
    set_msg(reason);
    sync_score();
    header2_cache = -30000;
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 20);
}

static void after_death(void)
{
    int other = 1 - cur_player;
    if (players_mode == 2 && p_lives[other] > 0)
        load_player(other);
    else if (lives > 0)
        respawn();
    else
        game_over();
}

static void sector_done(void)
{
    cross_no++;
    score += 200 + timer_no;
    level_no++;
    start_sector(1);
    set_msg(7);
    tone_set(90, 9, 8);
    sync_score();
    draw_header();
}

static int ghost_here(void)
{
    int i;
    for (i = 0; i < MAXGUARD; i++)
        if (guard_state[i] && guard_x[i] == cell_x
            && guard_y[i] == cell_y)
            return 1;
    return 0;
}

static void update_guards(void)
{
    int i, ox, oy, interval, scatter;
    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    for (i = 0; i < ghost_limit; i++) {
        if (!guard_state[i]
            && (int)(ticks - spawn_at[i]) >= 0) {
            guard_state[i] = 1;
            draw_guard_at(cell_px(guard_x[i]),
                          cell_py(guard_y[i]));
            tone_set(260, 7, 3);
            if (ghost_here()) {
                die(1);
                return;
            }
        }
    }
    if ((int)(ticks - guard_deadline) < 0) return;
    interval = 300 - skill_mode * 30 - level_no * 12;
    if (interval < 170) interval = 170;
    guard_deadline = ticks + (unsigned int)interval;
    /* ciclo: persegue, depois dispersa */
    scatter = ((ticks / 368U) % 17U) >= 12U ? 1 : 0;
    if (scatter != phase_no) {
        phase_no = scatter;
        set_msg(scatter ? 6 : 8);
    }
    for (i = 0; i < MAXGUARD; i++) {
        int best, bd, j, start_j;
        if (!guard_state[i]) continue;
        ox = guard_x[i];
        oy = guard_y[i];
        best = -1;
        bd = scatter ? -999 : 999;
        start_j = (int)(rnd() & 3U);
        for (j = 0; j < 4; j++) {
            int k = (start_j + j) & 3;
            int nx = ox + dx[k];
            int ny = oy + dy[k];
            int nd;
            if (nx < 0 || nx > 15 || ny < 0 || ny > 10)
                continue;
            if (is_wall(nx, ny))
                continue;
            nd = nx > cell_x ? nx - cell_x
                             : cell_x - nx;
            nd += ny > cell_y ? ny - cell_y
                              : cell_y - ny;
            if (nx == guard_px[i]
                && ny == guard_py[i])
                nd += scatter ? -3 : 3;
            if (scatter) {
                if (nd > bd) {
                    bd = nd;
                    best = k;
                }
            } else if (nd < bd) {
                bd = nd;
                best = k;
            }
        }
        guard_px[i] = ox;
        guard_py[i] = oy;
        if (best >= 0) {
            guard_x[i] = ox + dx[best];
            guard_y[i] = oy + dy[best];
        }
        draw_cell(ox, oy);
        draw_cell(guard_x[i], guard_y[i]);
        draw_guard_at(cell_px(guard_x[i]),
                      cell_py(guard_y[i]));
        if (guard_x[i] == cell_x
            && guard_y[i] == cell_y) {
            die(1);
            return;
        }
    }
    draw_player_at(player_x, player_y);
    sync_score();
}

static void eat_cell(void)
{
    if (bit_get(visited_bits, cell_x, cell_y)) {
        bit_set(visited_bits, cell_x, cell_y, 0);
        treasure_got++;
        if (cell_x == target_x
            && cell_y == target_y)
            target_dirty = 1;
        score += 10;
        tone_set(170, 6, 2);
        if (!fruit_done && treasure_got >= 30) {
            fruit_done = 1;
            exit_open = 1;
            treasure_state[0] = 1;
            fruit_deadline = ticks + 5520U;
            set_msg(3);
            draw_cell(exit_x, exit_y);
            draw_entities();
        }
        if (!extra_done && score >= 2000) {
            extra_done = 1;
            reveal_no++;
            lives++;
            set_msg(4);
            tone_set(90, 9, 6);
        }
    }
    if (exit_open && cell_x == exit_x
        && cell_y == exit_y) {
        exit_open = 0;
        treasure_state[0] = 0;
        hits_no++;
        score += 100 * level_no;
        set_msg(2);
        tone_set(128, 9, 5);
        header_cache = -30000;
        draw_header();
    }
    sync_score();
    if (treasure_left <= 0)
        sector_done();
}

static void step_player(void)
{
    int nx, ny, ox, oy, i;
    int prev_gx[MAXGUARD], prev_gy[MAXGUARD];
    if (want_dx != 0 || want_dy != 0) {
        if (!is_wall(cell_x + want_dx,
                     cell_y + want_dy)) {
            cur_dx = want_dx;
            cur_dy = want_dy;
        }
    }
    if (cur_dx == 0 && cur_dy == 0)
        return;
    nx = cell_x + cur_dx;
    ny = cell_y + cur_dy;
    if (is_wall(nx, ny)) {
        cur_dx = 0;
        cur_dy = 0;
        return;
    }
    for (i = 0; i < MAXGUARD; i++) {
        prev_gx[i] = guard_x[i];
        prev_gy[i] = guard_y[i];
    }
    ox = cell_x;
    oy = cell_y;
    cell_x = nx;
    cell_y = ny;
    face_dx = cur_dx;
    face_dy = cur_dy;
    facing_no = cur_dx > 0 ? 0 : cur_dx < 0 ? 1
        : cur_dy < 0 ? 2 : 3;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    draw_cell(ox, oy);
    draw_cell(cell_x, cell_y);
    for (i = 0; i < MAXGUARD; i++)
        if (guard_state[i]
            && ((guard_x[i] == ox && guard_y[i] == oy)
                || (guard_x[i] == cell_x
                    && guard_y[i] == cell_y)))
            draw_guard_at(cell_px(guard_x[i]),
                          cell_py(guard_y[i]));
    draw_player_at(player_x, player_y);
    /* encostou ou cruzou com um fantasma */
    for (i = 0; i < MAXGUARD; i++)
        if (guard_state[i]
            && guard_x[i] == cell_x
            && guard_y[i] == cell_y) {
            die(1);
            return;
        }
    (void)prev_gx;
    (void)prev_gy;
    eat_cell();
}

static void play_frame(int input)
{
    int held, edge, interval;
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
    if (held & 1) { want_dx = -1; want_dy = 0; }
    else if (held & 2) { want_dx = 1; want_dy = 0; }
    else if (held & 4) { want_dx = 0; want_dy = -1; }
    else if (held & 8) { want_dx = 0; want_dy = 1; }
    if (edge & 16) {
        want_dx = 0;
        want_dy = 0;
        cur_dx = 0;
        cur_dy = 0;
        shots_no++;
        set_msg(5);
        tone_set(500, 6, 2);
    }
    if ((int)(ticks - move_deadline) >= 0) {
        interval = 125 - skill_mode * 12;
        if (interval < 80) interval = 80;
        move_deadline = ticks + (unsigned int)interval;
        step_player();
        if (game_state != 2)
            return;
    }
    update_guards();
    if (game_state != 2)
        return;
    if (exit_open
        && (int)(ticks - fruit_deadline) >= 0) {
        exit_open = 0;
        treasure_state[0] = 0;
        draw_cell(exit_x, exit_y);
        draw_entities();
    }
    if ((int)(ticks - timer_deadline) >= 0) {
        if (timer_no > 0)
            timer_no--;
        timer_deadline += 368U;
        header2_cache = -30000;
        draw_header();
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
    round_no = 9001;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 99;
    reveal_no = 0;
    lamp_left = 0;
    phase_no = 1;
    kills_no = 0;
    quota_no = 100;
    treasure_left = 100;
    layout_no = 0;
    exit_x = 7;
    exit_y = 6;
    cell_x = 7;
    cell_y = 9;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    treasure_x[0] = 7;
    treasure_y[0] = 6;
    face_dx = 1;
    face_dy = 0;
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
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == 'T'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else
                play_frame(input);
        } else if (game_state == 4) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else {
                death_timer--;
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
                if (death_timer <= 0)
                    after_death();
            }
        }
        frame_wait();
    }
    return 0;
}
