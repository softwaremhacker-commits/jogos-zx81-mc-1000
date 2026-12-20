/*
 * GIN RUMMY ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era UNO,
 * mas nao se confirmou edicao ZX81:
 * buscas por Uno no ZX81 so acham o
 * jogo de cartas fisico, edicoes de
 * outras maquinas (Electron/BBC 1991,
 * ZX Spectrum) e o ZX-Uno (placa
 * FPGA). Nada nas listas NVG/WOS,
 * Sinclair Library, Timex/Sinclair
 * Computers ou zx81stuff. Slug uno
 * ausente no CATALOGO e no repo.
 * Entrou GIN RUMMY, edicao ZX/TS
 * confirmada: a revista Syntax
 * (vol.5, maio/1984) anuncia entre
 * os lancamentos da Biocal Software
 * para ZX/TS as fitas de Blackjack,
 * Gin-Rummy e Solitaire a 10 dolares.
 * Distinto do Rummy ja convertido
 * (gin e para 2, combinacoes ficam
 * na mao, bate com sobra ate 10).
 * Slug gin-rummy conferido contra
 * CATALOGO, repo e pastas da
 * sequencia 122 (spades, euchre,
 * canasta): ausente/livre. Pasta
 * uno renomeada gin-rummy.
 * Recriacao original das regras
 * classicas do gin rummy, sem ROM,
 * codigo ou arte copiados.
 * Adaptacoes declaradas no bloco
 * do jogo. Textos pt-BR sem acentos.
 * Opcoes: A nivel da CPU, Z meta
 * 50/100, 2 velocidade da CPU 1-4.
 * Teclado O/P cursor, M compra/
 * descarta, N bate; joystick 1
 * esquerda/direita/fogo, cima bate,
 * Q e o baixo do joystick 1 (sem
 * uso aqui). Quem comeca escolhe.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 122, conjunto ZX 81 -
 * MC 1000. Modo de jogo, IRQ propria
 * sem encadear a da ROM, matriz AY
 * reg7 reescrito a cada varredura,
 * desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (pretas
 * sobre branco), SG6 -DSG6 $60 (A/S
 * global, placar em blocos, EMU1000
 * nao renderiza SG6). BSS<$4000.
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

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

static const unsigned int font[45] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38
};

static unsigned int glyph_for(char ch)
{
    static const char *const tab =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ-!>+/:.=";
    int i;
    for (i = 0; tab[i]; i++)
        if (tab[i] == ch)
            return font[i + 1];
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
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD, 0xBF};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04, 0x02};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q', 'N'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 16; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 16; i++)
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
    if (y1 & 0x02) input |= MOVE_UP;      /* I / joystick sobe */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        if (y1 & 0x08) input |= MOVE_LEFT;   /* joystick esq ou Y */
        if (y1 & 0x10) input |= MOVE_RIGHT;  /* joystick dir ou 1 */
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;
        if (scan_line(0xDF) & 0x02) {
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
    push    af
    push    hl
    ld      hl, (_ticks)
    inc     hl
    ld      (_ticks), hl
    pop     hl
    pop     af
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


/* ---------------- o jogo: GIN RUMMY ----------------
 * Regras classicas recriadas: 2
 * jogadores, 10 cartas cada, vira
 * abre o descarte, quem nao carteou
 * comeca. Na vez: compra do monte
 * ou do descarte e descarta uma
 * (nao a que acabou de pegar do
 * descarte). Combinacoes: trinca/
 * quadra do mesmo valor ou sequencia
 * de 3+ do mesmo naipe (as baixo).
 * Sobra = pontos fora das combi-
 * nacoes (A=1, figuras=10). Bate
 * descartando com sobra ate 10;
 * gin e sobra 0. Quem bate marca a
 * diferenca das sobras, gin +25;
 * o defensor encosta cartas nas
 * combinacoes de quem bateu (nao no
 * gin); se a sobra do defensor fica
 * igual ou menor, ele marca a
 * diferenca +25 (undercut). Meta
 * 50/100 nas opcoes.
 * Adaptacoes declaradas: sem a
 * oferta inicial do vira (quem nao
 * carteou compra direto), sem bonus
 * de caixa/shutout, monte esgotado
 * reembaralha o descarte (menos o
 * topo) em vez de anular a mao,
 * encostar so nas pontas originais
 * das sequencias e calculado de
 * forma gulosa sobre as combinacoes
 * lidas em ordem, carteador alterna,
 * niveis/velocidade da CPU e
 * heuristicas sao desta conversao.
 * Carta id = naipe*13 + valor
 * (0=A .. 9=10, 10=J, 11=Q, 12=K).
 * Naipes: 0 copas, 1 ouros, 2 paus,
 * 3 espadas. Jogadores 0 voce, 1 CPU.
 * Fases: 0 comprar, 1 descartar,
 * 2 fim da mao (espera). */
#if defined(SG6)
#define COL_BG     4
#define COL_CARD   1
#define COL_FRAME  2
#define COL_RED    3
#define COL_BLACK  0
#elif defined(MONO)
#define COL_BG     1
#define COL_CARD   1
#define COL_FRAME  0
#define COL_RED    0
#define COL_BLACK  0
#else
#define COL_BG     2
#define COL_CARD   1
#define COL_FRAME  0
#define COL_RED    3
#define COL_BLACK  0
#endif

int game_state;
unsigned int score, hi_score;
int round_no, frame_no;
int skill_mode;
int shots_no, time_left;
int players_mode;
int phase_no, kills_no;
int speed_no;
int hand_card[22];
int hand_n[2];
int stock_card[52];
int stock_n;
int disc_card[52];
int disc_n;
int points_team[2];
int dealer_no, turn_no, cursor_no;
int dw_no[2];
int knocker_no, gin_flag, undercut_flag;
int last_gain, deal_no, match_winner;
int rejected_no, played_no, cpu_plays;
int draws_stock, draws_disc, reshuffles_no;
int took_disc_card;

static int diff_opt, meta_opt, spd_opt;
static int rng_state, prev_input, field_full;
static int msg_timer, cpu_timer;
static int deal_done;
static int hud_dirty, hand_dirty, pile_dirty;
static char msg_buf[24];
static int dw_cache_you;
/* scratch compartilhado: pilha curta
 * na SG6, arrays locais estouravam */
static int scratch[22];

static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7F) % n;
}
static int card_suit(int c)
{
    if (c >= 39) return 3;
    if (c >= 26) return 2;
    if (c >= 13) return 1;
    return 0;
}
static int card_rank(int c)
{
    return c - card_suit(c) * 13;
}
static int card_value(int c)
{
    int r;
    r = card_rank(c) + 1;
    if (r > 10) r = 10;
    return r;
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
static void pair(char *buf, const char *label, int v)
{
    char num[6];
    int i;
    scat(buf, label);
    i = 0;
    if (v < 0) {
        num[i++] = '-';
        v = -v;
    }
    if (v >= 100)
        num[i++] = (char)('0' + v / 100);
    if (v >= 10)
        num[i++] = (char)('0' + (v / 10) % 10);
    num[i++] = (char)('0' + v % 10);
    num[i] = 0;
    scat(buf, num);
}
static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    msg_timer = 140;
    hud_dirty = 1;
}
/* ---- sobra exata: recursao sobre mascara
 * da mao ordenada por id (ate 11 cartas;
 * toda chamada passa mao/subconjunto
 * ordenado).
 * Primeira carta livre: fica na sobra, ou
 * trinca/quadra do valor, ou sequencia
 * que comeca nela (cartas menores da
 * sequencia seriam anteriores na ordem).
 * Sem soma de comparacoes booleanas. ---- */
