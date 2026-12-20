/*
 * PANIQUE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * THE ELDER SCROLLS VI, sem edicao
 * ZX81. O substituto sugerido,
 * DIGGER DAN (Ocean, 1983), tambem
 * nao tem edicao ZX81 confirmada nas
 * descricoes publicas: e jogo do
 * ZX Spectrum 16K (Ocean Software,
 * Oxygen Software). O substituto
 * final e PANIQUE, com edicao ZX81
 * confirmada: ERE Informatique,
 * 1983, ZX81 16K (tambem houve
 * versao ZX Spectrum), do genero
 * Panic: plataformas e escadas,
 * cavar buracos, prender monstros
 * e derruba-los com a pa, com
 * oxigenio caindo. Titulo e slug
 * panique conferidos com grep -i
 * contra as pastas do repositorio
 * (430 titulos) e contra o
 * CATALOGO-ZX81.md: ausentes dos
 * dois. Pasta reservada digger-dan
 * na sequencia 109, sem tocar nas
 * dos agentes paralelos. Recriacao
 * original a partir da descricao
 * publica do genero, sem ROM, codigo
 * ou arte copiados; detalhes de
 * fases, valores e ritmo sao
 * adaptacao declarada.
 * Opcoes no titulo: A dificuldade
 * FACIL/NORMAL/DIFICIL, Z oxigenio
 * extra, 2 velocidade 1-4. Teclado
 * I/Q/O/P move, M cava/tapa/acerta;
 * joystick 1 move e fogo cava, Q e
 * o baixo do joystick 1.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 109, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick.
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
    beep(per[kind], 10, kind == 3 ? 6 : 3);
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
/* ---------------- o jogo: PANIQUE ----------------
 * Plataformas e escadas: cave buracos
 * nos andares, prenda os monstros e
 * acerte-os com a pa para derruba-los
 * pelo buraco. Monstro mais forte
 * precisa cair mais andares de uma vez;
 * se escapar do buraco, fica mais forte.
 * O oxigenio cai com o tempo; garrafas
 * surgem num andar e recarregam. Tocar
 * num monstro solto ou ficar sem
 * oxigenio custa uma das 3 vidas.
 * Limpar os monstros abre o nivel
 * seguinte, com mais monstros. */
#if defined(SG6)
#define COL_BG     4
#define COL_PLAYER 1
#define COL_MON    3
#define COL_WALL   0
#define COL_LAD    2
#define COL_PICK   1
#elif defined(MONO)
#define COL_BG     1
#define COL_PLAYER 0
#define COL_MON    0
#define COL_WALL   0
#define COL_LAD    0
#define COL_PICK   0
#else
#define COL_BG     2
#define COL_PLAYER 1
#define COL_MON    3
#define COL_WALL   0
#define COL_LAD    1
#define COL_PICK   1
#endif

#define FLOORS 5
#define MAXM   8
#define MAXH   4
#define PL_W   8
#define PL_H   12
#define MON_W  8
#define MON_H  12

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

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};
/* y do topo de cada plataforma (0 = mais alto) */
static const unsigned char floor_y[FLOORS] = {
    50, 72, 94, 116, 138
};
/* escadas: [desenho][vao 0..3][2 escadas] x do centro */
static const unsigned char ladder_tab[4][8] = {
    {28, 96, 56, 108, 20, 76, 44, 100},
    {48, 104, 24, 84, 64, 112, 32, 92},
    {20, 72, 44, 100, 28, 96, 56, 108},
    {64, 112, 32, 92, 48, 104, 20, 76}
};
/* nascimento dos monstros: andar, x */
static const unsigned char spawn_tab[MAXM][2] = {
    {3, 104}, {1, 16}, {2, 104}, {0, 60},
    {1, 104}, {2, 16}, {0, 16}, {3, 16}
};

