/*
 * ONE LITTLE GHOST ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o titulo da fila
 * era KNOT IN 3D (New Generation
 * Software, 1983), mas as descricoes
 * publicas confirmam que ele e jogo
 * do ZX Spectrum 48K, sem edicao
 * ZX81 (o catalogo ja registrava a
 * troca dele na sequencia 29). O
 * substituto e ONE LITTLE GHOST,
 * com edicao ZX81 confirmada em
 * descricoes publicas: Bob's Stuff,
 * 2012, ZX81 16K. Voce e o fantasma
 * num labirinto de pontos perseguido
 * por quatro Pacs; pilulas de poder
 * assustam os perseguidores, que
 * podem ser comidos em cadeia, e a
 * energia e o espirito, drenado no
 * contato, sem reiniciar a fase.
 * Titulo e slug one-little-ghost
 * conferidos com grep -i contra as
 * pastas do repositorio (434
 * titulos) e contra o
 * CATALOGO-ZX81.md: ausentes dos
 * dois. Pasta reservada knot-in-3d
 * na sequencia 110, sem tocar nas
 * dos agentes paralelos. Recriacao
 * original a partir das descricoes
 * publicas, sem ROM, codigo ou arte
 * copiados. Adaptacoes declaradas:
 * o labirinto isometrico com rolagem
 * do original vira labirinto plano
 * inteiro na tela; valores, ritmo e
 * o impulso com fogo/M sao desta
 * versao. Opcoes no titulo: A
 * dificuldade FACIL/NORMAL/DIFICIL,
 * Z espirito extra, 2 velocidade
 * 1-4. Teclado I/Q/O/P move, M
 * impulso; joystick 1 move e fogo
 * da impulso, Q e o baixo do
 * joystick 1.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 110, conjunto ZX 81 - MC 1000.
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

#ifdef MONO
#define rect(x, y, w, h, c) \
    rect_raw(x, y, w, h, (c) ? 3 : 0)
#else
#define rect(x, y, w, h, c) rect_raw(x, y, w, h, c)
#endif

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
        int bits;
        g = glyph_for(*s);
        for (r = 0; r < 5; r++) {
            bits = (g >> (12 - r * 3)) & 7;
            for (col = 0; col < 3; col++)
                if (bits & (4 >> col)) {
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
        int bits;
        for (r = 0; r < 3; r++) {
            bits = (g >> (12 - r * 6)) & 7;
            for (col = 0; col < 3; col++)
                if (bits & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        }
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

/* ---------------- o jogo: ONE LITTLE GHOST ----------------
 * Voce e o fantasma: coma todos os
 * pontos do labirinto fugindo dos
 * quatro Pacs. Pilula de poder
 * assusta os Pacs por um tempo e
 * eles podem ser comidos em cadeia
 * (200/400/800/1600; os quatro de
 * uma vez devolvem espirito). O
 * contato com Pac normal drena o
 * espirito sem reiniciar a fase;
 * espirito zero encerra o jogo.
 * Fruta bonus surge no meio da fase.
 * Tunel lateral liga os dois lados.
 * Fogo/M da um impulso (adaptacao). */
#if defined(SG6)
#define COL_BG     4
#define COL_PLAYER 1
#define COL_PAC    3
#define COL_WALL   2
#define COL_DOT    1
#define COL_FRIGHT 0
#define COL_FRUIT  3
#elif defined(MONO)
#define COL_BG     1
#define COL_PLAYER 0
#define COL_PAC    0
#define COL_WALL   0
#define COL_DOT    0
#define COL_FRIGHT 0
#define COL_FRUIT  0
#else
#define COL_BG     2
#define COL_PLAYER 1
#define COL_PAC    3
#define COL_WALL   0
#define COL_DOT    1
#define COL_FRIGHT 0
#define COL_FRUIT  3
#endif

#define COLS 16
#define ROWS 14
#define OY   32
#define NPAC 4
/* direcoes: 0 cima, 1 baixo, 2 esquerda, 3 direita */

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
/* labirinto proprio desta versao:
 * # parede, . ponto, o pilula */