static int dw_cards[11];
static int dw_n;

static int dw_rec(int mask)
{
    int i, j, k, c, best, v, sub;
    if (mask == 0) return 0;
    i = 0;
    while ((mask & (1 << i)) == 0)
        i++;
    c = dw_cards[i];
    best = card_value(c) + dw_rec(mask & ~(1 << i));
    /* trinca/quadra */
    {
        int mates[3];
        int nm;
        nm = 0;
        for (j = i + 1; j < dw_n; j++) {
            if ((mask & (1 << j)) == 0) continue;
            if (card_rank(dw_cards[j]) == card_rank(c))
                mates[nm++] = j;
        }
        if (nm >= 2) {
            for (j = 0; j < nm; j++)
                for (k = j + 1; k < nm; k++) {
                    sub = mask & ~(1 << i);
                    sub &= ~(1 << mates[j]);
                    sub &= ~(1 << mates[k]);
                    v = dw_rec(sub);
                    if (v < best) best = v;
                }
            if (nm == 3) {
                sub = mask & ~(1 << i);
                for (j = 0; j < 3; j++)
                    sub &= ~(1 << mates[j]);
                v = dw_rec(sub);
                if (v < best) best = v;
            }
        }
    }
    /* sequencia comecando em c: na mao
     * ordenada, c+k esta em i+k se a
     * sequencia estiver completa */
    if (card_rank(c) <= 10) {
        sub = mask & ~(1 << i);
        for (k = 1; k <= 12 - card_rank(c); k++) {
            if (i + k >= dw_n) break;
            if (dw_cards[i + k] != c + k) break;
            if ((mask & (1 << (i + k))) == 0) break;
            sub &= ~(1 << (i + k));
            if (k >= 2) {
                v = dw_rec(sub);
                if (v < best) best = v;
            }
        }
    }
    return best;
}
static int deadwood_of(int *cards, int n)
{
    int i;
    dw_n = n;
    for (i = 0; i < n; i++)
        dw_cards[i] = cards[i];
    return dw_rec((1 << n) - 1);
}
static int hand_deadwood(int p)
{
    return deadwood_of(&hand_card[p * 11], hand_n[p]);
}
/* melhor sobra descartando uma carta da mao
 * de 11 (fora o indice proibido, -1 nenhum) */
