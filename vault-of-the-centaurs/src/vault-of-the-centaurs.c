/*
 * VAULT OF THE CENTAURS ZX81 -> MC-1000
 * TROCA DECLARADA: o pedido era Pokemon
 * Legends: Z-A (2025, Nintendo Switch e
 * Switch 2), sem edicao ZX81. O substituto
 * e VAULT OF THE CENTAURS (Orbyte, 1983),
 * classico ZX81/TS1000 16K: voe ate o
 * cofre dos centauros, pegue o combustivel
 * Zykon e volte para casa desviando de
 * meteoros e misseis. Slug
 * "vault-of-the-centaurs" ausente dos 372
 * titulos do repositorio e reservado na
 * sequencia 94. Recriacao original, sem
 * ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: campo de 16x13
 * celulas, base a esquerda e cofre a
 * direita; 3 centauros perseguem voce e
 * um guarda patrulha o cofre; meteoros
 * destroem a nave; laser com M/fogo na
 * direcao do voo derruba centauro e
 * meteoro. Pegue o Zykon no cofre e
 * entregue na base: 5 missoes vencem,
 * cada uma mais rapida; 3 naves, tempo
 * por tentativa, recorde, tres
 * habilidades (tecla A no titulo gira
 * 1-3) e dois jogadores alternando a
 * partida inteira (tecla 2).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 94, conjunto ZX 81 - MC 1000.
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
    ld      (hl), 0xAA  /* espaco azul CG6 */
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
/* ---------------- o jogo: VAULT OF THE CENTAURS ----------------
 * VAULT OF THE CENTAURS (Orbyte, 1983), ZX81.
 * Adaptacoes no cabecalho. */
#if defined(SG6)
#define COL_FIELD  4
#define COL_LINE   2
#define COL_PLAYER 1
#define COL_OPP    3
#define COL_KEEPER 0
#define COL_BALL   1
#define COL_GOAL   0
#define COL_DARK   4
#define COL_LIGHT  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_FIELD  1
#define COL_LINE   0
#define COL_PLAYER 0
#define COL_OPP    0
#define COL_KEEPER 0
#define COL_BALL   0
#define COL_GOAL   0
#define COL_DARK   0
#define COL_LIGHT  1
#else
/* CG6: espaco azul, nave amarela,
 * centauros vermelhos, cofre verde */
#define COL_FIELD  2
#define COL_LINE   1
#define COL_PLAYER 1
#define COL_OPP    3
#define COL_KEEPER 0
#define COL_BALL   1
#define COL_GOAL   0
#define COL_DARK   2
#define COL_LIGHT  1
#endif

#define MAXOPP 4
#define MAXPICK 6
#define COLS 16
#define ROWS 13
#define CELL_W 8
#define CELL_H 12
#define FIELD_Y 24
#define HOME_X 1
#define VAULT_X 14
#define GATE_Y 6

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
unsigned char maze_cells[COLS * ROWS];
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held;
static unsigned int timer_deadline;
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;
static int move_cd, guard_cd, crack_cd;
static int face_dx, face_dy;
static int ball_cx, ball_cy, ball_dx, ball_dy, ball_cd;
static int keeper_cd, grace_no, laser_on;
static int guard_cx[MAXOPP], guard_cy[MAXOPP];
static int meteor_cx[MAXPICK], meteor_cy[MAXPICK];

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

static int cell_px(int cx) { return cx * CELL_W; }
static int cell_py(int cy) { return FIELD_Y + cy * CELL_H; }

static int mission_time(void)
{
    return 95 - skill_mode * 10 - level_no * 3;
}

static void sync_score(void)
{
    int i, dx;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9400 + level_no;
    time_left = timer_no;
    treasure_got = phase_no;
    treasure_left = quota_no - clues_no;
    if (treasure_left < 0) treasure_left = 0;
    lamp_left = lives;
    exit_open = phase_no;
    exit_x = cell_px(phase_no ? HOME_X : VAULT_X);
    exit_y = cell_py(GATE_Y);
    target_x = cell_px(ball_cx);
    target_y = cell_py(ball_cy);
    guard_no = 0;
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            guard_no++;
    enemy_no = guard_no;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    facing_no = face_dx + 2;
    kills_no = hits_no;
    dx = (phase_no ? HOME_X : VAULT_X) - cell_x;
    if (dx < 0) dx = -dx;
    dist_no = dx;
    scroll_no = phase_no;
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

static void draw_header(void)
{
    char buf[48];
    int code = (int)score * 3 + (int)hi_score * 11;
    int code2 = level_no * 101 + lives * 17
        + timer_no * 7 + cur_player * 1000
        + clues_no * 131 + phase_no * 10007;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", clues_no);
        pair(buf, "/", quota_no);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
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
        pair(buf, "ZYKON ", clues_no);
        pair(buf, "/", quota_no);
        pair(buf, " NAVES ", lives);
        pair(buf, " T", timer_no);
        pair(buf, " J", cur_player + 1);
        small_text_at(11, buf, C_ACC);
#endif
    }
}

