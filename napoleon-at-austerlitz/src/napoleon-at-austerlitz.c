/*
 * NAPOLEON AT AUSTERLITZ ZX81 ->
 * CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * RISK, mas nao se confirmou edicao
 * ZX81: buscas so acham o jogo de
 * tabuleiro, Risk da Leisure Genius
 * p/ ZX Spectrum 48K (1989) e uma
 * fita caseira de utilitario de
 * automacao do Risk p/ ZX81/TS1000
 * recuperada em 2026 (Timex/Sinclair
 * Computers) - nao e edicao do jogo.
 * Nada nas listas NVG/WOS, Sinclair
 * Library ou zx81stuff. Slug risk
 * ausente no CATALOGO e no repo.
 * Entrou NAPOLEON AT AUSTERLITZ,
 * de Ken Wright / KW Software,
 * publicado p/ ZX81 em 1982 (lista
 * de jogos perdidos do Wargaming
 * Scribe; artigo do mesmo autor
 * cita 1983) e hoje perdido, como
 * os demais titulos ZX81 dele.
 * Slug napoleon-at-austerlitz
 * conferido contra CATALOGO, repo
 * e pastas da sequencia 123
 * (diplomacy, trivial-pursuit,
 * jeopardy): ausente/livre. Pasta
 * risk renomeada.
 * Recriacao original: como o
 * original se perdeu, regras e mapa
 * reduzido sao desta conversao, a
 * partir da batalha de 1805 e de
 * descricoes publicas dos wargames
 * posteriores do autor. Sem ROM,
 * codigo, mapa ou arte copiados.
 * Adaptacoes declaradas no bloco
 * do jogo. Textos pt-BR sem acentos.
 * Opcoes: A nivel da CPU, Z rodadas
 * 8/12, 2 velocidade da CPU 1-4.
 * Teclado O/P/A/Z cursor, M ou
 * espaco seleciona, N encerra o
 * turno; joystick 1 move, fogo
 * seleciona (de novo passa a vez
 * do corpo), Q e o baixo do
 * joystick 1; turno acaba sozinho
 * quando todos os corpos agem. Quem comeca
 * escolhe o controle; nao misturar.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 123, conjunto ZX 81 -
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
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        /* joystick 1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O/P/A/Z cursor, M fogo.
         * Q nao e baixo no teclado: Q e o
         * baixo do joystick 1. */
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;
        if (y1 & 0x01) input |= MOVE_UP;       /* A */
        if (scan_line(0xFB) & 0x08) input |= MOVE_DOWN; /* Z */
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


/* ---------------- o jogo ----------------
 * Batalha de Austerlitz (2/12/1805)
 * em mapa reduzido 8x6: voce comanda
 * 6 corpos franceses (oeste) contra
 * 6 corpos aliados da CPU (leste).
 * Alturas de Pratzen (H) e aldeias
 * (V) sao objetivos; rio/lago (~) e
 * intransponivel. Cada rodada: voce
 * ativa cada corpo uma vez (mover
 * ate 2 casas ortogonais ou atacar
 * vizinho ortogonal), depois a CPU.
 * Combate com dados estilo conquista
 * de territorios: atacante rola ate
 * 3 dados, defensor ate 2 (conforme
 * a forca); pares ordenados, empate
 * do defensor; cada par perdido tira
 * 1 de forca (mil homens). Defensor
 * em altura/aldeia soma +1 ao maior
 * dado. Corpo com forca 0 sai; se o
 * defensor cai, o atacante avanca.
 * Reforcos: do inicio da 2a rodada,
 * cada lado ganha +1 por objetivo
 * ocupado (teto 3), no corpo mais
 * fraco. Vence quem eliminar o outro
 * ou, no fim das rodadas, tiver mais
 * pontos (forca total + 5/objetivo).
 * Adaptacoes declaradas: mapa,
 * corpos, forcas, dados, reforcos,
 * pontuacao e IA sao desta conversao
 * (original perdido); sem artilharia
 * a distancia, moral separada nem
 * nevoa de guerra. Niveis da CPU,
 * rodadas 8/12 e velocidade nas
 * opcoes. Lados: 0 voce, 1 CPU.
 * Fases: 0 seu turno, 1 CPU, 2 fim. */
