/*
 * X-MEN ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Deltarune (Toby Fox, 2018, GameMaker;
 * Windows/macOS e consoles), sem edicao
 * ZX81. O substituto e X-MEN (Amba
 * Software, 1982), confirmado para o
 * ZX81 16K na lista de jogos do ZX81 e
 * no Sinclair Library. Slug "x-men"
 * ausente dos 356 titulos do repositorio
 * e reservado na sequencia 90.
 * Recriacao original, sem ROM, codigo
 * ou arte copiados; mecanica adaptada
 * declarada: heroi mutante na sala de
 * perigo resgata alunos (50 pontos),
 * a cota abre a porta do Passaro Negro
 * (200 + tempo), sentinelas perseguem
 * pelo caminho mais curto, rajada
 * optica no fogo derruba sentinela na
 * linha de mira (+100) e, sem alvo,
 * o pulso do Cerebro revela o mapa e
 * congela os sentinelas (3 por fase),
 * nevoa, rastro, tempo, 3 vidas,
 * recorde, tres habilidades e dois
 * jogadores alternando a cada vida.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 90, conjunto ZX 81 - MC 1000.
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
/* CG6: fundo azul, chao amarelo,
 * heroi vermelho, sentinela verde */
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
    ld      (hl), 0xAA  /* agua azul CG6 */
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
    ld      (hl), 0x00  /* agua preta SG6 */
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

/* ---------------- o jogo: X-MEN ----------------
 * X-MEN (Amba, 1982), ZX81.
 * Adaptacoes declaradas no cabecalho. */
#if defined(SG6)
#define COL_WALL2 2
#define COL_FLOOR 1
#define COL_PLAYER 3
#define COL_GUARD 0
#define COL_TREAS 3
#define COL_DOOR  0
#define COL_TRAIL 2
#define COL_SKIN  1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (C_BG=1), como no ZX81 */
#define COL_WALL2 0
#define COL_FLOOR 1
#define COL_PLAYER 0
#define COL_GUARD 0
#define COL_TREAS 0
#define COL_DOOR  0
#define COL_TRAIL 0
#define COL_SKIN  1
#else
#define COL_WALL2 0
#define COL_FLOOR 1
#define COL_PLAYER 3
#define COL_GUARD 0
#define COL_TREAS 2
#define COL_DOOR  0
#define COL_TRAIL 2
#define COL_SKIN  1
#endif

#define MAXGUARD 2
#define MAXTREAS 6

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
int blast_no;
int treasure_x[MAXTREAS], treasure_y[MAXTREAS];
int treasure_state[MAXTREAS];
int guard_x[MAXGUARD], guard_y[MAXGUARD];
int guard_state[MAXGUARD];
unsigned char visited_bits[22];
static unsigned char wall_bits[22];
static int header_cache, header2_cache, msg_cache;
static int death_timer, tone_timer, noise_on;
static int prev_held, start_x, start_y;
static int redraw_row;
static int face_dx, face_dy, layout_no;
static unsigned int timer_deadline, guard_deadline;
static unsigned int spawn_deadline, reveal_until;
static int p_score[2], p_lives[2];
static int p_level[2], p_treas[2];
static unsigned int rng_state;
static unsigned char dist_map[176];
static unsigned char bfs_q[176];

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

static int bit_get(unsigned char *bits, int cx, int cy)
{
    int i = cy * 16 + cx;
    return (bits[i >> 3] >> (i & 7)) & 1;
}

static void bit_set(unsigned char *bits, int cx, int cy,
                    int v)
{
    int i = cy * 16 + cx;
    if (v)
        bits[i >> 3] |= (unsigned char)(1 << (i & 7));
    else
        bits[i >> 3] &= (unsigned char)~(1 << (i & 7));
}

static int base_wall(int cx, int cy)
{
    if (cx <= 0 || cx >= 15 || cy <= 0 || cy >= 10)
        return 1;
    if (cx == 4 && cy >= 2 && cy <= 6 && cy != 4)
        return 1;
    if (cx == 11 && cy >= 3 && cy <= 7 && cy != 5)
        return 1;
    if (cy == 4 && cx >= 7 && cx <= 8)
        return 1;
    if (cy == 7 && cx >= 7 && cx <= 8)
        return 1;
    if (cx == 7 && cy == 2)
        return 1;
    if (cx == 8 && cy == 8)
        return 1;
    return 0;
}

