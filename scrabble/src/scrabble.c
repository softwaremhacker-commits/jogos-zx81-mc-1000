/*
 * SCRABBLE -> CCE MC-1000
 * Confirmacao da edicao: nao ha edicao
 * completa oficial de Scrabble para o
 * ZX81 nas listas consultadas; a edicao
 * classica e Computer Scrabble (Psion/
 * Sinclair Research, 1983) para o ZX
 * Spectrum 48K. No ZX81 constam Scrabble
 * Scorer (16K, editora nao registrada,
 * Sinclair Library/ZXDB) e ZXrabble, do
 * pacote Wordplay 2 (Orbyte, citado na
 * SYNC v3 n3, 1983): 7 letras para formar
 * a palavra mais longa. Slug scrabble
 * conferido com grep -i contra o
 * CATALOGO-ZX81.md e o repo/: ausente
 * dos dois. Recriacao original das regras
 * publicas do jogo de tabuleiro, sem ROM,
 * codigo ou arte copiados.
 * Adaptacoes declaradas: grade 9x9 (nao
 * 15x15), casas de premio proprias,
 * dicionario embutido reduzido (18
 * palavras de 4-5 letras em pt-BR sem
 * acentos; cruzamentos de 2-3 letras
 * livres), valores
 * de letras aproximados, jogador contra
 * o computador, rodadas contadas, bingo
 * de 30 ao usar as 7 letras, sem coringa.
 * Opcoes no titulo: A dificuldade da CPU
 * FACIL/NORMAL/DIFICIL, Z rodadas
 * 6/10/14, 2 premio COM/SEM.
 * Teclado: O/P/A/Z move (a direcao segue
 * o eixo do movimento), M gira, ESPACO
 * digita (letras do suporte), ENTER
 * confirma a jogada ao digitar e pausa
 * ao mover, ] desfaz letra, T troca as
 * letras e passa a vez, V passa a vez,
 * Joystick 1:
 * direcoes movem; fogo abre o seletor do
 * suporte (cima/baixo giram, fogo coloca,
 * esquerda desfaz, direita confirma a
 * jogada; girar ate SAIR e fogo volta).
 * Q e o baixo do joystick 1. Nao misture
 * os controles: quem comeca escolhe.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 117, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (pretas sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * grade e suporte em letras de bloco,
 * EMU1000 nao renderiza SG6).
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
 * boi vermelho, nota verde */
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
    if (ch == '!') return font[38];
    if (ch == '/') return font[41];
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
    /* matriz completa: linha r pelo latch
     * ~(1<<r), bit = grupo de colunas.
     * Grupos: @ABCDEFG / HIJKLMNO /
     * PQRSTUVW / XYZ[\]^_ ([ = ENTER,
     * \ = espaco, ] = apaga) / 01234567 /
     * 89:;,-./  (I/Q/Y/1/9 sao tambem o
     * joystick 1: so valem como letra no
     * modo teclado) */
    static const char cols[] = "@HPX08";
    static unsigned char prev_rows[8];
    unsigned char rows, fresh;
    int r, g;
    ev_char = 0;
    for (r = 0; r < 8; r++) {
        rows = scan_line((unsigned char)~(1 << r));
        fresh = rows & (unsigned char)~prev_rows[r];
        prev_rows[r] = rows;
        if (fresh && !ev_char)
            for (g = 0; g < 6; g++)
                if (fresh & (1 << g)) {
                    ev_char = cols[g] + r;
                    break;
                }
    }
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
        /* joystick 1 na linha Y1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O esquerda, P direita, A sobe,
         * Z desce, M gira a palavra (seguradas).
         * Q nao e usado no teclado: e o baixo
         * do joystick 1 */
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;
        if (y1 & 0x01) input |= MOVE_UP;
        if (scan_line(0xFB) & 0x08) input |= MOVE_DOWN;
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
/* ---------------- o jogo: SCRABBLE ----------------
 * Grade 9x9 adaptada: forme palavras
 * cruzadas com as 7 letras do suporte,
 * ligando nas letras do tabuleiro (a
 * primeira passa pelo centro). Casas de
 * premio: ponto azul dobra a letra, casa
 * vermelha triplica a letra ou dobra/
 * triplica a palavra (cantos). Palavra
 * fora do dicionario embutido, cruzamento
 * invalido ou sem ligacao: jogada
 * recusada, -5 pontos e conta erro (8
 * erros encerram). Depois da sua jogada
 * a CPU joga com o suporte dela. Vence
 * quem somar mais ao fim das rodadas. */
#define GRID_W 9
#define GRID_H 9
#define MAX_ERRORS 8
#define RACK_N 7

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode, cur_player;
int timer_no, cross_no, exit_open;
int kills_no, quota_no;
int cell_x, cell_y, treasure_got, clues_no;
int enemy_no, exit_x, exit_y, treasure_left, facing_no;
int guard_no, reveal_no;
int speed_no, scroll_no;
char cur_word[8];
int word_len, errors_no, max_errors;

