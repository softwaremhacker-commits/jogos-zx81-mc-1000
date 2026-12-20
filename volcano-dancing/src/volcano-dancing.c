/*
 * VOLCANO DANCING ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * TYRANNOSAURUS REX, mas nao se
 * confirmou titulo ZX81 com esse nome:
 * as descricoes publicas mostram o
 * Tyrannosaurus Rex como o monstro do
 * 3D MONSTER MAZE (J.K. Greye Software,
 * 1981, ZX81 16K; Sinclair Library,
 * Timex/Sinclair Computers, MobyGames),
 * ja convertido na sequencia 01 deste
 * conjunto, e a edicao francesa dele,
 * Tyrannosaure Rex labyrinthe en trois
 * dimensions. O tema Dinosaurs da
 * Sinclair Library so lista, no ZX81, o
 * 3D Monster Maze e sua edicao Chroma
 * de 2015. grep -i tyrann no
 * CATALOGO-ZX81.md e no repo/: ausente.
 * Entrou VOLCANO DANCING, com edicao
 * ZX81 confirmada: Sinclair Library,
 * 1983, ZX81 16K, editora nao
 * registrada; mecanica nao consta das
 * descricoes publicas localizadas.
 * Slug volcano-dancing conferido contra
 * o CATALOGO-ZX81.md e o repo/: ausente
 * dos dois. Pasta tyrannosaurus-rex
 * renomeada para volcano-dancing, sem
 * tocar nas pastas paralelas.
 * Recriacao original a partir do titulo
 * e das descricoes publicas, sem ROM,
 * codigo ou arte copiados. Adaptacoes
 * declaradas (a mecanica aqui e desta
 * conversao): dancarino nas plataformas
 * da cratera coletando cota de gemas,
 * gema na batida vale o dobro, bombas
 * de lava miradas, queda na lava perde
 * vida, opcoes de
 * dificuldade/vidas/velocidade, vida
 * extra a 1500 e ritmo sao desta
 * conversao. Textos pt-BR sem acentos.
 * Opcoes: A FACIL/NORMAL/DIFICIL,
 * Z 3/5 vidas, 2 velocidade 1-4.
 * Teclado O/P move, M pula; joystick 1
 * move, fogo/cima pula, Q e o baixo do
 * joystick 1 (acelera a queda).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 119, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (pretas sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * placar em blocos, EMU1000 nao
 * renderiza SG6). BSS<$4000.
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
/* ---------------- o jogo: VOLCANO DANCING ----------------
 * Dancarino nas bordas e plataformas da
 * cratera: colete a cota de gemas para
 * fechar o nivel, desviando das bombas
 * de lava que o vulcao cospe (miradas
 * no dancarino) e sem cair na lava da
 * cratera. Gema pega no tempo da batida
 * (lampada acesa) vale o dobro. Pular
 * entre plataformas e a danca. */
#if defined(SG6)
#define COL_BG     4
#define COL_PLAYER 1
#define COL_ROCK   0
#define COL_LAVA   3
#define COL_GEM    1
#define COL_BOMB   3
#elif defined(MONO)
#define COL_BG     1
#define COL_PLAYER 0
#define COL_ROCK   0
#define COL_LAVA   0
#define COL_GEM    0
#define COL_BOMB   0
#else
#define COL_BG     2
#define COL_PLAYER 1
#define COL_ROCK   0
#define COL_LAVA   3
#define COL_GEM    1
#define COL_BOMB   3
#endif

#define MAXB 4
#define NPLAT 7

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
static const int plat_x[NPLAT] = {4, 88, 14, 84, 46, 8, 92};
static const int plat_y[NPLAT] = {164, 164, 128, 128, 104, 80, 80};
static const int plat_w[NPLAT] = {36, 36, 30, 30, 36, 28, 28};