#if defined(SG6)
#define COL_BG     4
#define COL_PLAIN  0
#define COL_HILL   1
#define COL_VILL   1
#define COL_RIVER  2
#define COL_FR     3
#define COL_AL     2
#define COL_LBL    1
#elif defined(MONO)
#define COL_BG     1
#define COL_PLAIN  1
#define COL_HILL   1
#define COL_VILL   0
#define COL_RIVER  1
#define COL_FR     0
#define COL_AL     1
#define COL_LBL    1
#else
#define COL_BG     2
#define COL_PLAIN  0
#define COL_HILL   1
#define COL_VILL   1
#define COL_RIVER  2
#define COL_FR     3
#define COL_AL     2
#define COL_LBL    1
#endif

int game_state;
unsigned int score, hi_score;
int round_no, frame_no;
int skill_mode;
int shots_no, time_left;
int players_mode;
int phase_no, kills_no;
int speed_no;
int turn_no, cursor_no, sel_no;
int unit_side[12], unit_x[12], unit_y[12];
int unit_str[12], unit_done[12];
int total_str[2], obj_held[2], losses_no[2];
int attacks_no, moves_no, cpu_plays;
int rejected_no, reinf_no, winner_no;
int dice_no[5], dice_atk_n, dice_def_n;
int last_loss_atk, last_loss_def;
int points_team[2], max_rounds;

static int diff_opt, rounds_opt, spd_opt;
static int rng_state, prev_input, field_full;
static int msg_timer, cpu_timer, cpu_idx;
static int hud_dirty, map_dirty;
static char msg_buf[20];
static const char *const map_row[6] = {
    "...HV...",
    ".~.HH...",
    ".~.HH.V.",
    ".~..H...",
    "..V..~..",
    ".V...~~."
};
static const char *const unit_name[12] = {
    "LANNES", "SOULT", "DAVOUT",
    "BERNADOTTE", "MURAT", "GUARDA",
    "BAGRATION", "KUTUZOV", "BUXHOWDEN",
    "LANGERON", "LIECHTENSTEIN", "GUARDA"
};

static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7F) % n;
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
static void txt_log(int x, int y, const char *s,
                    unsigned char c)
{
#ifdef SG6
    mini_text(x >> 1, y >> 2, s, c);
#else
    draw_text_xy(x, y, s, c, 1);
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
    msg_timer = 160;
    if (hud_dirty == 0) hud_dirty = 2;
}
static char terrain_at(int x, int y)
{
    const char *row;
    row = map_row[y];
    return row[x];
}
static int is_objective(int x, int y)
{
    char t;
    t = terrain_at(x, y);
    if (t == 'H') return 1;
    if (t == 'V') return 1;
    return 0;
}
static int unit_at(int x, int y)
{
    int i;
    for (i = 0; i < 12; i++) {
        if (unit_str[i] <= 0) continue;
        if (unit_x[i] == x && unit_y[i] == y)
            return i;
    }
    return -1;
}
static void recount(void)
{
    int i, s;
    total_str[0] = 0;
    total_str[1] = 0;
    obj_held[0] = 0;
    obj_held[1] = 0;
    for (i = 0; i < 12; i++) {
        if (unit_str[i] <= 0) continue;
        s = unit_side[i];
        total_str[s] += unit_str[i];
        if (is_objective(unit_x[i], unit_y[i]))
            obj_held[s]++;
    }
    points_team[0] = total_str[0] + obj_held[0] * 5;
    points_team[1] = total_str[1] + obj_held[1] * 5;
    time_left = max_rounds - round_no + 1;
    if (time_left < 0) time_left = 0;
}
static void sync_score(void)
{
    recount();
    score = (unsigned int)(points_team[0] * 10);
    if (score > hi_score) hi_score = score;
}