/* estado proprio (lido pelo smoke, sem
 * pokes): grid_cells = tabuleiro (0 =
 * vazia), player_cells = letras pendentes
 * da jogada atual, given_cells = 1 nas
 * letras colocadas pela CPU */
char grid_cells[GRID_W * GRID_H];
char player_cells[GRID_W * GRID_H];
unsigned char given_cells[GRID_W * GRID_H];
char rack[RACK_N + 1];
char cpu_rack[RACK_N + 1];
unsigned char rack_used[RACK_N];
int cpu_score, pending_no, tiles_left;
int dir_mode, edit_mode, sel_idx;
int last_gain, cpu_gain, board_no;
char last_word[8];
char cpu_word[8];

int diff_opt, words_opt, tempo_opt;
static char msg_buf[16];
static int lines_valid;
static int hud_key_a, hud_key_b;
static int prev_input, repeat_timer, sec_timer;
static int blink_no;
static unsigned int rng_state;
static unsigned char pend_x[RACK_N];
static unsigned char pend_y[RACK_N];
static unsigned char pend_idx[RACK_N];
static int pend_rack[RACK_N];

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};
static const int rounds_tab[3] = { 6, 10, 14 };

/* casas de premio 9x9: . normal, 2 dobra
 * letra, 3 triplica letra, 4 dobra
 * palavra, 5 triplica palavra, * centro
 * (dobra palavra) */
static const char *const prem_tab =
    "5..2.2..5"
    ".4..3..4."
    "..4...4.."
    "2..4.4..2"
    ".3..*..3."
    "2..4.4..2"
    "..4...4.."
    ".4..3..4."
    "5..2.2..5";

/* valores aproximados das letras */
static const unsigned char let_val[26] = {
    1,3,2,2,1,4,4,4,1,5,10,2,1,3,1,2,6,1,
    1,1,1,4,10,8,10,8
};
/* saco de letras (frequencia pt-BR) */
static const char *const bag_tab =
    "AAAAAAAAEEEEEEEIIIIOOOOSSSUUUMMRR"
    "TTTDDLLCCPPNNBBFGHVJQXZKWYAEIOU";

/* dicionario embutido pt-BR sem acentos,
 * agrupado por tamanho (2..7) para a
 * busca ser rapida; dict_first[k] e o
 * indice da primeira palavra de tamanho
 * k+2 */
/* dicionario empacotado (palavras
 * separadas por ponto) para caber */
static const char *const dict_packed =
    "RATO.OLHO.VIDA.JOGO.LEAO.PEIXE.AMIGO.TEMPO.C"
    "HUVA.PRATA.PEDRA.CAMPO.MONTE.NARIZ.CARTA.CAR"
    "RO.PONTE.LEITE.";
#define DICT_N 18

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


static unsigned int rnd(void)
{
    rng_state = rng_state * 251U + 11U;
    return (rng_state >> 8) & 0xFF;
}

static char draw_tile(void)
{
    if (tiles_left > 0)
        tiles_left--;
    return bag_tab[rnd() & 63];
}

static int dict_has(const char *w, unsigned char len)
{
    const char *p;
    unsigned char i, ok;
    if (len < 2 || len > 7)
        return 0;
    p = dict_packed;
    while (*p) {
        ok = 1;
        for (i = 0; i < len; i++)
            if (p[i] != w[i]) {
                ok = 0;
                break;
            }
        if (ok && p[len] == '.')
            return 1;
        while (*p && *p != '.')
            p++;
        if (*p)
            p++;
    }
    return 0;
}

static int board_at(unsigned char x, unsigned char y)
{
    if (x >= GRID_W || y >= GRID_H)
        return 0;
    return grid_cells[y * GRID_W + x];
}

/* cruzamento perpendicular de uma letra
 * nova em (x,y): palavra formada tem de
 * estar no dicionario (ou ser so ela) */
static int cross_ok(unsigned char x, unsigned char y,
                    unsigned char dir, char ch)
{
    char buf[10];
    unsigned char dx, dy, sx, sy, n, cx, cy;
    dx = dir ? 1 : 0;
    dy = dir ? 0 : 1;
    sx = x;
    sy = y;
    while (board_at(sx - dx, sy - dy)) {
        sx -= dx;
        sy -= dy;
    }
    n = 0;
    cx = sx;
    cy = sy;
    for (;;) {
        if (cx == x && cy == y)
            buf[n++] = ch;
        else if (board_at(cx, cy))
            buf[n++] = (char)board_at(cx, cy);
        else
            break;
        cx += dx;
        cy += dy;
        if (cx >= GRID_W || cy >= GRID_H)
            break;
    }
    /* cruzamentos de 2-3 letras sao livres
     * (dicionario reduzido, adaptacao) */
    if (n < 4)
        return 1;
    buf[n] = 0;
    return dict_has(buf, n);
}

