/*
 * JAWS ZX81 -> MC-1000 (troca declarada)
 * Cogitado Telephone (telefone sem fio):
 * sem edicao ZX81/TS1000 confirmada --
 * no ZX81 Telephone e agenda telefonica
 * (Sinclair Cassette 3, 1981) e o jogo
 * Telephone consta no ZX Spectrum 16K
 * (Sinclair Library). Substituto: Jaws,
 * The ZX81 Pocket Book (Trevor Toms,
 * Phipps Associates, 1981), p.71, 16K:
 * voce controla o tubarao que aterroriza
 * quatro nadadores; pegue todos no minimo
 * de movimentos. Teclas 5/6/7/8 mudam o
 * rumo sem precisar segurar; nadadores
 * comecam em posicoes aleatorias, cada um
 * numa direcao, a 1/4 da sua velocidade,
 * e ricocheteiam na borda. Slug jaws
 * livre no catalogo, no repo e na
 * sequencia 134 (conferido antes de
 * fixar e de novo antes de escrever).
 * Recriacao original pelas regras
 * publicas, textos pt-BR proprios: sem
 * ROM/codigo/arte copiados.
 * Adaptacoes: opcoes 4/6/8 nadadores e
 * velocidade do tubarao, tempo por mare,
 * pontos e bonus, mares seguintes com
 * nadadores mais rapidos. Teclado
 * O/P/A/Z ou 5/6/7/8, T pausa, R
 * recomeca; joystick 1 direcoes; Q e o
 * baixo do joystick 1, inerte no
 * teclado. Quem comeca escolhe; nao
 * misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 134, ZX 81. Modo de jogo,
 * IRQ propria, matriz AY reg7
 * reescrito, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * placar em blocos, EMU1000 nao
 * renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
 */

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
 * detalhe vermelho, balao verde */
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
    /* passos simples: "return ~z80_inp(0x40)"
     * miscompilou aqui (lia a porta $20) */
    latch = (unsigned char)z80_inp(0x40);
    latch = (unsigned char)~latch;
    return latch;
}

int control_joystick_mode;
static int input_fire_joy;
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

static unsigned char prev_line[8];

static void poll_input(void)
{
    /* matriz completa: linha r pelo latch
     * ~(1<<r), bit c = coluna c das tabelas
     * @ABCDEFG / HIJKLMNO / PQRSTUVW /
     * XYZ[\]^_ / 01234567 / 89:;,-./
     * ([ = ENTER, ] = apagar, \ = espaco) */
    static const char cols[6][9] = {
        "@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
        "XYZ[\\]^_", "01234567", "89:;,-./"
    };
    int r, c;
    unsigned char cur, novo;
    ev_char = 0;
    for (r = 0; r < 8; r++) {
        cur = scan_line((unsigned char)~(1 << r));
        novo = (unsigned char)(cur & ~prev_line[r]);
        if (novo && !ev_char) {
            for (c = 0; c < 6; c++)
                if (novo & (1 << c)) {
                    ev_char = cols[c][r];
                    break;
                }
        }
        prev_line[r] = cur;
    }
}

static void input_reset(void)
{
    int i;
    for (i = 0; i < 8; i++) prev_line[i] = 0;
    ev_prev = 0;
    ev_char = 0;
}

int held_p, held_o, held_a, held_s, held_k, held_l;
int held_z, held_m;

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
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
         * Z desce, M corre (seguradas). Q nao e
         * usado no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
        if (y1 & 0x01) { held_a = 1; input |= MOVE_UP; }
        if (scan_line(0xFB) & 0x08) { held_z = 1; input |= MOVE_DOWN; }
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



/* ---------------- o jogo: JAWS ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int nad_opt, nad_no, veloc_opt;
int level_no, caught_no, left_no, moves_no;
int shark_x, shark_y, shark_dx, shark_dy;
int swim_x[8], swim_y[8], swim_dx[8], swim_dy[8];
int swim_alive[8];
int wins_no, best_no, seconds_no, timer_no;
int total_pts, points_no, time_left, swim_tick;
static char msg_buf[24];
static unsigned int rng_state;

#if defined(SG6)
#define C_SEA 4
#define C_SHARK 3
#define C_BELLY 1
#define C_SKIN2 1
#define C_SUIT2 0
#define C_FIN 3
#elif defined(MONO)
#define C_SEA 1
#define C_SHARK 0
#define C_BELLY 1
#define C_SKIN2 0
#define C_SUIT2 0
#define C_FIN 0
#else
#define C_SEA 2
#define C_SHARK 3
#define C_BELLY 1
#define C_SKIN2 1
#define C_SUIT2 0
#define C_FIN 3
#endif
#define SEA_X0 2
#define SEA_X1 110
#define SEA_Y0 38
#define SEA_Y1 148

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{ scopy(msg_buf, s); msg_id++; }
static void sync_score(void)
{
    score = total_pts > 0 ? (unsigned int)total_pts : 0;
    *(unsigned char *)0x0123 = (unsigned char)(score & 0xFF);
    *(unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score) hi_score = score;
}
static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}
static void fill_r(int x, int y, int w, int h,
                   unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = (w + 1) / 2; eh = (h + 3) / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}
/* tubarao de perfil; focinho no rumo dx
 * (sem dx, olha p/ a direita) */
