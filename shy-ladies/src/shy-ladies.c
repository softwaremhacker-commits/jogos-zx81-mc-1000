/* SHY LADIES ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Jackdaw and the Pigeons
 * nao tem edicao ZX81/TS1000
 * distinta confirmada nas
 * buscas: e fabula de Esopo,
 * sem jogo ZX81 localizado.
 * (Rooks Rampant, capitulo
 * vizinho, ja estava com outro
 * conversor da sequencia.)
 * Substituto: Shy Ladies, de
 * Ian Stewart e Robin Jones,
 * type-in ZX81 em Computer
 * Puzzles for Spectrum & ZX81
 * (Shiva, 1982), capitulo 10,
 * p. 29; o sumario da edicao
 * confere o capitulo, entre
 * Rooks Rampant (cap. 9) e
 * Monkey Puzzle (cap. 11, ja
 * convertido na seq. 306), e
 * o livro traz as listagens
 * primeiro para o ZX81. A
 * mecanica e a classica das
 * damas timidas: por todas as
 * damas no tabuleiro sem que
 * nenhuma ataque outra
 * (linha, coluna ou diagonal).
 * Slug shy-ladies livre no
 * catalogo, repo e todas as
 * sequencias (variantes
 * shyladies e shy ladies
 * conferidas). Pasta reservada
 * the-jackdaw-and-the-pigeons/
 * renomeada p/ shy-ladies/
 * apos confirmar destino
 * livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo/descricao
 * publica, adaptacoes: cursor
 * O/P+A/Z ou joystick 1,
 * M/fogo poe ou tira a dama,
 * casa sob ataque ganha ponto,
 * dama em briga muda de cor,
 * nivel (A) tabuleiro
 * 5x5/6x6/8x8 com 5/6/8 damas
 * e limite de toques
 * 30/36/48; da 2a rodada em
 * diante uma dama fixa de uma
 * solucao conhecida ja vem
 * posta e nao sai. Cota 2/3
 * tabuleiros (B). 3 vidas,
 * metade da cota da vida
 * extra, bonus 300 da cota e
 * 100 por vida. Q inerte no
 * teclado (baixo do joystick
 * 1). ESPACO pausa
 * (ENTER/R/T), H ajuda. Quem
 * comeca escolhe controle,
 * sem misturar. pt-BR sem
 * acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 307, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6,
 * RG6 -DMONO preto/branco,
 * SG6 -DSG6 placar blocos.
 * BSS<$4000.
 */
#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_FIELD   4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     0
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    3
#define C_PACK    2
#define C_SKIN    1
#define C_BEAM    2
#define C_TRAP    3
#define C_WIN     0
#define C_BORDER  2
#define C_PAREDE    0
#define C_FRIGHT  3
#define C_DIRTY   2
#define C_PIGEON   2
#define C_MAN  1
#define C_GOLD    1
#define C_FRAME  1
#define C_SQUEEGEE  0
#elif defined(MONO)
#define C_BG      1
#define C_FIELD   1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     0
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
#define C_DIRTY   0
#define C_PIGEON   0
#define C_MAN  0
#define C_GOLD    0
#define C_FRAME  0
#define C_SQUEEGEE  0
#else
/* CG6: sala azul, heroi,
 * letra e cartoes amarelos,
 * sombra vermelha, vela verde */
#define C_BG      2
#define C_FIELD   2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     1
#define C_EYE     2
#define C_SUIT    3
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    1
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  1
#define C_PAREDE    2
#define C_FRIGHT  3
#define C_DIRTY   3
#define C_PIGEON   3
#define C_MAN  3
#define C_GOLD    1
#define C_FRAME  1
#define C_SQUEEGEE  2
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
/* letras de bloco 3x3 (placar SG6) */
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
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-cai=04 Y/joy-esq=08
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


static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        /* joystick 1 na linha Y1: I sobe, Q cai,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O/P esquerda/
         * direita, A/Z sobe/desce,
         * M poe ou tira a dama.
         * Q nao e usado
         * no teclado: e o baixo do joystick */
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


/* ---------------- o jogo ---------------- */
int game_state;