static int is_wall(int cx, int cy)
{
    if (cx < 0 || cx > 15 || cy < 0 || cy > 10)
        return 1;
    return bit_get(wall_bits, cx, cy);
}

static void fill_walls(void)
{
    int cx, cy, bx, by;
    for (cy = 0; cy < 11; cy++)
        for (cx = 0; cx < 16; cx++) {
            if (layout_no == 1) {
                bx = 15 - cx; by = cy;
            } else if (layout_no == 2) {
                bx = cx; by = 10 - cy;
            } else {
                bx = cx; by = cy;
            }
            bit_set(wall_bits, cx, cy,
                    base_wall(bx, by));
        }
}

static void xform(int bx, int by, int *x, int *y)
{
    if (layout_no == 1) {
        *x = 15 - bx;
        *y = by;
    } else if (layout_no == 2) {
        *x = bx;
        *y = 10 - by;
    } else {
        *x = bx;
        *y = by;
    }
}

static int cell_px(int cx) { return cx * 8; }
static int cell_py(int cy) { return 24 + cy * 12; }

static int revealing(void)
{
    return (int)(ticks - reveal_until) < 0;
}

static int fog_radius(void)
{
    return 4 - skill_mode;
}

static int cell_visible(int cx, int cy)
{
    int dx, dy;
    if (revealing())
        return 1;
    dx = cx - cell_x;
    if (dx < 0) dx = -dx;
    dy = cy - cell_y;
    if (dy < 0) dy = -dy;
    if (dx <= fog_radius() && dy <= fog_radius())
        return 1;
    return 0;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    if (score > 9999) score = 9999;
    round_no = 9000 + level_no;
    time_left = timer_no;
    clues_no = reveal_no;
    treasure_left = quota_no - treasure_got;
    if (treasure_left < 0) treasure_left = 0;
    exit_open = treasure_left == 0;
    target_x = exit_x;
    target_y = exit_y;
    if (!exit_open) {
        for (i = 0; i < MAXTREAS; i++)
            if (treasure_state[i]) {
                target_x = treasure_x[i];
                target_y = treasure_y[i];
                break;
            }
    }
    guard_no = 0;
    for (i = 0; i < MAXGUARD; i++)
        if (guard_state[i]) guard_no++;
    enemy_no = guard_no;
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
        + treasure_got * 131 + quota_no * 13
        + lamp_left * 1009;
    if (code != header_cache) {
        header_cache = code;
        buf[0] = 0;
#ifdef SG6
        pair(buf, "", (int)score);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " A", treasure_got);
        pair(buf, "/", quota_no);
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
        pair(buf, "N", level_no);
        pair(buf, " V", lives);
        pair(buf, " T", timer_no);
        pair(buf, " A ", treasure_got);
        pair(buf, "/", quota_no);
        pair(buf, " C", lamp_left);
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
        scat(buf, "PEGARAM VOCE!");
    else if (msg_id == 2)
        scat(buf, "ALUNO! +50");
    else if (msg_id == 3)
        scat(buf, "PASSARO ABERTO");
    else if (msg_id == 4)
        scat(buf, "SEM TEMPO!");
    else if (msg_id == 5)
        scat(buf, "CEREBRO PULSOU");
    else if (msg_id == 6)
        scat(buf, "SEM CEREBRO!");
    else if (msg_id == 7)
        scat(buf, "NOVA SALA!");
    else if (msg_id == 8)
        scat(buf, "PAREDE!");
    else if (msg_id == 10)
        scat(buf, "CAIU! +100");
    else if (msg_id == 9)
        scat(buf, "FECHADO");
    else
        scat(buf, "RESGATE ALUNOS");
#ifdef SG6
    text_at(44, buf, C_ACC);
#else
    small_text_at(182, buf, C_ACC);
#endif
}

static void set_msg(int id)
{
    msg_id = id;
    draw_msg();
}

static void erase_box(int x, int y, int w, int h)
{
    box_log(x, y, w, h, C_BG);
}