static int diff_opt, ammo_opt, spd_opt;
static int px, py, prev_px, prev_py, face;
static int pfloor, pstate;      /* 0 anda, 1 escada, 2 cai */
static int mx[MAXM], my[MAXM];
static int prev_mx[MAXM], prev_my[MAXM];
static int mfloor[MAXM], mstate[MAXM];
/* mstate: 0 morto, 1 anda, 2 preso, 3 escada, 4 cai */
static int mstr[MAXM], mtimer[MAXM], mdrop[MAXM];
static int mgrace[MAXM];
static int hole_x[FLOORS][MAXH];
static unsigned char hole_on[FLOORS][MAXH];
static int v_count;             /* monstros vivos */
static int ammo;                /* oxigenio */
static int o2_timer, bottle_timer;
static int pick_x, pick_y, pick_floor, pick_on;
static int prev_pick_on;
static int invuln, rng_state, prev_input, field_full;
static int field_dirty;
static int mon_timer;
static char msg_buf[20];
static char last_lines[5][20];
static int lines_valid;

static int iabs(int v) { return v < 0 ? -v : v; }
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

static int ladder_x(int gap, int k)
{
    const unsigned char *t =
        ladder_tab[(level_no - 1) & 3];
    return t[gap * 2 + k];
}

/* indice do buraco do andar perto de x, ou -1.
 * Passos simples de proposito: nada de soma
 * de comparacoes booleanas nem elemento de
 * array direto em expressao (o sccz80 ja
 * miscompilou esses padroes). */
static int hole_near(int fl, int x, int tol)
{
    int i, hx, d;
    if (fl >= FLOORS - 1)
        return -1;
    for (i = 0; i < MAXH; i++) {
        if (hole_on[fl][i]) {
            hx = hole_x[fl][i];
            d = hx - x;
            if (d < 0) d = -d;
            if (d <= tol)
                return i;
        }
    }
    return -1;
}

static int holes_in_floor(int fl)
{
    int i, n;
    n = 0;
    for (i = 0; i < MAXH; i++)
        if (hole_on[fl][i])
            n++;
    return n;
}

static void draw_platforms(void)
{
    int f, i, hx;
    for (f = 0; f < FLOORS; f++) {
        box_log(0, floor_y[f], 128, 3, COL_WALL);
        for (i = 0; i < MAXH; i++) {
            if (hole_on[f][i]) {
                hx = hole_x[f][i];
                box_log(hx - 5, floor_y[f], 10, 3,
                        COL_BG);
            }
        }
    }
}

static void draw_ladder_gap(int gap)
{
    int k, x, y0, y1, y;
    if (gap < 0 || gap >= FLOORS - 1)
        return;
    y0 = floor_y[gap];
    y1 = floor_y[gap + 1];
    for (k = 0; k < 2; k++) {
        x = ladder_x(gap, k);
        box_log(x - 3, y0, 2, y1 - y0, COL_LAD);
        box_log(x + 1, y0, 2, y1 - y0, COL_LAD);
        for (y = y0 + 4; y < y1; y += 6)
            box_log(x - 3, y, 6, 2, COL_LAD);
    }
}

static void draw_ladders(void)
{
    int g;
    for (g = 0; g < FLOORS - 1; g++)
        draw_ladder_gap(g);
}

static void draw_player_at(int x, int y,
                           unsigned char c)
{
    box_log(x + 2, y, 4, 4, c);          /* cabeca */
    box_log(x + 1, y + 4, 6, 5, c);      /* tronco */
    box_log(x + 1, y + 9, 6, 3, c);      /* pernas */
    if (c != COL_BG) {
        /* pa na direcao encarada */
        if (face == 2)
            box_log(x - 3, y + 6, 4, 2, COL_LAD);
        else
            box_log(x + 7, y + 6, 4, 2, COL_LAD);
    }
}

static void draw_mon_at(int x, int y,
                        unsigned char c)
{
    box_log(x + 1, y, 6, 5, c);          /* cabeca */
    box_log(x, y + 5, 8, 4, c);          /* corpo */
    box_log(x + 1, y + 9, 6, 3, c);
    if (c != COL_BG)
        box_log(x + 2, y + 2, 4, 1, COL_BG);
}