unsigned int score, hi_score;
int round_no, games, frame_no;
int phase_no, last_result;
int opt_speed, opt_lives;
int seconds_no, total_pts;
int cursor_x, cursor_y, pcursor_x, pcursor_y;
int lives_no, done_no, matches_no;
int peeks_no, turns_no, nsym_no;
int time_left, view_left, hud_dirty;
int fire_prev, move_cool;
int sel_x, sel_y;
static int act_cool;
unsigned char pat[16];
unsigned char inv_on[6];
unsigned char inv_x[6];
unsigned char inv_y[6];
unsigned char stun_no[6];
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
{ scopy(msg_buf, s); msg_tick = 150; hud_dirty = 1; }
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
/* Shy Ladies: tabuleiro
 * n x n, damas postas pelo
 * jogador atacam linha,
 * coluna e diagonais; meta
 * por n damas sem nenhuma
 * briga (nenhuma atacando
 * outra). Cursor O/P+A/Z (ou
 * joystick), M/fogo poe ou
 * tira a dama da casa.
 * Nivel (A): 5/6/8 damas,
 * limite de toques 30/36/48.
 * Da 2a rodada, uma dama fixa
 * (valor 2) de uma solucao
 * conhecida ja vem posta.
 * Cota (B): 2/3 tabuleiros.
 * board_no[casa]=0 vazia,
 * 1 dama, 2 dama fixa
 * card_state[casa]=0 livre,
 * 1 sob ataque, 2 dama
 * timida, 3 dama em briga
 * grid[y*20+x]=0 livre,
 * 1 sob ataque, 2 dama
 * timida, 3 em briga, 4 fixa
 * pat0=tabuleiros pat1=numero
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=cursor x pat7=damas
 * pat8=faltam pat9=timidas
 * pat10=cena pat11=rodadas
 * pat12=vidas perdidas
 * pat13=limite de toques
 * pat14=faltam
 * pat15=evento 1 tabuleiro
 * 3 invalido 4 pos dama
 * 5 metade 6 timida nova
 * 7 cota 8 limite 9 tirou
 * inv0 cursor x/damas
 * inv1 timidas/toques
 * inv2 timidas/vidas
 * inv3 faltam/cota ok
 * inv4 toques/timidas
 * inv5 rodada/timidas
 * matches=tabuleiros
 * nsym=cota ore=toques total
 * ore_price=vidas perdidas
 * weight=damas timidas
 * limit=limite de toques
 * hung=toques usados
 * slot=damas postas
 * round_timer=lado n
 * budget=damas da meta (=n)
 * conflict=damas em briga
 * fixed=dama fixa posta 0/1 */
