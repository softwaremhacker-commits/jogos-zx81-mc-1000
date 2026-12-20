/*
 * BASKETBALL ZX81 -> MC-1000 (troca declarada)
 * Cogitado Dodgeball (queimada): sem edicao
 * ZX81/TS1000 confirmada nas buscas (NVG/WOS,
 * Sinclair Library, Timex/Sinclair Computers,
 * zx81stuff) -- na lista Sinclair Library os
 * vizinhos sao Dodge It (ZX81, ja convertido
 * como dodge-it) e Dodgems (ZX81, ja
 * convertido); Dodgeball nao consta.
 * Substituto: Basketball, edicao ZX81/TS1000
 * confirmada (R. H. Enterprises, 1K, ZX81 e
 * TS 1000, no catalogo Timex/Sinclair
 * Computers; type-ins Basketball na Sinclair
 * Programs jan/1985 e na Sinclair User
 * out/1984; Strategy Basketball 1984, sim. de
 * tecnico em texto, dois tempos e prorrogacao
 * no empate). Slug basketball livre no
 * catalogo, no repo e na sequencia 135
 * (conferido antes de fixar e de novo antes
 * de escrever).
 * Recriacao original pelas regras publicas do
 * basquete, textos pt-BR proprios: sem
 * ROM/codigo/arte copiados.
 * Adaptacoes: arremesso arcade de mira e
 * forca contra o relogio (o original de
 * tecnico era texto); meta de cestas por
 * tempo escolhido, cesta de longe vale 3,
 * defensor que patrulha e salta, nivel a
 * cada 5 cestas com defensor mais rapido.
 * Teclado O/P move, A/Z mira, M segura p/
 * forca e solta p/ arremessar, T pausa, R
 * recomeca; joystick 1 move/mira/fogo; Q e o
 * baixo do joystick 1, inerte no teclado.
 * Quem comeca escolhe; nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 135, ZX 81. Modo de jogo,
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



/* ---------------- o jogo: BASKETBALL ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int tempo_opt, tempo_no, def_opt;
int level_no, baskets_no, shots_no, meta_no;
int player_x, angle_no, power_no, charging_no;
int ball_x, ball_y, ball_state, ball_vx, ball_vy;
int ball_px, ball_py, ball_timer, scored_no;
int def_x, def_y, def_dx, def_tick, blocked_no;
int wins_no, best_no, seconds_no, timer_no;
int total_pts, points_no, time_left, aim_tick;
static char msg_buf[24];
static unsigned int rng_state;

#if defined(SG6)
#define C_COURT 0
#define C_LINE  1
#define C_PLAYER 1
#define C_SHIRT 3
#define C_DEF   2
#define C_BALL  3
#define C_HOOP  1
#elif defined(MONO)
#define C_COURT 1
#define C_LINE  0
#define C_PLAYER 0
#define C_SHIRT 0
#define C_DEF   0
#define C_BALL  0
#define C_HOOP  0
#else
#define C_COURT 0
#define C_LINE  1
#define C_PLAYER 1
#define C_SHIRT 3
#define C_DEF   0
#define C_BALL  3
#define C_HOOP  1
#endif
#define FLOOR_Y 150
#define RIM_Y   78
#define RIM_X0  104
#define RIM_X1  120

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
static void erase_box(int x, int y, int w, int h)
{
    fill_r(x, y, w, h, C_BG);
}
/* jogador de perfil, pes em FLOOR_Y */
static void draw_player_at(int x, unsigned char shirt)
{
    fill_r(x + 3, 116, 5, 5, C_PLAYER);   /* cabeca */
    fill_r(x + 2, 121, 7, 12, shirt);     /* tronco */
    fill_r(x + 8, 122, 6, 3, C_PLAYER);   /* braco */
    fill_r(x + 2, 133, 3, 12, C_PLAYER);  /* pernas */
    fill_r(x + 6, 133, 3, 12, C_PLAYER);
    fill_r(x + 1, 145, 5, 3, shirt);      /* tenis */
    fill_r(x + 6, 145, 5, 3, shirt);
}
/* defensor com bracos p/ cima; dy = salto */
static void draw_def_at(int x, int dy)
{
    int y;
    y = 116 - dy;
    fill_r(x + 3, y, 5, 5, C_PLAYER);
    fill_r(x + 2, y + 5, 7, 12, C_DEF);
    fill_r(x, y - 8, 3, 12, C_PLAYER);    /* bracos */
    fill_r(x + 8, y - 8, 3, 12, C_PLAYER);
    fill_r(x + 2, y + 17, 3, 12, C_PLAYER);
    fill_r(x + 6, y + 17, 3, 12, C_PLAYER);
    fill_r(x + 1, y + 29, 5, 3, C_DEF);
    fill_r(x + 6, y + 29, 5, 3, C_DEF);
}
static void draw_ball_at(int x, int y)
{
    fill_r(x - 3, y - 2, 7, 5, C_BALL);
    fill_r(x - 2, y - 3, 5, 7, C_BALL);
    fill_r(x - 3, y, 7, 1, C_LINE);
}
static void draw_hoop(void)
{
    fill_r(121, 52, 4, 30, C_LINE);       /* tabela */
    fill_r(121, 52, 4, 3, C_ACC);
    fill_r(124, 52, 3, 98, C_ACC);        /* poste */
    fill_r(RIM_X0, RIM_Y, RIM_X1 - RIM_X0, 2, C_ACC);
    /* rede */
    fill_r(RIM_X0 + 1, RIM_Y + 2, 2, 10, C_LINE);
    fill_r(RIM_X1 - 3, RIM_Y + 2, 2, 10, C_LINE);
    fill_r(RIM_X0 + 4, RIM_Y + 12, 8, 2, C_LINE);
}
static void draw_court(void)
{
    int i;
    clear_screen();
    fill_r(0, 34, 128, 3, C_ACC);
    /* arquibancada: pontinhos */
    for (i = 0; i < 14; i++)
        fill_r(4 + (i * 17) % 118, 42 + (i * 11) % 22,
               3, 2, C_TXT);
    /* piso da quadra */
    fill_r(0, FLOOR_Y, 128, 8, C_COURT);
    fill_r(0, FLOOR_Y, 128, 2, C_LINE);
    fill_r(60, FLOOR_Y + 2, 3, 6, C_LINE);
    fill_r(98, FLOOR_Y + 2, 3, 6, C_LINE);
    draw_hoop();
}
/* direcao da mira: angulo 1..9 = 40..80 graus;
 * fatores x100 (cos, sen) */