static void sync_score(void)
{
    int i, f, best, d, traps, holes;
    if (score > hi_score)
        hi_score = score;
    round_no = 10900 + level_no;
    player_x = px;
    player_y = py;
    pfloor_no = pfloor;
    best = 9999;
    target_x = -20;
    target_y = -20;
    traps = 0;
    for (i = 0; i < MAXM; i++) {
        if (mstate[i] != 0) {
            guard_x[i] = mx[i];
            guard_y[i] = my[i];
            guard_state[i] =
                (unsigned char)mstate[i];
            d = iabs(mx[i] - px) + iabs(my[i] - py);
            if (d < best) {
                best = d;
                target_x = mx[i];
                target_y = my[i];
            }
            if (mstate[i] == 2)
                traps++;
        }
    }
    trapped_no = traps;
    holes = 0;
    exit_x = -20;
    exit_y = -20;
    for (f = 0; f < FLOORS; f++) {
        for (i = 0; i < MAXH; i++) {
            if (hole_on[f][i]) {
                int hx;
                hx = hole_x[f][i];
                holes++;
                exit_x = hx;
                exit_y = floor_y[f];
            }
        }
    }
    holes_no = holes;
    dist_no = best > 9000 ? -1 : best;
    time_left = ammo;
    timer_no = ammo;
    lamp_left = spd_opt + 1;
    bullet_no = ammo;
    quota_no = v_count;
    enemy_no = v_count;
    guard_no = v_count;
    alien_no = digs_no;
    bomb_no = deaths;
    treasure_left = pick_on;
    treasure_got = bottle_no;
    speed_no = holes;
    phase_no = traps;
    exit_open = v_count == 0 ? 1 : 0;
    facing_no = face;
    invuln_no = invuln;
    treasure_x[0] = pick_on ? pick_x : -20;
    treasure_y[0] = pick_on ? pick_y : -20;
    treasure_state[0] =
        (unsigned char)(pick_on ? 1 : 0);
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

static int hud_key_a, hud_key_b;
static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score * 131 + level_no * 17 + lives;
    kb = v_count * 1000 + (ammo / 5) * 10 + msg_id;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " NIV", level_no);
    pair(buf, " VID", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MON", v_count);
    pair(buf, " O2 ", ammo);
    pair(buf, " BUR", holes_no);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 9, msg_buf, C_TXT);
    else
        draw_line_cached(2, 9, "CAVE E PRENDA",
                         C_TXT);
    buf[0] = 0;
    scat(buf, mode_tab[diff_opt]);
    pair(buf, " REC", (int)hi_score);
    draw_line_cached(3, 10, buf, C_ACC);
    lines_valid = 1;
}

static void draw_entities(void)
{
    int i;
    if (pick_on)
        box_log(pick_x, pick_y, 5, 8, COL_PICK);
    for (i = 0; i < MAXM; i++)
        if (mstate[i] != 0)
            draw_mon_at(mx[i], my[i], COL_MON);
    draw_player_at(px, py, COL_PLAYER);
}

static void remember_prev(void)
{
    int i;
    prev_px = px;
    prev_py = py;
    for (i = 0; i < MAXM; i++) {
        if (mstate[i] != 0) {
            prev_mx[i] = mx[i];
            prev_my[i] = my[i];
        } else
            prev_mx[i] = -20;
    }
    prev_pick_on = pick_on;
}

static void draw_field_full(void)
{
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    draw_ladders();
    draw_platforms();
    draw_entities();
    remember_prev();
    lines_valid = 0;
    field_full = 0;
    field_dirty = 0;
    draw_hud();
    sync_score();
}