static void draw_treasure_at(int x, int y)
{
    /* aluno mutante: cabeca, uniforme, X */
    box_log(x + 3, y + 1, 2, 2, COL_SKIN);
    box_log(x + 2, y + 3, 4, 5, COL_TREAS);
    box_log(x + 2, y + 8, 4, 3, COL_DOOR);
}

static void draw_exit_at(int x, int y)
{
    /* porta do Passaro Negro com X */
    box_log(x + 1, y + 1, 6, 11, COL_DOOR);
    box_log(x + 2, y + 2, 4, 10,
            exit_open ? COL_TREAS : COL_FLOOR);
    box_log(x + 3, y + 5, 2, 2, COL_DOOR);
}

static void cell_fill(int cx, int cy, unsigned char c)
{
#ifdef SG6
    rect_el(cx * 4, 6 + cy * 3, 4, 3, c);
#else
    unsigned char *ptr =
        (unsigned char *)(0x8000 + (24 + cy * 12) * 32
                          + cx * 2);
    unsigned char pat;
    int r;
#ifdef MONO
    pat = c ? 0xFF : 0x00;
#else
    pat = (unsigned char)((c << 6) | (c << 4)
                          | (c << 2) | c);
#endif
    for (r = 0; r < 12; r++) {
        ptr[0] = pat;
        ptr[1] = pat;
        ptr += 32;
    }
#endif
}

static void draw_cell(int cx, int cy)
{
    int x = cell_px(cx), y = cell_py(cy);
    int i;
    cell_fill(cx, cy, C_BG);
    if (!cell_visible(cx, cy)) {
        if (bit_get(visited_bits, cx, cy))
            box_log(x + 3, y + 5, 2, 2, COL_TRAIL);
        return;
    }
    if (is_wall(cx, cy)) {
        cell_fill(cx, cy, COL_WALL2);
#ifndef SG6
#ifndef MONO
        box_log(x + 1, y + 3, 2, 1, COL_FLOOR);
        box_log(x + 5, y + 7, 2, 1, COL_FLOOR);
#endif
#endif
        return;
    }
#ifdef MONO
    {
        /* chao branco com borda preta, direto
         * na VRAM (entidades pretas sobre
         * fundo branco, como no ZX81) */
        unsigned char *ptr =
            (unsigned char *)(0x8000
                              + (24 + cy * 12) * 32
                              + cx * 2);
        int r;
        for (r = 0; r < 12; r++) {
            if (r == 1 || r == 10) {
                ptr[0] = 0x00;
                ptr[1] = 0x00;
            } else if (r > 1 && r < 10) {
                ptr[0] = 0x3F;
                ptr[1] = 0xFC;
            }
            ptr += 32;
        }
    }
#else
    cell_fill(cx, cy, COL_FLOOR);
#endif
    if (bit_get(visited_bits, cx, cy))
        box_log(x + 3, y + 5, 2, 2, COL_TRAIL);
    if (cx == exit_x && cy == exit_y)
        draw_exit_at(x, y);
    else {
        for (i = 0; i < MAXTREAS; i++)
            if (treasure_state[i]
                && treasure_x[i] == cx
                && treasure_y[i] == cy)
                draw_treasure_at(x, y);
    }
}

static void draw_sector(void)
{
    int cx, cy;
    for (cy = 0; cy < 11; cy++)
        for (cx = 0; cx < 16; cx++)
            draw_cell(cx, cy);
}

static void draw_player_at(int x, int y)
{
    /* heroi: viseira, uniforme, cinto X */
    box_log(x + 2, y + 3, 4, 6, COL_PLAYER);
    box_log(x + 3, y + 1, 2, 2, COL_SKIN);
    box_log(x + 2, y + 2, 4, 1, COL_TREAS);
    if (face_dx > 0)
        box_log(x + 6, y + 2, 2, 1, COL_TREAS);
    else if (face_dx < 0)
        box_log(x, y + 2, 2, 1, COL_TREAS);
    box_log(x + 2, y + 9, 2, 2, COL_DOOR);
    box_log(x + 4, y + 9, 2, 2, COL_DOOR);
}

