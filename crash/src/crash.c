/*
 * CRASH ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * CLIVE BARKER'S HELLRAISER:
 * REVIVAL, jogo de horror de
 * 2026 para PS5, Xbox Series X/S,
 * Nintendo Switch 2 e PC, sem
 * edicao ZX81 nas descricoes
 * publicas. O substituto e
 * CRASH, com edicao ZX81
 * confirmada (Michael Orwin,
 * Cassette Two, ZX81 16K, jogos
 * em BASIC de P. Canter e
 * C. Panayi: dirigir a minhoca
 * xadrez com as teclas de cursor
 * para encurralar a minhoca
 * preta do ZX81, que tenta o
 * mesmo). Titulo "Crash" e slug
 * "crash" ausentes do repositorio
 * (426 titulos) e do catalogo
 * (conferido com grep -i no
 * titulo e no slug), reservado
 * na sequencia 108 sem colisao
 * com alien-rain, impact e virus,
 * os outros titulos dela ate
 * aqui. Recriacao original a
 * partir da descricao publica,
 * sem ROM, codigo, arte ou texto
 * copiados.
 * Regras: as duas minhocas andam
 * sem parar deixando rastro
 * solido; quem bate na parede,
 * num rastro ou de frente perde
 * a rodada. Primeiro a 5 vence
 * (treino: primeiro a 3 e a
 * preta anda metade dos passos).
 * No titulo, A gira a velocidade
 * de 1 a 3 e 2 alterna
 * normal/treino.
 * Adaptacoes declaradas: placar
 * de rodadas e meta, pontos por
 * passo e por rodada, velocidade
 * e treino, recorde, R desiste
 * da rodada.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 108, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, painel em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * Desenho incremental: so as
 * cabecas novas de cada passo.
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
    x = (64 - (slen(s) << 2)) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - (slen(s) << 3)) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row << 2, s, c);
#else
    text_at(row << 4, s, c);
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
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 R I Q */
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFB, 0xFD, 0xFD};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x04, 0x02, 0x04};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'R', 'I', 'Q'};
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

int held_p, held_o, held_a, held_s, held_k, held_l;
int held_z, held_m;
int held_i, held_q;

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
    held_i = held_q = 0;
    if (!control_joystick_mode) {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xFD) & 0x02) held_i = 1;
        if (scan_line(0xFD) & 0x04) held_q = 1;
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
    x = (128 - (slen(s) << 2)) / 2;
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
/* ---------------- o jogo: CRASH ----------------
 * Dirija a minhoca xadrez com as
 * teclas de cursor e tente
 * encurralar a minhoca preta,
 * controlada pelo ZX81, para que
 * ela nao possa se mover sem
 * bater em voce ou nela mesma;
 * ela tenta fazer o mesmo. As
 * duas deixam rastro solido e
 * quem bate na parede, num rastro
 * ou de frente perde a rodada.
 * Primeiro a 5 rodadas vence a
 * partida (treino: primeiro a 3
 * e a minhoca preta anda metade
 * dos passos). No titulo, A gira
 * a velocidade de 1 a 3 e 2
 * alterna normal/treino.
 * Adaptacoes declaradas: placar
 * de rodadas e meta, pontos por
 * passo e por rodada, velocidade
 * e treino, recorde, R desiste da
 * rodada. Desenho incremental:
 * so as cabecas novas de cada
 * passo sao desenhadas. */
#if defined(SG6)
#define COL_BG     4
#define COL_WALL   2
#define COL_P1     1
#define COL_P2     0
#define COL_ENEMY  3
#define COL_EYE    4
#define COL_BOOM   1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0)
 * sobre fundo branco (1), ZX81;
 * a xadrez alterna preto/branco */
#define COL_BG     1
#define COL_WALL   0
#define COL_P1     0
#define COL_P2     1
#define COL_ENEMY  0
#define COL_EYE    1
#define COL_BOOM   0
#else
/* CG6: fundo azul, parede
 * amarela, xadrez verde/amarela,
 * minhoca do ZX81 vermelha */