static int diff_opt, ammo_opt, spd_opt;
static int px, py, vy, face, on_ground, cur_plat;
static int prev_px, prev_py;
static int quota, gems_got, gem_x, gem_y, gem_plat;
static int prev_gem_x, prev_gem_y;
static int bomb_on[MAXB], bomb_x[MAXB], bomb_y[MAXB];
static int bomb_vx[MAXB], bomb_vy[MAXB];
static int prev_bomb_on[MAXB];
static int prev_bomb_x[MAXB], prev_bomb_y[MAXB];
static int bomb_timer, bombs_launched, beat_gems;
static int beat_timer, invuln, rng_state, prev_input;
static int field_full, msg_timer, next_extra;
static char msg_buf[20];
static char last_lines[5][20];
static int lines_valid;

static int iabs(int v) { return v < 0 ? -v : v; }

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
    msg_timer = 90;
}

static int beat_on(void) { return beat_timer < 12; }

static void sync_score(void)
{
    int i, bombs;
    if (score > hi_score)
        hi_score = score;
    round_no = 11900 + level_no;
    player_x = px;
    player_y = py;
    pfloor_no = NPLAT;
    target_x = gem_x;
    target_y = gem_y;
    treasure_x[0] = gem_x;
    treasure_y[0] = gem_y;
    treasure_state[0] = 1;
    treasure_got = gems_got;
    treasure_left = quota - gems_got;
    exit_x = gem_x;
    exit_y = gem_y;
    exit_open = gems_got >= quota ? 1 : 0;
    quota_no = quota;
    enemy_no = quota - gems_got;
    alien_no = gems_got;
    guard_no = cur_plat;
    clues_no = beat_on();
    cross_no = beat_timer;
    cell_x = gem_plat;
    cell_y = on_ground;
    bullet_no = on_ground;
    bombs = 0;
    for (i = 0; i < MAXB; i++)
        if (bomb_on[i])
            bombs++;
    bomb_no = bombs;
    trapped_no = bombs;
    holes_no = bombs;
    bonks_no = bombs_launched;
    digs_no = beat_gems;
    bottle_no = beat_gems;
    spawn_no = kills_no;
    time_left = bomb_timer;
    timer_no = bomb_timer;
    lamp_left = spd_opt + 1;
    speed_no = spd_opt + 1;
    phase_no = face;
    facing_no = face;
    ball_dx = face == 2 ? -1 : 1;
    ball_dy = vy;
    dist_no = iabs(gem_x - px);
    invuln_no = invuln;
    landed_no = cur_plat;
    guard_x[7] = -20;
    guard_y[7] = -20;
    guard_state[7] = 0;
    for (i = 0; i < MAXB; i++)
        if (bomb_on[i]) {
            guard_x[7] = bomb_x[i];
            guard_y[7] = bomb_y[i];
            guard_state[7] = 1;
        }
    for (i = 0; i < 7; i++) {
        if (i < NPLAT) {
            guard_x[i] = plat_x[i];
            guard_y[i] = plat_y[i];
            guard_state[i] = 1;
        } else
            guard_state[i] = 0;
    }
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
    kb = gems_got * 1000 + msg_id * 10
        + (msg_timer > 0 ? 1 : 0);
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " N", level_no);
    pair(buf, " V", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    if (msg_timer > 0 && msg_buf[0])
        draw_line_cached(1, 1, msg_buf, C_ACC);
    else {
        buf[0] = 0;
        pair(buf, "GEMAS ", gems_got);
        pair(buf, "/", quota);
        pair(buf, " REC", (int)hi_score);
        draw_line_cached(1, 1, buf, C_ACC);
    }
    lines_valid = 1;
}

/* dancarino: cabeca, tronco, bracos e
 * pernas alternando com a batida */
static void draw_player_at(int x, int y, unsigned char c)
{
#ifdef SG6
    rect_el((x >> 1) + 1, y >> 2, 2, 1, c);
    rect_el(x >> 1, (y >> 2) + 1, 4, 1, c);
    rect_el((x >> 1) + 1, (y >> 2) + 2, 2, 1, c);
    return;
#endif
    box_log(x + 2, y, 4, 3, c);          /* cabeca */
    box_log(x + 3, y + 3, 2, 4, c);      /* tronco */
    if (beat_on()) {
        box_log(x, y + 2, 3, 2, c);      /* bracos p/ cima */
        box_log(x + 5, y + 2, 3, 2, c);
        box_log(x + 1, y + 7, 2, 5, c);  /* pernas juntas */
        box_log(x + 5, y + 7, 2, 5, c);
    } else {
        box_log(x, y + 5, 3, 2, c);      /* bracos p/ baixo */
        box_log(x + 5, y + 5, 3, 2, c);
        box_log(x, y + 7, 2, 5, c);      /* pernas abertas */
        box_log(x + 6, y + 7, 2, 5, c);
    }
}