static int best_discard(int p, int forbid, int *out)
{
    int *tmp = scratch;
    int i, j, m, dw, best, best_i;
    best = 999;
    best_i = -1;
    for (i = 0; i < hand_n[p]; i++) {
        if (i == forbid) continue;
        m = 0;
        for (j = 0; j < hand_n[p]; j++)
            if (j != i)
                tmp[m++] = hand_card[p * 11 + j];
        dw = deadwood_of(tmp, m);
        if (dw < best) {
            best = dw;
            best_i = i;
        }
    }
    *out = best_i;
    return best;
}
/* combinacoes de uma decomposicao otima da
 * mao p (para encostar), reconstruidas
 * conferindo a sobra restante */
static int meld_card[3][11];
static int meld_n[3];
static int meld_count;

static void find_melds(int p)
{
    int *cards = scratch;
    int *used = scratch + 11;
    int n, i, j, k;
    n = hand_n[p];
    for (i = 0; i < n; i++) {
        cards[i] = hand_card[p * 11 + i];
        used[i] = 0;
    }
    meld_count = 0;
    for (i = 0; i < n; i++) {
        int len;
        if (used[i]) continue;
        /* sequencia a partir de i */
        len = 1;
        while (i + len < n && !used[i + len]
               && cards[i + len] == cards[i] + len
               && card_rank(cards[i + len]) > len - 1)
            len++;
        if (len >= 3) {
            meld_n[meld_count] = len;
            for (j = 0; j < len; j++) {
                meld_card[meld_count][j] = cards[i + j];
                used[i + j] = 1;
            }
            meld_count++;
            continue;
        }
        /* trinca/quadra do valor de i */
        k = 0;
        for (j = i; j < n; j++)
            if (!used[j]
                && card_rank(cards[j]) ==
                   card_rank(cards[i]))
                k++;
        if (k >= 3) {
            meld_n[meld_count] = 0;
            for (j = i; j < n; j++)
                if (!used[j]
                    && card_rank(cards[j]) ==
                       card_rank(cards[i])) {
                    meld_card[meld_count]
                        [meld_n[meld_count]++] = cards[j];
                    used[j] = 1;
                }
            meld_count++;
        }
    }
}
static int layoff_ok(int c)
{
    int mi, mn, mx;
    for (mi = 0; mi < meld_count; mi++) {
        mn = card_rank(meld_card[mi][0]);
        mx = card_rank(meld_card[mi][meld_n[mi] - 1]);
        if (mn == mx) {
            if (card_rank(c) == mn) return 1;
        } else if (card_suit(c) ==
                   card_suit(meld_card[mi][0])) {
            if (card_rank(c) == mn - 1) return 1;
            if (card_rank(c) == mx + 1) return 1;
        }
    }
    return 0;
}
/* sobra do defensor encostando carta a
 * carta enquanto a sobra cair (guloso,
 * declarado nas adaptacoes) */