#define COL_BG     2
#define COL_WALL   1
#define COL_P1     0
#define COL_P2     1
#define COL_ENEMY  3
#define COL_EYE    2
#define COL_BOOM   1
#endif

#define GW 32
#define GH 18

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int players_mode, cur_player;
int enemy_x, enemy_y, player_dir, enemy_dir;
int steps_no, wins_no, losses_no, draws_no;
int target_no, retries_no, speed_no;
int round_timer;
unsigned char arena_grid[GW * GH];

static unsigned int rng_state;
static int pending_dir, step_clock, step_period;
static int msg_timer, header_key, bottom_key;
static int tone_timer, noise_on;
static char msg_buf[24];
static unsigned char flood_vis[GW * GH];
static int flood_q[72];

static const int dir_dx[4] = {1, 0, -1, 0};
static const int dir_dy[4] = {0, 1, 0, -1};

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 10800 + skill_mode;
    lives = wins_no;
    level_no = wins_no + losses_no + draws_no + 1;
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

static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    msg_timer = 90;
    msg_id++;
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

static void cbox(int x, int y, int w, int h,
                 unsigned char c)
{
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (y < 0) {
        h += y;
        y = 0;
    }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0)
        return;
    box_log(x, y, w, h, c);
}

static int iabs(int v)
{
    return v < 0 ? -v : v;
}

/* celula da arena: 4x8 logicos
 * (CG6 4x8, RG6 8x8, SG6 2x2) */
static void draw_cell(int cx, int cy, int kind)
{
    int x, y;
    x = cx << 2;
    y = 32 + (cy << 3);
    if (kind == 3) {
        cbox(x, y, 4, 8, COL_WALL);
    } else if (kind == 2) {
        cbox(x, y, 4, 8, COL_ENEMY);
    } else if (kind == 1) {
        /* xadrez 2x2 */
        cbox(x, y, 2, 4, COL_P1);
        cbox(x + 2, y, 2, 4, COL_P2);
        cbox(x, y + 4, 2, 4, COL_P2);
        cbox(x + 2, y + 4, 2, 4, COL_P1);
    } else {
        cbox(x, y, 4, 8, COL_BG);
    }
}

static void draw_head(int cx, int cy, int who)
{
    int x, y;
    draw_cell(cx, cy, who);
    x = cx << 2;
    y = 32 + (cy << 3);
    /* olho no centro da cabeca */
    cbox(x + 1, y + 2, 2, 4,
         who == 1 ? COL_BG : COL_EYE);
}

static void draw_boom(int cx, int cy)
{
    int x, y;
    if (cx < 0) cx = 0;
    if (cx >= GW) cx = GW - 1;
    if (cy < 0) cy = 0;
    if (cy >= GH) cy = GH - 1;
    x = cx << 2;
    y = 32 + (cy << 3);
    cbox(x, y + 3, 4, 2, COL_BOOM);
    cbox(x + 1, y, 2, 8, COL_BOOM);
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "VOCE ", wins_no);
    pair(buf, " PRETA ", losses_no);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    if (players_mode == 2)
        scat(buf, " T");
    else
        pair(buf, " V", speed_no);
    panel_line(1, buf, C_ACC);
}

static void draw_bottom(void)
{
    char buf[40];
    if (msg_timer > 0) {
        panel_line(11, msg_buf, C_ACC);
        return;
    }
    buf[0] = 0;
    pair(buf, "RODADA ", level_no);
    pair(buf, " META ", target_no);
    panel_line(11, buf, C_TXT);
}

static void refresh_panels(void)
{
    int hk, bk;
    sync_score();
    hk = wins_no * 1000 + losses_no * 100
        + target_no * 10 + speed_no
        + players_mode * 3 + (int)(score >> 4);
    if (hk != header_key) {
        draw_header();
        header_key = hk;
    }
    bk = msg_id * 1000 + (msg_timer > 0 ? 500 : 0)
        + level_no * 10 + steps_no / 20;
    if (bk != bottom_key) {
        draw_bottom();
        bottom_key = bk;
    }
}