static void draw_gem_at(int x, int y)
{
#ifdef SG6
    rect_el(x >> 1, y >> 2, 3, 2, COL_GEM);
    return;
#endif
    box_log(x + 2, y, 2, 2, COL_GEM);
    box_log(x, y + 2, 6, 2, COL_GEM);
    box_log(x + 2, y + 4, 2, 2, COL_GEM);
}

static void draw_volcano(void)
{
    int i;
    /* plataformas de rocha */
    for (i = 0; i < NPLAT; i++) {
        box_log(plat_x[i], plat_y[i], plat_w[i], 4, COL_ROCK);
        box_log(plat_x[i], plat_y[i] + 4, plat_w[i], 2, COL_LAVA);
    }
    /* cone e lago de lava da cratera */
    box_log(36, 170, 8, 6, COL_ROCK);
    box_log(84, 170, 8, 6, COL_ROCK);
    box_log(28, 178, 16, 14, COL_ROCK);
    box_log(84, 178, 16, 14, COL_ROCK);
    box_log(40, 176, 48, 16, COL_LAVA);
    box_log(52, 172, 24, 4, COL_LAVA);
    /* lampada da batida */
    box_log(118, 36, 6, 6,
            beat_on() ? COL_GEM : COL_BG);
}

static void draw_entities(void)
{
    int i;
    draw_gem_at(gem_x, gem_y);
    for (i = 0; i < MAXB; i++)
        if (bomb_on[i])
            box_log(bomb_x[i], bomb_y[i], 4, 4, COL_BOMB);
    if (invuln <= 0 || (frame_no & 4))
        draw_player_at(px, py, COL_PLAYER);
}

static void remember_prev(void)
{
    int i;
    prev_px = px;
    prev_py = py;
    prev_gem_x = gem_x;
    prev_gem_y = gem_y;
    for (i = 0; i < MAXB; i++) {
        prev_bomb_on[i] = bomb_on[i];
        prev_bomb_x[i] = bomb_x[i];
        prev_bomb_y[i] = bomb_y[i];
    }
}

static void draw_field_full(void)
{
    int i;
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    for (i = 0; i < 14; i++)
        box_log((i * 37) % 124, 36 + (i * 23) % 60,
                2, 2, COL_GEM);
    draw_volcano();
    draw_entities();
    remember_prev();
    lines_valid = 0;
    field_full = 0;
    draw_hud();
    sync_score();
}

static void draw_field(void)
{
    int i;
    if (field_full) {
        draw_field_full();
        return;
    }
    /* desenho incremental: apaga so as
     * entidades na posicao anterior e
     * repinta rocha/lava onde o apagao
     * pode ter cortado */
    box_log(prev_px, prev_py, 8, 12, COL_BG);
    box_log(prev_gem_x, prev_gem_y, 6, 6, COL_BG);
    for (i = 0; i < MAXB; i++)
        if (prev_bomb_on[i])
            box_log(prev_bomb_x[i], prev_bomb_y[i],
                    4, 4, COL_BG);
    draw_volcano();
    draw_entities();
    remember_prev();
    draw_hud();
    sync_score();
}