static void draw_msg(void)
{
    char buf[40];
    if (msg_id == msg_cache)
        return;
    msg_cache = msg_id;
    buf[0] = 0;
    if (msg_id == 1)
        scat(buf, "NAVE PERDIDA!");
    else if (msg_id == 2)
        scat(buf, "ZYKON ENTREGUE!");
    else if (msg_id == 3)
        scat(buf, "VOLTE P/ CASA!");
    else if (msg_id == 4)
        scat(buf, "CENTAURO CAIU!");
    else if (msg_id == 5)
        scat(buf, "METEORO CAIU!");
    else if (msg_id == 6)
        scat(buf, "TEMPO ESGOTADO!");
    else if (msg_id == 7)
        scat(buf, "MISSAO COMPLETA!");
    else
        scat(buf, "PEGUE O ZYKON!");
#ifdef SG6
    text_at(45, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void draw_cell(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    if (cy == 0 || cy == ROWS - 1 || cx == 0
        || cx == COLS - 1) {
        box_log(x, y, CELL_W, CELL_H, COL_LINE);
        box_log(x + 1, y + 1, CELL_W - 2, 2, COL_FIELD);
        return;
    }
    box_log(x, y, CELL_W, CELL_H, COL_FIELD);
    if ((cx * 7 + cy * 13) % 11 == 0)
        box_log(x + 3, y + 5, 2, 2, COL_LINE);
    if (cx == HOME_X && cy == GATE_Y) {
        /* base: plataforma e antena */
        box_log(x, y + 9, CELL_W, 3, COL_GOAL);
        box_log(x + 3, y + 2, 2, 7, COL_GOAL);
        box_log(x + 2, y, 4, 2, COL_BALL);
    }
    if (cx == VAULT_X && cy == GATE_Y) {
        /* cofre: porta com o Zykon dentro */
        box_log(x, y, CELL_W, CELL_H, COL_KEEPER);
        box_log(x + 2, y + 2, 4, 8, COL_FIELD);
        if (!phase_no)
            box_log(x + 3, y + 4, 2, 4, COL_BALL);
    }
}

static void draw_player_at(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    /* nave: fuselagem, bico, asa e chama */
    box_log(x, y + 5, 2, 2, COL_OPP);
    box_log(x + 2, y + 4, 4, 4, COL_PLAYER);
    box_log(x + 6, y + 5, 2, 2, COL_PLAYER);
    box_log(x + 2, y + 2, 2, 2, COL_PLAYER);
    box_log(x + 2, y + 8, 2, 2, COL_PLAYER);
    box_log(x + 3, y + 5, 2, 2, COL_DARK);
    if (phase_no)
        box_log(x + 3, y + 9, 2, 2, COL_BALL);
}

static void draw_centaur_at(int cx, int cy, int keeper)
{
    int x = cell_px(cx), y = cell_py(cy);
    unsigned char c = keeper ? COL_KEEPER : COL_OPP;
    /* centauro: tronco, cabeca, corpo e patas */
    box_log(x + 5, y, 2, 2, COL_LIGHT);
    box_log(x + 4, y + 2, 3, 4, c);
    box_log(x + 1, y + 6, 6, 3, c);
    box_log(x + 1, y + 9, 2, 3, c);
    box_log(x + 5, y + 9, 2, 3, c);
    box_log(x + 7, y + 1, 1, 5, COL_LINE);
}

static void draw_meteor_at(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    box_log(x + 2, y + 2, 4, 3, COL_LINE);
    box_log(x + 1, y + 5, 6, 3, COL_LINE);
    box_log(x + 2, y + 8, 4, 2, COL_LINE);
    box_log(x + 3, y + 4, 2, 2, COL_FIELD);
}

static void draw_laser_at(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    box_log(x + 2, y + 5, 4, 2, COL_BALL);
}

static int prev_pcx, prev_pcy, prev_bcx, prev_bcy;
static int prev_gcx[MAXOPP], prev_gcy[MAXOPP];

static void save_prev(void)
{
    int i;
    prev_pcx = cell_x;
    prev_pcy = cell_y;
    prev_bcx = ball_cx;
    prev_bcy = ball_cy;
    for (i = 0; i < MAXOPP; i++) {
        prev_gcx[i] = guard_cx[i];
        prev_gcy[i] = guard_cy[i];
    }
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i])
            draw_meteor_at(meteor_cx[i], meteor_cy[i]);
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            draw_centaur_at(guard_cx[i], guard_cy[i],
                            i == MAXOPP - 1);
    draw_player_at(cell_x, cell_y);
    if (laser_on)
        draw_laser_at(ball_cx, ball_cy);
}