/* ---------------- desenho ---------------- */
static void draw_cell(int cx, int cy)
{
    int x, y, u;
    char t;
    unsigned char bg;
    char buf[8];
    x = cx * 16;
    y = 32 + cy * 20;
    t = terrain_at(cx, cy);
    bg = COL_PLAIN;
    if (t == 'H') bg = COL_HILL;
    if (t == 'V') bg = COL_VILL;
    if (t == '~') bg = COL_RIVER;
    box_log(x, y, 16, 20, bg);
#ifdef MONO
    if (t == 'H') {
        box_log(x + 2, y + 2, 3, 3, 0);
        box_log(x + 11, y + 2, 3, 3, 0);
        box_log(x + 2, y + 15, 3, 3, 0);
        box_log(x + 11, y + 15, 3, 3, 0);
    }
    if (t == '~') {
        box_log(x + 1, y + 4, 6, 2, 0);
        box_log(x + 8, y + 10, 6, 2, 0);
        box_log(x + 1, y + 16, 6, 2, 0);
    }
    /* grade preta fina */
    box_log(x, y, 16, 1, 0);
    box_log(x, y, 1, 20, 0);
#elif !defined(SG6)
    if (t == 'H')
        txt_log(x + 1, y + 1, "H", COL_FR);
    if (t == 'V')
        txt_log(x + 1, y + 1, "V", COL_FR);
#endif
    u = unit_at(cx, cy);
    if (u >= 0) {
        unsigned char uc, lc;
        if (unit_side[u] == 0) {
            uc = COL_FR;
            lc = COL_LBL;
        } else {
            uc = COL_AL;
#ifdef MONO
            lc = 0;
#else
            lc = COL_LBL;
#endif
        }
        box_log(x + 1, y + 4, 14, 12, uc);
#ifdef MONO
        if (unit_side[u] == 0 && t == 'V') {
            box_log(x + 1, y + 4, 14, 1, 1);
            box_log(x + 1, y + 15, 14, 1, 1);
            box_log(x + 1, y + 4, 1, 12, 1);
            box_log(x + 14, y + 4, 1, 12, 1);
        }
        if (unit_side[u] == 1) {
            box_log(x + 1, y + 4, 14, 1, 0);
            box_log(x + 1, y + 15, 14, 1, 0);
            box_log(x + 1, y + 4, 1, 12, 0);
            box_log(x + 14, y + 4, 1, 12, 0);
        }
#endif
        buf[0] = 0;
#ifdef SG6
        /* SG6: cor por par de elementos;
         * numero como furo preto na caixa */
        lc = 4;
        pair(buf, "", unit_str[u]);
        txt_log(x + (unit_str[u] >= 10 ? 0 : 4),
                y + 4, buf, lc);
#else
        pair(buf, unit_side[u] == 0 ? "F" : "A",
             unit_str[u]);
        txt_log(x + 2, y + 8, buf, lc);
#endif
        if (unit_side[u] == 0 && unit_done[u]
            && phase_no == 0)
            box_log(x + 6, y + 17, 4, 2, C_ACC);
    }
    if (sel_no >= 0 && unit_str[sel_no] > 0
        && unit_x[sel_no] == cx
        && unit_y[sel_no] == cy) {
        box_log(x + 1, y + 1, 14, 2, C_TXT);
        box_log(x + 1, y + 17, 14, 2, C_TXT);
        box_log(x + 1, y + 1, 2, 18, C_TXT);
        box_log(x + 13, y + 1, 2, 18, C_TXT);
    }
    if (cursor_no == cy * 8 + cx) {
        box_log(x, y, 16, 2, C_ACC);
        box_log(x, y + 18, 16, 2, C_ACC);
        box_log(x, y, 2, 20, C_ACC);
        box_log(x + 14, y, 2, 20, C_ACC);
    }
}
static void draw_map(void)
{
    int cx, cy;
    for (cy = 0; cy < 6; cy++)
        for (cx = 0; cx < 8; cx++)
            draw_cell(cx, cy);
    map_dirty = 0;
}
static const char *terrain_name(int x, int y)
{
    char t;
    t = terrain_at(x, y);
    if (t == 'H') return "ALTURA";
    if (t == 'V') return "ALDEIA";
    if (t == '~') return "RIO/LAGO";
    return "PLANICIE";
}
static void draw_hud(void)
{
    char buf[24];
    int cx, cy, u;
    if (!hud_dirty) return;
    recount();
    if (hud_dirty == 1) {
        buf[0] = 0;
        pair(buf, "RODADA ", round_no);
        pair(buf, "/", max_rounds);
        panel_line(0, buf, C_TXT);
        buf[0] = 0;
        pair(buf, "FR ", points_team[0]);
        pair(buf, " AL ", points_team[1]);
        panel_line(1, buf, C_ACC);
    }
    hud_dirty = 0;
    cx = cursor_no % 8;
    cy = cursor_no / 8;
    u = unit_at(cx, cy);
    buf[0] = 0;
    if (u >= 0) {
        scat(buf, unit_name[u]);
        pair(buf, unit_side[u] == 0 ? " F" : " A",
             unit_str[u]);
    } else {
        scat(buf, terrain_name(cx, cy));
    }
    if (slen(buf) > 15) buf[15] = 0;
    panel_line(10, buf, C_TXT);
    if (msg_timer > 0)
        panel_line(11, msg_buf, C_ACC);
    else if (phase_no == 1)
        panel_line(11, "CPU JOGANDO", C_ACC);
    else if (sel_no >= 0)
        panel_line(11, "M MOVE/ATACA", C_TXT);
    else
        panel_line(11, "M SELECIONA N FIM", C_TXT);
}
static void draw_field(void)
{
    if (field_full) {
        clear_screen();
        box_log(0, 0, 128, 192, COL_BG);
        field_full = 0;
        map_dirty = 1;
        hud_dirty = 1;
    }
    if (map_dirty) draw_map();
    draw_hud();
    sync_score();
}
static void draw_scene_title(void)
{
    int i;
    box_log(0, 0, 128, 64, COL_BG);
    /* alturas e sol nascente */
#ifdef MONO
    box_log(16, 44, 40, 16, 0);
    box_log(48, 36, 40, 24, 0);
    box_log(80, 44, 32, 4, 0);
    box_log(56, 8, 16, 16, 0);
    for (i = 0; i < 4; i++) {
        box_log(12 + i * 8, 48, 6, 8, 1);
        box_log(96 + i * 8, 48, 6, 8, 0);
    }
#else
    box_log(16, 44, 40, 16, COL_HILL);
    box_log(48, 36, 40, 24, COL_HILL);
    box_log(80, 44, 32, 16, COL_PLAIN);
    box_log(56, 8, 16, 16, COL_FR);
    for (i = 0; i < 4; i++) {
        box_log(12 + i * 8, 48, 6, 8, COL_FR);
        box_log(96 + i * 8, 48, 6, 8, COL_AL);
    }
#endif
}
static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[5] = {
        "NAPOLEON", "AT AUSTERLITZ",
        "ZX81 KW 1982", "M TECLADO",
        "FOGO JOYSTICK"};
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 5, 4);
    draw_title_status();
}
static void draw_title_status(void)
{
    char buf[24];
    panel_line(9, diff_opt == 0 ? "A CPU FACIL" :
               diff_opt == 1 ? "A CPU NORMAL" :
               "A CPU DIFICIL", C_ACC);
    buf[0] = 0;
    pair(buf, "Z RODADAS ", rounds_opt ? 12 : 8);
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}
static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "6 CORPOS X 6 CORPOS",
        "MOVER ATE 2 CASAS",
        "ATACAR VIZINHO",
        "DADOS: ATE 3 X 2",
        "EMPATE DO DEFENSOR",
        "ALTURA/ALDEIA +1",
        "E DA REFORCO"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 8, 1);
    panel_line(10, "O/P/A/Z M N FIM", C_TXT);
    panel_line(11, "ENTER PAUSA", C_ACC);
}
static void draw_game_over(void)
{
    char buf[24];
    clear_screen();
    draw_scene_title();
    panel_line(5, winner_no == 0 ? "VITORIA" :
               winner_no == 1 ? "DERROTA" :
               "EMPATE", C_ACC);
    buf[0] = 0;
    pair(buf, "FR ", points_team[0]);
    pair(buf, " AL ", points_team[1]);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "BAIXAS ", losses_no[0]);
    pair(buf, " X ", losses_no[1]);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

