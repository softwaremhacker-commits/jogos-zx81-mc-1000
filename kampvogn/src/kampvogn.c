/*
 * KAMPVOGN ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era Grounded 2
 * (Obsidian/Eidos-Montreal, Windows e Xbox
 * Series em acesso antecipado em 2025, PS5
 * em 2026), sem edicao ZX81. O substituto
 * e KAMPVOGN, de Peter Gjorup, confirmado
 * na lista de jogos do ZX81 (kampvogn =
 * tanque/blindado em dinamarques). Slug
 * "kampvogn" ausente dos 360 titulos do
 * repositorio e reservado na sequencia 91.
 * Recriacao original, sem ROM, codigo ou
 * arte copiados.
 * Adaptacoes declaradas: arena vista de
 * cima, paredes de tijolo destrutiveis e
 * de aco, ondas de tanques inimigos com
 * cota de abates, kit de reparo (+tempo e
 * escudo), escudo que absorve um impacto,
 * tempo por onda, 3 vidas, recorde, tres
 * habilidades e dois jogadores alternando
 * a cada vida perdida.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 91, conjunto ZX 81 - MC 1000.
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
    ld      (hl), 0xAA  /* pista azul CG6 */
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
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z na matriz */
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB};
    static const unsigned char mask[8] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x10};
    static const char chars[8] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', '2'};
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

int held_key[5]; /* O P A Z M */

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
    {
        int i;
        static const unsigned char latch[5] =
            {0x7F, 0xFE, 0xFD, 0xFB, 0xDF};
        static const unsigned char mask[5] =
            {0x02, 0x04, 0x01, 0x08, 0x02};
        for (i = 0; i < 5; i++)
            held_key[i] = 0;
        if (!control_joystick_mode)
            for (i = 0; i < 5; i++)
                if (scan_line(latch[i]) & mask[i])
                    held_key[i] = 1;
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

#define sfx_flag()    beep(170, 10, 3)
#define sfx_fanfare() beep(90, 10, 6)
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

/* ---------------- o jogo: KAMPVOGN ----------------
 * KAMPVOGN (Peter Gjorup), ZX81.
 * Adaptacoes no cabecalho. Arena 128x160
 * em y=20..179, celulas de parede 8x8
 * (16x20): 0 livre, 1 tijolo, 2 aco. */
#if defined(SG6)
#define COL_ARENA 4
#define COL_BRICK 2
#define COL_STEEL 1
#define COL_PLAYER 3
#define COL_OPP   1
#define COL_OPP2  2
#define COL_PICK  3
#define COL_DARK  0
#define COL_LIGHT 1
#define COL_BULLET 1
#define COL_STRIPE 2
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_ARENA 1
#define COL_BRICK 0
#define COL_STEEL 0
#define COL_PLAYER 0
#define COL_OPP   0
#define COL_OPP2  0
#define COL_PICK  0
#define COL_DARK  0
#define COL_LIGHT 1
#define COL_BULLET 0
#define COL_STRIPE 1
#else
#define COL_ARENA 0
#define COL_BRICK 3
#define COL_STEEL 1
#define COL_PLAYER 1
#define COL_OPP   3
#define COL_OPP2  2
#define COL_PICK  1
#define COL_DARK  2
#define COL_LIGHT 1
#define COL_BULLET 1
#define COL_STRIPE 0
#endif

#define MAXOPP 4
#define MAXPICK 2
#define MAXPB 2
#define MAXEB 4
#define ARENA_Y 20
#define TANK 12
/* direcoes: 0 cima, 1 direita, 2 baixo, 3 esquerda */
static const signed char dir_x[4] = {0, 1, 0, -1};
static const signed char dir_y[4] = {-1, 0, 1, 0};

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
signed char guard_dir[MAXOPP];
signed char guard_timer[MAXOPP];
signed char guard_cool[MAXOPP];
int pb_x[MAXPB], pb_y[MAXPB];
signed char pb_dir[MAXPB], pb_state[MAXPB];
int eb_x[MAXEB], eb_y[MAXEB];
signed char eb_dir[MAXEB], eb_state[MAXEB];
unsigned char wall_map[320];
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int fire_cool, invuln_no;
static unsigned int timer_deadline, spawn_deadline;
static unsigned int pick_deadline;
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;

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

static int wave_time(void)
{
    int t = 78 - skill_mode * 5 - level_no * 2;
    if (t < 45) t = 45;
    return t;
}

static int wave_quota(void)
{
    return 3 + level_no + skill_mode - 1;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9100 + level_no;
    time_left = timer_no;
    quota_no = wave_quota();
    treasure_got = dist_no;
    treasure_left = quota_no - dist_no;
    if (treasure_left < 0) treasure_left = 0;
    exit_open = dist_no >= quota_no - 1;
    exit_x = 64;
    exit_y = 24;
    target_x = 64;
    target_y = 24;
    guard_no = 0;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i]) {
            if (guard_no == 0) {
                target_x = guard_x[i];
                target_y = guard_y[i];
            }
            guard_no++;
        }
    enemy_no = guard_no;
    cell_x = player_x;
    cell_y = player_y;
    facing_no = invuln_no > 0 ? 9 : scroll_no;
    kills_no = hits_no;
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