static const char *const maze_tab[ROWS] = {
    "################",
    "#o...#....#...o#",
    "#.##.#.##.#.##.#",
    "#..............#",
    "#.##.#.##.#.##.#",
    "#....#....#....#",
    "####.#....#.####",
    ".....#....#.....",
    "####.#....#.####",
    "#....#....#....#",
    "#.##.#.##.#.##.#",
    "#..............#",
    "#o##.#.##.#.##o#",
    "################"
};
static const signed char dir_dx[4] = {0, 0, -1, 1};
static const signed char dir_dy[4] = {-1, 1, 0, 0};
static const unsigned char dir_opp[4] = {1, 0, 3, 2};
static const unsigned char pac_spawn[NPAC][2] = {
    {7, 7}, {8, 7}, {6, 7}, {9, 7}
};

static int diff_opt, ammo_opt, spd_opt;
static int px, py, prev_px, prev_py, pdir, want_dir;
static int cx[NPAC], cy[NPAC];
static int prev_cx[NPAC], prev_cy[NPAC];
static int cdir[NPAC], cstate[NPAC], ctimer[NPAC];
/* cstate: 0 ativo, 2 comido esperando voltar */
unsigned char dot_state[COLS * ROWS];
static int dots_left, dots_eaten, power_left;
static int spirit, spirit_max, fright, chain_no;
static int fruit_on, fruit_eaten, dash_cool;
static int contact_timer, prev_input;
static unsigned int rng_state;
static int field_full;
static char msg_buf[20];
static char last_lines[5][20];
static int lines_valid;

static int iabs(int v) { return v < 0 ? -v : v; }
#ifdef SG6
static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
}
#else
#define box_log(x, y, w, h, c) rect(x, y, w, h, c)
#endif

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

static int is_wall(int col, int row)
{
    if (row == 7 && col < 0) col = COLS - 1;
    if (row == 7 && col >= COLS) col = 0;
    if (col < 0 || col >= COLS
        || row < 0 || row >= ROWS)
        return 1;
    return maze_tab[row][col] == '#';
}

/* celula vizinha na direcao d, com tunel.
 * Passos simples de proposito: nada de
 * soma de comparacoes booleanas nem
 * elemento de array direto em expressao
 * (o sccz80 ja miscompilou esses
 * padroes). */
static void neighbor(int col, int row, int d,
                     int *nc, int *nr)
{
    int dx, dy;
    dx = dir_dx[d];
    dy = dir_dy[d];
    *nc = col + dx;
    *nr = row + dy;
    if (*nr == 7 && *nc < 0) *nc = COLS - 1;
    if (*nr == 7 && *nc >= COLS) *nc = 0;
}

static int can_go(int col, int row, int d)
{
    int nc, nr;
    neighbor(col, row, d, &nc, &nr);
    return !is_wall(nc, nr);
}

static void draw_cell(int col, int row)
{
    int x, y, st;
    if (col < 0 || col >= COLS
        || row < 0 || row >= ROWS)
        return;
    x = col * 8;
    y = OY + row * 8;
    if (is_wall(col, row)) {
        box_log(x, y, 8, 8, COL_WALL);
        box_log(x + 2, y + 2, 4, 4, COL_BG);
        return;
    }
    st = dot_state[row * COLS + col];
    if (st == 1)
        box_log(x + 3, y + 3, 2, 2, COL_DOT);
    else if (st == 2)
        box_log(x + 1, y + 1, 6, 6, COL_DOT);
    if (fruit_on && col == 7 && row == 7) {
        box_log(x + 1, y + 3, 6, 5, COL_FRUIT);
        box_log(x + 3, y + 1, 2, 2, COL_WALL);
    }
}

static void draw_ghost_at(int x, int y)
{
    box_log(x, y, 8, 6, COL_PLAYER);
    box_log(x, y + 6, 2, 2, COL_PLAYER);
    box_log(x + 3, y + 6, 2, 2, COL_PLAYER);
    box_log(x + 6, y + 6, 2, 2, COL_PLAYER);
    box_log(x + 2, y + 2, 2, 2, COL_BG);
    box_log(x + 5, y + 2, 2, 2, COL_BG);
}

