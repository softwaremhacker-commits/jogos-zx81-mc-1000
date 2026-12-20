/*
 * LONDON BRIDGE ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Warhammer 40,000: Dawn of War IV,
 * RTS da King Art Games / Deep Silver
 * para Windows PC via Steam (2026 nas
 * descricoes publicas), sem edicao
 * ZX81. O substituto e LONDON BRIDGE,
 * jogo de ponte de pedras para
 * ZX81/TS1000 com 16K publicado em
 * 1983 (descricao publica da
 * Timex/Sinclair): grade de 5 colunas
 * por 10 fileiras de pedras numeradas
 * de 1 a 5, atravessar ate a outra
 * margem; a cada turno o computador
 * anuncia um numero e uma pedra desse
 * tipo esta para cair: pisar nela e
 * arriscar, jogar seguro e pisar em
 * outro numero; pontos 10 por passo
 * a frente, 20 de lado e 50 para tras,
 * triplicados no risco, recorde de
 * 1.700. Slug "london-bridge" ausente
 * dos titulos do repositorio e do
 * catalogo (grep -i; so "Bridge
 * Software" como editora de outro
 * jogo) e reservado na sequencia 99,
 * sem colisao com as pastas ja
 * presentes. Recriacao original a
 * partir de descricoes publicas, sem
 * ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: diagonais
 * valem pelo componente frente/tras;
 * pedra-perigo que cai vira buraco
 * intransponivel, custa uma vida e
 * devolve o jogador a margem inicial
 * (3 vidas, 2 no nivel 3; chance de
 * queda 1/4, 1/3 ou 1/2 por nivel,
 * tecla A no titulo); limite de
 * movimentos antes da mare (40/35/30
 * por nivel); margens nao pontuam;
 * atravessar rende bonus de 500 mais
 * movimentos e vidas restantes; M ou
 * fogo espera um turno (novo perigo);
 * dois jogadores alternando a
 * travessia inteira (tecla 2).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 99, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1
 * (passo para tras), quem comeca escolhe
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
/* CG6: rio azul, texto amarelo,
 * destaque vermelho */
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
    ld      (hl), 0xAA  /* rio azul CG6 */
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
/* ---------------- o jogo: LONDON BRIDGE ----------------
 * Atravessar a ponte de pedras numeradas
 * de 1 a 5 (grade 5x10): a cada turno o
 * computador anuncia o numero-perigo;
 * pisar nele e arriscar: se a pedra
 * aguentar, os pontos triplicam; se
 * cair, perde uma vida e a pedra vira
 * buraco. Frente 10, lado 20, volta 50.
 * Adaptacoes declaradas no cabecalho. */
#if defined(SG6)
#define COL_BANK  0
#define COL_EDGE  1
#define COL_HOLE  4
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BANK  1
#define COL_EDGE  0
#define COL_HOLE  0
#else
/* CG6: rio azul, pedras coloridas,
 * perigo com borda amarela */
#define COL_BANK  0
#define COL_EDGE  1
#define COL_HOLE  2
#endif

#define MAXOPP 8
#define MAXPICK 6
#define COLS 5
#define ROWS 10
#define START_ROW 10
#define GOAL_ROW (-1)
#define RECORD 1700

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
unsigned char maze_cells[128];
/* estado do london bridge (legivel no smoke) */
int px, py, danger_no, moves_left, lives_no;
int falls_no, crossed_no, waits_no, risks_no;
int holes_no, last_gain, score_no, msg_no;
int result_no, turn_timer, elapsed_no;
int streak_no, wrong_no, combo_no;
static int tone_timer, noise_on;
static int prev_held;
static int p_score[2], p_treas[2];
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