static void draw_guard_at(int x, int y)
{
    /* sentinela: robo, olhos, antena */
    box_log(x + 2, y + 2, 4, 8, COL_GUARD);
    box_log(x + 3, y + 3, 1, 1, C_BG);
    box_log(x + 4, y + 3, 1, 1, C_BG);
    box_log(x + 3, y, 1, 2, COL_TREAS);
    box_log(x + 2, y, 3, 1, COL_TREAS);
    box_log(x + 2, y + 10, 4, 2, COL_DOOR);
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAXGUARD; i++)
        if (guard_state[i]
            && cell_visible(guard_x[i], guard_y[i]))
            draw_guard_at(cell_px(guard_x[i]),
                          cell_py(guard_y[i]));
    draw_player_at(player_x, player_y);
}

static void redraw_around(int cx, int cy)
{
    /* so o perimetro da nevoa (celulas que
     * entram/saem de vista) e a vizinhanca */
    int dx, dy, r, adx, ady;
    r = fog_radius() + 1;
    for (dy = -r; dy <= r; dy++)
        for (dx = -r; dx <= r; dx++) {
            int x = cx + dx, y = cy + dy;
            adx = dx < 0 ? -dx : dx;
            ady = dy < 0 ? -dy : dy;
            if (adx < r && ady < r
                && (adx > 1 || ady > 1))
                continue;
            if (x >= 0 && x < 16 && y >= 0 && y < 11)
                draw_cell(x, y);
        }
    draw_entities();
}

static void draw_field(void)
{
    clear_screen();
    header_cache = -30000;
    header2_cache = -30000;
    msg_cache = -1;
    draw_sector();
    draw_entities();
    sync_score();
    draw_header();
    draw_msg();
}

static void draw_scene(void)
{
    face_dx = 1; face_dy = 0;
    draw_player_at(8, 8);
    draw_guard_at(40, 8);
    draw_treasure_at(72, 8);
    draw_exit_at(104, 8);
}

