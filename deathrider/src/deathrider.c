/*
 * DEATHRIDER ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada em descricoes
 * publicas: Deathrider, Matt Barber,
 * 1995, ZX81 16K (lista NVG/World of
 * Spectrum zx81/snaps/death.zip e
 * catalogo Sinclair; versao Spectrum
 * 16K do mesmo autor em 2007). Titulo e
 * slug deathrider conferidos com grep -i
 * contra as pastas do repositorio (443
 * titulos) e contra o CATALOGO-ZX81.md:
 * ausentes dos dois. As descricoes
 * publicas so registram acao arcade;
 * recriacao original no espirito do
 * genero (moto pseudo-3D pela floresta,
 * atirar nos dois pilotos rivais de cada
 * setor, desviar das arvores, dia/noite),
 * sem ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: valores, vidas,
 * setores, opcoes e ritmo sao desta
 * conversao. Opcoes no titulo: A
 * dificuldade FACIL/NORMAL/DIFICIL
 * (velocidade e densidade da floresta),
 * Z comeca DIA/NOITE, 2 som do motor
 * sim/nao. Teclado O/P vira, I acelera,
 * Q freia, M atira; joystick 1 direcoes
 * e fogo (Q e o baixo do joystick 1).
 * Nao misture os controles.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 112, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick. Desenho incremental.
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
/* CG6: ceu azul, texto amarelo,
 * alien vermelho, chao verde */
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
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 */
    static const unsigned char latch[15] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD};
    static const unsigned char mask[15] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04};
    static const char chars[15] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 15; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 15; i++)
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
    if (y1 & 0x02) input |= MOVE_UP;      /* I / joystick sobe */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (control_joystick_mode) {
        if (y1 & 0x08) input |= MOVE_LEFT;   /* joystick esq ou Y */
        if (y1 & 0x10) input |= MOVE_RIGHT;  /* joystick dir ou 1 */
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
            input_fire_key = 1;
            input |= MOVE_FIRE;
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

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
}

/* som sem bloquear o jogo: o tom fica
 * ligado por alguns quadros e o laco
 * principal desliga (rebote e tijolo
 * acontecem toda hora neste jogo) */
static int sfx_left;
static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    ay_tone(0, per[kind], 10);
    sfx_left = kind == 3 ? 18 : 4;
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}

/* ---------------- o jogo: DEATHRIDER ----------------
 * Moto pseudo-3D pela floresta: acelere
 * para alcancar os dois pilotos rivais
 * do setor e atire neles (o tiro segue a
 * direcao da moto); bater numa arvore a
 * velocidade custa uma das 3 vidas.
 * Derrubar os dois alterna dia/noite e
 * avanca o setor, com floresta mais
 * densa. Valores sao adaptacao. */
#if defined(SG6)
#define COL_SKY    4
#define COL_GND    4
#define COL_TREE   0
#define COL_LEAF   0
#define COL_ENEMY  3
#define COL_ENEMY2 1
#define COL_BULLET 1
#define COL_DASH   2
#elif defined(MONO)
#define COL_SKY    1
#define COL_GND    1
#define COL_TREE   0
#define COL_LEAF   0
#define COL_ENEMY  0
#define COL_ENEMY2 0
#define COL_BULLET 0
#define COL_DASH   0
#else
#define COL_SKY    2
#define COL_GND    0
#define COL_TREE   1
#define COL_LEAF   3
#define COL_ENEMY  3
#define COL_ENEMY2 1
#define COL_BULLET 1
#define COL_DASH   3
#endif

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
int ball_dx, ball_dy;
int treasure_x[1], treasure_y[1];
unsigned char treasure_state[1];
int guard_x[8], guard_y[8];
unsigned char guard_state[8];
unsigned char guard_speed[8];
unsigned char maze_cells[8];
unsigned char defl_cells[8];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
char cur_word[12];
int word_len, errors_no, max_errors;

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};

#define NTREE 12
#define HORIZON 46
static int diff_opt, night_opt, sound_opt;
static int speed_v, sector_no, night_v;
static int tree_x[NTREE], tree_z[NTREE];
static int tree_dx[NTREE], tree_dy[NTREE];
static int tree_dw[NTREE], tree_dh[NTREE];
static unsigned char tree_drawn[NTREE];
static int enemy_x[2], enemy_z[2], enemy_dir[2];
static int enemy_dx[2], enemy_dy[2];
static int enemy_dw[2], enemy_dh[2];
static unsigned char enemy_alive[2];
static unsigned char enemy_drawn[2];
static int bullet_on, bullet_x, bullet_z;
static int bullet_dx, bullet_dy, fire_cool;
static int move_acc, invuln_v, prev_speed_bar;
static unsigned int rng_state;
static int prev_input, field_full;
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;
static int hud_key_a, hud_key_b;