static const int aim_cos[9] =
    {77, 71, 64, 57, 50, 42, 34, 26, 17};
static const int aim_sin[9] =
    {64, 71, 77, 82, 87, 91, 94, 97, 98};
static void draw_aim(void)
{
    int i, x, y;
    if (ball_state != 0) return;
    for (i = 1; i <= 4; i++) {
        x = ball_x + aim_cos[angle_no - 1] * i / 6;
        y = ball_y - aim_sin[angle_no - 1] * i / 6;
        fill_r(x, y, 3, 3, C_LINE);
    }
}
static void erase_aim(void)
{
    int i, x, y;
    for (i = 1; i <= 4; i++) {
        x = ball_x + aim_cos[angle_no - 1] * i / 6;
        y = ball_y - aim_sin[angle_no - 1] * i / 6;
        erase_box(x - 1, y - 1, 5, 5);
    }
    /* pontinhos podem ter comido a tabela */
    draw_hoop();
}
/* so a barra: redesenhar o HUD inteiro a
 * cada incremento atrasava a carga */
static void draw_power(void)
{
#ifdef SG6
    char buf[24];
    buf[0] = 0;
    pair(buf, "T ", time_left);
    pair(buf, " ANG ", 35 + angle_no * 5);
    pair(buf, " F ", power_no);
    text_at(43, buf, C_TXT);
#else
#ifdef MONO
    rect(46, 180, 76, 8, C_TXT);
    rect(47, 181, 74, 6, C_BG);
    if (power_no > 0)
        rect(47, 181, power_no * 3, 6, C_TXT);
#else
    rect(46, 180, 76, 8, C_TXT);
    if (power_no > 0)
        rect(47, 181, power_no * 3, 6, C_ACC);
#endif
#endif
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "PTS ", total_pts);
    pair(buf, " CESTAS ", baskets_no);
#ifdef SG6
    text_at(0, buf, C_TXT);
    text_at(4, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "T ", time_left);
    pair(buf, " ANG ", 35 + angle_no * 5);
    pair(buf, " F ", power_no);
    text_at(43, buf, C_TXT);