static void erase_entities(void)
{
    int i;
    draw_cell(prev_pcx, prev_pcy);
    draw_cell(prev_bcx, prev_bcy);
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i])
            draw_cell(prev_gcx[i], prev_gcy[i]);
}

static void draw_field(void)
{
    int cx, cy;
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    for (cy = 0; cy < ROWS; cy++)
        for (cx = 0; cx < COLS; cx++)
            draw_cell(cx, cy);
    sync_score();
    draw_entities();
    save_prev();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    int i;
    for (i = 0; i < 10; i++)
        box_log(6 + i * 12, 6 + (i % 3) * 5, 2, 2,
                COL_LINE);
    box_log(104, 8, 16, 14, COL_KEEPER);
    box_log(109, 11, 6, 8, COL_FIELD);
    box_log(111, 13, 2, 4, COL_BALL);
    box_log(16, 14, 10, 4, COL_PLAYER);
    box_log(26, 15, 4, 2, COL_PLAYER);
    box_log(10, 15, 4, 2, COL_OPP);
    box_log(58, 10, 8, 6, COL_OPP);
    box_log(58, 16, 2, 5, COL_OPP);
    box_log(64, 16, 2, 5, COL_OPP);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"VAULT OF THE",
        "CENTAURS", "ZX81 1983",
        "PEGUE O ZYKON", "E VOLTE P/ CASA",
        "M OU FOGO"};
    char buf[36];
    clear_screen();
    draw_scene();
    panel_lines(ls, 6, 3);
    buf[0] = 0;
    pair(buf, "NIVEL ", skill_mode);
    pair(buf, " JOG ", players_mode);
    panel_line(10, buf, C_ACC);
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
        "O P A Z VOA", "M LASER P/ FRENTE",
        "COFRE A DIREITA", "BASE A ESQUERDA",
        "5 ZYKON VENCE", "CENTAURO MATA",
        "SEM TEMPO - T"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, clues_no >= quota_no
               ? "MISSAO COMPLETA!" : "FIM DA MISSAO",
               C_ACC);
    buf[0] = 0;
    pair(buf, "ZYKON ", clues_no);
    pair(buf, "/", quota_no);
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
    if (clues_no >= quota_no)
        scat(buf, "PLANETA SALVO!");
    else if (clues_no >= 3)
        scat(buf, "QUASE LA!");
    else
        scat(buf, "TREINE MAIS");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void reset_attempt(void)
{
    static const signed char ox[MAXOPP] = {10, 12, 9, 12};
    static const signed char oy[MAXOPP] = {2, 10, 10, 6};
    static const signed char mx[MAXPICK] =
        {6, 5, 8, 10, 11, 7};
    static const signed char my[MAXPICK] =
        {6, 3, 9, 4, 10, 2};
    int i;
    cell_x = 2;
    cell_y = GATE_Y;
    face_dx = 1;
    face_dy = 0;
    phase_no = 0;
    laser_on = 0;
    ball_cx = 3;
    ball_cy = GATE_Y;
    ball_dx = 1;
    ball_dy = 0;
    ball_cd = 0;
    for (i = 0; i < MAXOPP; i++) {
        guard_cx[i] = ox[i];
        guard_cy[i] = oy[i];
        guard_x[i] = cell_px(ox[i]);
        guard_y[i] = cell_py(oy[i]);
        guard_speed[i] = 1;
        guard_state[i] = 1;
    }
    for (i = 0; i < MAXPICK; i++) {
        meteor_cx[i] = mx[i];
        meteor_cy[i] = i == 0 ? my[i]
            : 1 + ((my[i] + level_no * 2) % 11);
        treasure_x[i] = cell_px(meteor_cx[i]);
        treasure_y[i] = cell_py(meteor_cy[i]);
        treasure_state[i] = 1;
    }
    move_cd = 0;
    guard_cd = 0;
    keeper_cd = 0;
    crack_cd = 0;
    grace_no = 60;
    prev_held = 0;
    timer_no = mission_time();
    timer_deadline = ticks + 368U;
    sync_score();
}