static int rnd(int n)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
    if (w < 1 || h < 1)
        return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w < 1 || h < 1)
        return;
#ifdef SG6
    {
        int ew, eh;
        ew = (w + 1) >> 1;
        eh = (h + 3) >> 2;
        rect_el(x >> 1, y >> 2, ew, eh, c);
    }
#else
    rect(x, y, w, h, c);
#endif
}

static unsigned char sky_col(void)
{
#if defined(SG6) || defined(MONO)
    return COL_SKY;
#else
    return night_v ? 2 : COL_SKY;
#endif
}

static unsigned char gnd_col(void)
{
#if defined(SG6) || defined(MONO)
    return COL_GND;
#else
    return night_v ? 2 : COL_GND;
#endif
}

/* apaga caixa repondo ceu/chao */
static void erase_box(int x, int y, int w, int h)
{
    if (y < HORIZON)
        box_log(x, y, w,
                (y + h < HORIZON ? h : HORIZON - y),
                sky_col());
    if (y + h > HORIZON) {
        int gy = y < HORIZON ? HORIZON : y;
        box_log(x, gy, w, y + h - gy, gnd_col());
    }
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

static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    msg_id++;
}

static void sync_score(void)
{
    int i, best, alive;
    if (score > hi_score)
        hi_score = score;
    round_no = 11200 + sector_no;
    level_no = sector_no;
    player_y = speed_v;
    speed_no = speed_v;
    phase_no = sector_no;
    quota_no = 2;
    cell_x = night_v;
    cell_y = diff_opt;
    alive = 0;
    target_x = 0;
    target_y = 0;
    for (i = 0; i < 2; i++)
        if (enemy_alive[i]) {
            alive++;
            target_x = enemy_x[i];
            target_y = enemy_z[i];
        }
    enemy_no = alive;
    treasure_left = alive;
    bullet_no = shots_no;
    lamp_left = sound_opt;
    best = 0;
    for (i = 1; i < NTREE; i++)
        if (tree_z[i] > tree_z[best])
            best = i;
    guard_x[0] = tree_x[best];
    guard_y[0] = tree_z[best];
    guard_no = NTREE;
    dist_no = scroll_no;
    timer_no = invuln_v;
    facing_no = bullet_on;
    exit_open = alive == 0 ? 1 : 0;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void draw_line_cached(int idx, int row,
                             const char *s,
                             unsigned char c)
{
    int i, same;
    same = lines_valid;
    if (same) {
        for (i = 0; i < 20; i++) {
            if (last_lines[idx][i] != s[i]) {
                same = 0;
                break;
            }
            if (!s[i]) break;
        }
    }
    if (same) return;
    for (i = 0; i < 19 && s[i]; i++)
        last_lines[idx][i] = s[i];
    last_lines[idx][i] = 0;
    panel_line(row, s, c);
}

static void draw_hud(void)
{
    char buf[36];
    int ka, kb, alive, i;
    alive = 0;
    for (i = 0; i < 2; i++)
        if (enemy_alive[i])
            alive++;
    ka = (int)score * 131 + sector_no * 17 + lives;
    kb = speed_v * 1000 + msg_id * 10 + alive * 100
        + night_v;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " SET", sector_no);
    pair(buf, " VID", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "VEL", speed_v);
    pair(buf, " ALVOS", alive);
    scat(buf, night_v ? " NOITE" : " DIA");
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 2, msg_buf, C_TXT);
    else
        draw_line_cached(2, 2, "PEGUE OS PILOTOS",
                         C_TXT);
    lines_valid = 1;
}

/* projecao: z 10 longe .. 110 perto */
static int proj_x(int wx, int z)
{
    return 64 + (wx - player_x) * z / 40;
}
static int proj_y(int z)
{
    return HORIZON + z * 13 / 10;
}