static void draw_arena_full(void)
{
    int cx, cy;
    for (cy = 0; cy < GH; cy++)
        for (cx = 0; cx < GW; cx++)
            draw_cell(cx, cy,
                      arena_grid[cy * GW + cx]);
    draw_head(player_x, player_y, 1);
    draw_head(enemy_x, enemy_y, 2);
}

static void draw_scene_title(void)
{
    int i;
    cbox(0, 32, 128, 48, COL_BG);
    for (i = 0; i < 9; i++)
        draw_cell(3 + i, 2, 1);
    draw_head(12, 2, 1);
    for (i = 0; i < 9; i++)
        draw_cell(20 + i, 4, 2);
    draw_head(19, 4, 2);
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "CRASH", "ZX81 16K",
        "MINHOCA XADREZ", "CERQUE A PRETA",
        "RASTRO E SOLIDO", "O P I Q DIRIGE"};
    char buf[36];
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 6, 5);
    buf[0] = 0;
    pair(buf, "VEL ", skill_mode);
    if (players_mode == 2)
        scat(buf, " TREINO M3");
    else
        scat(buf, " NORMAL M5");
    panel_line(11, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "VEL ", skill_mode);
    if (players_mode == 2)
        scat(buf, " TREINO M3");
    else
        scat(buf, " NORMAL M5");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[9] = {"AJUDA",
        "DIRIJA A XADREZ", "O P I Q DIRIGE",
        "JOY DIRIGE", "BAIXO DESCE",
        "RASTRO E SOLIDO", "QUEM BATE PERDE",
        "CERQUE A PRETA", "PRIMEIRO A META"};
    clear_screen();
    panel_lines(ls, 9, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, end_reason == 1 ? "VOCE VENCEU!"
                                  : "A PRETA VENCEU",
               C_ACC);
    buf[0] = 0;
    pair(buf, "VOCE ", wins_no);
    pair(buf, " PRETA ", losses_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", (int)hi_score);
    pair(buf, " EMP ", draws_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, wins_no >= target_no
               ? "CAMPEAO!"
               : wins_no >= 2 ? "QUASE LA!"
               : wins_no >= 1 ? "BOM DUELO"
                              : "TREINE MAIS",
               C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames,
                     int noise)
{
    ay_tone(0, period, vol);
    if (noise) {
        ay_noise(10, 9);
        noise_on = 1;
    }
    tone_timer = frames;
}

static int rnd_range(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 9) % (unsigned int)n);
}

static int cell_blocked(int cx, int cy)
{
    if (cx < 0 || cx >= GW || cy < 0 || cy >= GH)
        return 1;
    return arena_grid[cy * GW + cx] != 0;
}

/* espaco livre alcancavel a partir
 * de (sx,sy), com teto; avalia se
 * um rumo encurrala a minhoca */
static int flood_space(int sx, int sy, int cap)
{
    int head, tail, count, i, cx, cy, nx, ny, d;
    for (i = 0; i < GW * GH; i++)
        flood_vis[i] = 0;
    head = 0;
    tail = 0;
    count = 0;
    flood_q[tail++] = sy * GW + sx;
    flood_vis[sy * GW + sx] = 1;
    while (head < tail && count < cap) {
        cx = flood_q[head] % GW;
        cy = flood_q[head] / GW;
        head++;
        count++;
        for (d = 0; d < 4; d++) {
            nx = cx + dir_dx[d];
            ny = cy + dir_dy[d];
            if (nx < 0 || nx >= GW
                || ny < 0 || ny >= GH)
                continue;
            if (flood_vis[ny * GW + nx])
                continue;
            if (arena_grid[ny * GW + nx] != 0)
                continue;
            flood_vis[ny * GW + nx] = 1;
            if (tail < 72)
                flood_q[tail++] = ny * GW + nx;
        }
    }
    return count;
}