static void draw_pac_at(int x, int y, int d,
                        unsigned char c)
{
    box_log(x, y, 8, 8, c);
    if (d == 3)
        box_log(x + 5, y + 3, 3, 2, COL_BG);
    else if (d == 2)
        box_log(x, y + 3, 3, 2, COL_BG);
    else if (d == 0)
        box_log(x + 3, y, 2, 3, COL_BG);
    else
        box_log(x + 3, y + 5, 2, 3, COL_BG);
    box_log(x + 3, y + 2, 2, 2, COL_BG);
}

static void sync_score(void)
{
    int i, best, d, act;
    if (score > hi_score)
        hi_score = score;
    round_no = 11000 + level_no;
    player_x = px;
    player_y = py;
    cell_x = px >> 3;
    cell_y = (py - OY) >> 3;
    pfloor_no = cell_y;
    facing_no = pdir;
    best = 9999;
    target_x = -20;
    target_y = -20;
    act = 0;
    for (i = 0; i < NPAC; i++) {
        guard_x[i] = cx[i];
        guard_y[i] = cy[i];
        guard_state[i] = (unsigned char)cstate[i];
        if (cstate[i] == 0) {
            act++;
            d = iabs(cx[i] - px) + iabs(cy[i] - py);
            if (d < best) {
                best = d;
                target_x = cx[i];
                target_y = cy[i];
            }
        }
    }
    enemy_no = act;
    guard_no = act;
    trapped_no = fright > 0 ? act : 0;
    dist_no = best > 9000 ? -1 : best;
    lives = spirit;
    time_left = spirit;
    timer_no = fright;
    bullet_no = spirit;
    quota_no = dots_left;
    holes_no = power_left;
    digs_no = dots_eaten;
    alien_no = dots_eaten;
    phase_no = chain_no;
    lamp_left = spd_opt + 1;
    speed_no = fright;
    treasure_left = fruit_on;
    treasure_got = fruit_eaten;
    treasure_x[0] = fruit_on ? 56 : -20;
    treasure_y[0] = fruit_on ? OY + 56 : -20;
    treasure_state[0] =
        (unsigned char)(fruit_on ? 1 : 0);
    exit_x = treasure_x[0];
    exit_y = treasure_y[0];
    exit_open = dots_left == 0 ? 1 : 0;
    invuln_no = dash_cool;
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
    ka = ((int)score << 7) + (level_no << 4)
        + level_no + spirit;
    kb = (dots_left << 10) + ((fright >> 4) << 3)
        + msg_id;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " ESP", spirit);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "N", level_no);
    if (fright > 0)
        pair(buf, " MEDO", fright / 30);
    else
        pair(buf, " REST", dots_left);
    pair(buf, " PAC", enemy_no);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 9, msg_buf, C_TXT);
    else
        draw_line_cached(2, 9, "COMA OS PONTOS",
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
    for (i = 0; i < NPAC; i++) {
        if (cstate[i] == 0)
            draw_pac_at(cx[i], cy[i], cdir[i],
                        fright > 0 ? COL_FRIGHT
                                   : COL_PAC);
    }
    draw_ghost_at(px, py);
}

static void remember_prev(void)
{
    int i;
    prev_px = px;
    prev_py = py;
    for (i = 0; i < NPAC; i++) {
        prev_cx[i] = cx[i];
        prev_cy[i] = cy[i];
    }
}

/* repinta as celulas do labirinto sob
 * um retangulo de entidade apagado */
static void redraw_under(int x, int y)
{
    int c0, c1, r0, r1, c, r;
    c0 = x >> 3;
    c1 = (x + 7) >> 3;
    r0 = (y - OY) >> 3;
    r1 = (y + 7 - OY) >> 3;
    for (r = r0; r <= r1; r++)
        for (c = c0; c <= c1; c++)
            draw_cell(c, r);
}

static void draw_field_full(void)
{
    int c, r;
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++)
            draw_cell(c, r);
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
     * repinta as celulas sob elas */
    box_log(prev_px, prev_py, 8, 8, COL_BG);
    redraw_under(prev_px, prev_py);
    for (i = 0; i < NPAC; i++) {
        box_log(prev_cx[i], prev_cy[i], 8, 8,
                COL_BG);
        redraw_under(prev_cx[i], prev_cy[i]);
    }
    draw_entities();
    remember_prev();
    draw_hud();
    sync_score();
}