static void sync_score(void)
{
    int i;
    score = (unsigned int)score_no;
    if (score > hi_score)
        hi_score = score;
    round_no = 9901;
    level_no = skill_mode;
    lives = lives_no;
    time_left = moves_left;
    quota_no = RECORD;
    enemy_no = danger_no;
    guard_no = holes_no;
    treasure_left = moves_left;
    treasure_got = crossed_no;
    clues_no = risks_no;
    kills_no = crossed_no;
    cross_no = falls_no;
    exit_open = crossed_no;
    target_x = danger_no;
    target_y = moves_left;
    cell_x = px;
    cell_y = py;
    player_x = px;
    player_y = py;
    dist_no = py - GOAL_ROW;
    scroll_no = elapsed_no;
    speed_no = skill_mode;
    timer_no = turn_timer;
    reveal_no = shots_no;
    lamp_left = lives_no;
    facing_no = last_gain;
    exit_x = 2;
    exit_y = GOAL_ROW;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = (i < COLS) ? i : 0;
        guard_y[i] = danger_no;
        guard_state[i] = holes_no;
        guard_speed[i] = skill_mode;
    }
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

static int cell_at(int cx, int cy)
{
    if (cx < 0 || cx >= COLS || cy < 0 || cy >= ROWS)
        return 0;
    return maze_cells[cy * COLS + cx];
}

static unsigned char stone_color(int v)
{
#ifdef MONO
    (void)v;
    return 1;
#else
    if (v == 1) return 1;
    if (v == 2) return 3;
    if (v == 3) return 0;
    if (v == 4) return 2;
    return 1;
#endif
}

static unsigned char digit_color(int v, int danger)
{
#ifdef MONO
    return danger ? 1 : 0;
#else
    (void)danger;
    if (v == 1) return 2;
    if (v == 5) return 3;
    return 1;
#endif
}

/* pedra da grade; x,y logicos 128x192 */
static void draw_stone(int cx, int cy)
{
    int x, y, v, danger, i;
    char dig[2];
    x = 14 + cx * 20;
    y = 36 + cy * 12;
    v = cell_at(cx, cy);
    danger = (v == danger_no && v != 0);
    if (v == 0) {
        /* buraco: agua */
        box_log(x, y, 18, 10, COL_HOLE);
#ifdef MONO
        box_log(x + 3, y + 4, 12, 1, 1);
        box_log(x + 6, y + 2, 6, 1, 1);
#endif
        return;
    }
#ifdef MONO
    box_log(x, y, 18, 10, danger ? 0 : 1);
    box_log(x, y, 18, 1, 0);
    box_log(x, y + 9, 18, 1, 0);
    box_log(x, y, 1, 10, 0);
    box_log(x + 17, y, 1, 10, 0);
#else
    box_log(x, y, 18, 10, stone_color(v));
    if (danger || stone_color(v) == 2) {
        unsigned char ec;
        ec = (stone_color(v) == 1) ? 3 : COL_EDGE;
        box_log(x, y, 18, 1, ec);
        box_log(x, y + 9, 18, 1, ec);
        box_log(x, y, 1, 10, ec);
        box_log(x + 17, y, 1, 10, ec);
    }
#endif
#ifdef SG6
    /* valor em pontos na fileira de baixo */
    for (i = 0; i < v; i++)
        rect_el((x >> 1) + 2 + i, (y >> 2) + 1, 1, 1,
                digit_color(v, danger));
    if (danger)
        rect_el(x >> 1, y >> 2, 9, 1,
                stone_color(v) == 1 ? 3 : COL_EDGE);
#else
    dig[0] = (char)('0' + v);
    dig[1] = 0;
    draw_text_xy(x + 7, y + 2, dig,
                 digit_color(v, danger), 1);
    (void)i;
#endif
}

static void draw_player(void)
{
    int x, y;
    unsigned char c;
    if (py == START_ROW) {
        x = 14 + px * 20;
        y = 156;
    } else if (py == GOAL_ROW) {
        x = 14 + px * 20;
        y = 32;
    } else {
        x = 14 + px * 20;
        y = 36 + py * 12;
    }
#ifdef MONO
    c = (py >= 0 && py < ROWS &&
         cell_at(px, py) == danger_no) ? 1 : 0;
#else
    c = 3;
    if (py >= 0 && py < ROWS &&
        stone_color(cell_at(px, py)) == 3)
        c = 1;
#endif
#ifdef SG6
    if (py >= 0 && py < ROWS) {
        rect_el(10 + px * 10, 9 + py * 3, 3, 2,
                stone_color(cell_at(px, py)) == 1 ?
                3 : 1);
        return;
    }
    rect_el(10 + px * 10, py == GOAL_ROW ? 8 : 39,
            3, 1, 3);
    return;
#endif
    if (py == START_ROW || py == GOAL_ROW) {
        /* marcador na margem estreita */
        box_log(x + 5, y, 8, 4, c);
        return;
    }
    /* figura: cabeca e corpo */
    box_log(x + 7, y + 1, 4, 3, c);
    box_log(x + 6, y + 4, 6, 5, c);
    box_log(x + 5, y + 9, 3, 1, c);
    box_log(x + 10, y + 9, 3, 1, c);
}