static void draw_platform_seg(int x, int w, int yfeet)
{
    int f, i, hx;
    if (x < 0) x = 0;
    for (f = 0; f < FLOORS; f++) {
        if (iabs(floor_y[f] - yfeet) > 4)
            continue;
        box_log(x, floor_y[f], w, 3, COL_WALL);
        for (i = 0; i < MAXH; i++) {
            if (hole_on[f][i]) {
                hx = hole_x[f][i];
                if (hx + 5 > x && hx - 5 < x + w)
                    box_log(hx - 5, floor_y[f],
                            10, 3, COL_BG);
            }
        }
    }
}

static void draw_field(void)
{
    int i, climbing;
    if (field_full) {
        draw_field_full();
        return;
    }
    /* desenho incremental: apaga so as
     * entidades na posicao anterior e repinta
     * o trecho de plataforma atingido;
     * escadas/plataformas inteiras so quando
     * um buraco muda ou alguem esta nelas */
    box_log(prev_px - 3, prev_py, 14, PL_H, COL_BG);
    for (i = 0; i < MAXM; i++)
        if (prev_mx[i] >= 0)
            box_log(prev_mx[i], prev_my[i],
                    MON_W, MON_H, COL_BG);
    if (prev_pick_on)
        box_log(pick_x, pick_y, 5, 8, COL_BG);
    climbing = pstate == 1;
    if (field_dirty) {
        draw_ladders();
        draw_platforms();
        field_dirty = 0;
    } else {
        if (climbing) {
            draw_ladder_gap(pfloor - 1);
            draw_ladder_gap(pfloor);
        }
        for (i = 0; i < MAXM; i++)
            if (mstate[i] == 3) {
                draw_ladder_gap(mfloor[i] - 1);
                draw_ladder_gap(mfloor[i]);
            }
        draw_platform_seg(prev_px - 4, 16,
                          prev_py + PL_H);
        for (i = 0; i < MAXM; i++)
            if (prev_mx[i] >= 0)
                draw_platform_seg(prev_mx[i] - 2,
                                  12,
                                  prev_my[i] + MON_H);
    }
    draw_entities();
    remember_prev();
    draw_hud();
    sync_score();
}