static int ai_choose_dir(void)
{
    int d, rev, nx, ny, sc, best, best_sc;
    int safe[3], nsafe, cap;
    rev = (enemy_dir + 2) & 3;
    best = enemy_dir;
    best_sc = -10000;
    nsafe = 0;
    cap = players_mode == 2 ? 14 : 24;
    for (d = 0; d < 4; d++) {
        if (d == rev)
            continue;
        nx = enemy_x + dir_dx[d];
        ny = enemy_y + dir_dy[d];
        if (cell_blocked(nx, ny))
            continue;
        safe[nsafe++] = d;
        sc = flood_space(nx, ny, cap) * 4
            + rnd_range(7);
        if (d == enemy_dir)
            sc += 3;
        /* cortar a frente do jogador */
        if (iabs(nx - player_x)
                + iabs(ny - player_y) == 1)
            sc += 6;
        if (sc > best_sc) {
            best_sc = sc;
            best = d;
        }
    }
    if (nsafe == 0)
        return enemy_dir;
    /* erro ocasional: nem sempre o
     * melhor rumo, para dar chance */
    if (nsafe > 1
        && rnd_range(players_mode == 2 ? 4 : 8)
               == 0)
        return safe[rnd_range(nsafe)];
    return best;
}

static void load_round(void)
{
    int cx, cy, i;
    for (cy = 0; cy < GH; cy++)
        for (cx = 0; cx < GW; cx++)
            arena_grid[cy * GW + cx] =
                (cx == 0 || cx == GW - 1
                 || cy == 0 || cy == GH - 1)
                ? 3 : 0;
    player_x = 7;
    player_y = 9;
    player_dir = 0;
    pending_dir = 0;
    enemy_x = 24;
    enemy_y = 8;
    enemy_dir = 2;
    for (i = 1; i <= 2; i++) {
        arena_grid[player_y * GW + player_x - i] = 1;
        arena_grid[enemy_y * GW + enemy_x + i] = 2;
    }
    arena_grid[player_y * GW + player_x] = 1;
    arena_grid[enemy_y * GW + enemy_x] = 2;
    steps_no = 0;
    step_clock = 0;
    step_period = skill_mode == 1 ? 7
                  : skill_mode == 2 ? 5 : 3;
    speed_no = skill_mode;
    header_key = -999;
    bottom_key = -999;
    clear_screen();
    sync_score();
    draw_arena_full();
    refresh_panels();
}

static void start_game(void)
{
    score = 0;
    wins_no = 0;
    losses_no = 0;
    draws_no = 0;
    deaths = 0;
    retries_no = 0;
    end_reason = 0;
    target_no = players_mode == 2 ? 3 : 5;
    tone_timer = 0;
    noise_on = 0;
    rng_state = (unsigned int)(frame_no * 977
                + skill_mode * 131 + games * 17
                + 10801);
    game_state = 2;
    load_round();
    set_msg("CERQUE A PRETA");
    refresh_panels();
}

static void setup_game(void)
{
    games++;
    cur_player = 0;
    start_game();
    sfx_flag();
}

static void game_over(void)
{
    sync_score();
    game_state = 5;
    draw_game_over();
    if (end_reason == 1)
        sfx_fanfare();
    else
        sfx_bad();
}

static void round_over(int who, int bx, int by)
{
    /* who: 1 jogador venceu a rodada,
     * 2 preta venceu, 0 empate */
    if (who == 1) {
        wins_no++;
        score += 100;
        set_msg("PRETA CERCADA!");
        tone_set(128, 10, 6, 0);
    } else if (who == 2) {
        losses_no++;
        deaths++;
        set_msg("VOCE BATEU!");
        tone_set(500, 10, 6, 1);
    } else {
        draws_no++;
        set_msg("EMPATE!");
        tone_set(300, 10, 6, 1);
    }
    draw_boom(bx, by);
    sync_score();
    header_key = -999;
    bottom_key = -999;
    refresh_panels();
    if (wins_no >= target_no
        || losses_no >= target_no) {
        if (wins_no >= target_no) {
            end_reason = 1;
            score += 250;
        } else
            end_reason = 2;
        sync_score();
        game_over();
        return;
    }
    game_state = 3;
    round_timer = 100;
}