static int defender_deadwood(int p)
{
    int *cards = scratch;
    int *tmp = scratch + 11;
    int n, i, j, best, m;
    n = hand_n[p];
    for (i = 0; i < n; i++)
        cards[i] = hand_card[p * 11 + i];
    best = deadwood_of(cards, n);
    i = 0;
    while (i < n) {
        if (!layoff_ok(cards[i])) {
            i++;
            continue;
        }
        m = 0;
        for (j = 0; j < n; j++)
            if (j != i)
                tmp[m++] = cards[j];
        j = deadwood_of(tmp, m);
        if (j < best) {
            best = j;
            for (j = 0; j < m; j++)
                cards[j] = tmp[j];
            n = m;
            i = 0;
        } else
            i++;
    }
    return best;
}
static unsigned char suit_color(int suit)
{
    if (suit == 0) return COL_RED;
    if (suit == 1) return COL_RED;
    return COL_BLACK;
}
static const char *rank_str(int r)
{
    static const char *const t[13] = {
        "A", "2", "3", "4", "5", "6", "7",
        "8", "9", "10", "J", "Q", "K"
    };
    return t[r];
}
/* naipe desenhado so com retangulos,
 * centrado em (cx,cy), meia-largura u */
static void draw_suit(int cx, int cy, int suit,
                      unsigned char c, int u)
{
#ifdef SG6
    (void)suit; (void)u;
    rect_el((cx >> 1) - 1, cy >> 2, 3, 2, c);
    rect_el(cx >> 1, (cy >> 2) + 2, 1, 1, c);
    return;
#endif
    if (suit == 0 || suit == 1) {
        box_log(cx - 1, cy - u, 2, 2, c);
        box_log(cx - u, cy - 1, u * 2, 2, c);
        box_log(cx - 2, cy + 1, 4, 2, c);
        box_log(cx - 1, cy + u - 2, 2, 2, c);
        if (suit == 0)
            box_log(cx - u, cy - u, u * 2, 2, c);
    } else {
        box_log(cx - 2, cy - u, 4, 4, c);
        box_log(cx - u, cy - 1, 4, 4, c);
        box_log(cx + u - 4, cy - 1, 4, 4, c);
        box_log(cx - 1, cy + 2, 2, u - 1, c);
        if (suit == 3)
            box_log(cx - 1, cy - u - 1, 2, 2, c);
    }
}
static void draw_card(int x, int y, int w, int h,
                      int card, int face, int sel)
{
    unsigned char c;
    int suit;
#ifdef SG6
    /* em blocos: carta em elementos,
     * valor em mini-letra e naipe como
     * bloco colorido no rodape */
    {
        int ex, ey, ew, eh;
        ex = x >> 1; ey = y >> 2;
        ew = w >> 1; eh = h >> 2;
        if (ew < 3) ew = 3;
        if (eh < 3) eh = 3;
        rect_el(ex, ey, ew, eh, COL_BG);
        c = sel ? C_ACC : COL_FRAME;
        rect_el(ex, ey, ew, 1, c);
        rect_el(ex, ey + eh - 1, ew, 1, c);
        if (!face) {
            rect_el(ex + 1, ey + 1, ew - 2,
                    eh - 2, C_ACC);
            return;
        }
        rect_el(ex, ey, ew, 1,
                suit_color(card_suit(card)));
        rect_el(ex, ey, 1, eh,
                suit_color(card_suit(card)));
        rect_el(ex + ew - 1, ey, 1, eh,
                suit_color(card_suit(card)));
        suit = card_suit(card);
        mini_text(ex + 1, ey + 1,
                  rank_str(card_rank(card)),
                  suit_color(suit));
        rect_el(ex + ew / 2 - 1, ey + eh - 2,
                2, 1, suit_color(suit));
        return;
    }
#else
    box_log(x, y, w, h, COL_CARD);
    c = sel ? C_ACC : COL_FRAME;
    box_log(x, y, w, 1, c);
    box_log(x, y + h - 1, w, 1, c);
    box_log(x, y, 1, h, c);
    box_log(x + w - 1, y, 1, h, c);
    if (!face) {
        box_log(x + 3, y + 3, w - 6, 2, C_ACC);
        box_log(x + 3, y + h - 5, w - 6, 2, C_ACC);
        box_log(x + 3, y + 3, 2, h - 6, C_ACC);
        box_log(x + w - 5, y + 3, 2, h - 6, C_ACC);
        return;
    }
    suit = card_suit(card);
    c = suit_color(suit);
#ifdef SG6
    mini_text((x >> 1) + 1, (y >> 2) + 1,
              rank_str(card_rank(card)), c);
#else
    draw_text_xy(x + 2, y + 2,
                 rank_str(card_rank(card)), c, 1);
#endif
    draw_suit(x + w / 2, y + h - 7, suit, c,
              w > 12 ? 4 : 3);
#endif
}