static void draw_scene_title(void)
{
    box_log(0, 0, 128, 80, COL_BG);
    box_log(0, 52, 128, 3, COL_WALL);
    box_log(0, 74, 128, 3, COL_WALL);
    box_log(92, 52, 2, 22, COL_LAD);
    box_log(96, 52, 2, 22, COL_LAD);
    box_log(58, 74, 10, 3, COL_BG);
    face = 3;
    draw_player_at(44, 62, COL_PLAYER);
    draw_mon_at(66, 68, COL_MON);
    draw_mon_at(100, 40, COL_MON);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "PANIQUE", "ZX81 16K 1983",
        "M TECLADO", "FOGO JOYSTICK"};
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 4, 5);
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, mode_tab[diff_opt]);
    panel_line(9, buf, C_ACC);
    buf[0] = 0;
    scat(buf, ammo_opt ? "Z O2 EXTRA"
                       : "Z O2 NORMAL");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[6] = {"AJUDA",
        "CAVE BURACOS",
        "PRENDA MONSTROS",
        "IQOP M CAVA",
        "M ACERTA PRESO",
        "ENTER PAUSA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 6, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " FASES ", kills_no);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void setup_level(void)
{
    int i, f, n, s;
    for (f = 0; f < FLOORS; f++)
        for (i = 0; i < MAXH; i++)
            hole_on[f][i] = 0;
    n = 2 + level_no + diff_opt;
    if (n > MAXM) n = MAXM;
    v_count = 0;
    for (i = 0; i < MAXM; i++) {
        prev_mx[i] = -20;
        if (i < n) {
            mstate[i] = 1;
            mfloor[i] = spawn_tab[i][0];
            mx[i] = spawn_tab[i][1];
            my[i] = floor_y[mfloor[i]] - MON_H;
            s = 1;
            if (i + level_no - 1 >= 4) s = 2;
            if (i + level_no - 1 >= 7) s = 3;
            mstr[i] = s;
            mtimer[i] = 0;
            mdrop[i] = 0;
            mgrace[i] = 0;
            v_count++;
            spawn_no++;
        } else
            mstate[i] = 0;
    }
    px = 36;
    pfloor = 3;
    pstate = 0;
    py = floor_y[pfloor] - PL_H;
    face = 3;
    ammo = 180 + (ammo_opt ? 60 : 0);
    o2_timer = 0;
    pick_on = 0;
    prev_pick_on = 0;
    bottle_timer = 75;
    mon_timer = 0;
    invuln = 20;
    field_full = 1;
    set_msg("CAVE E PRENDA");
    game_state = 2;
    prev_input = read_input();
    draw_field();
}

static void setup_game(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    digs_no = 0;
    bonks_no = 0;
    bottle_no = 0;
    spawn_no = 0;
    rng_state = 12345 + frame_no * 37;
    games++;
    setup_level();
}

static void game_over(void)
{
    game_state = 5;
    sync_score();
    draw_game_over();
}

static void add_score(int pts)
{
    score += (unsigned int)pts;
    if (score > hi_score)
        hi_score = score;
}

static void level_cleared(void)
{
    kills_no++;
    add_score(100 + ammo);
    set_msg("FASE LIMPA");
    draw_field();
    sfx_fanfare();
    level_no++;
    setup_level();
    draw_field();
}

static void lose_life(int reason)
{
    deaths++;
    end_reason = reason;
    set_msg(reason == 2 ? "SEM O2" : "PEGOU");
    draw_field();
    sfx_boom();
    lives--;
    if (lives <= 0) {
        game_over();
        return;
    }
    px = 36;
    pfloor = 3;
    pstate = 0;
    py = floor_y[pfloor] - PL_H;
    invuln = 25;
    if (ammo < 90) ammo = 90;
    field_full = 1;
    draw_field();
}

/* M/fogo: acerta preso perto, tapa buraco
 * perto, senao cava na frente. */
static void try_action(void)
{
    int i, hx, d, slot;
    for (i = 0; i < MAXM; i++) {
        if (mstate[i] == 2 && mfloor[i] == pfloor) {
            d = mx[i] - px;
            if (d < 0) d = -d;
            if (d <= 24) {
                slot = hole_near(pfloor, mx[i], 6);
                if (slot >= 0) {
                    hole_on[pfloor][slot] = 0;
                    field_dirty = 1;
                }
                mstate[i] = 4;
                mdrop[i] = 0;
                bonks_no++;
                shots_no++;
                set_msg("ACERTOU");
                sfx_flag();
                return;
            }
        }
    }
    slot = hole_near(pfloor, px, 16);
    if (slot >= 0) {
        hole_on[pfloor][slot] = 0;
        field_dirty = 1;
        shots_no++;
        sfx_ok();
        return;
    }
    if (pfloor >= FLOORS - 1
        || holes_in_floor(pfloor) >= 3) {
        set_msg("CHEGA");
        sfx_bad();
        return;
    }
    hx = px + (face == 3 ? 14 : -6);
    if (hx < 8) hx = 8;
    if (hx > 116) hx = 116;
    if (hole_near(pfloor, hx, 10) >= 0) {
        sfx_bad();
        return;
    }
    for (i = 0; i < MAXH; i++) {
        if (!hole_on[pfloor][i]) {
            hole_on[pfloor][i] = 1;
            hole_x[pfloor][i] = hx;
            field_dirty = 1;
            digs_no++;
            shots_no++;
            set_msg("CAVADO");
            sfx_ok();
            return;
        }
    }
}

static int on_ladder_gap(int gap, int cx)
{
    int k, x, d;
    for (k = 0; k < 2; k++) {
        x = ladder_x(gap, k);
        d = x - cx;
        if (d < 0) d = -d;
        if (d <= 6)
            return x;
    }
    return -1;
}

static void move_player(int input, int edge)
{
    int sp, cx, lx, slot;
    sp = spd_opt + 1;
    cx = px + 4;
    if (pstate == 2) {          /* caindo */
        py += 3;
        if (py >= floor_y[pfloor + 1] - PL_H) {
            pfloor++;
            py = floor_y[pfloor] - PL_H;
            slot = hole_near(pfloor, px + 4, 5);
            if (slot < 0)
                pstate = 0;
        }
        return;
    }
    if (pstate == 1) {          /* na escada */
        if (input & MOVE_UP) py -= 3;
        if (input & MOVE_DOWN) py += 3;
        if (py <= floor_y[pfloor - 1] - PL_H) {
            pfloor--;
            py = floor_y[pfloor] - PL_H;
            pstate = 0;
        } else if (py >= floor_y[pfloor] - PL_H) {
            py = floor_y[pfloor] - PL_H;
            pstate = 0;
        }
        return;
    }
    if (input & MOVE_LEFT) {
        px -= sp;
        face = 2;
    }
    if (input & MOVE_RIGHT) {
        px += sp;
        face = 3;
    }
    if (px < 2) px = 2;
    if (px > 118) px = 118;
    cx = px + 4;
    if ((input & MOVE_UP) && pfloor > 0) {
        lx = on_ladder_gap(pfloor - 1, cx);
        if (lx >= 0) {
            px = lx - 4;
            pstate = 1;
            py -= 2;
            return;
        }
    }
    if ((input & MOVE_DOWN) && pfloor < FLOORS - 1) {
        lx = on_ladder_gap(pfloor, cx);
        if (lx >= 0) {
            px = lx - 4;
            pfloor++;
            pstate = 1;
            py += 2;
            return;
        }
    }
    slot = hole_near(pfloor, px + 4, 5);
    if (slot >= 0)
        pstate = 2;
    if (edge & MOVE_FIRE)
        try_action();
}

static int near_ladder(int gap, int cx)
{
    int a, b;
    a = ladder_x(gap, 0);
    b = ladder_x(gap, 1);
    if (iabs(cx - b) < iabs(cx - a))
        return b;
    return a;
}

static void move_monsters(void)
{
    int i, period, goal, gap, slot;
    period = 3 - diff_opt;
    mon_timer++;
    for (i = 0; i < MAXM; i++) {
        if (mstate[i] == 0)
            continue;
        if (mgrace[i] > 0)
            mgrace[i]--;
        if (mstate[i] == 2) {   /* preso */
            mtimer[i]--;
            if (mtimer[i] <= 0) {
                mstate[i] = 1;
                my[i] = floor_y[mfloor[i]] - MON_H;
                if (mstr[i] < 3)
                    mstr[i]++;
                mgrace[i] = 20;
                set_msg("ESCAPOU");
                sfx_bad();
            }
            continue;
        }
        if (mstate[i] == 4) {   /* caindo derrubado */
            my[i] += 3;
            if (my[i] >= floor_y[mfloor[i] + 1]
                         - MON_H) {
                mfloor[i]++;
                mdrop[i]++;
                my[i] = floor_y[mfloor[i]] - MON_H;
                slot = hole_near(mfloor[i],
                                 mx[i] + 4, 5);
                if (slot >= 0) {
                    hole_on[mfloor[i]][slot] = 0;
                    field_dirty = 1;
                } else if (mdrop[i] >= mstr[i]) {
                    mstate[i] = 0;
                    v_count--;
                    hits_no++;
                    add_score(100 * mstr[i]);
                    set_msg("CAIU");
                    sfx_flag();
                } else {
                    if (mstr[i] < 3)
                        mstr[i]++;
                    mstate[i] = 1;
                    mgrace[i] = 15;
                }
            }
            continue;
        }
        if (mstate[i] == 3) {   /* na escada */
            if (mtimer[i] < 0)
                my[i] -= 2;
            else
                my[i] += 2;
            if (my[i] <= floor_y[mfloor[i]] - MON_H
                && mtimer[i] < 0) {
                my[i] = floor_y[mfloor[i]] - MON_H;
                mstate[i] = 1;
            } else if (my[i] >= floor_y[mfloor[i]]
                                 - MON_H
                       && mtimer[i] > 0) {
                my[i] = floor_y[mfloor[i]] - MON_H;
                mstate[i] = 1;
            }
            continue;
        }
        /* andando: persegue o jogador */
        if (mon_timer % period != 0)
            continue;
        if (mfloor[i] > pfloor) {
            gap = mfloor[i] - 1;
            goal = near_ladder(gap, mx[i] + 4);
            if (iabs(mx[i] + 4 - goal) <= 1) {
                mx[i] = goal - 4;
                mfloor[i]--;
                mtimer[i] = -1;
                mstate[i] = 3;
                continue;
            }
        } else if (mfloor[i] < pfloor) {
            gap = mfloor[i];
            goal = near_ladder(gap, mx[i] + 4);
            if (iabs(mx[i] + 4 - goal) <= 1) {
                mx[i] = goal - 4;
                mfloor[i]++;
                mtimer[i] = 1;
                mstate[i] = 3;
                continue;
            }
        } else
            goal = px + 4;
        if (mx[i] + 4 < goal)
            mx[i]++;
        else if (mx[i] + 4 > goal)
            mx[i]--;
        if (mx[i] < 2) mx[i] = 2;
        if (mx[i] > 118) mx[i] = 118;
        if (mgrace[i] <= 0) {
            slot = hole_near(mfloor[i], mx[i] + 4, 5);
            if (slot >= 0) {
                mstate[i] = 2;
                mx[i] = hole_x[mfloor[i]][slot] - 4;
                my[i] = floor_y[mfloor[i]] - 6;
                mtimer[i] = 90 - diff_opt * 15;
                set_msg("PRESO");
                sfx_flag();
            }
        }
    }
}

static void update_oxygen(void)
{
    o2_timer++;
    if (o2_timer >= 2) {
        o2_timer = 0;
        ammo--;
    }
    if (pick_on) {
        if (pfloor == pick_floor
            && iabs(px - pick_x) < 10
            && pstate == 0) {
            pick_on = 0;
            ammo += 40;
            if (ammo > 300) ammo = 300;
            bottle_no++;
            add_score(25);
            set_msg("GARRAFA +O2");
            sfx_flag();
            bottle_timer = 125;
        }
        return;
    }
    bottle_timer--;
    if (ammo < 60 && bottle_timer > 25)
        bottle_timer = 25;
    if (bottle_timer <= 0) {
        pick_floor = pfloor;
        pick_x = px > 64 ? 12 : 108;
        pick_y = floor_y[pick_floor] - 8;
        pick_on = 1;
    }
}

static void play_frame(int input)
{
    int edge, i;
    edge = input & ~prev_input;
    prev_input = input;
    move_player(input, edge);
    move_monsters();
    if (v_count <= 0) {
        level_cleared();
        return;
    }
    update_oxygen();
    if (ammo <= 0) {
        lose_life(2);
        return;
    }
    if (invuln > 0)
        invuln--;
    else if (pstate != 2) {
        for (i = 0; i < MAXM; i++) {
            if (mstate[i] == 1
                && mfloor[i] == pfloor
                && iabs(mx[i] - px) < 7) {
                lose_life(1);
                return;
            }
        }
    }
    draw_field();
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
    round_no = 10901;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    diff_opt = 1;
    ammo_opt = 0;
    spd_opt = 1;
    px = 36;
    pfloor = 3;
    pstate = 0;
    py = 104;
    face = 3;
    v_count = 0;
    ammo = 180;
    pick_on = 0;
    invuln = 0;
    rng_state = 12345;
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
                ammo_opt = ammo_opt ? 0 : 1;
                players_mode = ammo_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                spd_opt++;
                if (spd_opt > 3) spd_opt = 0;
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
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                prev_input = read_input();
                field_full = 1;
                draw_field();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == '['
                       && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