static void concede_round(void)
{
    retries_no++;
    round_over(2, player_x, player_y);
}

static void step_worms(void)
{
    int pnx, pny, enx, eny, p_crash, e_crash;
    int enemy_moves;
    if (pending_dir != ((player_dir + 2) & 3))
        player_dir = pending_dir;
    enemy_moves = 1;
    if (players_mode == 2 && (steps_no & 1))
        enemy_moves = 0;
    if (enemy_moves)
        enemy_dir = ai_choose_dir();
    pnx = player_x + dir_dx[player_dir];
    pny = player_y + dir_dy[player_dir];
    enx = enemy_x + dir_dx[enemy_dir];
    eny = enemy_y + dir_dy[enemy_dir];
    p_crash = cell_blocked(pnx, pny);
    e_crash = 0;
    if (enemy_moves) {
        e_crash = cell_blocked(enx, eny);
        if (pnx == enx && pny == eny) {
            p_crash = 1;
            e_crash = 1;
        }
        if (pnx == enemy_x && pny == enemy_y
            && enx == player_x
            && eny == player_y) {
            p_crash = 1;
            e_crash = 1;
        }
    }
    steps_no++;
    score += 2;
    if (p_crash || e_crash) {
        if (p_crash && e_crash)
            round_over(0, pnx, pny);
        else if (e_crash)
            round_over(1, enx, eny);
        else
            round_over(2, pnx, pny);
        return;
    }
    /* incremental: cabeca velha vira
     * rastro, so a nova e desenhada */
    draw_cell(player_x, player_y, 1);
    player_x = pnx;
    player_y = pny;
    arena_grid[player_y * GW + player_x] = 1;
    draw_head(player_x, player_y, 1);
    if (enemy_moves) {
        draw_cell(enemy_x, enemy_y, 2);
        enemy_x = enx;
        enemy_y = eny;
        arena_grid[enemy_y * GW + enemy_x] = 2;
        draw_head(enemy_x, enemy_y, 2);
    }
    refresh_panels();
}

static void play_frame(int input)
{
    int want;
    want = -1;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) want = 2;
        if (input & MOVE_RIGHT) want = 0;
        if (input & MOVE_UP) want = 3;
        if (input & MOVE_DOWN) want = 1;
    } else {
        if (held_o) want = 2;
        if (held_p) want = 0;
        if (held_i) want = 3;
        if (held_q) want = 1;
    }
    if (want >= 0
        && want != ((player_dir + 2) & 3))
        pending_dir = want;
    step_clock++;
    if (step_clock >= step_period) {
        step_clock = 0;
        step_worms();
        if (game_state != 2)
            return;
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
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            bottom_key = -999;
    }
    refresh_panels();
}

static void round_pause_frame(void)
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
    if (msg_timer > 0)
        msg_timer--;
    round_timer--;
    if (round_timer <= 0) {
        game_state = 2;
        load_round();
        set_msg("NOVA RODADA");
        refresh_panels();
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
    int i;
    round_no = 10801;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    game_state = 0;
    skill_mode = 2;            /* velocidade inicial */
    players_mode = 1;          /* 1 normal, 2 treino */
    cur_player = 0;
    lives = 0;
    speed_no = 2;
    level_no = 1;
    wins_no = 0;
    losses_no = 0;
    draws_no = 0;
    deaths = 0;
    target_no = 5;
    steps_no = 0;
    retries_no = 0;
    player_x = 7;
    player_y = 9;
    player_dir = 0;
    enemy_x = 24;
    enemy_y = 8;
    enemy_dir = 2;
    for (i = 0; i < GW * GH; i++)
        arena_grid[i] = 0;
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
                if (skill_mode > 3)
                    skill_mode = 1;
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
            else if (ev_char == 'R')
                concede_round();
            else
                play_frame(input);
        } else if (game_state == 3) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else
                round_pause_frame();
        }
        frame_wait();
    }
    return 0;
}