static void start_match(void)
{
    reset_attempt();
    speed_no = skill_mode;
    msg_id = 0;
    game_state = 2;
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(94083 + frame_no * 97 +
                               games * 7919);
    (void)rnd();
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    clues_no = 0;
    quota_no = 5;
    reveal_no = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 3; p_lives[1] = 3;
    p_level[0] = 1; p_level[1] = 1;
    p_treas[0] = 0; p_treas[1] = 0;
    start_match();
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_treas[cur_player] = 1;
}

static void game_over(void)
{
    int other = 1 - cur_player;
    save_player();
    if (players_mode == 2 && !p_treas[other]) {
        cur_player = other;
        score = 0;
        deaths = 0;
        clues_no = 0;
        cross_no = 0;
        hits_no = 0;
        lives = 3;
        level_no = 1;
        start_match();
        set_msg(0);
        return;
    }
    end_reason = 1;
    game_state = 5;
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void lose_ship(int msg)
{
    deaths++;
    lives--;
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 16);
    sync_score();
    if (lives <= 0) {
        set_msg(msg);
        game_over();
        return;
    }
    reset_attempt();
    draw_field();
    set_msg(msg);
    sync_score();
}

static void deliver(void)
{
    clues_no++;
    cross_no++;
    score += 100;
    tone_set(90, 9, 10);
    sync_score();
    if (clues_no >= quota_no) {
        set_msg(7);
        game_over();
        return;
    }
    level_no = clues_no + 1;
    reset_attempt();
    draw_field();
    set_msg(2);
    sync_score();
}

static void shoot(void)
{
    if (laser_on || crack_cd > 0)
        return;
    shots_no++;
    crack_cd = 15;
    laser_on = 1;
    ball_cx = cell_x;
    ball_cy = cell_y;
    ball_dx = face_dx;
    ball_dy = face_dy;
    if (ball_dx == 0 && ball_dy == 0)
        ball_dx = 1;
    ball_cd = 0;
    tone_set(200, 9, 4);
}

static void laser_step(void)
{
    int i, nx, ny;
    if (!laser_on)
        return;
    ball_cd++;
    if (ball_cd < 2)
        return;
    ball_cd = 0;
    nx = ball_cx + ball_dx;
    ny = ball_cy + ball_dy;
    if (nx < 1 || nx > COLS - 2
        || ny < 1 || ny > ROWS - 2) {
        laser_on = 0;
        return;
    }
    for (i = 0; i < MAXOPP; i++)
        if (guard_state[i] && guard_cx[i] == nx
            && guard_cy[i] == ny) {
            laser_on = 0;
            hits_no++;
            score += 25;
            guard_cy[i] = (frame_no & 1) ? 1 : ROWS - 2;
            guard_cx[i] = COLS - 2;
            guard_x[i] = cell_px(guard_cx[i]);
            guard_y[i] = cell_py(guard_cy[i]);
            set_msg(4);
            tone_set(300, 8, 5);
            sync_score();
            return;
        }
    for (i = 0; i < MAXPICK; i++)
        if (treasure_state[i] && meteor_cx[i] == nx
            && meteor_cy[i] == ny) {
            laser_on = 0;
            hits_no++;
            score += 10;
            treasure_state[i] = 0;
            draw_cell(nx, ny);
            set_msg(5);
            tone_set(260, 8, 5);
            sync_score();
            return;
        }
    ball_cx = nx;
    ball_cy = ny;
}

static void centaur_step(void)
{
    int i, period;
    period = 27 - skill_mode * 3 - level_no;
    if (period < 13) period = 13;
    guard_cd++;
    if (guard_cd < period)
        return;
    guard_cd = 0;
    for (i = 0; i < MAXOPP - 1; i++) {
        int dx = cell_x - guard_cx[i];
        int dy = cell_y - guard_cy[i];
        int nx = guard_cx[i], ny = guard_cy[i], j, busy;
        if (dx > 0) dx = 1;
        if (dx < 0) dx = -1;
        if (dy > 0) dy = 1;
        if (dy < 0) dy = -1;
        if ((frame_no + i) & 1) {
            nx += dx;
            if (nx == guard_cx[i])
                ny += dy;
        } else {
            ny += dy;
            if (ny == guard_cy[i])
                nx += dx;
        }
        if (nx < 1) nx = 1;
        if (nx > COLS - 2) nx = COLS - 2;
        if (ny < 1) ny = 1;
        if (ny > ROWS - 2) ny = ROWS - 2;
        busy = 0;
        for (j = 0; j < MAXOPP; j++)
            if (j != i && guard_cx[j] == nx
                && guard_cy[j] == ny)
                busy = 1;
        if (!busy) {
            guard_cx[i] = nx;
            guard_cy[i] = ny;
            guard_x[i] = cell_px(nx);
            guard_y[i] = cell_py(ny);
        }
    }
}