static void draw_tree(int i)
{
    int x, yb, w, h;
    if (tree_drawn[i])
        erase_box(tree_dx[i], tree_dy[i],
                  tree_dw[i], tree_dh[i]);
    tree_drawn[i] = 0;
    x = proj_x(tree_x[i], tree_z[i]);
    yb = proj_y(tree_z[i]);
    if (tree_drawn[i]) {
        int cx = tree_dx[i] + tree_dw[i] / 2;
        int cy = tree_dy[i] + tree_dh[i] - 2;
        if (x > cx - 2 && x < cx + 2
            && yb > cy - 3 && yb < cy + 3)
            return;
    }
    w = 2 + tree_z[i] / 10;
    h = 8 + tree_z[i] / 2;
    if (x < -16 || x > 140)
        return;
    /* copa larga + tronco */
    box_log(x - w, yb - h, w * 2 + 1, h / 2,
            COL_LEAF);
    box_log(x - w / 2, yb - h / 2, w, h / 2 + 2,
            COL_TREE);
    tree_dx[i] = x - w;
    tree_dy[i] = yb - h;
    tree_dw[i] = w * 2 + 1;
    tree_dh[i] = h + 2;
    tree_drawn[i] = 1;
}

static void draw_enemy(int i)
{
    int x, yb, w, h;
    if (enemy_drawn[i])
        erase_box(enemy_dx[i], enemy_dy[i],
                  enemy_dw[i], enemy_dh[i]);
    enemy_drawn[i] = 0;
    if (!enemy_alive[i])
        return;
    x = proj_x(enemy_x[i], enemy_z[i]);
    yb = proj_y(enemy_z[i]);
    if (enemy_drawn[i]) {
        int cx = enemy_dx[i] + enemy_dw[i] / 2;
        int cy = enemy_dy[i] + enemy_dh[i] - 1;
        if (x > cx - 2 && x < cx + 2
            && yb > cy - 3 && yb < cy + 3)
            return;
    }
    w = 6 + enemy_z[i] / 5;
    h = 5 + enemy_z[i] / 6;
    if (x < -20 || x > 144)
        return;
    box_log(x - w / 2, yb - h / 2, w, h / 2,
            i ? COL_ENEMY2 : COL_ENEMY);
    box_log(x - 2, yb - h, 5, h / 2,
            i ? COL_ENEMY2 : COL_ENEMY);
    box_log(x - w / 2, yb - 2, 3, 3, COL_TREE);
    box_log(x + w / 2 - 3, yb - 2, 3, 3, COL_TREE);
    enemy_dx[i] = x - w / 2;
    enemy_dy[i] = yb - h;
    enemy_dw[i] = w;
    enemy_dh[i] = h + 1;
    enemy_drawn[i] = 1;
}

static void draw_bullet(void)
{
    int x, y;
    erase_box(bullet_dx, bullet_dy, 3, 6);
    if (!bullet_on)
        return;
    x = proj_x(bullet_x, bullet_z);
    y = proj_y(bullet_z) - 8;
    box_log(x - 1, y, 3, 6, COL_BULLET);
    bullet_dx = x - 1;
    bullet_dy = y;
}

static void draw_dash(void)
{
    int bar, i;
    /* guidao e painel fixos no rodape */
    box_log(24, 168, 80, 4, COL_DASH);
    box_log(24, 168, 4, 12, COL_DASH);
    box_log(100, 168, 4, 12, COL_DASH);
    box_log(56, 160, 16, 10, COL_DASH);
    bar = speed_v * 6;
    if (bar != prev_speed_bar) {
        erase_box(26, 182, 76, 4);
        box_log(26, 182, bar, 4, COL_BULLET);
        prev_speed_bar = bar;
    }
    for (i = 0; i < lives && i < 5; i++)
        box_log(4 + i * 6, 182, 4, 4, COL_ENEMY);
}

static void draw_field_full(void)
{
    int i;
    clear_screen();
    box_log(0, HORIZON, 128, 192 - HORIZON,
            gnd_col());
    if (sky_col() != COL_SKY || night_v)
        box_log(0, 32, 128, HORIZON - 32, sky_col());
    for (i = 0; i < NTREE; i++) {
        tree_drawn[i] = 0;
        draw_tree(i);
    }
    for (i = 0; i < 2; i++) {
        enemy_drawn[i] = 0;
        draw_enemy(i);
    }
    bullet_dx = 0;
    bullet_dy = 0;
    draw_bullet();
    prev_speed_bar = -1;
    draw_dash();
    lines_valid = 0;
    field_full = 0;
    draw_hud();
    sync_score();
}