/* ---------------- partida ---------------- */
static void game_over(void)
{
    recount();
    if (total_str[1] <= 0) winner_no = 0;
    else if (total_str[0] <= 0) winner_no = 1;
    else if (points_team[0] > points_team[1])
        winner_no = 0;
    else if (points_team[1] > points_team[0])
        winner_no = 1;
    else winner_no = 2;
    phase_no = 2;
    game_state = 5;
    sync_score();
    draw_game_over();
    if (winner_no == 0) sfx_fanfare();
    else sfx_boom();
}
static int side_alive(int s)
{
    int i, n;
    n = 0;
    for (i = 0; i < 12; i++)
        if (unit_side[i] == s && unit_str[i] > 0)
            n++;
    return n;
}
static void check_end(void)
{
    if (game_state != 2) return;
    recount();
    if (total_str[0] <= 0 || total_str[1] <= 0)
        game_over();
}
static void give_reinforcements(void)
{
    int s, k, i, best, gain;
    recount();
    for (s = 0; s < 2; s++) {
        gain = obj_held[s];
        if (gain > 3) gain = 3;
        for (k = 0; k < gain; k++) {
            best = -1;
            for (i = 0; i < 12; i++) {
                if (unit_side[i] != s) continue;
                if (unit_str[i] <= 0) continue;
                if (best < 0
                    || unit_str[i] < unit_str[best])
                    best = i;
            }
            if (best >= 0) {
                unit_str[best]++;
                reinf_no++;
            }
        }
    }
    recount();
}
static void setup_game(void)
{
    static const int sx[12] =
        {0, 0, 1, 0, 1, 0, 7, 7, 6, 7, 6, 7};
    static const int sy[12] =
        {1, 3, 0, 5, 5, 2, 0, 2, 1, 4, 4, 5};
    static const int base_fr[6] =
        {12, 14, 10, 11, 9, 8};
    static const int base_al[6] =
        {10, 14, 11, 10, 9, 8};
    int i, adj;
    max_rounds = rounds_opt ? 12 : 8;
    round_no = 1;
    phase_no = 0;
    turn_no = 0;
    sel_no = -1;
    cursor_no = 1 * 8 + 0;
    attacks_no = 0;
    moves_no = 0;
    cpu_plays = 0;
    rejected_no = 0;
    reinf_no = 0;
    kills_no = 0;
    shots_no = 0;
    winner_no = -1;
    losses_no[0] = 0;
    losses_no[1] = 0;
    dice_atk_n = 0;
    dice_def_n = 0;
    last_loss_atk = 0;
    last_loss_def = 0;
    for (i = 0; i < 5; i++) dice_no[i] = 0;
    adj = 0;
    if (diff_opt == 0) adj = -2;
    if (diff_opt == 2) adj = 2;
    for (i = 0; i < 12; i++) {
        unit_side[i] = i < 6 ? 0 : 1;
        unit_x[i] = sx[i];
        unit_y[i] = sy[i];
        unit_done[i] = 0;
        if (i < 6)
            unit_str[i] = base_fr[i] + rnd(3);
        else
            unit_str[i] = base_al[i - 6] + adj
                + rnd(3);
        if (unit_str[i] < 4) unit_str[i] = 4;
    }
    msg_buf[0] = 0;
    msg_timer = 0;
    game_state = 2;
    field_full = 1;
    sync_score();
    draw_field();
    set_msg("SEU TURNO");
    hud_dirty = 1;
    draw_field();
}
static int manhattan(int x1, int y1, int x2, int y2)
{
    int d;
    d = x1 - x2;
    if (d < 0) d = -d;
    if (y1 > y2) d += y1 - y2;
    else d += y2 - y1;
    return d;
}
static int passable_empty(int x, int y)
{
    if (x < 0 || x > 7 || y < 0 || y > 5)
        return 0;
    if (terrain_at(x, y) == '~') return 0;
    if (unit_at(x, y) >= 0) return 0;
    return 1;
}
static int can_move_to(int u, int x, int y)
{
    int d, mx, my;
    if (!passable_empty(x, y)) return 0;
    d = manhattan(unit_x[u], unit_y[u], x, y);
    if (d == 1) return 1;
    if (d != 2) return 0;
    /* caminho em L com meio livre */
    mx = x;
    my = unit_y[u];
    if (passable_empty(mx, my)) return 1;
    mx = unit_x[u];
    my = y;
    if (passable_empty(mx, my)) return 1;
    /* reto: casa do meio */
    mx = (unit_x[u] + x) / 2;
    my = (unit_y[u] + y) / 2;
    if (passable_empty(mx, my)) return 1;
    return 0;
}
static void sort_desc(int *a, int n)
{
    int i, j, tmp;
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (a[j] > a[i]) {
                tmp = a[i];
                a[i] = a[j];
                a[j] = tmp;
            }
}
static void do_attack(int atk, int def)
{
    int na, nd, i, pairs, la, ld;
    int da[3], dd[2];
    na = unit_str[atk] / 4;
    if (na < 1) na = 1;
    if (na > 3) na = 3;
    nd = unit_str[def] / 5;
    if (nd < 1) nd = 1;
    if (nd > 2) nd = 2;
    for (i = 0; i < na; i++) da[i] = rnd(6) + 1;
    for (i = 0; i < nd; i++) dd[i] = rnd(6) + 1;
    sort_desc(da, na);
    sort_desc(dd, nd);
    if (is_objective(unit_x[def], unit_y[def]))
        dd[0] += 1;
    pairs = na < nd ? na : nd;
    la = 0;
    ld = 0;
    for (i = 0; i < pairs; i++) {
        if (da[i] > dd[i]) ld++;
        else la++;
    }
    dice_atk_n = na;
    dice_def_n = nd;
    for (i = 0; i < 5; i++) dice_no[i] = 0;
    for (i = 0; i < na; i++) dice_no[i] = da[i];
    for (i = 0; i < nd; i++) dice_no[3 + i] = dd[i];
    last_loss_atk = la;
    last_loss_def = ld;
    unit_str[atk] -= la;
    unit_str[def] -= ld;
    losses_no[unit_side[atk]] += la;
    losses_no[unit_side[def]] += ld;
    attacks_no++;
    if (unit_side[atk] == 0) shots_no++;
    if (unit_str[def] <= 0) {
        unit_str[def] = 0;
        kills_no++;
        if (unit_str[atk] > 0) {
            unit_x[atk] = unit_x[def];
            unit_y[atk] = unit_y[def];
        }
    }
    if (unit_str[atk] <= 0) unit_str[atk] = 0;
    unit_done[atk] = 1;
    map_dirty = 1;
    hud_dirty = 1;
    recount();
}
static void do_move(int u, int x, int y)
{
    unit_x[u] = x;
    unit_y[u] = y;
    unit_done[u] = 1;
    moves_no++;
    map_dirty = 1;
    hud_dirty = 1;
    recount();
}
static void start_player_turn(void)
{
    int i;
    for (i = 0; i < 12; i++) unit_done[i] = 0;
    phase_no = 0;
    turn_no = 0;
    sel_no = -1;
    set_msg("SEU TURNO");
    map_dirty = 1;
    hud_dirty = 1;
}
static void end_player_turn(void)
{
    int i;
    if (phase_no != 0) return;
    sel_no = -1;
    phase_no = 1;
    turn_no = 1;
    cpu_idx = 6;
    cpu_timer = 0;
    for (i = 6; i < 12; i++) unit_done[i] = 0;
    set_msg("CPU JOGANDO");
    map_dirty = 1;
    hud_dirty = 1;
}
static void cpu_step(void)
{
    int u, i, x, y, best, best_score, score_v;
    int tx, ty, d;
    while (cpu_idx < 12
           && unit_str[cpu_idx] <= 0)
        cpu_idx++;
    if (cpu_idx >= 12) {
        if (round_no >= max_rounds) {
            game_over();
            return;
        }
        round_no++;
        give_reinforcements();
        start_player_turn();
        return;
    }
    u = cpu_idx;
    cpu_idx++;
    cpu_plays++;
    /* atacar vizinho mais fraco, se
     * nao estiver muito mais fraco;
     * no facil, as vezes hesita */
    best = -1;
    for (i = 0; i < 6; i++) {
        if (unit_str[i] <= 0) continue;
        d = manhattan(unit_x[u], unit_y[u],
                      unit_x[i], unit_y[i]);
        if (d != 1) continue;
        if (best < 0
            || unit_str[i] < unit_str[best])
            best = i;
    }
    if (best >= 0) {
        int go;
        go = 1;
        if (diff_opt == 0 && rnd(3) == 0) go = 0;
        if (unit_str[u] + 4 < unit_str[best]
            && diff_opt != 2)
            go = 0;
        if (go) {
            cursor_no = unit_y[best] * 8
                + unit_x[best];
            do_attack(u, best);
            sfx_boom();
            draw_field();
            check_end();
            return;
        }
    }
    /* mover: aproximar do frances mais
     * perto e de objetivos */
    best_score = -9999;
    tx = unit_x[u];
    ty = unit_y[u];
    for (y = 0; y < 6; y++)
        for (x = 0; x < 8; x++) {
            if (!can_move_to(u, x, y)) continue;
            d = 99;
            for (i = 0; i < 6; i++) {
                int dd;
                if (unit_str[i] <= 0) continue;
                dd = manhattan(x, y, unit_x[i],
                               unit_y[i]);
                if (dd < d) d = dd;
            }
            score_v = -d * 10;
            if (is_objective(x, y)) score_v += 25;
            if (d == 1) score_v += 15;
            score_v += rnd(4);
            if (score_v > best_score) {
                best_score = score_v;
                tx = x;
                ty = y;
            }
        }
    if (tx != unit_x[u] || ty != unit_y[u]) {
        cursor_no = ty * 8 + tx;
        do_move(u, tx, ty);
        sfx_flag();
    } else {
        unit_done[u] = 1;
    }
    draw_field();
    check_end();
}
static void reject(const char *s)
{
    rejected_no++;
    set_msg(s);
    sfx_bad();
    hud_dirty = 1;
    draw_field();
}
static void player_action(void)
{
    int cx, cy, u, d;
    if (phase_no != 0) return;
    cx = cursor_no % 8;
    cy = cursor_no / 8;
    u = unit_at(cx, cy);
    if (sel_no < 0) {
        if (u < 0 || unit_side[u] != 0) {
            reject("ESCOLHA UM CORPO");
            return;
        }
        if (unit_done[u]) {
            reject("JA AGIU");
            return;
        }
        sel_no = u;
        set_msg(unit_name[u]);
        map_dirty = 1;
        hud_dirty = 1;
        sfx_ok();
        draw_field();
        return;
    }
    if (u == sel_no) {
        /* selecionar de novo: corpo
         * passa a vez nesta rodada */
        unit_done[sel_no] = 1;
        sel_no = -1;
        set_msg("PASSOU");
        map_dirty = 1;
        hud_dirty = 1;
        draw_field();
        return;
    }
    if (u >= 0 && unit_side[u] == 1) {
        d = manhattan(unit_x[sel_no],
                      unit_y[sel_no], cx, cy);
        if (d != 1) {
            reject("SO VIZINHO");
            return;
        }
        do_attack(sel_no, u);
        sel_no = -1;
        set_msg("COMBATE");
        sfx_boom();
        draw_field();
        check_end();
        return;
    }
    if (u >= 0 && unit_side[u] == 0) {
        if (unit_done[u]) {
            reject("JA AGIU");
            return;
        }
        sel_no = u;
        set_msg(unit_name[u]);
        map_dirty = 1;
        hud_dirty = 1;
        draw_field();
        return;
    }
    if (!can_move_to(sel_no, cx, cy)) {
        reject("NAO PODE MOVER");
        return;
    }
    do_move(sel_no, cx, cy);
    sel_no = -1;
    set_msg("AVANCOU");
    sfx_ok();
    draw_field();
}
static void move_cursor(int dx, int dy)
{
    int cx, cy, old;
    cx = cursor_no % 8;
    cy = cursor_no / 8;
    old = cursor_no;
    cx += dx;
    cy += dy;
    if (cx < 0) cx = 0;
    if (cx > 7) cx = 7;
    if (cy < 0) cy = 0;
    if (cy > 5) cy = 5;
    cursor_no = cy * 8 + cx;
    if (cursor_no != old) {
        draw_cell(old % 8, old / 8);
        draw_cell(cx, cy);
        if (hud_dirty == 0) hud_dirty = 2;
        sfx_flag();
    }
}
static void play_frame(int input)
{
    int edge, delay;
    edge = input & ~prev_input;
    prev_input = input;
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0 && hud_dirty == 0)
            hud_dirty = 2;
    }
    if (phase_no == 1) {
        delay = 42 - spd_opt * 11;
        if (delay < 8) delay = 8;
        cpu_timer++;
        if (cpu_timer >= delay) {
            cpu_timer = 0;
            cpu_step();
        } else
            draw_field();
        return;
    }
    if (phase_no != 0) {
        draw_field();
        return;
    }
    {
        int i, pending;
        pending = 0;
        for (i = 0; i < 6; i++)
            if (unit_str[i] > 0 && !unit_done[i])
                pending++;
        if (pending == 0) {
            end_player_turn();
            draw_field();
            return;
        }
    }
    if (control_joystick_mode) {
        if (edge & MOVE_LEFT) move_cursor(-1, 0);
        else if (edge & MOVE_RIGHT)
            move_cursor(1, 0);
        else if (edge & MOVE_DOWN)
            move_cursor(0, 1);
        else if (edge & MOVE_UP)
            move_cursor(0, -1);
        else if (edge & MOVE_FIRE) {
            player_action();
            return;
        }
        draw_field();
    } else {
        if (ev_char == 'O') move_cursor(-1, 0);
        else if (ev_char == 'P') move_cursor(1, 0);
        else if (ev_char == 'A') move_cursor(0, -1);
        else if (ev_char == 'Z') move_cursor(0, 1);
        else if (ev_char == 'N') {
            end_player_turn();
            draw_field();
            return;
        } else if (ev_char == 'M'
                   || ev_char == '\\') {
            player_action();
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
    round_no = 12301;
    skill_mode = 1;
    players_mode = 0;
    diff_opt = 1;
    rounds_opt = 0;
    spd_opt = 1;
    winner_no = -1;
    sel_no = -1;
    rng_state = 18051202 % 32749;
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
        rng_state += 7;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'A') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                draw_title_status();
            } else if (ev_char == 'Z') {
                rounds_opt = rounds_opt ? 0 : 1;
                players_mode = rounds_opt;
                max_rounds = rounds_opt ? 12 : 8;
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