static void keeper_step(void)
{
    int k = MAXOPP - 1;
    keeper_cd++;
    if (keeper_cd < 22 - skill_mode * 2)
        return;
    keeper_cd = 0;
    if (guard_cy[k] < cell_y && guard_cy[k] < ROWS - 2)
        guard_cy[k]++;
    else if (guard_cy[k] > cell_y && guard_cy[k] > 1)
        guard_cy[k]--;
    if (cell_x > 10 && guard_cx[k] < VAULT_X - 1)
        guard_cx[k]++;
    else if (cell_x <= 10 && guard_cx[k] > 12)
        guard_cx[k]--;
    guard_x[k] = cell_px(guard_cx[k]);
    guard_y[k] = cell_py(guard_cy[k]);
}

static void play_frame(int input)
{
    int held, edge, i, dx = 0, dy = 0;
    held = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) held |= 1;
        if (input & MOVE_RIGHT) held |= 2;
        if (input & MOVE_UP) held |= 4;
        if (input & MOVE_DOWN) held |= 8;
        if (input_fire_joy) held |= 16;
    } else {
        if (held_o) held |= 1;
        if (held_p) held |= 2;
        if (held_a) held |= 4;
        if (held_z) held |= 8;
        if (held_m) held |= 16;
    }
    edge = held & ~prev_held;
    prev_held = held;
    if (crack_cd > 0) crack_cd--;
    if (grace_no > 0) grace_no--;
    if (edge & 16)
        shoot();
    if (move_cd > 0) move_cd--;
    if (held & 1) dx = -1;
    if (held & 2) dx = 1;
    if (held & 4) dy = -1;
    if (held & 8) dy = 1;
    if ((dx || dy) && move_cd == 0) {
        int nx = cell_x + dx, ny = cell_y + dy;
        if (nx < 1) nx = 1;
        if (nx > COLS - 2) nx = COLS - 2;
        if (ny < 1) ny = 1;
        if (ny > ROWS - 2) ny = ROWS - 2;
        if (nx != cell_x || ny != cell_y) {
            cell_x = nx;
            cell_y = ny;
            face_dx = dx;
            face_dy = dy;
            move_cd = 5;
            reveal_no++;
        }
    }
    centaur_step();
    keeper_step();
    laser_step();
    if (game_state != 2)
        return;
    erase_entities();
    draw_entities();
    save_prev();
    draw_header();
    draw_msg();
    /* cofre: pega o Zykon; base: entrega */
    if (!phase_no && cell_x == VAULT_X
        && cell_y == GATE_Y) {
        phase_no = 1;
        score += 50;
        draw_cell(VAULT_X, GATE_Y);
        draw_player_at(cell_x, cell_y);
        set_msg(3);
        tone_set(140, 9, 6);
        sync_score();
    } else if (phase_no && cell_x == HOME_X
               && cell_y == GATE_Y) {
        deliver();
        return;
    }
    if (grace_no == 0) {
        for (i = 0; i < MAXOPP; i++)
            if (guard_state[i]
                && guard_cx[i] == cell_x
                && guard_cy[i] == cell_y) {
                lose_ship(1);
                return;
            }
        for (i = 0; i < MAXPICK; i++)
            if (treasure_state[i]
                && meteor_cx[i] == cell_x
                && meteor_cy[i] == cell_y) {
                lose_ship(1);
                return;
            }
    }
    if ((int)(ticks - timer_deadline) >= 0) {
        timer_no--;
        timer_deadline += 368U;
        if (timer_no <= 0) {
            timer_no = 0;
            lose_ship(6);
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
    int i;
    round_no = 9401;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 80;
    quota_no = 5;
    clues_no = 0;
    treasure_left = 5;
    lamp_left = 3;
    phase_no = 0;
    ball_cx = 3;
    ball_cy = 6;
    player_x = 16;
    player_y = 96;
    cell_x = 2;
    cell_y = 6;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = 104;
        guard_y[i] = 96;
        guard_speed[i] = 1;
        guard_state[i] = 0;
    }
    treasure_x[0] = 48;
    treasure_y[0] = 96;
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
        }
        frame_wait();
    }
    return 0;
}