unsigned char grid[200];
int ore_no, ore_price, year_no;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int ncats_no;
int board_no[64];
int card_state[64];
int budget_no;
int conflict_no, fixed_no;
static int best_no;
static char hud_old[3][24];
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
    pair(buf, "", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " V", lives_no);
    if (hud_force || !hud_same(buf, hud_old[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_old[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
#if defined(SG6)
#define K_LIGHT  1
#define K_DARK   0
#define K_COVL   3
#define K_COVD   2
#define K_QUEEN  1
#define K_DOT    1
#define K_CUR    3
#elif defined(MONO)
#define K_LIGHT  1
#define K_DARK   0
#define K_COVL   0
#define K_COVD   1
#define K_QUEEN  1
#define K_DOT    1
#define K_CUR    0
#else
#define K_LIGHT  1
#define K_DARK   0
#define K_COVL   3
#define K_COVD   2
#define K_QUEEN  1
#define K_DOT    1
#define K_CUR    3
#endif
static int cell_idx(int x, int y)
{
    int i;
    i = y * ncats_no;
    i = i + x;
    return i;
}
static int queen_attacks(int qx, int qy, int x, int y)
{
    int dx, dy;
    if (qx == x) return 1;
    if (qy == y) return 1;
    dx = qx - x;
    if (dx < 0) dx = -dx;
    dy = qy - y;
    if (dy < 0) dy = -dy;
    if (dx == dy) return 1;
    return 0;
}
/* coluna da dama da linha y
 * numa solucao conhecida de
 * cada tabuleiro (p/ a dama
 * fixa da 2a rodada em diante) */
static int sol_col(int y)
{
    static const unsigned char s5[5] =
        {0, 2, 4, 1, 3};
    static const unsigned char s6[6] =
        {1, 3, 5, 0, 2, 4};
    static const unsigned char s8[8] =
        {0, 4, 7, 5, 2, 6, 1, 3};
    if (ncats_no <= 5) return s5[y];
    if (ncats_no <= 6) return s6[y];
    return s8[y];
}
/* recalcula card_state e
 * devolve as damas timidas
 * (sem briga); conflict_no
 * conta as damas em briga.
 * Passos simples, sem soma
 * de booleanos (sccz80) */
static int count_shy(void)
{
    int x, y, qx, qy, i, qi, cov, n, briga;
    for (y = 0; y < ncats_no; y++)
        for (x = 0; x < ncats_no; x++) {
            cov = 0;
            for (qy = 0; qy < ncats_no; qy++)
                for (qx = 0; qx < ncats_no; qx++) {
                    qi = cell_idx(qx, qy);
                    if (board_no[qi]) {
                        if (queen_attacks(qx, qy, x, y))
                            cov = 1;
                    }
                }
            i = cell_idx(x, y);
            card_state[i] = cov;
        }
    n = 0;
    conflict_no = 0;
    for (y = 0; y < ncats_no; y++)
        for (x = 0; x < ncats_no; x++) {
            i = cell_idx(x, y);
            if (board_no[i]) {
                briga = 0;
                for (qy = 0; qy < ncats_no; qy++)
                    for (qx = 0; qx < ncats_no; qx++) {
                        qi = cell_idx(qx, qy);
                        if (board_no[qi]) {
                            if (qx != x || qy != y) {
                                if (queen_attacks(qx, qy,
                                                  x, y))
                                    briga = 1;
                            }
                        }
                    }
                if (briga) {
                    card_state[i] = 3;
                    conflict_no++;
                } else {
                    card_state[i] = 2;
                    n++;
                }
            }
        }
    return n;
}
static int cell_px(void)
{
#ifdef SG6
    if (ncats_no >= 8) return 3;
    return 4;
#else
    if (ncats_no <= 5) return 18;
    if (ncats_no <= 6) return 15;
    return 11;
#endif
}
static void draw_cell(int cx, int cy)
{
    int i, queen, cov, light, x, y, cs, base, ink, gi;
    int briga;
    i = cell_idx(cx, cy);
    queen = board_no[i];
    cov = card_state[i] ? 1 : 0;
    briga = card_state[i] == 3 ? 1 : 0;
    light = (cx + cy) & 1;
    if (cov)
        base = light ? K_COVL : K_COVD;
    else
        base = light ? K_LIGHT : K_DARK;
#ifdef MONO
    if (briga) base = base ? 0 : 1;
    ink = base ? 0 : 1;
#else
    /* dama em briga fica verde;
     * timida e fixa, amarelas */
    ink = briga ? 0 : K_QUEEN;
#endif
    cs = cell_px();
#ifdef SG6
    x = (64 - ncats_no * cs) / 2 + cx * cs;
    y = 16 + cy * cs;
    fillr(x, y, cs, cs, (unsigned char)base);
    if (queen) {
        /* coroa em blocos: tres
         * pontas e base; a fixa
         * ganha filete na base */
        fillr(x, y, 1, cs - 1, (unsigned char)ink);
        fillr(x + cs / 2, y, 1, cs - 1,
              (unsigned char)ink);
        fillr(x + cs - 1, y, 1, cs - 1,
              (unsigned char)ink);
        fillr(x, y + cs - 2, cs, 1, (unsigned char)ink);
        if (queen == 2)
            fillr(x, y + cs - 1, cs, 1, K_CUR);
        else
            fillr(x, y + cs - 1, cs, 1,
                  (unsigned char)ink);
    } else if (cov) {
        fillr(x + cs / 2, y + cs / 2, 1, 1,
              (unsigned char)ink);
    }
    if (cx == cursor_x && cy == cursor_y) {
        fillr(x, y, cs, 1, K_CUR);
        fillr(x, y + cs - 1, cs, 1, K_CUR);
        fillr(x, y, 1, cs, K_CUR);
        fillr(x + cs - 1, y, 1, cs, K_CUR);
        /* cantos amarelos p/ o cursor
         * aparecer sobre casa vermelha */
        fillr(x, y, 1, 1, K_QUEEN);
        fillr(x + cs - 1, y, 1, 1, K_QUEEN);
        fillr(x, y + cs - 1, 1, 1, K_QUEEN);
        fillr(x + cs - 1, y + cs - 1, 1, 1, K_QUEEN);
    }
#else
    x = (128 - ncats_no * cs) / 2 + cx * cs;
    y = 66 + cy * cs;
    fillr(x, y, cs, cs, (unsigned char)base);
    if (queen) {
        /* coroa: tres pontas com
         * bolinha, corpo e base;
         * a fixa ganha filete */
        fillr(x + 2, y + 1, 2, 2, (unsigned char)ink);
        fillr(x + cs / 2 - 1, y + 1, 2, 2,
              (unsigned char)ink);
        fillr(x + cs - 4, y + 1, 2, 2,
              (unsigned char)ink);
        fillr(x + 2, y + 3, 2, cs / 2,
              (unsigned char)ink);
        fillr(x + cs / 2 - 1, y + 3, 2, cs / 2,
              (unsigned char)ink);
        fillr(x + cs - 4, y + 3, 2, cs / 2,
              (unsigned char)ink);
        fillr(x + 2, y + 3 + cs / 2, cs - 4,
              cs - 8 - cs / 2, (unsigned char)ink);
        fillr(x + 2, y + cs - 5, cs - 4, 3,
              (unsigned char)ink);
        if (queen == 2)
            fillr(x + 2, y + cs - 3, cs - 4, 1,
                  K_CUR);
    } else if (cov) {
        fillr(x + cs / 2 - 1, y + cs / 2 - 1, 3, 3,
              (unsigned char)ink);
    }
    if (cx == cursor_x && cy == cursor_y) {
#ifdef MONO
        ink = base ? 0 : 1;
#else
        ink = K_CUR;
#endif
        fillr(x, y, cs, 2, (unsigned char)ink);
        fillr(x, y + cs - 2, cs, 2, (unsigned char)ink);
        fillr(x, y, 2, cs, (unsigned char)ink);
        fillr(x + cs - 2, y, 2, cs, (unsigned char)ink);
        /* filete interno de outra cor:
         * cursor visivel em qualquer casa */
#ifdef MONO
        ink = base;
#else
        ink = K_QUEEN;
#endif
        fillr(x + 2, y + 2, cs - 4, 1, (unsigned char)ink);
        fillr(x + 2, y + cs - 3, cs - 4, 1,
              (unsigned char)ink);
        fillr(x + 2, y + 2, 1, cs - 4, (unsigned char)ink);
        fillr(x + cs - 3, y + 2, 1, cs - 4,
              (unsigned char)ink);
    }
#endif
    gi = cy * 20;
    gi = gi + cx;
    if (briga) grid[gi] = 3;
    else if (queen == 2) grid[gi] = 4;
    else if (queen) grid[gi] = 2;
    else if (cov) grid[gi] = 1;
    else grid[gi] = 0;
}
static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "TIMIDAS ", weight_no);
    pair(buf, "/", ncats_no);
    pair(buf, " C", conflict_no);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "DAMAS ", slot_no);
    pair(buf, "/", budget_no);
    pair(buf, " T", year_no);
    panel_line(2, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "TOQUES ", hung_no);
    pair(buf, "/", limit_no);
    panel_line(3, buf, C_TXT);
    sb_shown = weight_no * 1000 + conflict_no * 100
        + hung_no * 10 + slot_no;
}
static void draw_board(void)
{
    int x, y;
    for (y = 0; y < ncats_no; y++)
        for (x = 0; x < ncats_no; x++)
            draw_cell(x, y);
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
}
static void draw_arena(void)
{
    int i, cs, x0;
    for (i = 0; i < 200; i++) grid[i] = 0;
    cs = cell_px();
#ifdef SG6
    x0 = (64 - ncats_no * cs) / 2;
    fillr(x0 - 1, 15, ncats_no * cs + 2, 1, C_ACC);
    fillr(x0 - 1, 16 + ncats_no * cs,
          ncats_no * cs + 2, 1, C_ACC);
#else
    x0 = (128 - ncats_no * cs) / 2;
    fillr(x0 - 2, 64, ncats_no * cs + 4, 2, C_ACC);
    fillr(x0 - 2, 66 + ncats_no * cs,
          ncats_no * cs + 4, 2, C_ACC);
#endif
    draw_board();
    sb_shown = -1;
    draw_info_lines();
    panel_line(11, "O/P A/Z M DAMA", C_TXT);
    pat[10] = 1;
    hud_force = 1;
    hud_dirty = 1;
}
static void draw_field(void)
{
    clear_screen();
    draw_arena();
    hud_force = 1;
    draw_hud();
}
static void finish_game(int won)
{
    last_result = won;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(0, "TIMIDAS!", C_ACC);
    else
        panel_line(0, "BRIGA DE DAMAS!", C_ACC);
    panel_line(1, "SHY LADIES", C_TXT);
    panel_line(2, "TABULEIROS", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(3, buf, C_TXT);
        buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
        panel_line(4, buf, C_TXT);
        buf[0] = 0; pair(buf, "PLACAR ", total_pts);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(6, buf, C_ACC);
    }
    panel_line(7, "ENTER VOLTA", C_ACC);
    panel_line(8, "PREPARADO POR", C_TXT);
    panel_line(9, "MARCELO COELHO", C_TXT);
    panel_line(10, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void sync_pat(void)
{
    int faltam;
    sel_no = cursor_x;
    peeks_no = weight_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)weight_no;
    inv_y[1] = (unsigned char)hung_no;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)weight_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)hung_no;
    inv_y[4] = (unsigned char)weight_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)year_no;
    inv_y[5] = (unsigned char)weight_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)slot_no;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)weight_no;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
    sel_x = cursor_x;
    sel_y = cursor_y;
    time_left = limit_no - hung_no;
}
static void setup_round(void)
{
    int i;
    pat[11]++;
    year_no++;
    if (opt_speed == 0) {
        ncats_no = 5;
        limit_no = 30;
    } else if (opt_speed == 2) {
        ncats_no = 8;
        limit_no = 48;
    } else {
        ncats_no = 6;
        limit_no = 36;
    }
    budget_no = ncats_no;
    round_timer = ncats_no;
    for (i = 0; i < 64; i++) {
        board_no[i] = 0;
        card_state[i] = 0;
    }
    slot_no = 0;
    fixed_no = 0;
    conflict_no = 0;
    /* da 2a rodada em diante, uma
     * dama fixa de uma solucao
     * conhecida ja vem posta */
    if (year_no >= 2) {
        int fy;
        fy = year_no;
        while (fy >= ncats_no) fy -= ncats_no;
        i = cell_idx(sol_col(fy), fy);
        board_no[i] = 2;
        slot_no = 1;
        fixed_no = 1;
    }
    cursor_x = 0;
    cursor_y = 0;
    weight_no = count_shy();
    best_no = weight_no;
    hung_no = 0;
    phase_no = 1;
    view_left = 0;
    act_cool = 0;
    sb_shown = -1;
    sync_pat();
    set_msg(fixed_no ? "DAMA FIXA!" : "SEM BRIGAS!");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    for (i = 0; i < 6; i++) {
        inv_on[i] = 0;
        inv_x[i] = 0;
        inv_y[i] = 0;
        stun_no[i] = 0;
    }
    nsym_no = opt_lives ? 2 : 3;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    pcursor_x = 1;
    pcursor_y = 0;
    setup_round();
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_round_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 50;
    act_cool = 20;
    sync_pat();
    hud_dirty = 1;
}
static void lose_life(const char *msg, int ev)
{
    lives_no--;
    ore_price++;
    pat[12]++;
    pat[15] = (unsigned char)ev;
    sfx_boom();
    last_result = 0;
    set_msg(msg);
    sync_pat();
    if (lives_no <= 0)
        end_round_pending(2);
    else
        end_round_pending(1);
}
static void win_round(const char *msg)
{
    matches_no++;
    done_no++;
    pat[15] = 1;
    last_result = 1;
    total_pts += 300 + (limit_no - hung_no) * 5;
    set_msg(msg);
    sfx_ok();
    if (matches_no * 2 >= nsym_no && !pat[2]) {
        pat[2] = 1;
        if (lives_no < 9) lives_no++;
        pat[15] = 5;
        set_msg("METADE! VIDA +1");
        sfx_flag();
    }
    sync_score();
    sync_pat();
    if (matches_no >= nsym_no) {
        total_pts += 300;
        pat[15] = 7;
        sync_score();
        sfx_fanfare();
        set_msg("COTA CUMPRIDA!");
        end_round_pending(3);
    } else {
        end_round_pending(1);
    }
}
static void apply_pending(void)
{
    int p;
    p = stun_no[5];
    stun_no[5] = 0;
    if (p == 3) {
        total_pts += lives_no * 100;
        sync_score();
        finish_game(1);
    } else if (p == 2) {
        finish_game(0);
    } else {
        setup_round();
        draw_field();
    }
}
static void move_cursor(int dx, int dy)
{
    int nx, ny;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    if (nx < 0 || nx >= ncats_no
        || ny < 0 || ny >= ncats_no) {
        pat[15] = 3;
        set_msg("FIM DA GRADE!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    cursor_x = nx;
    cursor_y = ny;
    draw_cell(pcursor_x, pcursor_y);
    draw_cell(cursor_x, cursor_y);
    sync_pat();
    hud_dirty = 1;
}
static int old_cov[64];
static void toggle_queen(void)
{
    int i, x, y, total;
    i = cell_idx(cursor_x, cursor_y);
    if (board_no[i] == 2) {
        pat[15] = 3;
        set_msg("DAMA FIXA!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    if (!board_no[i] && slot_no >= budget_no) {
        pat[15] = 3;
        set_msg("SEM DAMAS!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    for (x = 0; x < 64; x++)
        old_cov[x] = card_state[x];
    if (board_no[i]) {
        board_no[i] = 0;
        slot_no--;
        pat[15] = 9;
        set_msg("DAMA RETIRADA");
    } else {
        board_no[i] = 1;
        slot_no++;
        pat[15] = 4;
        set_msg("DAMA POSTA");
    }
    hung_no++;
    turns_no++;
    ore_no++;
    weight_no = count_shy();
    /* redesenha so as casas cujo
     * estado mudou e a do cursor */
    for (y = 0; y < ncats_no; y++)
        for (x = 0; x < ncats_no; x++) {
            i = cell_idx(x, y);
            if (card_state[i] != old_cov[i])
                draw_cell(x, y);
        }
    draw_cell(cursor_x, cursor_y);
    sfx_ok();
    if (weight_no > best_no) {
        total_pts += 25 * (weight_no - best_no);
        best_no = weight_no;
        if (pat[15] == 4) {
            pat[15] = 6;
            set_msg("DAMA TIMIDA!");
        }
        sfx_flag();
        sync_score();
    }
    sync_pat();
    hud_dirty = 1;
    total = ncats_no;
    if (slot_no >= total && conflict_no == 0) {
        /* sem tirar nenhuma dama,
         * bonus de perfeicao */
        if (hung_no <= slot_no - fixed_no)
            total_pts += 100;
        win_round("SEM BRIGAS!");
        return;
    }
    if (slot_no >= total) {
        pat[15] = 10;
        set_msg("HA BRIGA!");
        sfx_bad();
        sync_pat();
        hud_dirty = 1;
    }
    if (hung_no >= limit_no) {
        lose_life("SEM TOQUES!", 8);
        return;
    }
}
static void play_frame(int input)
{
    int fire, now_sb;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (phase_no == 2) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                move_cursor(-1, 0);
                move_cool = 4;
            } else if (input & MOVE_RIGHT) {
                move_cursor(1, 0);
                move_cool = 4;
            } else if (input & MOVE_UP) {
                move_cursor(0, -1);
                move_cool = 4;
            } else if (input & MOVE_DOWN) {
                move_cursor(0, 1);
                move_cool = 4;
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (phase_no == 1 && fire && !fire_prev)
            toggle_queen();
        fire_prev = fire;
    }
    now_sb = weight_no * 1000 + conflict_no * 100
        + hung_no * 10 + slot_no;
    if (now_sb != sb_shown)
        draw_info_lines();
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
    scat(buf, opt_lives ? "2" : "3");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "SHY LADIES", C_ACC);
    panel_line(1, "DAMAS TIMIDAS", C_TXT);
    panel_line(2, "NINGUEM ATACA", C_ACC);
    panel_line(3, "O/P A/Z CURSOR", C_TXT);
    panel_line(4, "M POE/TIRA DAMA", C_ACC);
    panel_line(5, "LINHA COL DIAG", C_TXT);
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
    panel_line(1, "DAMA ATACA", C_TXT);
    panel_line(2, "LINHA COL DIAG", C_ACC);
    panel_line(3, "PONHA TODAS", C_TXT);
    panel_line(4, "SEM BRIGAS", C_ACC);
    panel_line(5, "PONTO E ATAQUE", C_TXT);
    panel_line(6, "DA 2A RODADA", C_ACC);
    panel_line(7, "UMA DAMA FIXA", C_TXT);
    panel_line(8, "DAMA TIMIDA +25", C_ACC);
    panel_line(9, "SEM TOQUES", C_TXT);
    panel_line(10, "CUSTA UMA VIDA", C_ACC);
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
    round_no = 30701;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 2;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    phase_no = 0; frame_div = 0;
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
        if (msg_tick > 0) msg_tick--;
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        if (hud_dirty && game_state == 2) draw_hud();
        frame_wait();
    }
    return 0;
}