static const char *msg_text(void)
{
    if (msg_no == 1) return "PASSO SEGURO!";
    if (msg_no == 2) return "RISCO! TRIPLO!";
    if (msg_no == 3) return "A PEDRA CAIU!";
    if (msg_no == 4) return "ATRAVESSOU!";
    if (msg_no == 5) return "CUIDADO!";
    if (msg_no == 6) return "SEM SAIDA AI!";
    if (msg_no == 7) return "ESPEROU...";
    if (msg_no == 8) return "A MARE SUBIU!";
    if (msg_no == 9) return "AFOGOU-SE!";
    return "PASSE A PONTE!";
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "PTS", score_no);
    pair(buf, " REC", (int)hi_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PER ", danger_no);
    pair(buf, " MOV", moves_left);
    pair(buf, " V", lives_no);
    panel_line(1, buf, C_ACC);
}

static void draw_field(void)
{
    char buf[40];
    int cx, cy;
    clear_screen();
    draw_header();
    /* margens e torres */
    box_log(0, 32, 128, 4, COL_BANK);
    box_log(0, 156, 128, 4, COL_BANK);
#ifdef MONO
    box_log(0, 32, 128, 1, 0);
    box_log(0, 159, 128, 1, 0);
#endif
    box_log(4, 36, 6, 120, COL_BANK);
    box_log(118, 36, 6, 120, COL_BANK);
#ifdef MONO
    box_log(4, 36, 1, 120, 0);
    box_log(9, 36, 1, 120, 0);
    box_log(118, 36, 1, 120, 0);
    box_log(123, 36, 1, 120, 0);
#endif
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_stone(cx, cy);
    draw_player();
    panel_line(10, msg_text(), C_ACC);
    (void)buf;
    panel_line(11, control_joystick_mode ?
               "JOY CIMA Q VOLTA" :
               "A FRENTE Z VOLTA", C_TXT);
    sync_score();
}

static void draw_bridge_art(void)
{
    int cx, cy;
    box_log(14, 44, 100, 4, COL_BANK);
    box_log(14, 76, 100, 4, COL_BANK);
    box_log(20, 40, 8, 44, COL_BANK);
    box_log(100, 40, 8, 44, COL_BANK);
    for (cy = 0; cy < 3; cy++)
        for (cx = 0; cx < COLS; cx++) {
            int v;
            v = 1 + ((cx + cy * 2) % 5);
            box_log(34 + cx * 13, 50 + cy * 9, 11, 7,
                    stone_color(v));
#ifdef MONO
            box_log(34 + cx * 13, 50 + cy * 9, 11, 1, 0);
            box_log(34 + cx * 13, 56 + cy * 9, 11, 1, 0);
            box_log(34 + cx * 13, 50 + cy * 9, 1, 7, 0);
            box_log(44 + cx * 13, 50 + cy * 9, 1, 7, 0);
#endif
        }
#ifdef MONO
    box_log(14, 44, 100, 1, 0);
    box_log(14, 79, 100, 1, 0);
    box_log(20, 40, 1, 44, 0);
    box_log(107, 40, 1, 44, 0);
#endif
}