static void draw_shark_at(int x, int y, int dx,
                          unsigned char c,
                          unsigned char belly)
{
    int nose, tail;
    if (dx < 0) { nose = x; tail = x + 12; }
    else { nose = x + 12; tail = x; }
    fill_r(x + 2, y + 2, 12, 5, c);          /* corpo */
    fill_r(nose, y + 3, 2, 3, c);            /* focinho */
    fill_r(tail, y, 2, 4, c);                /* cauda */
    fill_r(tail, y + 5, 2, 4, c);
    fill_r(x + 6, y - 3, 3, 4, c);           /* barbatana */
    fill_r(x + 3, y + 6, 10, 2, belly);      /* barriga */
    fill_r(nose, y + 3, 1, 1, belly);        /* olho */
    fill_r(x + 5, y + 8, 4, 2, c);           /* nadadeira */
}
static void draw_swimmer_at(int x, int y)
{
    fill_r(x + 2, y, 4, 4, C_SKIN2);         /* cabeca */
    fill_r(x, y + 4, 8, 3, C_SUIT2);         /* corpo */
    fill_r(x - 2, y + 3, 3, 2, C_SKIN2);     /* braco */
    fill_r(x + 7, y + 3, 3, 2, C_SKIN2);
    fill_r(x + 1, y + 7, 2, 3, C_SKIN2);     /* pernas */
    fill_r(x + 5, y + 7, 2, 3, C_SKIN2);
}
static void erase_box(int x, int y, int w, int h)
{
    fill_r(x, y, w, h, C_SEA);
}
static void draw_sea(void)
{
    int i;
    clear_screen();
    /* moldura do mar */
    fill_r(0, 34, 128, 3, C_ACC);
    fill_r(0, 157, 128, 3, C_ACC);
    fill_r(0, 34, 3, 126, C_ACC);
    fill_r(125, 34, 3, 126, C_ACC);
    /* ondinhas fixas */
    for (i = 0; i < 10; i++)
        fill_r(8 + (i * 37) % 108, 48 + (i * 29) % 100,
               6, 2, C_TXT);
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "MARE ", level_no);
    pair(buf, " PTS ", total_pts);
#ifdef SG6
    text_at(0, buf, C_TXT);
    text_at(4, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "FALTAM ", left_no);
    pair(buf, " T ", time_left);
    text_at(43, buf, C_TXT);