static void draw_scene_title(void)
{
    int i;
    box_log(0, 0, 128, 80, COL_BG);
    box_log(0, 52, 128, 3, COL_WALL);
    box_log(0, 74, 128, 3, COL_WALL);
    for (i = 0; i < 6; i++)
        box_log(84 + i * 8, 64, 2, 2, COL_DOT);
    box_log(8, 60, 6, 6, COL_DOT);
    draw_ghost_at(44, 60);
    draw_pac_at(64, 60, 2, COL_PAC);
    draw_pac_at(100, 40, 2, COL_FRIGHT);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "ONE LITTLE", "GHOST ZX81 2012",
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
    panel_line(10, ammo_opt ? "Z ESP EXTRA"
                            : "Z ESP NORMAL",
               C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[7] = {"AJUDA",
        "VOCE E FANTASMA",
        "COMA OS PONTOS",
        "PILULA ASSUSTA",
        "COMA OS PACS",
        "IQOP M IMPULSO",
        "ENTER PAUSA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 7, 1);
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
    pair(buf, " PONTOS ", dots_eaten);
    panel_line(7, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void add_score(int pts)
{
    score += (unsigned int)pts;
    if (score > hi_score)
        hi_score = score;
}

static void setup_level(void)
{
    int i, c, r;
    dots_left = 0;
    dots_eaten = 0;
    power_left = 0;
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            char ch;
            ch = maze_tab[r][c];
            if (ch == '.') {
                dot_state[r * COLS + c] = 1;
                dots_left++;
            } else if (ch == 'o') {
                dot_state[r * COLS + c] = 2;
                dots_left++;
                power_left++;
            } else
                dot_state[r * COLS + c] = 0;
        }
    }
    px = 7 * 8;
    py = OY + 11 * 8;
    pdir = 2;
    want_dir = 2;
    for (i = 0; i < NPAC; i++) {
        cx[i] = pac_spawn[i][0] * 8;
        cy[i] = OY + pac_spawn[i][1] * 8;
        cdir[i] = i & 1 ? 3 : 2;
        cstate[i] = 0;
        ctimer[i] = 0;
        spawn_no++;
    }
    fright = 0;
    chain_no = 0;
    fruit_on = 0;
    dash_cool = 0;
    contact_timer = 0;
    field_full = 1;
    set_msg("COMA OS PONTOS");
    game_state = 2;
    prev_input = read_input();
    draw_field();
}

static void setup_game(void)
{
    score = 0;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    bonks_no = 0;
    bottle_no = 0;
    fruit_eaten = 0;
    spawn_no = 0;
    spirit_max = ammo_opt ? 150 : 100;
    spirit = spirit_max;
    rng_state = 12345 + frame_no * 37;
    games++;
    setup_level();
}

static void game_over(void)
{
    deaths++;
    end_reason = 1;
    game_state = 5;
    sync_score();
    draw_game_over();
}

static void level_cleared(void)
{
    kills_no++;
    add_score(100 + spirit / 2);
    set_msg("FASE LIMPA");
    draw_field();
    sfx_fanfare();
    level_no++;
    spirit += 30;
    if (spirit > spirit_max)
        spirit = spirit_max;
    setup_level();
    draw_field();
}

static int fright_duration(void)
{
    int d;
    d = 360 - diff_opt * 90 - (level_no - 1) * 15;
    if (d < 90) d = 90;
    return d;
}

/* come o que estiver na celula do
 * fantasma (chamado no alinhamento) */
static void eat_at_player_cell(void)
{
    int col, row, idx, st, i;
    col = px >> 3;
    row = (py - OY) >> 3;
    if (col < 0 || col >= COLS
        || row < 0 || row >= ROWS)
        return;
    idx = row * COLS + col;
    st = dot_state[idx];
    if (st != 0) {
        dot_state[idx] = 0;
        dots_left--;
        dots_eaten++;
        if (st == 2) {
            power_left--;
            shots_no++;
            add_score(50);
            fright = fright_duration();
            chain_no = 0;
            for (i = 0; i < NPAC; i++) {
                if (cstate[i] == 0) {
                    int od;
                    od = cdir[i];
                    cdir[i] = dir_opp[od];
                }
            }
            set_msg("PACS ASSUSTADOS");
            field_full = 1;
            sfx_flag();
        } else {
            add_score(10);
        }
        if (dots_eaten == 50 && !fruit_on
            && !fruit_eaten) {
            fruit_on = 1;
            set_msg("FRUTA BONUS");
            draw_cell(7, 7);
        }
    }
    if (fruit_on && col == 7 && row == 7) {
        fruit_on = 0;
        fruit_eaten++;
        bottle_no++;
        add_score(300);
        set_msg("FRUTA +300");
        sfx_flag();
    }
}

/* um passo de 1 pixel do fantasma */
static void player_step(void)
{
    int col, row, dx, dy;
    if ((px & 7) == 0 && ((py - OY) & 7) == 0) {
        col = px >> 3;
        row = (py - OY) >> 3;
        eat_at_player_cell();
        if (want_dir != pdir
            && can_go(col, row, want_dir))
            pdir = want_dir;
        if (!can_go(col, row, pdir))
            return;
    }
    dx = dir_dx[pdir];
    dy = dir_dy[pdir];
    px += dx;
    py += dy;
    if (px < 0) px = (COLS - 1) * 8;
    if (px > (COLS - 1) * 8) px = 0;
}

static void try_dash(void)
{
    int i, ox, oy;
    if (dash_cool > 0 || spirit <= 4)
        return;
    ox = px;
    oy = py;
    for (i = 0; i < 8; i++)
        player_step();
    if (px != ox || py != oy) {
        spirit -= 2;
        dash_cool = 45;
        bonks_no++;
        set_msg("IMPULSO");
        sfx_ok();
    }
}

/* alvo de cada Pac conforme a
 * personalidade (passos simples) */
static void pac_target(int i, int *tx, int *ty)
{
    int pc, pr, dx, dy;
    pc = px >> 3;
    pr = (py - OY) >> 3;
    *tx = pc;
    *ty = pr;
    if (fright > 0)
        return;
    if (i == 1) {
        dx = dir_dx[pdir];
        dy = dir_dy[pdir];
        *tx = pc + dx * 3;
        *ty = pr + dy * 3;
    } else if (i == 2) {
        if ((frame_no / 450) & 1) {
            *tx = 14;
            *ty = 12;
        }
    } else if (i == 3) {
        *tx = (COLS - 1) - pc;
    }
    if (*tx < 0) *tx = 0;
    if (*tx >= COLS) *tx = COLS - 1;
    if (*ty < 0) *ty = 0;
    if (*ty >= ROWS) *ty = ROWS - 1;
}

/* IA gulosa dos Pacs: na celula, escolhe
 * a direcao aberta (sem reverter) que
 * aproxima do alvo da personalidade;
 * assustado, a que afasta. BFS em C a
 * cada decisao deixava o quadro lento
 * demais no emulador. Um desvio raro
 * aleatorio evita travar em canto. */
static void pac_decide(int i)
{
    int col, row, d, nc, nr, tx, ty;
    int best_d, best_v, v, opp, open_no;
    int open_dir[4];
    col = cx[i] >> 3;
    row = (cy[i] - OY) >> 3;
    pac_target(i, &tx, &ty);
    opp = dir_opp[cdir[i]];
    best_d = -1;
    best_v = fright > 0 ? -1 : 1000;
    open_no = 0;
    for (d = 0; d < 4; d++) {
        int dd;
        dd = (d + i) & 3;
        if (dd == opp)
            continue;
        if (!can_go(col, row, dd))
            continue;
        open_dir[open_no++] = dd;
        neighbor(col, row, dd, &nc, &nr);
        v = iabs(nc - tx) + iabs(nr - ty);
        if (fright > 0) {
            if (v > best_v) {
                best_v = v;
                best_d = dd;
            }
        } else {
            if (v < best_v) {
                best_v = v;
                best_d = dd;
            }
        }
    }
    if (best_d < 0) {
        best_d = opp;
    } else if (open_no > 1) {
        rng_state = rng_state * 25173U + 13849U;
        if (((rng_state >> 8) & 7) == 0) {
            int pick;
            pick = (rng_state >> 12) & 3;
            if (pick >= open_no) pick = 0;
            best_d = open_dir[pick];
        }
    }
    cdir[i] = best_d;
}

static void pac_step(int i)
{
    int dx, dy;
    if ((cx[i] & 7) == 0
        && ((cy[i] - OY) & 7) == 0)
        pac_decide(i);
    dx = dir_dx[cdir[i]];
    dy = dir_dy[cdir[i]];
    cx[i] += dx;
    cy[i] += dy;
    if (cx[i] < 0) cx[i] = (COLS - 1) * 8;
    if (cx[i] > (COLS - 1) * 8) cx[i] = 0;
}

static int pac_speed_num(void)
{
    int n;
    n = 2 + diff_opt;
    if (level_no > 2)
        n++;
    if (n > 4) n = 4;
    if (fright > 0)
        n = n / 2;
    if (n < 1) n = 1;
    return n;
}

static int pac_acc[NPAC];
static void move_pacs(void)
{
    int i, n;
    n = pac_speed_num();
    for (i = 0; i < NPAC; i++) {
        if (cstate[i] != 0) {
            ctimer[i]--;
            if (ctimer[i] <= 0) {
                cstate[i] = 0;
                cx[i] = pac_spawn[i][0] * 8;
                cy[i] = OY + pac_spawn[i][1] * 8;
                cdir[i] = i & 1 ? 3 : 2;
                field_full = 1;
            }
            continue;
        }
        pac_acc[i] += n;
        while (pac_acc[i] >= 4) {
            pac_acc[i] -= 4;
            pac_step(i);
        }
    }
}

static void check_contact(void)
{
    int i, pts;
    for (i = 0; i < NPAC; i++) {
        if (cstate[i] != 0)
            continue;
        if (iabs(cx[i] - px) >= 6)
            continue;
        if (iabs(cy[i] - py) >= 6)
            continue;
        if (fright > 0) {
            chain_no++;
            pts = 200;
            if (chain_no == 2) pts = 400;
            if (chain_no == 3) pts = 800;
            if (chain_no >= 4) pts = 1600;
            add_score(pts);
            hits_no++;
            cstate[i] = 2;
            ctimer[i] = 120;
            if (chain_no >= 4) {
                spirit += 30;
                if (spirit > spirit_max)
                    spirit = spirit_max;
                set_msg("CADEIA +ESP");
            } else
                set_msg("PAC COMIDO");
            sfx_flag();
            field_full = 1;
        } else {
            contact_timer++;
            if ((contact_timer & 1) == 0) {
                spirit--;
                set_msg("ESPIRITO -");
            }
            if ((contact_timer % 20) == 0)
                sfx_bad();
        }
    }
}

static void play_frame(int input)
{
    int edge, i, sp;
    edge = input & ~prev_input;
    prev_input = input;
    if (input & MOVE_UP) want_dir = 0;
    if (input & MOVE_DOWN) want_dir = 1;
    if (input & MOVE_LEFT) want_dir = 2;
    if (input & MOVE_RIGHT) want_dir = 3;
    sp = spd_opt + 1;
    for (i = 0; i < sp; i++)
        player_step();
    if (edge & MOVE_FIRE)
        try_dash();
    if (dash_cool > 0)
        dash_cool--;
    move_pacs();
    if (fright > 0) {
        fright--;
        if (fright == 0) {
            chain_no = 0;
            set_msg("PACS VOLTARAM");
            field_full = 1;
        }
    }
    check_contact();
    if (spirit <= 0) {
        spirit = 0;
        set_msg("SEM ESPIRITO");
        draw_field();
        sfx_boom();
        game_over();
        return;
    }
    if (dots_left <= 0) {
        level_cleared();
        return;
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
    round_no = 11001;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 100;
    level_no = 1;
    diff_opt = 1;
    ammo_opt = 0;
    spd_opt = 1;
    px = 56;
    py = OY + 88;
    pdir = 2;
    want_dir = 2;
    spirit = 100;
    spirit_max = 100;
    dots_left = 114;
    fright = 0;
    fruit_on = 0;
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