static void sync_score(void)
{
    score = (unsigned int)points_team[0];
    if (score > hi_score)
        hi_score = score;
    round_no = 12200 + deal_no;
    skill_mode = diff_opt;
    players_mode = meta_opt;
    speed_no = spd_opt + 1;
    time_left = stock_n;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void draw_hud(void)
{
    char buf[36];
    if (!hud_dirty)
        return;
    hud_dirty = 0;
    buf[0] = 0;
    pair(buf, "VOCE ", points_team[0]);
    pair(buf, " CPU ", points_team[1]);
    pair(buf, " M", meta_opt ? 100 : 50);
    panel_line(0, buf, C_TXT);
    if (msg_timer > 0 && msg_buf[0])
        panel_line(7, msg_buf, C_ACC);
    else if (deal_done)
        panel_line(7, "FIM DA MAO", C_TXT);
    else if (turn_no == 0 && phase_no == 0)
        panel_line(7, "COMPRE O/P M", C_TXT);
    else if (turn_no == 0)
        panel_line(7, "DESCARTE M N BATE",
                         C_TXT);
    else
        panel_line(7, "VEZ DA CPU", C_TXT);
    buf[0] = 0;
    pair(buf, "SOBRA", dw_cache_you);
    pair(buf, " MONTE", stock_n);
    panel_line(10, buf, C_TXT);
}
static void draw_hand(void)
{
    int i, x, sel;
#ifdef SG6
    rect_el(0, 31, 64, 9, COL_BG);
    for (i = 0; i < hand_n[0]; i++) {
        int ex, card;
        ex = 2 + i * 5;
        card = hand_card[i];
        if (i == cursor_no && turn_no == 0)
            rect_el(ex + 1, 31, 2, 1, C_ACC);
        rect_el(ex, 32, 4, 7, COL_BG);
        rect_el(ex, 32, 4, 1,
                i == cursor_no && turn_no == 0 ?
                C_ACC : suit_color(card_suit(card)));
        mini_text(ex, 33,
                  rank_str(card_rank(card)),
                  suit_color(card_suit(card)));
        rect_el(ex, 37, 4, 1,
                suit_color(card_suit(card)));
    }
    return;
#else
    box_log(0, 126, 128, 34, COL_BG);
    for (i = 0; i < hand_n[0]; i++) {
        x = 4 + i * 11;
        sel = 0;
        if (i == cursor_no && turn_no == 0) sel = 1;
        if (sel) {
            box_log(x + 3, 126, 3, 2, C_ACC);
            box_log(x + 4, 128, 1, 2, C_ACC);
        }
        draw_card(x, 130, 10, 26,
                  hand_card[i], 1, sel);
    }
#endif
}
static void draw_piles(void)
{
    int i;
    box_log(0, 34, 128, 76, COL_BG);
    /* versos da CPU no topo */
    for (i = 0; i < hand_n[1]; i++)
        draw_card(14 + i * 9, 36, 8, 14, 0, 0, 0);
    /* monte (esquerda) e descarte (direita);
     * na fase de comprar o cursor escolhe
     * entre os dois (0 monte, 1 descarte) */
    draw_card(34, 62, 20, 30, 0, 0,
              turn_no == 0 && phase_no == 0
              && cursor_no == 0);
    if (disc_n > 0)
        draw_card(74, 62, 20, 30,
                  disc_card[disc_n - 1], 1,
                  turn_no == 0 && phase_no == 0
                  && cursor_no == 1);
    if (turn_no == 0 && phase_no == 0)
        box_log(cursor_no == 0 ? 42 : 82,
                56, 3, 4, C_ACC);
}
static void draw_field_full(void)
{
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    field_full = 0;
    hand_dirty = 0;
    pile_dirty = 0;
    hud_dirty = 1;
    draw_piles();
    draw_hand();
    draw_hud();
    sync_score();
}
static void draw_field(void)
{
    if (field_full) {
        draw_field_full();
        return;
    }
    if (pile_dirty) {
        draw_piles();
        pile_dirty = 0;
    }
    if (hand_dirty) {
        draw_hand();
        hand_dirty = 0;
    }
    draw_hud();
    sync_score();
}
static void draw_scene_title(void)
{
    int i;
    box_log(0, 0, 128, 80, COL_BG);
    for (i = 0; i < 4; i++)
        draw_card(14 + i * 26, 10, 20, 30,
                  i * 13 + 0, 1, 0);
}
static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "GIN RUMMY", "ZX81 BIOCAL 84",
        "M TECLADO", "FOGO JOYSTICK"};
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 4, 5);
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[36];
    panel_line(9, diff_opt == 0 ? "A CPU FACIL" :
               diff_opt == 1 ? "A CPU NORMAL" :
               "A CPU DIFICIL", C_ACC);
    buf[0] = 0;
    pair(buf, "Z META ", meta_opt ? 100 : 50);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}