static void draw_header(void)
{
    char buf[48];
    int code = (int)score * 3 + (int)hi_score * 11;
    int code2 = level_no * 101 + lives * 17
        + timer_no * 7 + cur_player * 1000
        + dist_no * 131 + lamp_left * 17
        + guard_no * 1009;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " A", dist_no);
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
        pair(buf, "O", level_no);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " A", dist_no);
        pair(buf, "/", quota_no);
        pair(buf, " ESC", lamp_left);
        pair(buf, " J", cur_player + 1);
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static void draw_msg(void)
{
    static const char *const msgs[10] = {
        "DESTRUA OS TANQUES!", "TANQUE ATINGIDO!",
        "INIMIGO ABATIDO! +100", "FALTA UM!",
        "SEM TEMPO!", "ESCUDO ABSORVEU!",
        "TIJOLO QUEBRADO! +10", "ONDA VENCIDA!",
        "COLISAO!", "KIT! +10T +ESCUDO"};
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
#ifdef SG6
    text_at(44, msgs[msg_id], C_ACC);
#else
    small_text_at(182, msgs[msg_id], C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_tank_at(int x, int y, int dir,
                         unsigned char body,
                         unsigned char stripe)
{
    int v = (dir == 0 || dir == 2);
    box_log(x, y, v ? 3 : 12, v ? 12 : 3, COL_DARK);
    box_log(x + (v ? 9 : 0), y + (v ? 0 : 9),
            v ? 3 : 12, v ? 12 : 3, COL_DARK);
    box_log(x + (v ? 3 : 2), y + (v ? 2 : 3),
            v ? 6 : 8, v ? 8 : 6, body);
    box_log(x + 4, y + 4, 4, 4, stripe);
    box_log(x + 5 + dir_x[dir] * 6, y + 5 + dir_y[dir] * 6,
            2, 2, COL_DARK);
    box_log(x + 5 + dir_x[dir] * 9, y + 5 + dir_y[dir] * 9,
            2, 2, COL_DARK);
}

static void draw_pick_at(int x, int y)
{
    /* kit de reparo com cruz */
    box_log(x + 1, y + 1, 8, 8, COL_PICK);
    box_log(x + 4, y + 2, 2, 6, COL_DARK);
    box_log(x + 2, y + 4, 6, 2, COL_DARK);
}

static void draw_wall_cell(int cx, int cy)
{
    unsigned char w = wall_map[(cy << 4) + cx];
    int x = cx << 3;
    int y = ARENA_Y + (cy << 3);
    box_log(x, y, 8, 8, w == 0 ? COL_ARENA :
            w == 1 ? COL_BRICK : COL_STEEL);
    if (w == 1)
        box_log(x, y + 3, 8, 1, COL_DARK);
    else if (w == 2)
        box_log(x + 3, y + 3, 2, 2, COL_DARK);
}

static void draw_walls_rect(int x, int y, int w, int h)
{
    int cx, cy, cx0, cx1, cy0, cy1;
    cx0 = x >> 3;
    cx1 = (x + w - 1) >> 3;
    cy0 = (y - ARENA_Y) >> 3;
    cy1 = (y + h - 1 - ARENA_Y) >> 3;
    if (cx1 > 15) cx1 = 15;
    if (cy1 > 19) cy1 = 19;
    for (cy = cy0; cy <= cy1; cy++)
        for (cx = cx0; cx <= cx1; cx++)
            if (wall_map[(cy << 4) + cx])
                draw_wall_cell(cx, cy);
}

static void erase_rect(int x, int y, int w, int h)
{
    box_log(x, y, w, h, COL_ARENA);
    draw_walls_rect(x, y, w, h);
}

static void erase_entities(void)
{
    int i;
    for (i = 0; i < MAXOPP; i++) {
        if (eb_state[i])
            erase_rect(eb_x[i] - 1, eb_y[i] - 1, 5, 5);
        if (i < MAXPB && pb_state[i])
            erase_rect(pb_x[i] - 1, pb_y[i] - 1, 5, 5);
        if (i < MAXPICK && treasure_state[i])
            erase_rect(treasure_x[i], treasure_y[i], 10, 10);
        if (guard_state[i])
            erase_rect(guard_x[i] - 3, guard_y[i] - 3, 18, 18);
    }
    erase_rect(player_x - 3, player_y - 3, 18, 18);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i])
            draw_pick_at(treasure_x[i], treasure_y[i]);
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            draw_tank_at(guard_x[i], guard_y[i], guard_dir[i],
                         (i & 1) ? COL_OPP2 : COL_OPP,
                         COL_STRIPE);
    if (!(invuln_no > 0 && (frame_no & 2)))
        draw_tank_at(player_x, player_y, scroll_no,
                     COL_PLAYER, COL_STRIPE);
    for (i = 0; i < MAXPB; i++)
        if (pb_state[i])
            box_log(pb_x[i], pb_y[i], 3, 3, COL_BULLET);
    for (i = 0; i < MAXEB; i++)
        if (eb_state[i])
            box_log(eb_x[i], eb_y[i], 3, 3, COL_OPP);
}

