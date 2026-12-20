/* HARRIET DODGES THE SPIDERS
 * ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Young Giant nao tem
 * edicao ZX81/TS1000
 * confirmada nas buscas: e o
 * conto dos Grimm, sem jogo
 * ZX81 localizado com esse
 * titulo.
 * Substituto: Harriet Dodges
 * the Spiders, type-in da
 * secao ZX-81 de Sinclair
 * Programs, maio de 1984,
 * p. 13 (autor nao consta no
 * sumario consultado).
 * Slug harriet-dodges-the-
 * spiders livre no catalogo,
 * no repo e nas sequencias
 * (conferido antes de fixar,
 * incluindo harriet/spider;
 * distinto de Spider Attack,
 * Sinclair Programs jan/1985,
 * e de Spider-Dan ja
 * convertidos); pasta
 * renomeada de
 * the-young-giant/.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada do
 * titulo, adaptacoes
 * declaradas: jardim 16x9
 * com 6 arbustos e cerca viva
 * a direita com portao e
 * casa H; Harriet apanha 8
 * macas (+25; a dourada
 * +100) fugindo de 3 aranhas
 * que a perseguem contornando
 * os arbustos; com as 8, o
 * portao abre e chegar a
 * casa fecha o jardim (+100
 * e bonus do tempo); spray
 * (fogo) congela as aranhas
 * por 3 s (3 latas, +1 a
 * cada jardim, teto 3);
 * graca breve apos cada maca;
 * ser pega ou o tempo acabar
 * custa uma de 3 vidas (as
 * macas ficam apanhadas);
 * tempo 100/80/60 s por
 * nivel; cota de 3 ou 5
 * jardins, bonus de 100 por
 * vida e 25 por lata que
 * sobrarem.
 * A nivel, B cota, ESPACO
 * pausa (R recomeca, T
 * titulo), H ajuda. Teclado
 * O/P/A/Z move, M usa o
 * spray; Q inerte no teclado
 * (baixo do joystick 1).
 * Joystick 1 direcoes movem,
 * fogo usa o spray. Quem
 * comeca escolhe o controle;
 * nao misture. Textos pt-BR
 * sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 216, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6,
 * RG6 -DMONO (preto sobre
 * branco), SG6 -DSG6 (A/S
 * global, placar em blocos,
 * EMU1000 nao renderiza
 * SG6). BSS<$4000.
 * Sem soma de comparacoes
 * booleanas.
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
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    2
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    0
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    0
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
#define C_PAREDE    0
#define C_FRIGHT  0
#else
/* CG6: jardim verde, cerca
 * e aranhas azuis, arbustos
 * e textos amarelos, Harriet
 * de vestido vermelho */
#define C_BG      0
#define C_TXT     1
#define C_ACC     1
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     1
#define C_SUIT    2
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    0
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    0
#define C_FRIGHT  1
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
    ld      (hl), 0x00  /* labirinto verde CG6 */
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