static void draw_scene_title(void)
{
    box_log(0, 0, 128, 80, COL_BG);
    /* cone do vulcao com erupcao */
    box_log(56, 8, 4, 4, COL_BOMB);
    box_log(68, 14, 4, 4, COL_BOMB);
    box_log(60, 20, 8, 4, COL_LAVA);
    box_log(52, 24, 24, 6, COL_LAVA);
    box_log(44, 30, 40, 8, COL_ROCK);
    box_log(36, 38, 56, 8, COL_ROCK);
    box_log(28, 46, 72, 8, COL_ROCK);
    box_log(20, 54, 88, 8, COL_ROCK);
    draw_player_at(24, 42, COL_PLAYER);
    draw_player_at(96, 42, COL_PLAYER);
    draw_gem_at(61, 62);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "VOLCANO DANCING", "ZX81 1983",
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
    scat(buf, ammo_opt ? "Z 5 VIDAS"
                       : "Z 3 VIDAS");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[6] = {"AJUDA",
        "COLETE AS GEMAS",
        "NA BATIDA VALE 2X",
        "OP M PULA",
        "FUJA DA LAVA",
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
    pair(buf, " GEMAS ", hits_no);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void spawn_gem(void)
{
    int p;
    p = rnd(NPLAT);
    if (p == cur_plat)
        p = (p + 1 + rnd(NPLAT - 1)) % NPLAT;
    gem_plat = p;
    gem_x = plat_x[p] + 4 + rnd(plat_w[p] - 12);
    gem_y = plat_y[p] - 8;
}

static void setup_level(void)
{
    int i;
    quota = 3 + diff_opt * 3;
    gems_got = 0;
    px = 18;
    py = plat_y[0] - 12;
    vy = 0;
    face = 3;
    on_ground = 1;
    cur_plat = 0;
    bomb_timer = 90;
    beat_timer = 0;
    for (i = 0; i < MAXB; i++) {
        bomb_on[i] = 0;
        prev_bomb_on[i] = 0;
    }
    spawn_gem();
    invuln = 40;
    field_full = 1;
    set_msg("DANCE E COLETE");
    game_state = 2;
    prev_input = read_input();
    draw_field();
}

static void setup_game(void)
{
    score = 0;
    lives = ammo_opt ? 5 : 3;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    bombs_launched = 0;
    beat_gems = 0;
    wave_kills = 0;
    next_extra = 1500;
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
    if ((int)score >= next_extra) {
        lives++;
        next_extra += 1500;
        set_msg("VIDA EXTRA");
        sfx_fanfare();
    }
}

static void level_cleared(void)
{
    kills_no++;
    add_score(100 + 50 * level_no);
    set_msg("NIVEL LIMPO");
    draw_field();
    sfx_fanfare();
    level_no++;
    setup_level();
    draw_field();
}

static void lose_life(int reason)
{
    int i;
    deaths++;
    end_reason = reason;
    set_msg(reason == 2 ? "CAIU NA LAVA" : "BOMBA DE LAVA");
    draw_field();
    sfx_boom();
    lives--;
    if (lives <= 0) {
        game_over();
        return;
    }
    px = 18;
    py = plat_y[0] - 12;
    vy = 0;
    on_ground = 1;
    cur_plat = 0;
    for (i = 0; i < MAXB; i++)
        bomb_on[i] = 0;
    invuln = 90;
    field_full = 1;
    draw_field();
}

/* bomba de lava: sai da cratera em arco
 * mirado no dancarino, com dispersao.
 * Passos simples de proposito: nada de
 * soma de comparacoes booleanas nem
 * elemento de array direto em expressao
 * (o sccz80 ja miscompilou isso). */
static void spawn_bomb(void)
{
    int i, slot, vx;
    slot = -1;
    for (i = 0; i < MAXB; i++)
        if (!bomb_on[i] && slot < 0)
            slot = i;
    if (slot < 0)
        return;
    if (diff_opt == 0)
        vx = rnd(5) - 2;   /* facil: sem mira */
    else {
        vx = (px + 4 - 64) / 36;
        if (vx < -2) vx = -2;
        if (vx > 2) vx = 2;
        vx = vx + rnd(3) - 1;
    }
    bomb_on[slot] = 1;
    bomb_x[slot] = 62;
    bomb_y[slot] = 166;
    bomb_vx[slot] = vx;
    bomb_vy[slot] = -6 - rnd(2);
    bombs_launched++;
    set_msg("ERUPCAO");
}

static void play_frame(int input)
{
    int i, sp, period, max_bombs, bombs, feet, prev_feet;
    prev_input = input;
    if (msg_timer > 0)
        msg_timer--;
    beat_timer++;
    if (beat_timer >= 36)
        beat_timer = 0;
    sp = spd_opt + 1;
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
    /* pulo: fogo ou cima do joystick;
     * baixo (Q) acelera a queda */
    if (on_ground
        && (input & (MOVE_FIRE | MOVE_UP))) {
        vy = -7;
        on_ground = 0;
        shots_no++;
        sfx_ok();
    }
    if (!on_ground) {
        prev_feet = py + 12;
        py += vy;
        if ((frame_no & 1) == 0) {
            vy++;
            if (vy > 7) vy = 7;
        }
        if ((input & MOVE_DOWN) && vy < 7)
            vy++;
        if (py < 36) {
            py = 36;
            vy = 0;
        }
        /* pouso em plataforma caindo */
        if (vy >= 0) {
            feet = py + 12;
            for (i = 0; i < NPLAT; i++) {
                if (px + 7 >= plat_x[i]
                    && px <= plat_x[i] + plat_w[i] - 1
                    && feet >= plat_y[i]
                    && prev_feet <= plat_y[i] + 4) {
                    py = plat_y[i] - 12;
                    vy = 0;
                    on_ground = 1;
                    cur_plat = i;
                    break;
                }
            }
        }
    } else {
        /* andando: saiu da plataforma, cai */
        i = cur_plat;
        if (px + 7 < plat_x[i]
            || px > plat_x[i] + plat_w[i] - 1) {
            on_ground = 0;
            vy = 0;
        }
    }
    /* caiu na lava da cratera */
    if (py >= 166 && px + 4 >= 42 && px + 4 <= 86) {
        if (invuln <= 0) {
            lose_life(2);
            return;
        }
        px = 18;
        py = plat_y[0] - 12;
        vy = 0;
        on_ground = 1;
        cur_plat = 0;
        field_full = 1;
    }
    if (py > 178) {
        lose_life(2);
        return;
    }
    /* bombas de lava */
    period = 190 - diff_opt * 55 - (level_no - 1) * 6;
    if (period < 45) period = 45;
    max_bombs = 2 + diff_opt;
    if (level_no > 2 && max_bombs < MAXB)
        max_bombs++;
    bombs = 0;
    for (i = 0; i < MAXB; i++)
        if (bomb_on[i])
            bombs++;
    bomb_timer--;
    if (bomb_timer <= 0) {
        bomb_timer = period + rnd(30);
        if (bombs < max_bombs)
            spawn_bomb();
    }
    for (i = 0; i < MAXB; i++) {
        if (!bomb_on[i])
            continue;
        bomb_x[i] += bomb_vx[i];
        bomb_y[i] += bomb_vy[i];
        if (frame_no % 3 == 0) {
            bomb_vy[i]++;
            if (bomb_vy[i] > 7) bomb_vy[i] = 7;
        }
        if (bomb_y[i] > 174 || bomb_x[i] < 0
            || bomb_x[i] > 124)
            bomb_on[i] = 0;
    }
    /* gema: na batida vale o dobro */
    if (iabs(px + 4 - (gem_x + 3)) <= 7
        && iabs(py + 6 - (gem_y + 3)) <= 9) {
        gems_got++;
        hits_no++;
        wave_kills++;
        if (beat_on()) {
            beat_gems++;
            add_score(100);
            set_msg("NA BATIDA 100");
        } else {
            add_score(50);
            set_msg("GEMA 50");
        }
        sfx_flag();
        if (gems_got >= quota) {
            level_cleared();
            return;
        }
        spawn_gem();
    }
    if (invuln > 0)
        invuln--;
    /* bomba x dancarino */
    if (invuln <= 0) {
        for (i = 0; i < MAXB; i++) {
            if (bomb_on[i]
                && bomb_x[i] + 3 >= px
                && bomb_x[i] <= px + 7
                && bomb_y[i] + 3 >= py
                && bomb_y[i] <= py + 11) {
                bomb_on[i] = 0;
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
    round_no = 11901;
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
    px = 18;
    py = 152;
    pfloor_no = NPLAT;
    player_y = 152;
    face = 3;
    quota = 6;
    bullet_no = 0;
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