static int prem_at(unsigned char x, unsigned char y)
{
    return prem_tab[y * GRID_W + x];
}

static int tmp_used[RACK_N];

/* colocacao valida? devolve pontos ou -1;
 * marca em tmp_used os indices do suporte
 * usados (para apply_best) */
static int place_valid(const char *w, unsigned char len,
                       unsigned char x, unsigned char y,
                       unsigned char dir,
                       const char *rk)
{
    unsigned char i, j, cx, cy, dx, dy;
    unsigned char news, touch, center, f;
    int sum, mult, v, pp;
    char avail[RACK_N];
    news = 0; touch = 0; center = 0;
    sum = 0; mult = 1;
    dx = dir ? 0 : 1;
    dy = dir ? 1 : 0;
    for (i = 0; i < RACK_N; i++) {
        avail[i] = rk[i];
        tmp_used[i] = -1;
    }
    if (board_at(x - dx, y - dy))
        return -1;
    cx = x;
    cy = y;
    for (i = 0; i < len; i++) {
        if (cx >= GRID_W || cy >= GRID_H)
            return -1;
        if (cx == 4 && cy == 4)
            center = 1;
        v = let_val[w[i] - 'A'];
        if (board_at(cx, cy)) {
            if (board_at(cx, cy) != w[i])
                return -1;
            touch = 1;
        } else {
            news++;
            pp = tempo_opt ? prem_at(cx, cy) : '.';
            if (pp == '2') v <<= 1;
            else if (pp == '3') v += v << 1;
            else if (pp == '4' || pp == '*')
                mult <<= 1;
            else if (pp == '5')
                mult += mult << 1;
            if (board_at(cx + 1, cy)
                || board_at(cx - 1, cy)
                || board_at(cx, cy + 1)
                || board_at(cx, cy - 1))
                touch = 1;
            f = 255;
            for (j = 0; j < RACK_N; j++)
                if (avail[j] == w[i]) {
                    f = j;
                    break;
                }
            if (f == 255)
                return -1;
            avail[f] = 0;
            tmp_used[f] = i;
        }
        sum += v;
        cx += dx;
        cy += dy;
    }
    if (board_at(cx, cy))
        return -1;
    if (news == 0)
        return -1;
    if (board_no == 0) {
        if (!center)
            return -1;
    } else if (!touch)
        return -1;
    cx = x;
    cy = y;
    for (i = 0; i < len; i++) {
        if (!board_at(cx, cy)
            && !cross_ok(cx, cy, dir, w[i]))
            return -1;
        cx += dx;
        cy += dy;
    }
    sum *= mult;
    if (news == RACK_N)
        sum += 30;
    return sum;
}

/* busca de jogada: mode 0 primeira valida
 * (FACIL), 1 melhor com ate 5 letras novas
 * (NORMAL), 2 melhor de todas (DIFICIL e
 * dica). Resultado em best_*; -1 se nada. */
static char best_word[8];
static int best_x, best_y, best_dir, best_len;
static int search_move(const char *rk, int mode)
{
    const char *p;
    char w[10];
    unsigned char len, dir, x, y, k;
    int sc, best;
    best = -1;
    best_word[0] = 0;
    /* comeca num ponto sorteado do
     * dicionario e da a volta uma vez */
    p = dict_packed + (rnd() & 255);
    while (*p && *p != '.')
        p++;
    if (*p)
        p++;
    for (k = 0; k < DICT_N; k++) {
        if (!*p)
            p = dict_packed;
        len = 0;
        while (p[len] && p[len] != '.') {
            w[len] = p[len];
            len++;
        }
        w[len] = 0;
        p += len + 1;
        for (dir = 0; dir < 2; dir++)
            for (y = 0; y <= (dir ? GRID_H - len
                                   : GRID_H - 1); y++)
                for (x = 0; x <= (dir ? GRID_W - 1
                                       : GRID_W - len);
                     x++) {
                    sc = place_valid(w, len, x, y,
                                     dir, rk);
                    if (sc < 0)
                        continue;
                    if (mode == 0
                        || (mode == 1 && sc >= 18)) {
                        scopy(best_word, w);
                        best_x = x; best_y = y;
                        best_dir = dir;
                        best_len = len;
                        return sc;
                    }
                    if (sc > best) {
                        best = sc;
                        scopy(best_word, w);
                        best_x = x; best_y = y;
                        best_dir = dir;
                        best_len = len;
                    }
                }
    }
    return best;
}

/* suporte inicial/trocado ganha as letras
 * de uma palavra de 5 do dicionario mais
 * 2 sorteadas: sempre ha jogada possivel;
 * nas reposicoes vale o saco, e sem
 * jogada o jogador troca (T) ou passa */