static void draw_title(void)
{
    static const char *const ls[2] = {"M OU FOGO",
        "H AJUDA"};
    char buf[36];
    clear_screen();
    panel_line(0, "LONDON", C_ACC);
    panel_line(1, "BRIDGE", C_TXT);
    draw_bridge_art();
    panel_line(5, "PEDRAS 1 A 5", C_TXT);
    panel_line(6, "RECORDE 1700", C_ACC);
    panel_lines(ls, 2, 8);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
    panel_line(11, "A NIVEL 2 JOG", C_TXT);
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
    static const char *const ls[10] = {"AJUDA",
        "PASSE A PONTE", "PEDRAS 1 A 5",
        "PERIGO ANUNCIADO", "PISAR NELE:",
        "TRIPLO OU CAI!", "FRENTE 10",
        "LADO 20 VOLTA 50", "M ESPERA",
        "RECORDE 1700"};
    clear_screen();
    panel_lines(ls, 10, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    panel_line(0, result_no == 1 ?
               "ATRAVESSOU!" :
               result_no == 3 ? "A MARE SUBIU!" :
               "AFOGOU-SE!", C_ACC);
    panel_line(1, "LONDON BRIDGE", C_TXT);
    draw_bridge_art();
    buf[0] = 0;
    if (players_mode == 2) {
        pair(buf, "J1 ", p_score[0]);
        pair(buf, " J2 ", p_score[1]);
    } else {
        pair(buf, "PTS", score_no);
        pair(buf, " REC", (int)hi_score);
    }
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RISCOS ", risks_no);
    pair(buf, " QUEDAS ", falls_no);
    panel_line(7, buf, C_ACC);
    if (players_mode == 2)
        panel_line(9, p_score[0] > p_score[1] ?
                   "J1 VENCEU!" :
                   p_score[1] > p_score[0] ?
                   "J2 VENCEU!" : "EMPATE GERAL!",
                   C_ACC);
    else
        panel_line(9, score_no > RECORD ?
                   "NOVO RECORDE!" :
                   crossed_no ? "BOA TRAVESSIA!" :
                   "TENTE DE NOVO", C_ACC);
    panel_line(11, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void new_danger(void)
{
    danger_no = 1 + (int)(rnd() % 5U);
}

static void gen_board(void)
{
    int cx, cy, v, same;
    for (cy = 0; cy < ROWS; cy++) {
        for (cx = 0; cx < COLS; cx++)
            maze_cells[cy * COLS + cx] =
                (unsigned char)(1 + (rnd() % 5U));
        same = 1;
        v = maze_cells[cy * COLS];
        for (cx = 1; cx < COLS; cx++)
            if (maze_cells[cy * COLS + cx] != v)
                same = 0;
        if (same)
            maze_cells[cy * COLS] =
                (unsigned char)(v % 5 + 1);
    }
}

static void init_demo(void)
{
    int cx, cy;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            maze_cells[cy * COLS + cx] =
                (unsigned char)(1 + ((cx + cy) % 5));
    px = 2;
    py = START_ROW;
    danger_no = 3;
    moves_left = 35;
    lives_no = 3;
    phase_no = 0;
    result_no = 0;
}

static void start_run(void)
{
    score_no = 0;
    falls_no = 0;
    crossed_no = 0;
    waits_no = 0;
    risks_no = 0;
    holes_no = 0;
    last_gain = 0;
    shots_no = 0;
    wrong_no = 0;
    combo_no = 0;
    streak_no = 0;
    elapsed_no = 0;
    deaths = 0;
    px = 2;
    py = START_ROW;
    lives_no = (skill_mode == 3) ? 2 : 3;
    moves_left = (skill_mode == 1) ? 40 :
                 (skill_mode == 2) ? 35 : 30;
    phase_no = 0;
    result_no = 0;
    msg_no = 0;
    prev_held = 4;
    gen_board();
    new_danger();
    game_state = 2;
    sync_score();
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(99082 + frame_no * 97 +
                               games * 7919);
    (void)rnd();
    end_reason = 0;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_treas[0] = 0; p_treas[1] = 0;
    start_run();
    sfx_flag();
}

static void finish_match(void)
{
    int other = 1 - cur_player;
    p_score[cur_player] = score_no;
    p_treas[cur_player] = 1;
    sync_score();
    if (players_mode == 2 && !p_treas[other]) {
        cur_player = other;
        start_run();
        return;
    }
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

/* result: 1 atravessou, 2 afogou, 3 mare */
static void end_run(int result)
{
    result_no = result;
    end_reason = result;
    phase_no = 2;
    turn_timer = 60;
    if (result == 1) {
        msg_no = 4;
        tone_set(110, 10, 8);
    } else if (result == 3) {
        msg_no = 8;
        tone_set(420, 9, 8);
    } else {
        msg_no = 9;
        tone_set(500, 9, 8);
    }
    sync_score();
    draw_field();
}

static void after_move(void)
{
    if (phase_no != 0)
        return;
    if (moves_left <= 0) {
        end_run(3);
        return;
    }
    new_danger();
    sync_score();
    draw_field();
}

static void do_wait(void)
{
    waits_no++;
    shots_no++;
    moves_left--;
    last_gain = 0;
    msg_no = 7;
    tone_set(300, 8, 3);
    after_move();
}

static void do_move(int dx, int dy)
{
    int nx, ny, v, gain, denom;
    nx = px + dx;
    ny = py + dy;
    if (nx < 0 || nx >= COLS || ny < GOAL_ROW ||
        ny > START_ROW) {
        msg_no = 6;
        wrong_no++;
        tone_set(480, 8, 3);
        sync_score();
        draw_field();
        return;
    }
    if (ny >= 0 && ny < ROWS && cell_at(nx, ny) == 0) {
        msg_no = 6;
        wrong_no++;
        tone_set(480, 8, 3);
        sync_score();
        draw_field();
        return;
    }
    shots_no++;
    moves_left--;
    if (dy < 0)
        gain = 10;
    else if (dy > 0)
        gain = 50;
    else
        gain = 20;
    if (ny == GOAL_ROW) {
        px = nx;
        py = ny;
        crossed_no = 1;
        gain = 500 + moves_left * 10 + lives_no * 100;
        last_gain = gain;
        score_no += gain;
        streak_no++;
        end_run(1);
        return;
    }
    if (ny == START_ROW) {
        px = nx;
        py = ny;
        last_gain = 0;
        msg_no = 1;
        tone_set(260, 8, 3);
        after_move();
        return;
    }
    v = cell_at(nx, ny);
    if (v == danger_no) {
        risks_no++;
        denom = (skill_mode == 1) ? 4 :
                (skill_mode == 2) ? 3 : 2;
        if ((int)(rnd() % (unsigned int)denom) == 0) {
            /* a pedra cai: buraco, vida, margem */
            maze_cells[ny * COLS + nx] = 0;
            holes_no++;
            falls_no++;
            deaths++;
            lives_no--;
            streak_no = 0;
            last_gain = 0;
            if (score_no >= 50)
                score_no -= 50;
            else
                score_no = 0;
            px = 2;
            py = START_ROW;
            msg_no = 3;
            tone_set(520, 10, 8);
            if (lives_no <= 0) {
                end_run(2);
                return;
            }
            after_move();
            return;
        }
        gain *= 3;
        combo_no++;
        msg_no = 2;
        tone_set(140, 10, 5);
    } else {
        msg_no = 1;
        tone_set(200, 8, 3);
    }
    px = nx;
    py = ny;
    last_gain = gain;
    score_no += gain;
    streak_no++;
    after_move();
}

static void play_frame(int input)
{
    int dx, dy, fire, combo;
    dx = 0;
    dy = 0;
    fire = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) dx = -1;
        if (input & MOVE_RIGHT) dx = 1;
        if (input & MOVE_UP) dy = -1;
        if (input & MOVE_DOWN) dy = 1;
        if (input_fire_joy) fire = 1;
    } else {
        if (held_o) dx = -1;
        if (held_p) dx = 1;
        if (held_a) dy = -1;
        if (held_z) dy = 1;
        if (held_m) fire = 1;
    }
    combo = (dx + 1) + (dy + 1) * 3 + fire * 16;
    elapsed_no++;
    if (phase_no == 0) {
        if (combo != prev_held && combo != 4) {
            if (dx != 0 || dy != 0)
                do_move(dx, dy);
            else if (fire)
                do_wait();
        }
    } else if (phase_no == 2) {
        turn_timer--;
        if (turn_timer <= 0) {
            finish_match();
            return;
        }
    }
    prev_held = combo;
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
    round_no = 9901;
    games = 0;
    hi_score = RECORD;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    score_no = 0;
    hits_no = 0;
    shots_no = 0;
    wrong_no = 0;
    combo_no = 0;
    streak_no = 0;
    elapsed_no = 0;
    msg_no = 0;
    end_reason = 0;
    init_demo();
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
                init_demo();
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                init_demo();
                draw_title();
                game_state = 0;
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