static void draw_help(void)
{
    static const char *const ls[5] = {"AJUDA",
        "10 CARTAS COMPRE DESCARTE",
        "TRINCA OU SEQUENCIA",
        "SOBRA ATE 10 BATE N",
        "O/P M JOGA ENTER PAUSA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 5, 1);
}
static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, match_winner == 0 ?
               "VITORIA" : "DERROTA", C_ACC);
    buf[0] = 0;
    pair(buf, "VOCE ", points_team[0]);
    pair(buf, " CPU ", points_team[1]);
    panel_line(6, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- partida ---------------- */
static void sort_hand(int p)
{
    int i, j, tmp;
    for (i = 1; i < hand_n[p]; i++) {
        tmp = hand_card[p * 11 + i];
        j = i - 1;
        while (j >= 0 && hand_card[p * 11 + j] > tmp) {
            hand_card[p * 11 + j + 1] =
                hand_card[p * 11 + j];
            j--;
        }
        hand_card[p * 11 + j + 1] = tmp;
    }
}
static void mark_dirty(void)
{
    pile_dirty = 1;
    hand_dirty = 1;
    hud_dirty = 1;
}
static void refresh_dw(void)
{
    int idx;
    if (hand_n[0] == 11)
        dw_cache_you = best_discard(0, -1, &idx);
    else
        dw_cache_you = hand_deadwood(0);
    dw_no[0] = dw_cache_you;
    hud_dirty = 1;
}
static void shuffle(int *a, int n)
{
    int i, j, tmp;
    for (i = n - 1; i > 0; i--) {
        j = rnd(i + 1);
        tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
    }
}
static void new_deal(void)
{
    int *deck = disc_card;
    int i, p, top;
    for (i = 0; i < 52; i++)
        deck[i] = i;
    shuffle(deck, 52);
    hand_n[0] = 0;
    hand_n[1] = 0;
    for (i = 0; i < 20; i++) {
        p = i & 1;
        hand_card[p * 11 + hand_n[p]] = deck[i];
        hand_n[p]++;
    }
    top = deck[20];
    stock_n = 0;
    for (i = 51; i >= 21; i--)
        stock_card[stock_n++] = deck[i];
    disc_n = 0;
    disc_card[disc_n++] = top;
    sort_hand(0);
    sort_hand(1);
    turn_no = dealer_no == 0 ? 1 : 0;
    phase_no = 0;
    cursor_no = 0;
    knocker_no = -1;
    gin_flag = 0;
    undercut_flag = 0;
    last_gain = 0;
    took_disc_card = -1;
    deal_done = 0;
    cpu_timer = 0;
    deal_no++;
    field_full = 1;
    refresh_dw();
    dw_no[1] = hand_deadwood(1);
    set_msg("NOVA MAO");
    sync_score();
}
static void setup_game(void)
{
    points_team[0] = 0;
    points_team[1] = 0;
    dealer_no = rnd(2);
    deal_no = 0;
    rejected_no = 0;
    played_no = 0;
    cpu_plays = 0;
    draws_stock = 0;
    draws_disc = 0;
    reshuffles_no = 0;
    match_winner = -1;
    rng_state = 23456 + frame_no * 37;
    game_state = 2;
    new_deal();
    prev_input = read_input();
    draw_field();
}
static void game_over(void)
{
    game_state = 5;
    sync_score();
    draw_game_over();
    if (match_winner == 0)
        sfx_fanfare();
    else
        sfx_boom();
}
static void reshuffle_stock(void)
{
    int i, top;
    if (disc_n <= 1) return;
    top = disc_card[disc_n - 1];
    stock_n = 0;
    for (i = 0; i < disc_n - 1; i++)
        stock_card[stock_n++] = disc_card[i];
    shuffle(stock_card, stock_n);
    disc_n = 0;
    disc_card[disc_n++] = top;
    reshuffles_no++;
    set_msg("REEMBARALHA");
}
static void do_draw(int p, int from_disc)
{
    int c;
    if (from_disc) {
        c = disc_card[--disc_n];
        took_disc_card = c;
        draws_disc++;
    } else {
        if (stock_n == 0)
            reshuffle_stock();
        c = stock_card[--stock_n];
        took_disc_card = -1;
        draws_stock++;
    }
    hand_card[p * 11 + hand_n[p]] = c;
    hand_n[p]++;
    sort_hand(p);
    phase_no = 1;
    cursor_no = 0;
    mark_dirty();
    refresh_dw();
    sfx_flag();
    sync_score();
    draw_field();
}
static void finish_hand(int knocker)
{
    int defender, dk, dd, meta;
    defender = knocker == 0 ? 1 : 0;
    dk = hand_deadwood(knocker);
    dw_no[knocker] = dk;
    gin_flag = dk == 0 ? 1 : 0;
    if (gin_flag) {
        dd = hand_deadwood(defender);
    } else {
        find_melds(knocker);
        dd = defender_deadwood(defender);
    }
    dw_no[defender] = dd;
    knocker_no = knocker;
    undercut_flag = 0;
    if (gin_flag) {
        last_gain = dd + 25;
        points_team[knocker] += last_gain;
        set_msg(knocker == 0 ? "GIN SEU" : "GIN CPU");
    } else if (dd <= dk) {
        undercut_flag = 1;
        last_gain = dk - dd + 25;
        points_team[defender] += last_gain;
        set_msg("UNDERCUT");
    } else {
        last_gain = dd - dk;
        points_team[knocker] += last_gain;
        set_msg(knocker == 0 ? "VOCE BATEU" : "CPU BATEU");
    }
    if (knocker == 0)
    kills_no++;
    deal_done = 1;
    phase_no = 2;
    cpu_timer = 0;
    mark_dirty();
    refresh_dw();
    dw_no[0] = hand_deadwood(0);
    dw_no[1] = hand_deadwood(1);
    meta = meta_opt ? 100 : 50;
    sync_score();
    draw_field();
    if (points_team[0] >= meta
        || points_team[1] >= meta) {
        match_winner =
            points_team[0] > points_team[1] ? 0 : 1;
        game_over();
    } else if (gin_flag)
        sfx_fanfare();
    else
        sfx_ok();
}
static void do_discard(int p, int idx, int knock)
{
    int i, c, dw;
    c = hand_card[p * 11 + idx];
    for (i = idx; i < hand_n[p] - 1; i++)
        hand_card[p * 11 + i] =
            hand_card[p * 11 + i + 1];
    hand_n[p]--;
    disc_card[disc_n++] = c;
    played_no++;
    if (p == 0)
        shots_no++;
    else
        cpu_plays++;
    mark_dirty();
    took_disc_card = -1;
    dw = hand_deadwood(p);
    dw_no[p] = dw;
    refresh_dw();
    sfx_ok();
    if (knock) {
        finish_hand(p);
        return;
    }
    turn_no = p == 0 ? 1 : 0;
    phase_no = 0;
    cursor_no = 0;
    cpu_timer = 0;
    sync_score();
    draw_field();
}
static void try_player_draw(void)
{
    if (turn_no != 0 || phase_no != 0) return;
    do_draw(0, cursor_no == 1 ? 1 : 0);
}
static void try_player_discard(int knock)
{
    int *tmp = scratch;
    int i, m, dw;
    if (turn_no != 0 || phase_no != 1) return;
    if (cursor_no < 0 || cursor_no >= hand_n[0])
        return;
    if (hand_card[cursor_no] == took_disc_card) {
        rejected_no++;
        set_msg("NAO ESSA");
        sfx_bad();
        sync_score();
        draw_field();
        return;
    }
    if (knock) {
        m = 0;
        for (i = 0; i < hand_n[0]; i++)
            if (i != cursor_no)
                tmp[m++] = hand_card[i];
        dw = deadwood_of(tmp, m);
        if (dw > 10) {
            rejected_no++;
            set_msg("SOBRA > 10");
            sfx_bad();
            sync_score();
            draw_field();
            return;
        }
    }
    do_discard(0, cursor_no, knock);
}
/* CPU: compra do descarte se a melhor
 * sobra apos descartar melhora (facil:
 * as vezes erra); descarta a de menor
 * sobra; bate conforme o nivel. */
static void cpu_turn(void)
{
    int idx, dw, cur, forbid, i, knock;
    if (phase_no == 0) {
        cur = hand_deadwood(1);
        dw = 999;
        if (disc_n > 0) {
            hand_card[11 + hand_n[1]] =
                disc_card[disc_n - 1];
            hand_n[1]++;
            forbid = -1;
            for (i = 0; i < hand_n[1]; i++)
                if (hand_card[11 + i] ==
                    disc_card[disc_n - 1])
                    forbid = i;
            dw = best_discard(1, forbid, &idx);
            hand_n[1]--;
        }
        if (diff_opt == 0 && rnd(3) == 0)
            do_draw(1, 0);
        else
            do_draw(1, dw < cur ? 1 : 0);
        return;
    }
    forbid = -1;
    for (i = 0; i < hand_n[1]; i++)
        if (hand_card[11 + i] == took_disc_card)
            forbid = i;
    dw = best_discard(1, forbid, &idx);
    knock = 0;
    if (dw == 0)
        knock = 1;
    else if (diff_opt == 0) {
        if (dw <= 5) knock = 1;
    } else if (diff_opt == 1) {
        if (dw <= 10) knock = 1;
    } else if (dw <= 7)
        knock = 1;
    do_discard(1, idx, knock);
}
static void play_frame(int input)
{
    int edge, delay, maxcur;
    edge = input & ~prev_input;
    prev_input = input;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            hud_dirty = 1;
    }
    delay = 42 - spd_opt * 11;
    if (delay < 8) delay = 8;
    if (deal_done) {
        cpu_timer++;
        if (cpu_timer >= delay * 6) {
            dealer_no = dealer_no == 0 ? 1 : 0;
            new_deal();
            draw_field();
        } else
            draw_field();
        return;
    }
    if (turn_no != 0) {
        cpu_timer++;
        if (cpu_timer >= delay) {
            cpu_timer = 0;
            cpu_turn();
        } else
            draw_field();
        return;
    }
    maxcur = phase_no == 0 ? 1 : hand_n[0] - 1;
    if (control_joystick_mode) {
        if (edge & MOVE_LEFT) {
            if (cursor_no > 0) cursor_no--;
            hand_dirty = 1;
            pile_dirty = 1;
            sfx_flag();
        } else if (edge & MOVE_RIGHT) {
            if (cursor_no < maxcur) cursor_no++;
            hand_dirty = 1;
            pile_dirty = 1;
            sfx_flag();
        } else if (edge & MOVE_UP) {
            try_player_discard(1);
            return;
        } else if (edge & MOVE_FIRE) {
            if (phase_no == 0)
                try_player_draw();
            else
                try_player_discard(0);
            return;
        }
        draw_field();
    } else {
        if (ev_char == 'O') {
            if (cursor_no > 0) cursor_no--;
            hand_dirty = 1;
            pile_dirty = 1;
            sfx_flag();
        } else if (ev_char == 'P') {
            if (cursor_no < maxcur) cursor_no++;
            hand_dirty = 1;
            pile_dirty = 1;
            sfx_flag();
        } else if (ev_char == 'N') {
            try_player_discard(1);
            return;
        } else if (ev_char == 'M'
                   || ev_char == '\\') {
            if (phase_no == 0)
                try_player_draw();
            else
                try_player_discard(0);
            return;
        }
        draw_field();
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

int main(void)
{
    round_no = 12201;
    skill_mode = 1;
    players_mode = 0;
    diff_opt = 1;
    meta_opt = 0;
    spd_opt = 1;
    knocker_no = -1;
    rng_state = 23456;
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
                meta_opt = meta_opt ? 0 : 1;
                players_mode = meta_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                spd_opt++;
                if (spd_opt > 3) spd_opt = 0;
                speed_no = spd_opt + 1;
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
                panel_line(7, "PAUSA", C_ACC);
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