static void seed_rack(char *rk)
{
    const char *p;
    unsigned char i, len;
    p = dict_packed + (rnd() & 255);
    for (;;) {
        while (*p && *p != '.')
            p++;
        if (!*p)
            p = dict_packed;
        else
            p++;
        len = 0;
        while (p[len] && p[len] != '.')
            len++;
        if (len == 5)
            break;
    }
    for (i = 0; i < RACK_N; i++)
        rk[i] = i < len ? p[i] : draw_tile();
    rk[RACK_N] = 0;
}

static void rack_fill(char *rk)
{
    int i;
    for (i = 0; i < RACK_N; i++)
        if (!rk[i])
            rk[i] = draw_tile();
    rk[RACK_N] = 0;
}


/* ---------------- desenho ----------------
 * CG6/RG6: celula 11x11, grade x=14..113
 * y=34..133, suporte abaixo. SG6: celula
 * 4x4, grade x=0..36 y=4..40, suporte e
 * placar a direita em blocos. */
#ifdef SG6
#define GX 0
#define GY 4
#define CW 4
#define CH 4
#else
#define GX 14
#define GY 34
#define CW 11
#define CH 11
#endif
#ifdef SG6
/* letras de bloco 3x4 desenhadas para a
 * grade: as 26 sao distintas entre si
 * (a mini 3x3 do painel confunde H/M/N/W) */
static const unsigned int sg_font4[26] = {
    0x57D, 0xDAE, 0x723, 0xD6E, 0xFA7, 0xFA4,
    0x72B, 0xBED, 0xE97, 0x26A, 0xBAD, 0x927,
    0xF6D, 0xD6D, 0x56A, 0xD74, 0x573, 0xD75,
    0x70E, 0xE92, 0xB6F, 0xB6A, 0xB7F, 0xA95,
    0xB52, 0xE57
};