static void draw_title(void)
{
    static const char *const ls[6] = {"X-MEN",
        "ZX81 1982 AMBA", "RESGATE ALUNOS",
        "FUJA SENTINELAS", "M RAJADA",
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
    static const char *const ls[6] = {"AJUDA",
        "O P A Z ANDAM", "M RAJADA OPTICA",
        "SEM ALVO CEREBRO", "ALUNOS ABREM O",
        "PASSARO NEGRO"};
    clear_screen();
    panel_lines(ls, 6, 1);
}

static void draw_game_over(void)
{
    char buf[36];
    clear_screen();
    draw_scene();
    panel_line(4, "CAPTURADO!", C_ACC);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " SALAS ", cross_no);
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
    if (score >= 1200)
        scat(buf, "MESTRE!");
    else if (score >= 500)
        scat(buf, "BOM MUTANTE");
    else
        scat(buf, "ELES VENCERAM");
    panel_line(7, buf, C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames)
{
    ay_tone(0, period, vol);
    tone_timer = frames;
}

static void place_treasures(void)
{
    static const int bx[MAXTREAS] = {6, 13, 8, 2, 13, 6};
    static const int by[MAXTREAS] = {8, 8, 5, 1, 2, 1};
    int i;
    for (i = 0; i < MAXTREAS; i++) {
        xform(bx[i], by[i],
              &treasure_x[i], &treasure_y[i]);
        treasure_state[i] = 1;
    }
    for (i = 0; i < treasure_got && i < MAXTREAS; i++)
        treasure_state[i] = 0;
}

static void start_sector(int fresh)
{
    int i;
    phase_no = 1;
    layout_no = (level_no - 1) % 3;
    fill_walls();
    quota_no = 2 + skill_mode + level_no;
    if (quota_no > MAXTREAS) quota_no = MAXTREAS;
    if (fresh) {
        treasure_got = 0;
        lamp_left = 3;
        for (i = 0; i < 22; i++)
            visited_bits[i] = 0;
    }
    if (treasure_got > quota_no)
        treasure_got = quota_no;
    kills_no = treasure_got;
    timer_no = 130 - skill_mode * 10;
    timer_deadline = ticks + 368U;
    guard_deadline = ticks + 720U;
    spawn_deadline = ticks + 2600U;
    reveal_until = ticks + 1400U;
    redraw_row = -1;
    prev_held = 0;
    xform(2, 8, &start_x, &start_y);
    xform(13, 1, &exit_x, &exit_y);
    cell_x = start_x;
    cell_y = start_y;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    face_dx = layout_no == 1 ? -1 : 1;
    face_dy = 0;
    facing_no = 0;
    for (i = 0; i < MAXGUARD; i++)
        guard_state[i] = 0;
    /* um sentinela ja patrulha a sala;
     * congelado durante a vista geral */
    xform(14, 5, &guard_x[0], &guard_y[0]);
    guard_state[0] = 1;
    if (fresh)
        place_treasures();
    bit_set(visited_bits, cell_x, cell_y, 1);
    msg_id = 0;
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void respawn(void)
{
    int i;
    timer_no = 130 - skill_mode * 10;
    timer_deadline = ticks + 368U;
    spawn_deadline = ticks + 2600U;
    reveal_until = ticks + 1400U;
    cell_x = start_x;
    cell_y = start_y;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    for (i = 0; i < MAXGUARD; i++)
        guard_state[i] = 0;
    bit_set(visited_bits, cell_x, cell_y, 1);
    game_state = 2;
    sync_score();
    draw_field();
    sync_score();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(90031 + frame_no * 97 +
                               games * 7919);
    score = 0;
    deaths = 0;
    end_reason = 0;
    hits_no = 0;
    shots_no = 0;
    cross_no = 0;
    reveal_no = 0;
    blast_no = 0;
    lives = 3;
    level_no = 1;
    cur_player = 0;
    p_score[0] = 0; p_score[1] = 0;
    p_lives[0] = 3; p_lives[1] = 3;
    p_level[0] = 1; p_level[1] = 1;
    p_treas[0] = 0; p_treas[1] = 0;
    start_sector(1);
    sfx_flag();
}

static void save_player(void)
{
    p_score[cur_player] = (int)score;
    p_lives[cur_player] = lives;
    p_level[cur_player] = level_no;
    p_treas[cur_player] = treasure_got;
}

static void load_player(int p)
{
    cur_player = p;
    score = (unsigned int)p_score[p];
    lives = p_lives[p];
    level_no = p_level[p];
    treasure_got = p_treas[p];
    lamp_left = 3;
    start_sector(0);
    place_treasures();
    draw_field();
}

static void game_over(void)
{
    end_reason = 1;
    game_state = 5;
    save_player();
    sync_score();
    draw_game_over();
    sfx_fanfare();
}

static void die(int reason)
{
    lives--;
    deaths++;
    save_player();
    game_state = 4;
    death_timer = 24;
    erase_box(player_x, player_y, 8, 12);
    box_log(player_x, player_y + 2, 8, 2, COL_TREAS);
    box_log(player_x, player_y + 7, 8, 2, COL_TREAS);
    set_msg(reason);
    sync_score();
    header2_cache = -30000;
    draw_header();
    ay_noise(10, 10);
    noise_on = 1;
    tone_set(500, 10, 20);
}

static void after_death(void)
{
    int other = 1 - cur_player;
    if (players_mode == 2 && p_lives[other] > 0)
        load_player(other);
    else if (lives > 0)
        respawn();
    else
        game_over();
}

static void sector_done(void)
{
    cross_no++;
    hits_no++;
    score += 200 + timer_no;
    level_no++;
    start_sector(1);
    set_msg(7);
    tone_set(90, 9, 8);
    sync_score();
    draw_header();
}

static void use_lamp(void)
{
    int step, i, gx, gy;
    /* rajada optica: sentinela na linha
     * de mira, sem parede no caminho */
    for (step = 1; step <= 10; step++) {
        gx = cell_x + face_dx * step;
        gy = cell_y + face_dy * step;
        if (is_wall(gx, gy))
            break;
        for (i = 0; i < MAXGUARD; i++)
            if (guard_state[i]
                && guard_x[i] == gx
                && guard_y[i] == gy) {
                guard_state[i] = 0;
                blast_no++;
                hits_no++;
                shots_no++;
                score += 100;
                spawn_deadline = ticks + 3600U;
                set_msg(10);
                tone_set(90, 10, 6);
                draw_cell(gx, gy);
                draw_entities();
                header_cache = -30000;
                header2_cache = -30000;
                draw_header();
                sync_score();
                return;
            }
    }
    if (revealing())
        return;
    shots_no++;
    if (lamp_left <= 0) {
        set_msg(6);
        tone_set(500, 7, 3);
        return;
    }
    lamp_left--;
    reveal_no++;
    reveal_until = ticks + 900U;
    set_msg(5);
    tone_set(128, 8, 4);
    redraw_row = 0;
    draw_entities();
    header2_cache = -30000;
    draw_header();
    sync_score();
}

/* distancia BFS do heroi, para o
 * sentinela seguir o caminho mais curto */
static void compute_dist(void)
{
    int i, head, tail, cx, cy, d;
    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    for (i = 0; i < 176; i++)
        dist_map[i] = 255;
    head = 0;
    tail = 0;
    bfs_q[tail++] = (unsigned char)(cell_y * 16 + cell_x);
    dist_map[cell_y * 16 + cell_x] = 0;
    while (head < tail) {
        int cur = bfs_q[head++];
        cx = cur & 15;
        cy = cur >> 4;
        d = dist_map[cur];
        for (i = 0; i < 4; i++) {
            int nx = cx + dx[i];
            int ny = cy + dy[i];
            int ni;
            if (nx < 0 || nx > 15 || ny < 0 || ny > 10)
                continue;
            if (is_wall(nx, ny))
                continue;
            ni = ny * 16 + nx;
            if (dist_map[ni] != 255)
                continue;
            dist_map[ni] = (unsigned char)(d + 1);
            bfs_q[tail++] = (unsigned char)ni;
        }
    }
}

static void spawn_guard(void)
{
    int i, active = 0, limit, gx, gy;
    static const int bx[MAXGUARD] = {14, 1};
    static const int by[MAXGUARD] = {5, 1};
    limit = 1;
    if (level_no >= 3)
        limit = 2;
    if (skill_mode == 3 && level_no >= 2)
        limit = 2;
    for (i = 0; i < MAXGUARD; i++)
        if (guard_state[i]) active++;
    if (active >= limit) return;
    for (i = 0; i < MAXGUARD; i++) {
        if (guard_state[i]) continue;
        xform(bx[i], by[i], &gx, &gy);
        if (gx == cell_x && gy == cell_y)
            return;
        if (is_wall(gx, gy))
            return;
        guard_x[i] = gx;
        guard_y[i] = gy;
        guard_state[i] = 1;
        if (cell_visible(gx, gy))
            draw_guard_at(cell_px(gx), cell_py(gy));
        tone_set(260, 7, 3);
        return;
    }
}

static void update_guards(void)
{
    int i, ox, oy, interval;
    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    if (revealing())
        return;
    if ((int)(ticks - spawn_deadline) >= 0) {
        spawn_guard();
        spawn_deadline = ticks + 3600U;
    }
    if ((int)(ticks - guard_deadline) < 0) return;
    interval = 1000 - skill_mode * 120 - level_no * 40;
    if (interval < 560) interval = 560;
    guard_deadline = ticks + (unsigned int)interval;
    compute_dist();
    for (i = 0; i < MAXGUARD; i++) {
        int best, bd, j;
        if (!guard_state[i]) continue;
        ox = guard_x[i];
        oy = guard_y[i];
        best = -1;
        bd = dist_map[oy * 16 + ox];
        for (j = 0; j < 4; j++) {
            int nx = ox + dx[j];
            int ny = oy + dy[j];
            int nd;
            if (nx < 0 || nx > 15 || ny < 0 || ny > 10)
                continue;
            if (is_wall(nx, ny))
                continue;
            nd = dist_map[ny * 16 + nx];
            if (nd < bd) {
                bd = nd;
                best = j;
            }
        }
        if (best >= 0) {
            guard_x[i] = ox + dx[best];
            guard_y[i] = oy + dy[best];
        }
        draw_cell(ox, oy);
        draw_cell(guard_x[i], guard_y[i]);
        draw_entities();
        if (guard_x[i] == cell_x
            && guard_y[i] == cell_y) {
            die(1);
            return;
        }
    }
    sync_score();
}

static void enter_cell(int ox, int oy)
{
    int i;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    bit_set(visited_bits, cell_x, cell_y, 1);
    redraw_around(ox, oy);
    redraw_around(cell_x, cell_y);
    for (i = 0; i < MAXGUARD; i++)
        if (guard_state[i] && guard_x[i] == cell_x
            && guard_y[i] == cell_y) {
            die(1);
            return;
        }
    if (cell_x == exit_x && cell_y == exit_y
        && exit_open) {
        sector_done();
        return;
    }
    for (i = 0; i < MAXTREAS; i++) {
        if (treasure_state[i]
            && treasure_x[i] == cell_x
            && treasure_y[i] == cell_y) {
            treasure_state[i] = 0;
            treasure_got++;
            kills_no = treasure_got;
            hits_no++;
            score += 50;
            sync_score();
            if (exit_open) {
                set_msg(3);
                tone_set(90, 9, 6);
                draw_cell(exit_x, exit_y);
            } else {
                set_msg(2);
                tone_set(128, 9, 5);
            }
            redraw_around(cell_x, cell_y);
            header_cache = -30000;
            header2_cache = -30000;
            draw_header();
            break;
        }
    }
    sync_score();
}

static void move_player(int dcx, int dcy)
{
    int nx, ny, ox, oy;
    face_dx = dcx;
    face_dy = dcy;
    facing_no = dcx > 0 ? 0 : dcx < 0 ? 1
        : dcy < 0 ? 2 : 3;
    nx = cell_x + dcx;
    ny = cell_y + dcy;
    shots_no++;
    if (is_wall(nx, ny)) {
        set_msg(8);
        tone_set(500, 6, 2);
        redraw_around(cell_x, cell_y);
        sync_score();
        return;
    }
    if (nx == exit_x && ny == exit_y && !exit_open) {
        set_msg(9);
        tone_set(500, 7, 3);
        redraw_around(cell_x, cell_y);
        sync_score();
        return;
    }
    ox = cell_x;
    oy = cell_y;
    cell_x = nx;
    cell_y = ny;
    tone_set(170, 6, 2);
    enter_cell(ox, oy);
}

static void play_frame(int input)
{
    int held, edge;
    static int was_revealing;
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
    if (edge & 1) move_player(-1, 0);
    else if (edge & 2) move_player(1, 0);
    else if (edge & 4) move_player(0, -1);
    else if (edge & 8) move_player(0, 1);
    else if (edge & 16) use_lamp();
    if (game_state != 2)
        return;
    if (was_revealing && !revealing()) {
        redraw_row = 0;
        /* separa os quadros pesados: sentinela
         * so anda/spawna depois do redesenho */
        guard_deadline = ticks + 720U;
        if ((int)(ticks - spawn_deadline) >= 0)
            spawn_deadline = ticks + 720U;
    }
    was_revealing = revealing();
    if (redraw_row >= 0) {
        /* redesenha o mapa em fatias, sem
         * bloquear a leitura das teclas */
        int cx, n;
        for (n = 0; n < 1 && redraw_row < 11; n++) {
            for (cx = 0; cx < 16; cx++)
                draw_cell(cx, redraw_row);
            redraw_row++;
        }
        if (redraw_row >= 11)
            redraw_row = -1;
        draw_entities();
    }
    update_guards();
    if (game_state != 2)
        return;
    if ((int)(ticks - timer_deadline) >= 0) {
        timer_no--;
        timer_deadline += 368U;
        if (timer_no <= 0) {
            timer_no = 0;
            die(4);
            return;
        }
        header2_cache = -30000;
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
    round_no = 9001;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 1;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    timer_no = 110;
    reveal_no = 0;
    lamp_left = 3;
    phase_no = 1;
    kills_no = 0;
    quota_no = 5;
    treasure_left = 5;
    layout_no = 0;
    exit_x = 13;
    exit_y = 1;
    cell_x = 2;
    cell_y = 8;
    player_x = cell_px(cell_x);
    player_y = cell_py(cell_y);
    treasure_x[0] = 6;
    treasure_y[0] = 8;
    face_dx = 1;
    face_dy = 0;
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
        poll_input();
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
        } else if (game_state == 4) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else {
                death_timer--;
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
                if (death_timer <= 0)
                    after_death();
            }
        }
        frame_wait();
    }
    return 0;
}