#else
    text_at(0, buf, C_TXT);
    text_at(16, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "FALTAM ", left_no);
    pair(buf, " T ", time_left);
    text_at(160, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MOVIMENTOS ", moves_no);
    text_at(176, buf, C_TXT);
#endif
}
static const char *veloc_name(void)
{
    if (veloc_opt == 0) return "LENTO";
    if (veloc_opt == 2) return "RAPIDO";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "A NADADORES ", nad_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "B VELOC ");
    scat(buf, veloc_name());
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", best_no);
    pair(buf, " VENC ", wins_no);
    panel_line(8, buf, C_ACC);
}
static void draw_title(void)
{
    clear_screen();
    fill_r(0, 88, 128, 3, C_ACC);
    fill_r(0, 34, 128, 3, C_ACC);
    draw_shark_at(18, 58, 1, C_SHARK, C_BELLY);
    draw_shark_at(70, 72, -1, C_SHARK, C_BELLY);
    draw_swimmer_at(48, 44);
    draw_swimmer_at(96, 50);
    draw_swimmer_at(34, 76);
    panel_line(0, "JAWS", C_ACC);
    panel_line(1, "O TUBARAO", C_TXT);
    draw_title_status();
    panel_line(9, "H AJUDA", C_TXT);
    panel_line(10, "M OU ENTER JOGA", C_ACC);
    panel_line(11, "MARCELO SILVA", C_TXT);
}
static void draw_help(void)
{
    static const char *const ls[] = {
        "COMO JOGAR","VOCE E O TUBARAO",
        "PEGUE OS NADADORES","NO MINIMO DE",
        "MOVIMENTOS","O P A Z OU 5 6 7 8",
        "MUDAM O RUMO","SEM SEGURAR",
        "NADADOR FOGE DEVAGAR","E RICOCHETEIA",
        "NA BORDA DO MAR","M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void new_level(void)
{
    int i, d;
    shark_x = 56; shark_y = 92;
    shark_dx = 1; shark_dy = 0;
    caught_no = 0; left_no = nad_no;
    swim_tick = 0;
    time_left = 45 + nad_no * 5;   /* 4:65 6:75 8:85 */
    for (i = 0; i < 8; i++) {
        swim_alive[i] = 0;
        if (i < nad_no) {
            swim_alive[i] = 1;
            swim_x[i] = 8 + rnd(100);
            swim_y[i] = 44 + rnd(96);
            /* longe do tubarao no comeco */
            if (swim_x[i] > 40 && swim_x[i] < 76
                && swim_y[i] > 76 && swim_y[i] < 112)
                swim_x[i] = 8 + rnd(24);
            d = (i + level_no) & 3;  /* direcoes distintas */
            swim_dx[i] = 0; swim_dy[i] = 0;
            if (d == 0) swim_dx[i] = 1;
            if (d == 1) swim_dx[i] = -1;
            if (d == 2) swim_dy[i] = 1;
            if (d == 3) swim_dy[i] = -1;
        }
    }
    phase_no = 0;
    set_msg("PEGUE TODOS");
    draw_sea();
    for (i = 0; i < nad_no; i++)
        draw_swimmer_at(swim_x[i], swim_y[i]);
    draw_shark_at(shark_x, shark_y, shark_dx,
                  C_SHARK, C_BELLY);
    draw_hud();
}
static void setup_game(void)
{
    games++;
    level_no = 1;
    moves_no = 0; seconds_no = 0;
    total_pts = 0; points_no = 0;
    last_result = 0; end_reason = 0;
    sync_score();
    game_state = 2;
    new_level();
}
static void finish_game(int won)
{
    last_result = won;
    end_reason = won ? 1 : 2;
    if (won) wins_no++;
    if (total_pts > best_no) best_no = total_pts;
    set_msg(won ? "MAR VAZIO" : "FIM DA MARE");
    sync_score();
    game_state = 5;
    panel_line(4, won ? "MAR VAZIO" : "FIM DA MARE",
               C_ACC);
    {
        char buf[24];
        buf[0] = 0;
        pair(buf, "MARE ", level_no);
        pair(buf, " PTS ", total_pts);
        panel_line(5, buf, C_TXT);
        buf[0] = 0;
        pair(buf, "MOV ", moves_no);
        pair(buf, " PEGOS ", caught_no);
        panel_line(6, buf, C_TXT);
    }
    panel_line(8, "M VOLTA", C_TXT);
}
static void level_clear(void)
{
    points_no = time_left * 5;
    total_pts += points_no;
    wins_no++;
    if (total_pts > best_no) best_no = total_pts;
    {
        char buf[24];
        buf[0] = 0;
        scat(buf, "MARE LIMPA +");
        pair(buf, "", points_no);
        set_msg(buf);
    }
    sync_score();
    phase_no = 3; timer_no = 90;
    draw_hud();
}
static void set_dir(int dx, int dy)
{
    if (dx != shark_dx || dy != shark_dy) {
        shark_dx = dx; shark_dy = dy;
        moves_no++;
    }
}
static void steer(int input)
{
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) set_dir(-1, 0);
        else if (input & MOVE_RIGHT) set_dir(1, 0);
        else if (input & MOVE_UP) set_dir(0, -1);
        else if (input & MOVE_DOWN) set_dir(0, 1);
    } else {
        if (held_o || ev_char == '5') set_dir(-1, 0);
        else if (held_p || ev_char == '8') set_dir(1, 0);
        else if (held_a || ev_char == '7') set_dir(0, -1);
        else if (held_z || ev_char == '6') set_dir(0, 1);
        /* Q inerte no teclado */
    }
}
static void move_shark_step(void)
{
    int nx, ny;
    erase_box(shark_x - 1, shark_y - 4, 17, 15);
    nx = shark_x + shark_dx;
    ny = shark_y + shark_dy;
    if (nx < SEA_X0) nx = SEA_X0;
    if (nx > SEA_X1) nx = SEA_X1;
    if (ny < SEA_Y0) ny = SEA_Y0;
    if (ny > SEA_Y1) ny = SEA_Y1;
    shark_x = nx; shark_y = ny;
    draw_shark_at(shark_x, shark_y, shark_dx,
                  C_SHARK, C_BELLY);
}
static void move_swimmers(void)
{
    int i, every;
    every = 4;
    if (level_no == 2) every = 3;
    if (level_no >= 3) every = 2;
    swim_tick++;
    if (swim_tick < every) return;
    swim_tick = 0;
    for (i = 0; i < nad_no; i++) {
        if (!swim_alive[i]) continue;
        erase_box(swim_x[i] - 3, swim_y[i] - 1, 14, 12);
        swim_x[i] += swim_dx[i];
        swim_y[i] += swim_dy[i];
        if (swim_x[i] < 6) {
            swim_x[i] = 6; swim_dx[i] = 1;
        }
        if (swim_x[i] > 112) {
            swim_x[i] = 112; swim_dx[i] = -1;
        }
        if (swim_y[i] < SEA_Y0) {
            swim_y[i] = SEA_Y0; swim_dy[i] = 1;
        }
        if (swim_y[i] > SEA_Y1) {
            swim_y[i] = SEA_Y1; swim_dy[i] = -1;
        }
        draw_swimmer_at(swim_x[i], swim_y[i]);
    }
    /* tubarao por cima se cruzou */
    draw_shark_at(shark_x, shark_y, shark_dx,
                  C_SHARK, C_BELLY);
}
static void check_catch(void)
{
    int i, adx, ady;
    for (i = 0; i < nad_no; i++) {
        if (!swim_alive[i]) continue;
        adx = swim_x[i] - shark_x;
        if (adx < 0) adx = -adx;
        ady = swim_y[i] - shark_y;
        if (ady < 0) ady = -ady;
        if (adx < 12 && ady < 9) {
            swim_alive[i] = 0;
            caught_no++; left_no--;
            points_no = 100;
            total_pts += points_no;
            erase_box(swim_x[i] - 3, swim_y[i] - 1,
                      14, 12);
            draw_shark_at(shark_x, shark_y, shark_dx,
                          C_SHARK, C_BELLY);
            set_msg("PEGUEI +100");
            sfx_ok();
            sync_score();
            draw_hud();
            if (left_no <= 0) level_clear();
            return;
        }
    }
}
static void play_frame(int input)
{
    int steps, s;
    if (phase_no == 3) {
        timer_no--;
        if (timer_no <= 0) {
            level_no++;
            new_level();
        }
        return;
    }
    steer(input);
    steps = 1;
    if (veloc_opt == 0 && (frame_no & 1)) steps = 0;
    if (veloc_opt == 2 && (frame_no & 1)) steps = 2;
    for (s = 0; s < steps; s++)
        move_shark_step();
    move_swimmers();
    check_catch();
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
    int frame_div;
    round_no = 13404;
    games = 0; hi_score = 0; frame_no = 0;
    nad_opt = 0; nad_no = 4; veloc_opt = 1;
    score = 0; total_pts = 0; points_no = 0;
    level_no = 1; caught_no = 0; left_no = 4;
    moves_no = 0; wins_no = 0; best_no = 0;
    shark_x = 56; shark_y = 92;
    shark_dx = 1; shark_dy = 0;
    time_left = 65; timer_no = 0; swim_tick = 0;
    seconds_no = 0; last_result = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("JAWS");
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
    ticks = 0; next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    sync_score();
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        rng_state += (unsigned int)frame_no;
        frame_div++;
        if (frame_div >= 30) {
            frame_div = 0;
            if (game_state == 2 && phase_no == 0) {
                seconds_no++;
                time_left--;
                draw_hud();
                if (time_left <= 0)
                    finish_game(level_no > 1);
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                nad_opt++;
                if (nad_opt > 2) nad_opt = 0;
                nad_no = 4 + nad_opt * 2;
                draw_title_status();
            } else if (ev_char == 'B') {
                veloc_opt++;
                if (veloc_opt > 2) veloc_opt = 0;
                draw_title_status();
            } else if (ev_char == 'M'
                       || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9'
                       || ev_char == 'Y'
                       || ev_char == '1'
                       || ev_char == 'I'
                       || ev_char == 'Q') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1
                   || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == 'S'
                || ev_char == '\\'
                || ev_char == '[') {
                draw_title(); game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[' || ev_char == 'M'
                || ev_char == '9') {
                game_state = 2;
                draw_sea();
                {
                    int i;
                    for (i = 0; i < nad_no; i++)
                        if (swim_alive[i])
                            draw_swimmer_at(swim_x[i],
                                            swim_y[i]);
                }
                draw_shark_at(shark_x, shark_y,
                              shark_dx,
                              C_SHARK, C_BELLY);
                draw_hud();
            } else if (ev_char == 'T') {
                draw_title(); game_state = 0;
            }
        } else if (game_state == 2) {
            if (!control_joystick_mode) {
                if (ev_char == 'R') {
                    setup_game();
                } else if (ev_char == 'T') {
                    game_state = 3;
                    panel_line(4, "PAUSA", C_ACC);
                    panel_line(5, "ENTER VOLTA",
                               C_TXT);
                }
            }
            if (game_state == 2) play_frame(input);
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