static void sg_text4(int x, int y, const char *s,
                     unsigned char c)
{
    unsigned char r, col;
    unsigned int g;
    for (; *s; s++) {
        if (*s >= 'A' && *s <= 'Z') {
            g = sg_font4[*s - 'A'];
            for (r = 0; r < 4; r++)
                for (col = 0; col < 3; col++)
                    if (((g >> (9 - r * 3)) & 7)
                        & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        }
        x += 4;
    }
}
#endif

static void draw_cursor_box(int x, int y)
{
#ifdef SG6
    sg_plot_el(x + 3, y, C_ACC);
    sg_plot_el(x + 3, y + 3, C_ACC);
    sg_plot_el(x, y + 3, C_ACC);
#else
    rect(x, y, CW, 1, C_ACC);
    rect(x, y + CH - 1, CW, 1, C_ACC);
    rect(x, y, 1, CH, C_ACC);
    rect(x + CW - 1, y, 1, CH, C_ACC);
#endif
}

static void draw_cell(unsigned char cx, unsigned char cy)
{
    int idx, x, y, p;
    unsigned char bg, c;
    char buf[2];
    idx = cy * GRID_W + cx;
    x = GX + cx * CW;
    y = GY + cy * CH;
    p = prem_at(cx, cy);
    buf[0] = player_cells[idx]
        ? player_cells[idx] : grid_cells[idx];
    buf[1] = 0;
#ifdef SG6
    rect_el(x, y, CW, CH, 4);
    if (buf[0]) {
        c = player_cells[idx] ? 0
            : given_cells[idx] ? 3 : 1;
        sg_text4(x, y, buf, c);
    } else
        sg_plot_el(x + 1, y + 1,
                   p == '2' ? 2
                   : p == '4' || p == '*' ? 1
                   : p == '.' ? 2 : 3);
#else
#ifdef MONO
    bg = player_cells[idx] ? 0 : 1;
    c = player_cells[idx] ? 1 : 0;
#else
    if (player_cells[idx]) {
        bg = 0; c = 1;
    } else if (grid_cells[idx]) {
        bg = given_cells[idx] ? 3 : 1;
        c = given_cells[idx] ? 1 : 2;
    } else if (p == '5' || p == '3') {
        bg = 3; c = 1;
    } else if (p == '4' || p == '*') {
        bg = 1; c = 2;
    } else if (p == '2') {
        bg = 2; c = 1;
    } else {
        bg = 0; c = 1;
    }
#endif
    rect(x, y, CW, CH, bg);
#ifdef MONO
    rect(x, y, CW, 1, 0);
    rect(x, y, 1, CH, 0);
    if (cx == GRID_W - 1)
        rect(x + CW - 1, y, 1, CH, 0);
    if (cy == GRID_H - 1)
        rect(x, y + CH - 1, CW, 1, 0);
    if (grid_cells[idx] && given_cells[idx]
        && !player_cells[idx])
        rect(x + 1, y + CH - 2, CW - 2, 1, 0);
#endif
    if (buf[0])
        draw_text_xy(x + 2, y + 1, buf, c, 2);
    else if (p != '.')
        rect(x + 4, y + 4, 3, 3, c);
#endif
    if (cx == cell_x && cy == cell_y
        && game_state == 2 && !(blink_no & 16))
        draw_cursor_box(x, y);
}

static void draw_grid_full(void)
{
    unsigned char cx, cy;
    for (cy = 0; cy < GRID_H; cy++)
        for (cx = 0; cx < GRID_W; cx++)
            draw_cell(cx, cy);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 11700 + level_no;
    lives = MAX_ERRORS - errors_no;
    quota_no = rounds_tab[words_opt];
    enemy_no = cpu_score;
    guard_no = edit_mode;
    target_x = cell_x;
    target_y = cell_y;
    exit_x = pending_no;
    exit_y = dir_mode;
    facing_no = dir_mode;
    player_x = cell_x;
    player_y = cell_y;
    cross_no = board_no;
    treasure_left = tiles_left;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}


/* suporte do jogador + ultima jogada */
static void draw_rack(void)
{
    char buf[36];
    int i;
#ifdef SG6
    rect_el(37, 4, 27, 36, 4);
    draw_text_xy(37, 4, "VOCE", C_TXT, 1);
    buf[0] = 0;
    pair(buf, "", (int)score);
    draw_text_xy(37, 10, buf, C_ACC, 1);
    draw_text_xy(37, 16, "CPU", C_TXT, 1);
    buf[0] = 0;
    pair(buf, "", cpu_score);
    draw_text_xy(37, 22, buf, C_ACC, 1);
    for (i = 0; i < RACK_N; i++) {
        buf[0] = rack_used[i] ? '-' : rack[i];
        buf[1] = 0;
        sg_text4(37 + (i & 3) * 5,
                 29 + (i >> 2) * 5, buf,
                 rack_used[i] ? 2 : 1);
    }
#else
    rect(0, 136, 128, 38, C_BG);
    draw_text_xy(2, 138, "SUPORTE", C_ACC, 1);
    for (i = 0; i < RACK_N; i++) {
        buf[0] = rack_used[i] ? '-' : rack[i];
        buf[1] = 0;
        draw_text_xy(38 + i * 12, 136, buf,
                     rack_used[i] ? C_BG : C_TXT,
                     2);
    }
    buf[0] = 0;
    if (cpu_word[0]) {
        scat(buf, "CPU ");
        scat(buf, cpu_word);
        pair(buf, " +", cpu_gain);
    } else if (last_word[0]) {
        scat(buf, "VOCE ");
        scat(buf, last_word);
        pair(buf, " +", last_gain);
    }
    draw_text_xy(2, 158, buf, C_TXT, 1);
#endif
}

static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score + (cpu_score << 3) + time_left;
    kb = (errors_no << 8) + (msg_id << 4)
         + (level_no << 4) + pending_no
         + (edit_mode << 2) + dir_mode;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
#ifndef SG6
    buf[0] = 0;
    pair(buf, "VOCE", (int)score);
    pair(buf, " CPU", cpu_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "ROD ", level_no);
    pair(buf, "/", rounds_tab[words_opt]);
    pair(buf, " ER", errors_no);
    panel_line(1, buf, C_ACC);
#endif
    panel_line(11, msg_buf[0] ? msg_buf
               : edit_mode ? "DIGITAR" : "MOVER",
               msg_buf[0] ? C_TXT : C_ACC);
    lines_valid = 1;
}

static void hud_refresh(void)
{
    lines_valid = 0;
    draw_hud();
}

static void msg_refresh(const char *m)
{
    set_msg(m);
    hud_refresh();
}

static void draw_field_full(void)
{
    clear_screen();
    draw_grid_full();
    draw_rack();
    hud_refresh();
    sync_score();
}