static void set_cell(int cx, int cy, int w)
{
    wall_map[(cy << 4) + cx] = (unsigned char)w;
}

static void build_walls(void)
{
    int cx, cy, s, r0, r2;
    memset(wall_map, 0, 320);
    for (cy = 0; cy < 20; cy++) {
        set_cell(0, cy, 2);
        set_cell(15, cy, 2);
        if (cy < 16) {
            set_cell(cy, 0, 2);
            set_cell(cy, 19, 2);
        }
    }
    s = (level_no - 1) & 3;
    r0 = 4 + (s & 1);
    r2 = 14 - (s & 1);
    for (cx = 2; cx <= 5; cx++)
        set_cell(cx, 9, 1);
    for (cx = 10; cx <= 13; cx++)
        set_cell(cx, 9, 1);
    for (cy = r0; cy <= r0 + 1; cy++) {
        set_cell(3, cy, 1);
        set_cell(12, cy, 1);
    }
    for (cy = r2; cy <= r2 + 1; cy++) {
        set_cell(3, cy, 1);
        set_cell(12, cy, 1);
    }
    set_cell(7, 6 + s, 2);
    set_cell(8, 13 - s, 2);
    set_cell(7, r0, 1);
    set_cell(8, r2, 1);
}

static void draw_field(void)
{
    int cx, cy;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    box_log(0, ARENA_Y, 128, 160, COL_ARENA);
    for (cy = 0; cy < 20; cy++)
        for (cx = 0; cx < 16; cx++)
            if (wall_map[(cy << 4) + cx])
                draw_wall_cell(cx, cy);
    draw_entities();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    draw_tank_at(20, 8, 1, COL_PLAYER, COL_STRIPE);
    draw_tank_at(92, 8, 3, COL_OPP, COL_STRIPE);
    box_log(56, 10, 16, 8, COL_BRICK);
    box_log(56, 13, 16, 1, COL_DARK);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[6] = {"KAMPVOGN",
        "ZX81 GJORUP", "ABATA TANQUES",
        "QUEBRE TIJOLOS", "KIT +T +ESCUDO",
        "M OU FOGO"};
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 3);
    draw_title_status();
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
        "O P A Z DIRIGE", "M ATIRA",
        "ABATE+100 TIJOLO+10",
        "ACO NAO QUEBRA",
        "KIT +10T +ESCUDO",
        "CUMPRA A COTA",
        "T TITULO"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "FIM DA BATALHA!", C_ACC);
    buf[0] = 0;
    pair(buf, "ONDA ", level_no);
    pair(buf, " VENCEU ", cross_no);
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
    if (score >= 1200)
        scat(buf, "GENERAL!");
    else if (score >= 500)
        scat(buf, "BOM COMANDANTE");
    else
        scat(buf, "OFICINA PARA VOCE");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void clear_entities(void)
{
    int i;
    for (i = 0; i < MAXOPP; i++) {
        guard_state[i] = 0;
        eb_state[i] = 0;
        if (i < MAXPICK) {
            treasure_state[i] = 0;
            pb_state[i] = 0;
        }
    }
}