#else
    text_at(0, buf, C_TXT);
    text_at(16, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "TEMPO ", time_left);
    pair(buf, " ANG ", 35 + angle_no * 5);
    text_at(160, buf, C_TXT);
    rect(0, 176, 128, 16, C_BG);
    draw_text_xy(2, 178, "FORCA", C_TXT, 2);
    draw_power();
#endif
}
static const char *def_name(void)
{
    if (def_opt == 0) return "LENTO";
    if (def_opt == 2) return "RAPIDO";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "A TEMPO ", tempo_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "B DEF ");
    scat(buf, def_name());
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
    fill_r(0, 84, 128, 4, C_COURT);
    fill_r(121, 40, 4, 24, C_LINE);
    fill_r(124, 40, 3, 48, C_ACC);
    fill_r(RIM_X0, 62, RIM_X1 - RIM_X0, 2, C_ACC);
    fill_r(RIM_X0 + 1, 64, 2, 9, C_LINE);
    fill_r(RIM_X1 - 3, 64, 2, 9, C_LINE);
    fill_r(RIM_X0 + 4, 73, 8, 2, C_LINE);
    /* jogador e bola na cena do titulo */
    fill_r(20, 52, 5, 5, C_PLAYER);
    fill_r(19, 57, 7, 12, C_SHIRT);
    fill_r(19, 69, 3, 12, C_PLAYER);
    fill_r(23, 69, 3, 12, C_PLAYER);
    draw_ball_at(38, 50);
    draw_ball_at(70, 44);
    draw_ball_at(96, 52);
    panel_line(0, "BASKETBALL", C_ACC);
    panel_line(1, "BASQUETE ZX81", C_TXT);
    draw_title_status();
    panel_line(9, "H AJUDA", C_TXT);
    panel_line(10, "M OU ENTER JOGA", C_ACC);
    panel_line(11, "DE LONGE VALE 3", C_TXT);
}
static void draw_help(void)
{
    static const char *const ls[] = {
        "COMO JOGAR","OP MOVE AZ MIRA",
        "SEGURE M FORCA","SOLTE ARREMESSA",
        "CESTA VALE 2","DE LONGE VALE 3",
        "BATA A META DE","CESTAS NO TEMPO",
        "M VOLTA","PREPARADO POR",
        "MARCELO COELHO","SILVA."
    };
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void new_possession(void)
{
    player_x = 10 + rnd(46);      /* 10..55 */
    angle_no = 5;
    power_no = 0;
    charging_no = 0;
    ball_state = 0;
    ball_timer = 0;
    scored_no = 0;
    ball_x = player_x + 13;
    ball_y = 118;
    ball_px = ball_x * 16;
    ball_py = ball_y * 16;
    ball_vx = 0; ball_vy = 0;
}
static void redraw_play(void)
{
    draw_court();
    draw_player_at(player_x, C_SHIRT);
    draw_def_at(def_x, def_y);
    draw_ball_at(ball_x, ball_y);
    if (ball_state == 0) draw_aim();
    draw_hud();
}
static void setup_game(void)
{
    games++;
    level_no = 1;
    baskets_no = 0; shots_no = 0;
    blocked_no = 0; seconds_no = 0;
    total_pts = 0; points_no = 0;
    last_result = 0; end_reason = 0;
    time_left = tempo_no;
    meta_no = tempo_no / 10 + 2;  /* 60:8 90:11 120:14 */
    def_x = 88; def_y = 0; def_dx = 1; def_tick = 0;
    aim_tick = 0;
    sync_score();
    game_state = 2;
    phase_no = 0;
    new_possession();
    set_msg("ARREMESSE");
    redraw_play();
}
static void finish_game(void)
{
    int won;
    won = baskets_no >= meta_no;
    last_result = won;
    end_reason = won ? 1 : 2;
    if (won) wins_no++;
    if (total_pts > best_no) best_no = total_pts;
    set_msg(won ? "META BATIDA" : "FIM DO TEMPO");
    sync_score();
    game_state = 5;
    panel_line(4, won ? "META BATIDA" : "FIM DO TEMPO",
               C_ACC);
    {
        char buf[24];
        buf[0] = 0;
        pair(buf, "PTS ", total_pts);
        pair(buf, " CESTAS ", baskets_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0;
        pair(buf, "META ", meta_no);
        pair(buf, " ARREM ", shots_no);
        panel_line(6, buf, C_TXT);
    }
    panel_line(8, "M VOLTA", C_TXT);
}
static void shoot(void)
{
    shots_no++;
    ball_state = 1;
    ball_timer = 0;
    scored_no = 0;
    /* velocidade: forca x direcao (1/16 px);
     * em passos: o produto direto passa de
     * 32767 e estoura o int de 16 bits */
    {
        int c, sn, v;
        c = aim_cos[angle_no - 1];
        sn = aim_sin[angle_no - 1];
        v = power_no * c;
        v = v / 5;
        v = v * 28;
        ball_vx = v / 125;
        v = power_no * sn;
        v = v / 5;
        v = v * 28;
        ball_vy = -(v / 125);
    }
    if (ball_vx < 4) ball_vx = 4;
    erase_aim();
    set_msg("VAI");
    sfx_flag();
    draw_hud();
}
static void score_basket(void)
{
    baskets_no++;
    points_no = player_x < 34 ? 3 : 2;
    total_pts += points_no;
    scored_no = 1;
    ball_vx = ball_vx / 4;
    if (baskets_no % 5 == 0) {
        level_no++;
        set_msg("NIVEL SOBE");
    } else if (points_no == 3) {
        set_msg("CESTA DE 3");
    } else {
        set_msg("CESTA +2");
    }
    sfx_fanfare();
    sync_score();
    draw_hud();
}
static void move_defender(void)
{
    int every, jump;
    every = 3 - def_opt;          /* lento 3, rapido 1 */
    if (level_no >= 3 && every > 1) every--;
    def_tick++;
    /* salto em triangulo de 24 quadros */
    jump = def_tick % 24;
    if (jump > 12) jump = 24 - jump;
    erase_box(def_x - 2, 92, 16, 58);
    fill_r(def_x - 2, FLOOR_Y, 16, 8, C_COURT);
    fill_r(def_x - 2, FLOOR_Y, 16, 2, C_LINE);
    if (def_tick % every == 0) {
        def_x += def_dx;
        if (def_x < 76) { def_x = 76; def_dx = 1; }
        if (def_x > 96) { def_x = 96; def_dx = -1; }
    }
    def_y = jump;
    draw_def_at(def_x, def_y);
    draw_hoop();
}
static void ball_step(void)
{
    int prev_y, nx, ny;
    ball_timer++;
    prev_y = ball_y;
    erase_box(ball_x - 4, ball_y - 4, 9, 9);
    ball_px += ball_vx;
    ball_py += ball_vy;
    ball_vy += 3;                 /* gravidade */
    nx = ball_px / 16;
    ny = ball_py / 16;
    /* cesta: desce cruzando o aro por dentro */
    if (!scored_no && ball_vy > 0 && prev_y < RIM_Y
        && ny >= RIM_Y && nx > RIM_X0 + 2
        && nx < RIM_X1 - 2) {
        score_basket();
        nx = (RIM_X0 + RIM_X1) / 2;
        ball_px = nx * 16;
    }
    /* tabela: ricochete */
    if (nx >= 118 && ny > 48 && ny < 84 && ball_vx > 0) {
        nx = 118;
        ball_px = nx * 16;
        ball_vx = -ball_vx / 2;
        sfx_ok();
    }
    /* aro: bate na ponta esquerda */
    if (!scored_no && nx >= RIM_X0 - 3 && nx <= RIM_X0
        && ny >= RIM_Y - 3 && ny <= RIM_Y + 3
        && ball_vy > 0) {
        ball_vx = -ball_vx / 2 - 4;
        ball_vy = -ball_vy / 3;
        sfx_ok();
    }
    /* defensor bloqueia */
    if (!scored_no && nx >= def_x - 2 && nx <= def_x + 13
        && ny >= 104 - def_y && ny <= 140 - def_y
        && ball_vx > 0) {
        blocked_no++;
        ball_vx = -ball_vx / 2 - 6;
        ball_vy = -8;
        set_msg("BLOQUEIO");
        sfx_boom();
        draw_hud();
    }
    /* piso: quica e perde forca */
    if (ny >= FLOOR_Y - 3) {
        ny = FLOOR_Y - 3;
        ball_py = ny * 16;
        if (ball_vy > 10) sfx_ok();
        ball_vy = -ball_vy / 2;
        ball_vx = ball_vx * 3 / 4;
    }
    if (nx < 4) { nx = 4; ball_px = nx * 16;
                  ball_vx = -ball_vx / 2; }
    if (nx > 124) { nx = 124; ball_px = nx * 16;
                    ball_vx = -ball_vx / 2; }
    if (ny < 38) { ny = 38; ball_py = ny * 16;
                   ball_vy = 0; }
    ball_x = nx; ball_y = ny;
    draw_hoop();
    draw_player_at(player_x, C_SHIRT);
    draw_def_at(def_x, def_y);
    draw_ball_at(ball_x, ball_y);
    /* posse nova: bola assentou ou demorou */
    if (ball_timer > 110
        || (ball_timer > 40 && ball_y >= FLOOR_Y - 4
            && ball_vy >= -6 && ball_vy <= 6)) {
        timer_no = scored_no;
        new_possession();
        if (game_state == 2) {
            set_msg(timer_no ? "DE NOVO" : "ARREMESSE");
            redraw_play();
        }
    }
}
static void play_frame(int input)
{
    int fire, move, aim;
    move_defender();
    if (ball_state == 1) {
        ball_step();
        return;
    }
    fire = 0; move = 0; aim = 0;
    if (control_joystick_mode) {
        if (input & MOVE_FIRE) fire = 1;
        if (input & MOVE_LEFT) move = -1;
        if (input & MOVE_RIGHT) move = 1;
        if (input & MOVE_UP) aim = 1;
        if (input & MOVE_DOWN) aim = -1;
    } else {
        if (held_m) fire = 1;
        if (held_o) move = -1;
        if (held_p) move = 1;
        if (held_a) aim = 1;
        if (held_z) aim = -1;
        /* Q inerte no teclado */
    }
    if (fire) {
        if (!charging_no) {
            charging_no = 1;
            power_no = 0;
        }
        if ((frame_no & 1) == 0 && power_no < 24) {
            power_no++;
            draw_power();
        }
        return;
    }
    if (charging_no) {
        charging_no = 0;
        if (power_no >= 5) {
            shoot();
            return;
        }
        power_no = 0;
        draw_power();
        return;
    }
    if (move != 0) {
        erase_aim();
        erase_box(player_x - 2, 112, 22, 38);
        erase_box(ball_x - 4, ball_y - 4, 9, 9);
        fill_r(player_x - 2, FLOOR_Y, 22, 8, C_COURT);
        fill_r(player_x - 2, FLOOR_Y, 22, 2, C_LINE);
        player_x += move * 2;
        if (player_x < 6) player_x = 6;
        if (player_x > 68) player_x = 68;
        ball_x = player_x + 13;
        ball_px = ball_x * 16;
        draw_player_at(player_x, C_SHIRT);
        draw_ball_at(ball_x, ball_y);
        draw_aim();
    }
    aim_tick++;
    if (aim != 0 && aim_tick >= 6) {
        aim_tick = 0;
        erase_aim();
        angle_no += aim;
        if (angle_no < 1) angle_no = 1;
        if (angle_no > 9) angle_no = 9;
        draw_ball_at(ball_x, ball_y);
        draw_aim();
        draw_hud();
    }
    if (aim == 0) aim_tick = 6;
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
    round_no = 13504;
    games = 0; hi_score = 0; frame_no = 0;
    tempo_opt = 1; tempo_no = 90; def_opt = 1;
    score = 0; total_pts = 0; points_no = 0;
    level_no = 1; baskets_no = 0; shots_no = 0;
    meta_no = 11; player_x = 24; angle_no = 5;
    power_no = 0; charging_no = 0;
    ball_x = 37; ball_y = 118; ball_state = 0;
    def_x = 88; def_y = 0; def_dx = 1;
    time_left = 90; timer_no = 0;
    seconds_no = 0; last_result = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    wins_no = 0; best_no = 0; blocked_no = 0;
    rng_state = 0xACE1U;
    set_msg("BASKETBALL");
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
            if (game_state == 2) {
                seconds_no++;
                time_left--;
                draw_hud();
                if (time_left <= 0)
                    finish_game();
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                tempo_opt++;
                if (tempo_opt > 2) tempo_opt = 0;
                tempo_no = 60 + tempo_opt * 30;
                draw_title_status();
            } else if (ev_char == 'B') {
                def_opt++;
                if (def_opt > 2) def_opt = 0;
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
                redraw_play();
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