/* ---------------- telas ---------------- */

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[2] = {
        "M JOGA", "CRUZE"
    };
    clear_screen();
    panel_line(0, "SCRABBLE", C_ACC);
    panel_line(1, "CRUZE", C_TXT);
    panel_line(3, "PEIXE", 0);
    panel_lines(ls, 2, 7);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, mode_tab[diff_opt]);
    panel_line(9, buf, C_ACC);
    lines_valid = 1;
    buf[0] = 0;
    pair(buf, "Z RODADAS ",
         rounds_tab[words_opt]);
    panel_line(10, buf, C_TXT);
    panel_line(11, tempo_opt ? "2 PREMIO COM"
                             : "2 PREMIO SEM",
               C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[5] = {
        "CENTRO",
        "OPAZ",
        "ESPACO",
        "ENTER",
        "TROCA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 5, 2);
    panel_line(10, "JOY FOGO", C_TXT);
    panel_line(11, "M TITULO", C_TXT);
}

static void draw_end(void)
{
    char buf[36];
    clear_screen();
    panel_line(0, "FIM", C_ACC);
    panel_line(1, game_state == 5
               ? "ERROS!"
               : (int)score > cpu_score
                 ? "VOCE VENCEU!"
                 : (int)score < cpu_score
                   ? "CPU VENCEU" : "EMPATE",
               C_TXT);
    buf[0] = 0;
    pair(buf, "VOCE ", (int)score);
    pair(buf, " CPU ", cpu_score);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "JOGADAS ", hits_no);
    pair(buf, " REC", (int)hi_score);
    panel_line(8, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void setup_game(void)
{
    int i;
    games++;
    score = 0;
    cpu_score = 0;
    level_no = 1;
    hits_no = 0;
    deaths = 0;
    shots_no = 0;
    clues_no = 0;
    errors_no = 0;
    end_reason = 0;
    max_errors = MAX_ERRORS;
    board_no = 0;
    pending_no = 0;
    tiles_left = 80;
    rng_state = (unsigned int)(12345 + games * 777
                               + frame_no * 13);
    memset(grid_cells, 0, GRID_W * GRID_H);
    memset(player_cells, 0, GRID_W * GRID_H);
    memset(given_cells, 0, GRID_W * GRID_H);
    memset(rack_used, 0, RACK_N);
    seed_rack(rack);
    seed_rack(cpu_rack);
    last_word[0] = 0;
    cpu_word[0] = 0;
    last_gain = 0;
    cpu_gain = 0;
    cell_x = 4;
    cell_y = 4;
    dir_mode = 0;
    edit_mode = 0;
    sel_idx = 0;
    time_left = 0;
    sec_timer = 0;
    prev_input = 15;
    repeat_timer = 0;
    set_msg("");
    game_state = 2;
    draw_field_full();
}

static void game_over(int reason)
{
    end_reason = reason;
    deaths++;
    game_state = 5;
    draw_end();
    sync_score();
}

static void finish_match(void)
{
    sfx_fanfare();
    game_state = 4;
    draw_end();
    sync_score();
}

/* ---------------- jogada do jogador ------- */

static void clear_pending(void)
{
    int i;
    for (i = 0; i < pending_no; i++) {
        player_cells[pend_idx[i]] = 0;
        rack_used[pend_rack[i]] = 0;
        draw_cell(pend_x[i], pend_y[i]);
    }
    pending_no = 0;
    draw_rack();
}

static void cpu_turn(void)
{
    int gain;
    msg_refresh("CPU...");
    gain = search_move(cpu_rack, diff_opt);
    if (gain >= 0) {
    unsigned char i, cx, cy;
    place_valid(best_word, best_len, best_x,
                best_y, best_dir, cpu_rack);
    for (i = 0; i < RACK_N; i++)
        if (tmp_used[i] >= 0)
            cpu_rack[i] = 0;
    for (i = 0; i < best_len; i++) {
        cx = best_x + (best_dir ? 0 : i);
        cy = best_y + (best_dir ? i : 0);
        if (!board_at(cx, cy)) {
            grid_cells[cy * GRID_W + cx] =
                best_word[i];
            given_cells[cy * GRID_W + cx] =
                (unsigned char)(1);
            board_no++;
        }
    }
    rack_fill(cpu_rack);
        cpu_score += gain;
        cpu_gain = gain;
        scopy(cpu_word, best_word);
        sfx_flag();
    } else {
        cpu_gain = 0;
        scopy(cpu_word, "PASSOU");
    }
    draw_grid_full();
    draw_rack();
    if (level_no >= rounds_tab[words_opt]) {
        finish_match();
        return;
    }
    level_no++;
    msg_refresh("");
    sync_score();
}

static void reject_move(const char *why)
{
    errors_no++;
    shots_no++;
    if (score >= 5)
        score -= 5;
    else
        score = 0;
    sfx_bad();
    clear_pending();
    set_msg(why);
    if (errors_no >= MAX_ERRORS) {
        game_over(1);
        return;
    }
    hud_refresh();
    sync_score();
}

static void confirm_move(void)
{
    char w[10];
    char fake[RACK_N + 1];
    unsigned char i, a0, a1, fx, len, cx, cy;
    unsigned char sx, sy;
    int gain;
    if (pending_no == 0) {
        msg_refresh("SEM LETRAS");
        return;
    }
    a0 = a1 = dir_mode ? pend_y[0] : pend_x[0];
    fx = dir_mode ? pend_x[0] : pend_y[0];
    for (i = 0; i < pending_no; i++) {
        unsigned char a, b;
        a = dir_mode ? pend_y[i] : pend_x[i];
        b = dir_mode ? pend_x[i] : pend_y[i];
        if (b != fx) {
            reject_move("UMA LINHA");
            return;
        }
        if (a < a0) a0 = a;
        if (a > a1) a1 = a;
        fake[i] = player_cells[pend_idx[i]];
    }
    for (i = pending_no; i < RACK_N; i++)
        fake[i] = 0;
    fake[RACK_N] = 0;
    while (a0 > 0 && board_at(dir_mode ? fx : a0 - 1,
                              dir_mode ? a0 - 1 : fx))
        a0--;
    while (a1 < 8 && board_at(dir_mode ? fx : a1 + 1,
                              dir_mode ? a1 + 1 : fx))
        a1++;
    len = a1 - a0 + 1;
    if (len < 2) {
        reject_move("CURTA");
        return;
    }
    sx = dir_mode ? fx : a0;
    sy = dir_mode ? a0 : fx;
    for (i = 0; i < len; i++) {
        cx = sx + (dir_mode ? 0 : i);
        cy = sy + (dir_mode ? i : 0);
        if (board_at(cx, cy))
            w[i] = (char)board_at(cx, cy);
        else if (player_cells[cy * GRID_W + cx])
            w[i] = player_cells[cy * GRID_W + cx];
        else {
            reject_move("BURACO");
            return;
        }
    }
    w[len] = 0;
    if (!dict_has(w, len)) {
        reject_move("FORA DIC");
        return;
    }
    gain = place_valid(w, len, sx, sy, dir_mode,
                       fake);
    if (gain < 0) {
        reject_move(board_no == 0 ? "CENTRO"
                                  : "NAO VALE");
        return;
    }
    for (i = 0; i < pending_no; i++) {
        grid_cells[pend_idx[i]] =
            player_cells[pend_idx[i]];
        player_cells[pend_idx[i]] = 0;
        given_cells[pend_idx[i]] = 0;
        rack[pend_rack[i]] = 0;
        rack_used[pend_rack[i]] = 0;
        board_no++;
    }
    pending_no = 0;
    rack_fill(rack);
    score += (unsigned int)gain;
    last_gain = gain;
    scopy(last_word, w);
    hits_no++;
    kills_no++;
    edit_mode = 0;
    sfx_ok();
    draw_grid_full();
    draw_rack();
    hud_refresh();
    sync_score();
    cpu_turn();
}

static void set_cursor(int nx, int ny)
{
    int ox, oy;
    ox = cell_x;
    oy = cell_y;
    cell_x = nx;
    cell_y = ny;
    draw_cell(ox, oy);
    draw_cell(nx, ny);
    sync_score();
}

static void advance_cursor(void)
{
    int nx, ny;
    nx = cell_x + (dir_mode ? 0 : 1);
    ny = cell_y + (dir_mode ? 1 : 0);
    if (nx < GRID_W && ny < GRID_H)
        set_cursor(nx, ny);
}

static void type_letter(char ch)
{
    int idx, i, f;
    idx = cell_y * GRID_W + cell_x;
    if (grid_cells[idx]) {
        if (grid_cells[idx] == ch) {
            sfx_ok();
            advance_cursor();
        } else {
            msg_refresh("OUTRA LETRA");
        }
        return;
    }
    if (player_cells[idx]) {
        msg_refresh("TEM LETRA");
        return;
    }
    f = -1;
    for (i = 0; i < RACK_N; i++)
        if (!rack_used[i] && rack[i] == ch) {
            f = i;
            break;
        }
    if (f < 0) {
        set_msg("SEM LETRA");
        sfx_bad();
        hud_refresh();
        return;
    }
    rack_used[f] = 1;
    player_cells[idx] = ch;
    pend_x[pending_no] = (unsigned char)cell_x;
    pend_y[pending_no] = (unsigned char)cell_y;
    pend_idx[pending_no] = (unsigned char)idx;
    pend_rack[pending_no] = f;
    pending_no++;
    sfx_ok();
    draw_cell(cell_x, cell_y);
    draw_rack();
    advance_cursor();
    hud_refresh();
    sync_score();
}

static void undo_letter(void)
{
    int i;
    if (pending_no == 0)
        return;
    i = --pending_no;
    player_cells[pend_idx[i]] = 0;
    rack_used[pend_rack[i]] = 0;
    sfx_flag();
    set_cursor(pend_x[i], pend_y[i]);
    draw_cell(pend_x[i], pend_y[i]);
    draw_rack();
    hud_refresh();
    sync_score();
}

static void pass_turn(int exchange)
{
    int i;
    clear_pending();
    edit_mode = 0;
    if (exchange) {
        seed_rack(rack);
        scopy(last_word, "TROCOU");
    } else
        scopy(last_word, "PASSOU");
    last_gain = 0;
    draw_rack();
    cpu_turn();
}


/* seletor do joystick: sel_idx 0..6 letra
 * do suporte, 7 = SAIR; mostra no suporte
 * e na mensagem */
static void joy_show_sel(void)
{
    char buf[10];
    if (sel_idx >= RACK_N)
        set_msg("SAIR");
    else {
        scopy(buf, "LETRA ");
        buf[6] = rack_used[sel_idx]
            ? '-' : rack[sel_idx];
        buf[7] = 0;
        set_msg(buf);
    }
    hud_refresh();
    sync_score();
}

static void joy_cycle(int step)
{
    sel_idx += step;
    if (sel_idx > RACK_N) sel_idx = 0;
    if (sel_idx < 0) sel_idx = RACK_N;
    sfx_ok();
    joy_show_sel();
}

static void joy_place(void)
{
    if (sel_idx >= RACK_N) {
        edit_mode = 0;
        msg_refresh("");
        return;
    }
    if (rack_used[sel_idx]) {
        msg_refresh("JA USADA");
        return;
    }
    type_letter(rack[sel_idx]);
    if (game_state == 2)
        joy_show_sel();
}

static void move_cursor(int dx, int dy)
{
    int nx, ny;
    nx = cell_x + dx;
    ny = cell_y + dy;
    if (nx < 0) nx = 0;
    if (nx >= GRID_W) nx = GRID_W - 1;
    if (ny < 0) ny = 0;
    if (ny >= GRID_H) ny = GRID_H - 1;
    if (nx == cell_x && ny == cell_y)
        return;
    if (pending_no == 0) {
        if (dx != 0)
            dir_mode = 0;
        if (dy != 0)
            dir_mode = 1;
        lines_valid = 0;
    }
    set_cursor(nx, ny);
    draw_hud();
}

static void play_frame(int input)
{
    int dx, dy, fresh;
    dx = 0; dy = 0;
    if (!edit_mode) {
        if (input & MOVE_LEFT) dx = -1;
        if (input & MOVE_RIGHT) dx = 1;
        if (input & MOVE_UP) dy = -1;
        if (input & MOVE_DOWN) dy = 1;
    }
    fresh = input & ~prev_input;
    if ((fresh & 15) && !edit_mode) {
        move_cursor(dx, dy);
        repeat_timer = 0;
    } else if ((input & 15) && !edit_mode) {
        repeat_timer++;
        if (repeat_timer >= 14) {
            move_cursor(dx, dy);
            repeat_timer = 8;
        }
    } else
        repeat_timer = 0;
    prev_input = input;
    blink_no++;
    if ((blink_no & 31) == 0
        || (blink_no & 31) == 16)
        draw_cell(cell_x, cell_y);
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
    round_no = 11701;
    hi_score = 0;
    lives = MAX_ERRORS;
    level_no = 1;
    diff_opt = 1;
    words_opt = 1;
    tempo_opt = 1;
    max_errors = MAX_ERRORS;
    time_left = 360;
    prev_input = 15;
    scopy(cur_word, "PEIXE");
    word_len = 4;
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
                if (++diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                if (++words_opt > 2) words_opt = 0;
                players_mode = words_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                if (++tempo_opt > 1) tempo_opt = 0;
                lines_valid = 0;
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
        } else if (game_state == 1
                   || game_state == 4
                   || game_state == 5) {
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
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if (edit_mode) {
                    if (ev_char == 'I')
                        joy_cycle(1);
                    else if (ev_char == 'Q')
                        joy_cycle(-1);
                    else if (ev_char == '9')
                        joy_place();
                    else if (ev_char == 'Y')
                        undo_letter();
                    else if (ev_char == '1')
                        confirm_move();
                    if (game_state == 2)
                        play_frame(0);
                } else if (ev_char == '9') {
                    edit_mode = 1;
                    sel_idx = 0;
                    joy_show_sel();
                    play_frame(0);
                } else
                    play_frame(input);
            } else if (edit_mode) {
                if (ev_char == '\\') {
                    edit_mode = 0;
                    msg_refresh("");
                    play_frame(0);
                } else if (ev_char == '[') {
                    confirm_move();
                    if (game_state == 2)
                        play_frame(0);
                } else if (ev_char == ']') {
                    undo_letter();
                    play_frame(0);
                } else if (ev_char >= 'A'
                           && ev_char <= 'Z') {
                    type_letter((char)ev_char);
                    if (game_state == 2)
                        play_frame(0);
                } else
                    play_frame(0);
            } else {
                if (ev_char == '[') {
                    game_state = 3;
                    panel_line(5, "PAUSA", C_ACC);
                    panel_line(6, "ENTER VOLTA",
                               C_TXT);
                } else if (ev_char == '\\') {
                    edit_mode = 1;
                    msg_refresh("");
                    play_frame(0);
                } else if (ev_char == 'M') {
                    if (pending_no == 0)
                        dir_mode = dir_mode ? 0 : 1;
                    hud_refresh();
                    play_frame(0);
                } else if (ev_char == 'T') {
                    pass_turn(1);
                    if (game_state == 2)
                        play_frame(0);
                } else if (ev_char == 'V') {
                    pass_turn(0);
                    if (game_state == 2)
                        play_frame(0);
                } else if (ev_char == ']') {
                    undo_letter();
                    play_frame(0);
                } else
                    play_frame(input);
            }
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