static const unsigned int font[46] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38, 0x72C2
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
    if (ch == '?') return font[45];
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
                        rect_raw(x + col * scale,
                                 y + r * scale,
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
/* letras de bloco 3x3 (placar/muro SG6) */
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
 * row 0..11 nas telas de muro; no jogo, pos e o y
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
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas extras:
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
         * Z desce, M vira (seguradas). Q nao e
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
 * principal desliga (pulo e queda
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


/* ---------------- o jogo ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_speed, opt_lives;
int level_no, seconds_no, total_pts;
int cursor_x, cursor_y, pcursor_x, pcursor_y;
int lives_no, done_no, matches_no;
int peeks_no, turns_no, nsym_no;
int time_left, view_left, hud_dirty;
int fire_prev, move_cool;
int sel_x, sel_y, sel_on;
static int act_cool;
unsigned char pat[16];
unsigned char inv_on[20];
unsigned char inv_x[20];
unsigned char inv_y[20];
unsigned char inv_ch[20];
unsigned char fish_dir[5];
unsigned char stun_no[5];
static char msg_buf[24];
static unsigned int rng_state;
static int msg_tick;
static void pair(char *buf, const char *rotulo, int v)
{
    char num[10];
    scat(buf, rotulo);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{ scopy(msg_buf, s); msg_id++; msg_tick = 150; hud_dirty = 1; }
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
static void fillr(int x, int y, int w, int h,
                  unsigned char c)
{
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x, y, w, h, c);
#endif
}

#ifdef SG6
#define GX(i) ((i) * 4)
#define GY(j) (6 + (j) * 3)
#define GW 4
#define GH 3
#define MSG_Y 39
#else
#define GX(i) ((i) * 8)
#define GY(j) (32 + (j) * 12)
#define GW 8
#define GH 12
#define MSG_Y 164
#endif

/* pat[0,1]=Harriet coluna/fileira (16x9)
 * pat[2,3]=aranha 0 (espelho de inv_x/y[0])
 * inv_x/y[0..2]=as 3 aranhas
 * inv_x/y[3]=maca dourada
 * stun_no[0..2]=quadros p/ cada aranha andar
 * pat[4]=baixo do joystick
 * pat[5]=graca apos ser pega
 * pat[7]=latas de spray
 * pat[8,9]=Harriet desenhada
 * pat[10,11]=alvo da vez (maca/casa)
 * pat[12]=vezes pega ou sem tempo
 * pat[13]=direcao do olhar
 *   0 dir 1 esq 2 cima 3 baixo
 * pat[14]=portao aberto (8 macas)
 * pat[15]=quadros de aranhas congeladas
 * sel_x=macas apanhadas no jardim
 * grid: 0 vazio 30 arbusto/cerca
 *       40 maca 41 casa H (15,4)
 *       42 portao da cerca (14,4)
 * matches=jardins feitos
 * nsym=cota (3 ou 5 jardins)
 * done=jardins feitos
 * peeks=sprays usados
 * turns=passos
 * time_left=quadros do jardim
 * phase 0 prepare 1 jogo 2 fim */
unsigned char grid[144];
static int cell_at(int cx, int cy)
{
    if (cx < 0 || cx > 15 || cy < 0 || cy > 8)
        return 30;
    return grid[cy * 16 + cx];
}
static void draw_player(int cx, int cy)
{
    int x, y;
    x = GX(cx); y = GY(cy);
#ifdef SG6
    fillr(x + 1, y, 2, 1, C_TXT);
    fillr(x, y + 1, 4, 1, C_TRAP);
    fillr(x, y + 2, 4, 1, C_TRAP);
    fillr(x + 1, y + 2, 2, 1, C_BG);
    if (pat[13] == 0) fillr(x + 3, y, 1, 1, C_BG);
    else if (pat[13] == 1) fillr(x, y, 1, 1, C_BG);
#else
    /* Harriet: cabelo, rosto, vestido, pernas */
    fillr(x + 2, y, 4, 2, C_TXT);
    fillr(x + 2, y + 2, 4, 2, C_TXT);
#ifdef MONO
    fillr(x + 3, y + 4, 2, 2, C_TXT);
    fillr(x + 2, y + 6, 4, 1, C_TXT);
    fillr(x + 1, y + 7, 6, 2, C_TXT);
    fillr(x, y + 9, 8, 1, C_TXT);
#else
    fillr(x + 3, y + 4, 2, 2, C_TRAP);
    fillr(x + 2, y + 6, 4, 1, C_TRAP);
    fillr(x + 1, y + 7, 6, 2, C_TRAP);
    fillr(x, y + 9, 8, 1, C_TRAP);
#endif
    fillr(x + 2, y + 10, 1, 2, C_TXT);
    fillr(x + 5, y + 10, 1, 2, C_TXT);
    if (pat[13] == 0) fillr(x + 5, y + 2, 1, 1, C_BG);
    else if (pat[13] == 1) fillr(x + 2, y + 2, 1, 1, C_BG);
    else {
        fillr(x + 2, y + 2, 1, 1, C_BG);
        fillr(x + 5, y + 2, 1, 1, C_BG);
    }
#endif
}
static void draw_spider(int cx, int cy)
{
    int x, y;
    x = GX(cx); y = GY(cy);
#ifdef SG6
    fillr(x, y, 1, 1, C_FOG);
    fillr(x + 3, y, 1, 1, C_FOG);
    fillr(x + 1, y + 1, 2, 1, C_FOG);
    fillr(x, y + 2, 1, 1, C_FOG);
    fillr(x + 3, y + 2, 1, 1, C_FOG);
    if (pat[15]) fillr(x + 1, y + 1, 2, 1, C_TXT);
#else
    /* aranha: patas, corpo, olhos */
#ifdef MONO
    fillr(x, y + 1, 2, 1, C_TXT);
    fillr(x + 6, y + 1, 2, 1, C_TXT);
    fillr(x, y + 4, 2, 1, C_TXT);
    fillr(x + 6, y + 4, 2, 1, C_TXT);
    fillr(x, y + 7, 2, 1, C_TXT);
    fillr(x + 6, y + 7, 2, 1, C_TXT);
    fillr(x + 2, y + 2, 4, 6, C_TXT);
    fillr(x + 2, y + 3, 1, 1, C_BG);
    fillr(x + 5, y + 3, 1, 1, C_BG);
#else
    fillr(x, y + 1, 2, 1, C_FOG);
    fillr(x + 6, y + 1, 2, 1, C_FOG);
    fillr(x, y + 4, 2, 1, C_FOG);
    fillr(x + 6, y + 4, 2, 1, C_FOG);
    fillr(x, y + 7, 2, 1, C_FOG);
    fillr(x + 6, y + 7, 2, 1, C_FOG);
    fillr(x + 2, y + 2, 4, 6, C_FOG);
    fillr(x + 2, y + 3, 1, 1, C_TXT);
    fillr(x + 5, y + 3, 1, 1, C_TXT);
#endif
    fillr(x + 1, y + 9, 1, 2, C_TXT);
    fillr(x + 6, y + 9, 1, 2, C_TXT);
    if (pat[15]) fillr(x + 2, y + 5, 4, 2, C_TXT);
#endif
}
static void draw_lane(int cy)
{
    int x, y, cx, v;
    y = GY(cy);
    if (cy == 9) {
        fillr(0, y, GX(16), GH, C_BORDER);
        return;
    }
    fillr(0, y, GX(16), GH, C_BG);
    for (cx = 0; cx < 16; cx++) {
        x = GX(cx);
        v = grid[cy * 16 + cx];
        if (v == 30) {
#ifdef SG6
            fillr(x, y, 4, 3, cx >= 14 ? C_FOG : C_TXT);
#else
            if (cx >= 14) {
                /* cerca viva da direita */
#ifdef MONO
                fillr(x, y, 8, 12, C_TXT);
                fillr(x, y + 5, 8, 1, C_BG);
                fillr(x + 3, y, 1, 5, C_BG);
                fillr(x + 5, y + 6, 1, 6, C_BG);
#else
                fillr(x, y, 8, 12, C_FOG);
                fillr(x, y + 5, 8, 1, C_BG);
                fillr(x + 3, y, 1, 5, C_BG);
                fillr(x + 5, y + 6, 1, 6, C_BG);
#endif
            } else {
                /* arbusto do jardim */
#ifdef MONO
                fillr(x + 1, y + 3, 6, 6, C_TXT);
                fillr(x + 2, y + 2, 4, 1, C_TXT);
                fillr(x + 2, y + 4, 1, 1, C_BG);
                fillr(x + 5, y + 6, 1, 1, C_BG);
                fillr(x + 3, y + 9, 2, 3, C_TXT);
#else
                fillr(x + 1, y + 3, 6, 6, C_TXT);
                fillr(x + 2, y + 2, 4, 1, C_TXT);
                fillr(x + 2, y + 4, 1, 1, C_BG);
                fillr(x + 5, y + 6, 1, 1, C_BG);
                fillr(x + 3, y + 9, 2, 3, C_FOG);
#endif
            }
#endif
        } else if (v == 40) {
            int gold;
            gold = 0;
            if (cx == inv_x[3] && cy == inv_y[3])
                gold = 1;
#ifdef SG6
            fillr(x + 1, y, 2, 1, C_FOG);
            fillr(x + 1, y + 1, 2, 2,
                  gold ? C_TXT : C_TRAP);
#else
            /* maca (dourada se for a inv[3]) */
            fillr(x + 3, y + 1, 1, 2, C_FOG);
            fillr(x + 4, y + 1, 2, 1, C_FOG);
#ifdef MONO
            fillr(x + 1, y + 3, 6, 6, C_TXT);
            fillr(x + 2, y + 4, 1, 2, C_BG);
            if (gold) fillr(x + 1, y + 5, 6, 1, C_BG);
#else
            fillr(x + 1, y + 3, 6, 6,
                  gold ? C_TXT : C_TRAP);
            fillr(x + 2, y + 4, 1, 2, C_BG);
#endif
#endif
        } else if (v == 42) {
#ifdef SG6
            fillr(x, y, 4, 3, pat[14] ? C_TXT : C_FOG);
            fillr(x + 1, y, 1, 3, C_BG);
            fillr(x + 3, y, 1, 3, C_BG);
#else
            /* portao na cerca viva */
            fillr(x, y, 8, 12, pat[14] ? C_TXT : C_FOG);
            fillr(x + 1, y, 2, 12, C_BG);
            fillr(x + 4, y, 2, 12, C_BG);
            fillr(x + 7, y, 1, 12, C_BG);
            fillr(x, y + 5, 8, 2, pat[14] ? C_TXT : C_FOG);
#endif
        } else if (v == 41) {
#ifdef SG6
            fillr(x, y, 4, 3, C_TXT);
            fillr(x + 1, y + 1, 2, 2, C_BG);
#else
            /* casa H alem da cerca */
#ifdef MONO
            fillr(x, y + 3, 8, 9, C_TXT);
            fillr(x + 1, y + 1, 6, 3, C_TXT);
            fillr(x + 3, y + 7, 2, 5, C_BG);
#else
            fillr(x, y + 3, 8, 9, C_TXT);
            fillr(x + 1, y + 1, 6, 3, C_TRAP);
            fillr(x + 3, y + 7, 2, 5, C_BG);
#endif
#endif
        }
    }
    if (phase_no != 2) {
        int k, sx, sy;
        for (k = 0; k < 3; k++) {
            sx = inv_x[k]; sy = inv_y[k];
            if (sy == cy) draw_spider(sx, cy);
        }
    }
    if (pat[1] == cy && phase_no != 2)
        draw_player(pat[0], cy);
}
static char hud_cache[3][24];
static int hud_force;
static int hud_same(const char *a, const char *b)
{
    int i;
    for (i = 0; i < 24; i++) {
        if (a[i] != b[i]) return 0;
        if (a[i] == 0) return 1;
    }
    return 1;
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " T", time_left / 30);

    if (hud_force || !hud_same(buf, hud_cache[0])) {
        text_at(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "V", lives_no);
    pair(buf, " SPR", pat[7]);
    pair(buf, " MACA", sel_x);
    scat(buf, "/8");
    if (hud_force || !hud_same(buf, hud_cache[1])) {
#ifdef SG6
        text_at(43, buf, C_TXT);
#else
        text_at(16, buf, C_TXT);
#endif
        scopy(hud_cache[1], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        text_at(MSG_Y, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void draw_field(void)
{
    int j;
    clear_screen();
    for (j = 0; j < 10; j++)
        draw_lane(j);
    pat[8] = pat[0]; pat[9] = pat[1];
    hud_force = 1;
    draw_hud();
}
static void draw_arena(void)
{
    int j;
    for (j = 0; j < 9; j++)
        draw_lane(j);
    pat[8] = pat[0]; pat[9] = pat[1];
}
static void finish_game(int won)
{
    last_result = won;
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "JARDIM COMPLETO!", C_ACC);
    else
        panel_line(1, "AS ARANHAS PEGARAM", C_ACC);
    panel_line(3, "HARRIET", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "JARDINS ", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "PASSOS ", turns_no);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "PLACAR ", total_pts);
        panel_line(7, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(8, buf, C_ACC);
    }
    panel_line(9, "ENTER VOLTA", C_ACC);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static int spider_period(void)
{
    int p;
    if (opt_speed == 0) p = 32;
    else if (opt_speed == 2) p = 22;
    else p = 27;
    p -= matches_no;
    if (p < 9) p = 9;
    return p;
}
static int garden_time(void)
{
    if (opt_speed == 0) return 3000;
    if (opt_speed == 2) return 1800;
    return 2400;
}
static void setup_screen(void)
{
    int i, cx, cy, placed, gold_i;
    for (i = 0; i < 144; i++) grid[i] = 0;
    for (cy = 0; cy < 9; cy++) {
        grid[cy * 16 + 14] = 30;
        grid[cy * 16 + 15] = 30;
    }
    grid[4 * 16 + 14] = 42;
    grid[4 * 16 + 15] = 41;
    placed = 0;
    while (placed < 6) {
        cx = 3 + rnd(9); cy = rnd(9);
        if (grid[cy * 16 + cx] == 0
            && !(cy == 4 && cx >= 10)) {
            grid[cy * 16 + cx] = 30;
            placed++;
        }
    }
    placed = 0;
    gold_i = rnd(8);
    while (placed < 8) {
        cx = 1 + rnd(12); cy = rnd(9);
        if (grid[cy * 16 + cx] == 0
            && !(cx == 1 && cy == 4)
            && !(cx == 12 && cy == 4)
            && !(cx == 12 && cy == 0)
            && !(cx == 12 && cy == 8)) {
            grid[cy * 16 + cx] = 40;
            if (placed == gold_i) {
                inv_x[3] = (unsigned char)cx;
                inv_y[3] = (unsigned char)cy;
                pat[10] = (unsigned char)cx;
                pat[11] = (unsigned char)cy;
            }
            placed++;
        }
    }
    pat[0] = 1; pat[1] = 4; pat[13] = 0;
    inv_x[0] = 12; inv_y[0] = 4;
    inv_x[1] = 12; inv_y[1] = 0;
    inv_x[2] = 12; inv_y[2] = 8;
    pat[2] = 12; pat[3] = 4;
    stun_no[0] = 0; stun_no[1] = 0; stun_no[2] = 0;
    sel_x = 0;
    cursor_x = 1; cursor_y = 4;
    pcursor_x = 1; pcursor_y = 4;
    pat[14] = 0;
    pat[15] = 0;
    pat[6] = 0;
    pat[5] = 0;
    time_left = garden_time();
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    nsym_no = opt_lives ? 3 : 5;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    lives_no = 3;
    total_pts = 0;
    pat[7] = 3;
    setup_screen();
    done_no = 0;
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 30;
    sync_score();
    game_state = 2;
    draw_field();
    set_msg("PEGUE AS MACAS");
}
static void win_check(void)
{
    if (matches_no < nsym_no) return;
    if (phase_no != 1) return;
    total_pts += lives_no * 100;
    total_pts += pat[7] * 25;
    total_pts += time_left / 30 > 30 ? 30 : time_left / 30;
    sync_score();
    last_result = 1;
    phase_no = 2;
    view_left = 60;
    set_msg("JARDIM COMPLETO!");
    hud_dirty = 1;
}
static void lose_life(const char *msg)
{
    if (phase_no != 1) return;
    lives_no--;
    pat[12]++;
    sfx_bad();
    if (lives_no <= 0) {
        last_result = 0;
        phase_no = 2;
        view_left = 60;
        draw_lane(pat[1]);
    } else {
        pat[0] = 1; pat[1] = 4; pat[13] = 0;
        inv_x[0] = 12; inv_y[0] = 4;
        inv_x[1] = 12; inv_y[1] = 0;
        inv_x[2] = 12; inv_y[2] = 8;
        pat[2] = 12; pat[3] = 4;
        stun_no[0] = 0; stun_no[1] = 0;
        stun_no[2] = 0;
        pat[15] = 0;
        pat[6] = 0;
        pat[5] = 60;
        cursor_x = 1; cursor_y = 4;
        time_left = garden_time();
        draw_arena();
    }
    set_msg(msg);
    hud_dirty = 1;
}
static void check_catch(void)
{
    int k, sx, sy;
    if (phase_no != 1) return;
    if (pat[5] > 0) return;
    for (k = 0; k < 3; k++) {
        sx = inv_x[k]; sy = inv_y[k];
        if (pat[0] == sx && pat[1] == sy) {
            lose_life("PEGA PELA ARANHA");
            return;
        }
    }
}
static void try_move(int nx, int ny, int dir)
{
    int old_y, v;
    old_y = pat[1];
    pat[13] = (unsigned char)dir;
    v = cell_at(nx, ny);
    if (v == 30) {
        draw_lane(old_y);
        return;
    }
    if (v == 42 && !pat[14]) {
        set_msg("FALTAM MACAS");
        hud_dirty = 1;
        draw_lane(old_y);
        return;
    }
    turns_no++;
    pat[0] = (unsigned char)nx;
    pat[1] = (unsigned char)ny;
    cursor_x = nx; cursor_y = ny;
    if (v == 40) {
        int gold, gx, gy, found;
        grid[ny * 16 + nx] = 0;
        sel_x++;
        gold = 0;
        if (nx == inv_x[3] && ny == inv_y[3])
            gold = 1;
        if (gold) {
            total_pts += 100;
            set_msg("MACA DOURADA!");
        } else {
            total_pts += 25;
            set_msg("MACA +25");
        }
        sfx_ok();
        pat[5] = 30;
        if (sel_x >= 8) {
            pat[14] = 1;
            pat[5] = 60;
            pat[10] = 15; pat[11] = 4;
            set_msg("PORTAO ABERTO!");
        } else {
            found = 0;
            for (gy = 0; gy < 9 && !found; gy++) {
                for (gx = 0; gx < 16 && !found; gx++) {
                    if (grid[gy * 16 + gx] == 40) {
                        pat[10] = (unsigned char)gx;
                        pat[11] = (unsigned char)gy;
                        found = 1;
                    }
                }
            }
        }
        sync_score();
        draw_arena();
        pat[8] = pat[0]; pat[9] = pat[1];
        hud_dirty = 1;
        check_catch();
        return;
    }
    if (v == 41 && pat[14]) {
        total_pts += 100;
        total_pts += time_left / 30 > 30 ? 30 : time_left / 30;
        matches_no++;
        done_no = matches_no;
        if (pat[7] < 3) pat[7]++;
        sync_score();
        sfx_flag();
        if (matches_no >= nsym_no) {
            pat[5] = 60;
            set_msg("EM CASA! +100");
            draw_arena();
            hud_dirty = 1;
            win_check();
            return;
        }
        setup_screen();
        phase_no = 0;
        view_left = 30;
        set_msg("OUTRO JARDIM!");
        draw_arena();
        pat[8] = pat[0]; pat[9] = pat[1];
        hud_dirty = 1;
        return;
    }
    draw_lane(old_y);
    if (ny != old_y) draw_lane(ny);
    pat[8] = pat[0]; pat[9] = pat[1];
    check_catch();
}
static void spray_use(void)
{
    if (pat[7] == 0 || act_cool > 0 || pat[15] > 0) {
        sfx_bad();
        return;
    }
    pat[7]--;
    peeks_no++;
    act_cool = 20;
    pat[15] = 90;
    sfx_flag();
    set_msg("SPRAY! PARARAM");
    draw_arena();
    hud_dirty = 1;
}
static void spider_step(void)
{
    int k, sx, sy, dx, dy, nx, ny, old_y, adx, ady;
    int period, other, ox, oy, blocked;
    if (pat[5] > 0) return;
    if (pat[15] > 0) {
        pat[15]--;
        if (pat[15] == 0) draw_arena();
        return;
    }
    for (k = 0; k < 3; k++) {
        stun_no[k]++;
        period = spider_period() + k * 6;
        if (stun_no[k] < period) continue;
        stun_no[k] = 0;
        sx = inv_x[k]; sy = inv_y[k];
        dx = 0; dy = 0;
        if (pat[0] > sx) dx = 1;
        else if (pat[0] < sx) dx = -1;
        if (pat[1] > sy) dy = 1;
        else if (pat[1] < sy) dy = -1;
        adx = pat[0] - sx;
        if (adx < 0) adx = -adx;
        ady = pat[1] - sy;
        if (ady < 0) ady = -ady;
        nx = sx; ny = sy;
        /* rumo a Harriet; se o arbusto barrar,
         * contorna pela perpendicular; aranha
         * nao passa da cerca (x<14) nem pisa
         * em outra aranha */
        if (adx >= ady && dx != 0
            && cell_at(sx + dx, sy) != 30) {
            nx = sx + dx;
        } else if (dy != 0
                   && cell_at(sx, sy + dy) != 30) {
            ny = sy + dy;
        } else if (dx != 0
                   && cell_at(sx + dx, sy) != 30) {
            nx = sx + dx;
        } else if (sy > 0
                   && cell_at(sx, sy - 1) != 30) {
            ny = sy - 1;
        } else if (sy < 8
                   && cell_at(sx, sy + 1) != 30) {
            ny = sy + 1;
        } else if (sx > 0
                   && cell_at(sx - 1, sy) != 30) {
            nx = sx - 1;
        } else if (sx < 13
                   && cell_at(sx + 1, sy) != 30) {
            nx = sx + 1;
        }
        if (nx >= 14) continue;
        if (nx == sx && ny == sy) continue;
        blocked = 0;
        for (other = 0; other < 3; other++) {
            if (other == k) continue;
            ox = inv_x[other]; oy = inv_y[other];
            if (nx == ox && ny == oy) blocked = 1;
        }
        if (blocked) continue;
        old_y = sy;
        inv_x[k] = (unsigned char)nx;
        inv_y[k] = (unsigned char)ny;
        if (k == 0) {
            pat[2] = (unsigned char)nx;
            pat[3] = (unsigned char)ny;
        }
        draw_lane(old_y);
        if (ny != old_y) draw_lane(ny);
        check_catch();
        if (phase_no != 1) return;
        if (pat[5] > 0) return;
    }
}
static void play_frame(int input)
{
    int fire, nx, ny, dir;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            set_msg(pat[14] ? "PARA CASA H" : "PEGUE AS MACAS");
            draw_lane(pat[1]);
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            finish_game(last_result);
            return;
        }
    } else {
        if (pat[5] > 0) pat[5]--;
        if (act_cool > 0) act_cool--;
        if (time_left > 0) {
            time_left--;
            if (time_left % 30 == 0) hud_dirty = 1;
            if (time_left == 0) {
                lose_life("TEMPO ESGOTADO");
                if (msg_tick > 0) msg_tick--;
                if (hud_dirty) draw_hud();
                return;
            }
        }
        spider_step();
        if (phase_no != 1) {
            if (msg_tick > 0) msg_tick--;
            if (hud_dirty) draw_hud();
            return;
        }
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            nx = pat[0]; ny = pat[1]; dir = pat[13];
            if (input & MOVE_LEFT) { nx--; dir = 1; }
            else if (input & MOVE_RIGHT) { nx++; dir = 0; }
            else if (input & MOVE_UP) { ny--; dir = 2; }
            else if (input & MOVE_DOWN) { ny++; dir = 3; }
            if (nx != pat[0] || ny != pat[1]) {
                move_cool = 3;
                try_move(nx, ny, dir);
                if (phase_no != 1) {
                    if (msg_tick > 0) msg_tick--;
                    if (hud_dirty) draw_hud();
                    return;
                }
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev)
            spray_use();
        fire_prev = fire;
    }
    if (msg_tick > 0) msg_tick--;
    if (hud_dirty) draw_hud();
}
static const char *speed_name(void)
{
    if (opt_speed == 0) return "FACIL";
    if (opt_speed == 2) return "DIFICIL";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A NIVEL ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B COTA ");
    scat(buf, opt_lives ? "3" : "5");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "HARRIET DODGES", C_ACC);
    panel_line(1, "THE SPIDERS", C_TXT);
    panel_line(2, "PEGUE 8 MACAS", C_TXT);
    panel_line(3, "NO JARDIM FUJA", C_TXT);
    panel_line(4, "DAS 3 ARANHAS", C_TXT);
    panel_line(5, "H AJUDA", C_TXT);
    draw_title_status();
    panel_line(8, "ENTER JOGA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
}
static void draw_help(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_line(1, "O P A Z MOVE", C_TXT);
    panel_line(2, "8 MACAS ABREM", C_ACC);
    panel_line(3, "O PORTAO DA CASA", C_TXT);
    panel_line(4, "DOURADA VALE 100", C_TXT);
    panel_line(5, "COMUM VALE 25", C_ACC);
    panel_line(6, "M USA O SPRAY E", C_TXT);
    panel_line(7, "PARA ARANHAS 3S", C_TXT);
    panel_line(8, "PEGA/SEM TEMPO", C_ACC);
    panel_line(9, "CUSTA UMA VIDA", C_TXT);
    panel_line(10, "JOY MOVE E SPRAY", C_TXT);
    panel_line(11, "ENTER VOLTA", C_ACC);
}
static void redraw_play(void)
{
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
    int frame_div;
    round_no = 21604;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 1; cursor_y = 4;
    pcursor_x = 1; pcursor_y = 4;
    lives_no = 3; nsym_no = 3;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("PREPARE!");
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
            if (game_state == 2) seconds_no++;
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                opt_speed++;
                if (opt_speed > 2) opt_speed = 0;
                draw_title_status();
            } else if (ev_char == 'B') {
                opt_lives = opt_lives ? 0 : 1;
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
            if (ev_char == 'R') {
                setup_game();
            } else if (ev_char == 'T') {
                draw_title(); game_state = 0;
            } else if (ev_char == '['
                       || ev_char == '\\') {
                game_state = 2;
                redraw_play();
            }
        } else if (game_state == 2) {
            if (ev_char == '\\') {
                game_state = 3;
                panel_line(4, "PAUSA", C_ACC);
                panel_line(5, "ENTER VOLTA", C_TXT);
                panel_line(6, "R RECOMECA", C_TXT);
                panel_line(7, "T TITULO", C_TXT);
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