static void start_sector(int fresh)
{
    phase_no = 1;
    if (fresh) {
        dist_no = 0;
        lamp_left = 1;
    }
    timer_no = wave_time();
    timer_deadline = ticks + 368U;
    spawn_deadline = ticks + 60U;
    pick_deadline = ticks + 2200U;
    fire_cool = 0;
    invuln_no = fresh ? 30 : 60;
    player_x = 58;
    player_y = 156;
    scroll_no = 0;
    speed_no = 2;
    build_walls();
    clear_entities();
    msg_id = 0;
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void respawn(void)
{
    start_sector(0);
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(91031 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    reveal_no = 0;
    clues_no = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    {
        int i;
        for (i = 0; i < 2; i++) {
            p_score[i] = 0;
            p_lives[i] = 3;
            p_level[i] = 1;
            p_treas[i] = 0;
        }
    }
    start_sector(1);
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_treas[cur_player] = dist_no;
}

static void load_player(int p)
{
    cur_player = p;
    score = (unsigned int)p_score[p];
    lives = p_lives[p];
    level_no = p_level[p];
    start_sector(1);
    dist_no = p_treas[p];
    sync_score();
    draw_field();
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
    box_log(player_x, player_y + 2, 12, 3, COL_PICK);
    box_log(player_x, player_y + 5, 12, 3, COL_BRICK);
    box_log(player_x, player_y + 8, 12, 3, COL_PICK);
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

static int overlap(int ax, int ay, int bx, int by,
                   int dx, int dy)
{
    int ddx = ax - bx;
    int ddy = ay - by;
    if (ddx < 0) ddx = -ddx;
    if (ddy < 0) ddy = -ddy;
    if (ddx < dx && ddy < dy)
        return 1;
    return 0;
}

static int point_wall(int x, int y)
{
    if (x < 0 || x > 127 || y < ARENA_Y || y > 179)
        return 2;
    return wall_map[(((y - ARENA_Y) >> 3) << 4) + (x >> 3)];
}

/* tanque 12x12 livre de parede em (x,y)? */
static int tank_free(int x, int y)
{
    int dx, dy;
    if (x < 8 || x > 108 || y < ARENA_Y + 8 || y > 160)
        return 0;
    for (dy = 0; dy <= 11; dy += 5)
        for (dx = 0; dx <= 11; dx += 5)
            if (point_wall(x + dx, y + dy))
                return 0;
    return 1;
}

static void spawn_opp(void)
{
    int i, active = 0, limit, remaining;
    limit = 1 + skill_mode;
    if (limit > MAXOPP) limit = MAXOPP;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i]) active++;
    remaining = wave_quota() - dist_no - active;
    if (active >= limit || remaining <= 0) return;
    for (i = 0; i < MAXOPP; i++) {
        int g, j, busy;
        if (guard_state[i]) continue;
        g = 10 + (int)(rnd() % 3) * 48;
        busy = 0;
        for (j = 0; j < MAXOPP; j++)
            if (guard_state[j]
                && overlap(g, 30,
                           guard_x[j], guard_y[j], 16, 16))
                busy = 1;
        if (busy) return;
        guard_x[i] = g;
        guard_y[i] = 30;
        guard_dir[i] = 2;
        guard_speed[i] = skill_mode;
        guard_timer[i] = 30 + (int)(rnd() & 31);
        guard_cool[i] = 100 + (int)(rnd() & 63);
        guard_state[i] = 1;
        return;
    }
}

static void spawn_pick(void)
{
    int i, x, y;
    for (i = 0; i < MAXPICK; i++) {
        if (treasure_state[i]) continue;
        x = 12 + (int)(rnd() & 63) + (int)(rnd() & 31);
        y = 36 + (int)(rnd() & 63) + (int)(rnd() & 31);
        if (tank_free(x, y)
            && !overlap(x, y, player_x, player_y, 20, 20)) {
            treasure_x[i] = x;
            treasure_y[i] = y;
            treasure_state[i] = 1;
        }
        return;
    }
}

static void fire_player(void)
{
    int i;
    if (fire_cool > 0) return;
    for (i = 0; i < MAXPB; i++) {
        if (pb_state[i]) continue;
        pb_dir[i] = scroll_no;
        pb_x[i] = player_x + 5 + dir_x[scroll_no] * 8;
        pb_y[i] = player_y + 5 + dir_y[scroll_no] * 8;
        pb_state[i] = 1;
        fire_cool = 10;
        shots_no++;
        tone_set(170, 7, 2);
        return;
    }
}

static void fire_enemy(int i)
{
    int j;
    for (j = 0; j < MAXEB; j++) {
        if (eb_state[j]) continue;
        eb_dir[j] = guard_dir[i];
        eb_x[j] = guard_x[i] + 5 + dir_x[guard_dir[i]] * 8;
        eb_y[j] = guard_y[i] + 5 + dir_y[guard_dir[i]] * 8;
        eb_state[j] = 1;
        guard_cool[i] = 122 - skill_mode * 14
            + (int)(rnd() & 47);
        return;
    }
}

static void hurt_player(int reason)
{
    if (invuln_no > 0)
        return;
    if (lamp_left > 0) {
        lamp_left--;
        invuln_no = 90;
        set_msg(5);
        tone_set(128, 9, 5);
        header2_cache = -30000;
        draw_header();
        sync_score();
        return;
    }
    die(reason);
}

static void enemy_choose_dir(int i)
{
    int dx = player_x - guard_x[i];
    int dy = player_y - guard_y[i];
    int adx = dx < 0 ? -dx : dx;
    int ady = dy < 0 ? -dy : dy;
    if ((rnd() & 3) == 0) {
        guard_dir[i] = (int)(rnd() & 3);
        return;
    }
    if (adx > ady)
        guard_dir[i] = dx > 0 ? 1 : 3;
    else
        guard_dir[i] = dy > 0 ? 2 : 0;
}

static void play_frame(int input)
{
    int held, i, j, want_dir;
    held = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) held |= 1;
        if (input & MOVE_RIGHT) held |= 2;
        if (input & MOVE_UP) held |= 4;
        if (input & MOVE_DOWN) held |= 8;
        if (input_fire_joy) held |= 16;
    } else {
        if (held_key[0]) held |= 1;
        if (held_key[1]) held |= 2;
        if (held_key[2]) held |= 4;
        if (held_key[3]) held |= 8;
        if (held_key[4]) held |= 16;
    }
    erase_entities();
    if (fire_cool > 0) fire_cool--;
    if (invuln_no > 0) invuln_no--;
    if (held & 16)
        fire_player();
    /* direcao: ultima tecla do quadro vence
     * na ordem cima, baixo, esquerda, direita */
    want_dir = -1;
    if (held & 4) want_dir = 0;
    if (held & 8) want_dir = 2;
    if (held & 1) want_dir = 3;
    if (held & 2) want_dir = 1;
    if (want_dir >= 0) {
        int nx, ny;
        scroll_no = want_dir;
        nx = player_x + dir_x[want_dir] * 2;
        ny = player_y + dir_y[want_dir] * 2;
        if (tank_free(nx, ny)) {
            player_x = nx;
            player_y = ny;
        }
    }
    /* nascimentos */
    if ((int)(ticks - spawn_deadline) >= 0) {
        spawn_opp();
        spawn_deadline = ticks + 500U;
    }
    if ((int)(ticks - pick_deadline) >= 0) {
        spawn_pick();
        pick_deadline = ticks + 3200U;
    }
    /* inimigos: andam, viram e atiram */
    for (i = 0; i < MAXOPP; i++) {
        int nx, ny, step;
        if (!guard_state[i]) continue;
        if (guard_cool[i] > 0) guard_cool[i]--;
        if (guard_timer[i] > 0) guard_timer[i]--;
        if (guard_timer[i] == 0) {
            enemy_choose_dir(i);
            guard_timer[i] = 36 + (int)(rnd() & 31);
        }
        step = 1;
        if (skill_mode >= 3 && (frame_no & 1))
            step = 2;
        if (skill_mode == 1 && (frame_no & 1))
            step = 0;
        if (step > 0) {
            nx = guard_x[i] + dir_x[guard_dir[i]] * step;
            ny = guard_y[i] + dir_y[guard_dir[i]] * step;
            if (tank_free(nx, ny)
                && !overlap(nx, ny, player_x, player_y, 13, 13)) {
                guard_x[i] = nx;
                guard_y[i] = ny;
            } else {
                enemy_choose_dir(i);
                guard_timer[i] = 20 + (int)(rnd() & 15);
            }
        }
        /* atira se alinhado com o jogador
         * ou de vez em quando na direcao dele */
        if (guard_cool[i] == 0) {
            if (overlap(guard_x[i], guard_y[i],
                        player_x, player_y,
                        (guard_dir[i] & 1) ? 200 : 7,
                        (guard_dir[i] & 1) ? 7 : 200)
                || (rnd() & 15) == 0)
                fire_enemy(i);
            else
                guard_cool[i] = 14;
        }
        if (overlap(player_x, player_y,
                    guard_x[i], guard_y[i], 12, 12)) {
            hurt_player(8);
            if (game_state != 2) return;
        }
    }
    /* balas do jogador */
    for (i = 0; i < MAXPB; i++) {
        int w, cx, cy;
        if (!pb_state[i]) continue;
        pb_x[i] += dir_x[pb_dir[i]] * 5;
        pb_y[i] += dir_y[pb_dir[i]] * 5;
        w = point_wall(pb_x[i] + 1, pb_y[i] + 1);
        if (w) {
            if (w == 1) {
                cx = (pb_x[i] + 1) >> 3;
                cy = (pb_y[i] + 1 - ARENA_Y) >> 3;
                wall_map[(cy << 4) + cx] = 0;
                erase_rect(cx * 8, ARENA_Y + cy * 8, 8, 8);
                reveal_no++;
                score += 10;
                set_msg(6);
                tone_set(300, 7, 3);
            }
            pb_state[i] = 0;
            continue;
        }
        for (j = 0; j < MAXOPP; j++)
            if (guard_state[j]
                && overlap(pb_x[i], pb_y[i],
                           guard_x[j] + 5, guard_y[j] + 5,
                           8, 8)) {
                guard_state[j] = 0;
                pb_state[i] = 0;
                hits_no++;
                dist_no++;
                score += 100;
                ay_noise(12, 9);
                noise_on = 1;
                tone_set(500, 9, 6);
                if (dist_no >= wave_quota()) {
                    sector_done();
                    return;
                }
                set_msg(dist_no >= wave_quota() - 1 ? 3 : 2);
                header2_cache = -30000;
                break;
            }
    }
    /* balas inimigas */
    for (i = 0; i < MAXEB; i++) {
        if (!eb_state[i]) continue;
        eb_x[i] += dir_x[eb_dir[i]] * 3;
        eb_y[i] += dir_y[eb_dir[i]] * 3;
        if (point_wall(eb_x[i] + 1, eb_y[i] + 1)) {
            eb_state[i] = 0;
            continue;
        }
        if (overlap(eb_x[i], eb_y[i],
                    player_x + 5, player_y + 5, 8, 8)) {
            eb_state[i] = 0;
            hurt_player(1);
            if (game_state != 2) return;
        }
    }
    /* kit de reparo */
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i]
            && overlap(player_x, player_y,
                       treasure_x[i], treasure_y[i],
                       12, 12)) {
            treasure_state[i] = 0;
            clues_no++;
            timer_no += 10;
            if (lamp_left < 3) lamp_left++;
            score += 25;
            set_msg(9);
            tone_set(170, 8, 4);
            header2_cache = -30000;
        }
    draw_entities();
    draw_header();
    draw_msg();
    if ((int)(ticks - timer_deadline) >= 0) {
        timer_no--;
        timer_deadline += 368U;
        if (timer_no <= 0) {
            timer_no = 0;
            die(4);
            return;
        }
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
    round_no = 9101;
    skill_mode = 2;
    players_mode = 1;
    lives = 3;
    level_no = 1;
    timer_no = 66;
    lamp_left = 1;
    quota_no = 5;
    treasure_left = 5;
    speed_no = 2;
    player_x = 58;
    player_y = 156;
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