static void spawn_trees(void)
{
    int i, dens;
    dens = 6 + diff_opt * 2 + sector_no;
    if (dens > NTREE) dens = NTREE;
    for (i = 0; i < NTREE; i++) {
        tree_z[i] = 12 + i * 8 + rnd(6);
        tree_x[i] = rnd(181) - 90;
        if (i >= dens)
            tree_z[i] = 8;
        tree_drawn[i] = 0;
    }
}

static void spawn_enemies(void)
{
    enemy_alive[0] = 1;
    enemy_alive[1] = 1;
    enemy_x[0] = player_x;
    enemy_z[0] = 55;
    enemy_dir[0] = 1;
    enemy_x[1] = player_x + 30;
    enemy_z[1] = 40;
    enemy_dir[1] = -1;
    enemy_drawn[0] = 0;
    enemy_drawn[1] = 0;
}

static void setup_sector(void)
{
    spawn_trees();
    spawn_enemies();
    bullet_on = 0;
    fire_cool = 0;
    invuln_v = 60;
    set_msg("");
    game_state = 2;
    field_full = 1;
    draw_field_full();
    prev_input = read_input();
}

static void setup_game(void)
{
    games++;
    score = 0;
    lives = 3;
    sector_no = 1;
    night_v = night_opt;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    scroll_no = 0;
    end_reason = 0;
    player_x = 0;
    speed_v = 0;
    move_acc = 0;
    rng_state = (unsigned int)(54321 + frame_no * 37);
    setup_sector();
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA  H AJUDA", "O/P VIRA M TIRA"
    };
    int i;
    clear_screen();
    panel_line(0, "DEATHRIDER", C_ACC);
    panel_line(1, "MOTO NA MATA", C_TXT);
    night_v = night_opt;
    player_x = 0;
    box_log(0, HORIZON + 16, 128, 34, gnd_col());
    for (i = 0; i < 6; i++) {
        tree_x[i] = -70 + i * 28;
        tree_z[i] = 30 + (i % 3) * 25;
        tree_drawn[i] = 0;
        draw_tree(i);
    }
    enemy_alive[0] = 1;
    enemy_x[0] = 0;
    enemy_z[0] = 60;
    enemy_drawn[0] = 0;
    draw_enemy(0);
    enemy_alive[1] = 0;
    panel_lines(ls, 2, 7);
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, mode_tab[diff_opt]);
    pair(buf, " REC", (int)hi_score);
    panel_line(9, buf, C_ACC);
    buf[0] = 0;
    scat(buf, "Z COMECA ");
    scat(buf, night_opt ? "NOITE" : "DIA");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 MOTOR ");
    scat(buf, sound_opt ? "SIM" : "NAO");
    panel_line(11, buf, C_ACC);
    sync_score();
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "ACELERE E PEGUE OS",
        "DOIS PILOTOS DO SETOR",
        "TIRO SEGUE A DIRECAO",
        "ARVORE DERRUBA A MOTO",
        "3 VIDAS DIA E NOITE",
        "I ACELERA Q FREIA",
        "ENTER PAUSA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 7, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    panel_line(0, "FIM DO JOGO", C_ACC);
    panel_line(1, "A MOTO CAIU", C_TXT);
    buf[0] = 0;
    pair(buf, "PONTOS ", (int)score);
    panel_line(4, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PILOTOS ", kills_no);
    pair(buf, " SETOR", sector_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(6, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    ay_tone(1, 0, 0);
    draw_game_over();
}

static void crash(void)
{
    deaths++;
    lives--;
    speed_v = 0;
    sfx_boom();
    if (lives <= 0) {
        game_over();
        return;
    }
    set_msg("BATEU! CUIDADO");
    spawn_trees();
    invuln_v = 120;
    draw_field_full();
}

static void sector_done(void)
{
    score += 200;
    sector_no++;
    night_v = night_v ? 0 : 1;
    sfx_fanfare();
    set_msg(night_v ? "SETOR! NOITE" : "SETOR! DIA");
    spawn_trees();
    spawn_enemies();
    invuln_v = 60;
    draw_field_full();
}

static void play_frame(int input)
{
    int i, step, steer, alive;
    steer = 0;
    if (input & MOVE_LEFT) steer = -1;
    if (input & MOVE_RIGHT) steer = 1;
    if (steer != 0 && speed_v > 0) {
        player_x += steer * (1 + speed_v / 4);
        if (player_x < -80) player_x = -80;
        if (player_x > 80) player_x = 80;
    }
    if (input & MOVE_UP) {
        if ((frame_no & 3) == 0 && speed_v < 8 + diff_opt * 2)
            speed_v++;
    }
    if (input & MOVE_DOWN) {
        if ((frame_no & 1) == 0 && speed_v > 0)
            speed_v--;
    }
    if (sound_opt)
        ay_tone(1, 300 - speed_v * 18, speed_v ? 6 : 0);
    if (invuln_v > 0)
        invuln_v--;
    if (fire_cool > 0)
        fire_cool--;
    if ((input & MOVE_FIRE) && !bullet_on
        && fire_cool == 0 && speed_v > 2) {
        bullet_on = 1;
        bullet_x = player_x;
        bullet_z = 100;
        shots_no++;
        fire_cool = 12;
        sfx_flag();
    }
    /* avanco da floresta */
    move_acc += speed_v;
    step = move_acc / 6;
    move_acc -= step * 6;
    if (step > 0) {
        scroll_no += step;
        if ((scroll_no % 40) < step && speed_v > 5)
            score += 5;
        for (i = 0; i < NTREE; i++) {
            tree_z[i] += step;
            if (tree_z[i] >= 108) {
                if (invuln_v == 0 && speed_v > 2
                    && tree_x[i] > player_x - 7
                    && tree_x[i] < player_x + 7) {
                    crash();
                    if (game_state != 2)
                        return;
                    break;
                }
                tree_z[i] = 10 + rnd(8);
                tree_x[i] = player_x + rnd(181) - 90;
            }
        }
    }
    /* pilotos rivais: fogem e serpenteiam */
    alive = 0;
    for (i = 0; i < 2; i++) {
        if (!enemy_alive[i])
            continue;
        alive++;
        if ((frame_no & 3) == 0) {
            enemy_x[i] += enemy_dir[i];
            if (enemy_x[i] > 60) enemy_dir[i] = -1;
            if (enemy_x[i] < -60) enemy_dir[i] = 1;
        }
        if ((frame_no & 7) == 0) {
            if (speed_v > 6 && enemy_z[i] < 88)
                enemy_z[i] += 2;
            if (speed_v < 5 && enemy_z[i] > 30)
                enemy_z[i] -= 2;
        }
    }
    /* tiro guiado pela direcao */
    if (bullet_on) {
        bullet_z -= 5;
        bullet_x += steer * 2;
        for (i = 0; i < 2; i++) {
            int d;
            if (!enemy_alive[i])
                continue;
            d = bullet_x - enemy_x[i];
            if (d < 0) d = -d;
            if (bullet_z <= enemy_z[i] + 5
                && bullet_z >= enemy_z[i] - 12
                && d < 9) {
                enemy_alive[i] = 0;
                bullet_on = 0;
                hits_no++;
                kills_no++;
                score += 100;
                sfx_ok();
                set_msg("PILOTO DERRUBADO");
                alive--;
                break;
            }
        }
        if (bullet_on && bullet_z < 14)
            bullet_on = 0;
    }
    if (alive == 0) {
        sector_done();
        return;
    }
    /* desenho incremental, longe p/ perto */
    for (i = 0; i < NTREE; i++)
        draw_tree(i);
    for (i = 0; i < 2; i++)
        draw_enemy(i);
    draw_bullet();
    draw_dash();
    draw_hud();
    sync_score();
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
    round_no = 11201;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    sector_no = 1;
    diff_opt = 1;
    night_opt = 0;
    sound_opt = 1;
    night_v = 0;
    player_x = 0;
    speed_v = 0;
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
    sync_score();
    lines_valid = 0;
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
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                draw_title_status();
            } else if (ev_char == 'Z') {
                night_opt = night_opt ? 0 : 1;
                players_mode = night_opt;
                night_v = night_opt;
                draw_title();
            } else if (ev_char == '2') {
                sound_opt = sound_opt ? 0 : 1;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9' || ev_char == 'Y'
                       || ev_char == '1' || ev_char == 'I'
                       || ev_char == 'Q') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_field_full();
            } else if (ev_char == 'T') {
                ay_tone(1, 0, 0);
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == '['
                && !control_joystick_mode) {
                game_state = 3;
                ay_tone(1, 0, 0);
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA",
                           C_TXT);
            } else
                play_frame(input);
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0)
                ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
