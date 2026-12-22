/* HIDDEN WORDS ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Lion and the Dolphin
 * nao tem edicao ZX81/TS1000
 * confirmada conhecida: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado nas buscas.
 * Substituto: Hidden Words,
 * de Ian Stewart e Robin
 * Jones, type-in ZX81 em
 * Computer Puzzles for
 * Spectrum & ZX81 (Shiva,
 * 1982), capitulo 18, p. 54;
 * o sumario da edicao confere
 * o capitulo e a pagina.
 * Slug hidden-words livre no
 * catalogo, repo e todas as
 * sequencias (variantes
 * hiddenwords e hidden words
 * conferidas; capitulos 1-15
 * do mesmo livro ja
 * convertidos sao outros
 * jogos). Pasta reservada
 * the-lion-and-the-dolphin/
 * renomeada p/ hidden-words/
 * apos confirmar destino
 * livre. Sem ROM/codigo/
 * arte/listagem copiados;
 * mecanica recriada do
 * titulo/descricao publica,
 * adaptacoes: caca-palavras
 * de animais em pt-BR sem
 * acentos; cursor O/P A/Z
 * ou joystick 1, M/fogo
 * marca o inicio e o fim da
 * palavra em linha reta
 * (horizontal, vertical ou
 * diagonal, nos dois
 * sentidos); selecao torta e
 * recusada sem gastar,
 * selecao errada gasta um
 * erro do limite; nivel (A)
 * grade 12x8/14x9/16x10 com
 * 4/5/6 palavras e limite de
 * 8/10/12 erros. Cota (B)
 * 2/3 quadros. 3 vidas,
 * metade da cota da vida
 * extra, bonus 300 da cota e
 * 100 por vida. Q inerte no
 * teclado (baixo do joystick
 * 1). ESPACO pausa
 * (ENTER/R/T), H ajuda. Quem
 * comeca escolhe controle,
 * sem misturar.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 309, ZX 81. Modo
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
         * M marca.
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
/* Hidden Words: grade de
 * letras grid[y*16+x]=letra
 * (1=A..26=Z), card_state
 * [y*16+x]=1 celula de
 * palavra achada. board_no
 * [i*4..]=x,y,dir,len da
 * palavra i (dir 0=E 1=S
 * 2=SE 3=NE). ncats=n de
 * palavras, round_timer=
 * largura, budget=altura,
 * slot/weight=achadas,
 * hung=erros, limit=limite
 * de erros, year=quadro,
 * ore=selecoes, ore_price=
 * vidas perdidas, sel_no=
 * inicio marcado.
 * pat0=quadros pat1=numero
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=cursor x pat7=cursor y
 * pat8=faltam pat9=achadas
 * pat10=cena pat11=quadros
 * pat12=vidas perdidas
 * pat13=limite de erros
 * pat14=faltam
 * pat15=evento 1 quadro
 * 3 recusado/erro 4 marcou
 * 5 metade 6 palavra achada
 * 7 cota 8 limite 9 cancelou
 * inv0 cursor inv1 achadas/
 * erros inv2 achadas/vidas
 * inv3 faltam/cota ok
 * inv4 erros/achadas
 * inv5 quadro/achadas
 * matches=quadros nsym=cota */
unsigned char grid[200];
int ore_no, ore_price, year_no;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int ncats_no;
int board_no[160];
int card_state[160];
int budget_no;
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

/* animais do caca-palavras */
static const char *pool[18] = {
    "GATO", "LEAO", "ZEBRA", "TIGRE",
    "CAVALO", "MACACO", "PATO", "SAPO",
    "LOBO", "URSO", "COBRA", "PEIXE",
    "AGUIA", "CORUJA", "BURRO", "OVELHA",
    "RAPOSA", "JACARE"
};
static int word_idx[6];
static int word_found[6];
static int sel_sx, sel_sy;
static const int dirx[4] = {1, 0, 1, 1};
static const int diry[4] = {0, 1, 1, -1};

static int gw(void) { return round_timer; }
static int gh(void) { return budget_no; }

static int get_cell(int x, int y)
{
    int v;
    v = grid[y * 16 + x];
    return v;
}
static void set_cell(int x, int y, int v)
{
    grid[y * 16 + x] = (unsigned char)v;
}
static int get_found(int x, int y)
{
    int v;
    v = card_state[y * 16 + x];
    return v;
}
static void set_found(int x, int y, int v)
{
    card_state[y * 16 + x] = v;
}

static int cell_px(int x)
{
#ifdef SG6
    return (64 - gw() * 4) / 2 + x * 4;
#else
    return (128 - gw() * 7) / 2 + x * 7;
#endif
}
static int cell_py(int y)
{
#ifdef SG6
    return 9 + (10 - gh()) / 2 * 3 + y * 3;
#else
    return 48 + (10 - gh()) * 5 + y * 10;
#endif
}

static int cc_bg, cc_ink;
static void cell_colors(int x, int y)
{
    int st;
    st = 0;
    if (get_found(x, y)) st = 1;
    if (sel_no && x == sel_sx && y == sel_sy) st = 2;
    if (x == cursor_x && y == cursor_y) st = 3;
#if defined(SG6)
    cc_bg = 4;
    if (st == 0) cc_ink = 1;
    else if (st == 1) cc_ink = 0;
    else if (st == 2) cc_ink = 2;
    else cc_ink = 3;
#elif defined(MONO)
    if (st == 0) { cc_bg = 1; cc_ink = 0; }
    else if (st == 1) { cc_bg = 0; cc_ink = 1; }
    else if (st == 2) { cc_bg = 1; cc_ink = 0; }
    else { cc_bg = 0; cc_ink = 1; }
#else
    if (st == 0) { cc_bg = 0; cc_ink = 1; }
    else if (st == 1) { cc_bg = 3; cc_ink = 1; }
    else if (st == 2) { cc_bg = 2; cc_ink = 1; }
    else { cc_bg = 1; cc_ink = 2; }
#endif
}

static void draw_cell(int x, int y)
{
    int px, py, v;
    char buf[2];
    px = cell_px(x);
    py = cell_py(y);
    cell_colors(x, y);
    v = get_cell(x, y);
    buf[0] = (char)('A' + v - 1);
    buf[1] = 0;
#ifdef SG6
    fillr(px, py, 4, 3, (unsigned char)cc_bg);
    mini_text(px, py, buf, (unsigned char)cc_ink);
    if (cc_ink == 2 || cc_ink == 3)
        fillr(px, py + 2, 4, 1,
              (unsigned char)cc_ink);
#else
    fillr(px, py, 6, 9, (unsigned char)cc_bg);
    draw_text_xy(px + 2, py + 2, buf,
                 (unsigned char)cc_ink, 1);
#endif
}

static int sb_shown;
#ifdef SG6
/* letras de bloco empacotadas (passo 3):
 * a lista de palavras nao cabe em 16 */
static void sg_packed(int y, const char *s,
                      unsigned char c)
{
    int x, r, col;
    rect_el(0, y, 64, 3, C_BG);
    x = (64 - slen(s) * 3) / 2;
    if (x < 0) x = 0;
    for (; *s; s++) {
        unsigned int g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 2; col++)
                if (((g >> (12 - r * 6)) & 7) &
                    (col ? 1 : 4))
                    sg_plot_el(x + col, y + r, c);
        x += 3;
    }
}
#endif
static void info_line(int which, const char *s)
{
#ifdef SG6
    sg_packed(which ? 6 : 3, s, C_ACC);
#else
    rect(0, which ? 24 : 16, 128, 8, C_BG);
    draw_text_xy((128 - slen(s) * 4) / 2,
                 which ? 25 : 17, s, C_ACC, 1);
#endif
}
static void draw_info_lines(void)
{
    char buf[24];
    int i, half;
    half = (ncats_no + 1) / 2;
    buf[0] = 0;
    for (i = 0; i < half; i++) {
        if (i) scat(buf, " ");
        if (word_found[i]) scat(buf, "+");
        scat(buf, pool[word_idx[i]]);
    }
    info_line(0, buf);
    buf[0] = 0;
    for (i = half; i < ncats_no; i++) {
        if (i > half) scat(buf, " ");
        if (word_found[i]) scat(buf, "+");
        scat(buf, pool[word_idx[i]]);
    }
    info_line(1, buf);
    buf[0] = 0;
    pair(buf, "ERRO ", hung_no);
    pair(buf, "/", limit_no);
    scat(buf, " M MARCA");
    panel_line(11, buf, C_TXT);
    sb_shown = slot_no * 100 + hung_no;
}

static void draw_board(void)
{
    int x, y;
    for (y = 0; y < gh(); y++)
        for (x = 0; x < gw(); x++)
            draw_cell(x, y);
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
}

static void draw_arena(void)
{
#ifdef SG6
    fillr(2, 41, 60, 1, C_TXT);
#else
    fillr(4, 150, 120, 4, C_TXT);
    fillr(10, 156, 3, 3, C_ACC);
    fillr(60, 156, 3, 3, C_ACC);
    fillr(108, 156, 3, 3, C_ACC);
#endif
    draw_board();
    sb_shown = -1;
    draw_info_lines();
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
        panel_line(0, "QUADROS LIMPOS!", C_ACC);
    else
        panel_line(0, "PALAVRAS FUGIRAM", C_ACC);
    panel_line(1, "HIDDEN WORDS", C_TXT);
    panel_line(2, "QUADROS", C_TXT);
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
    peeks_no = slot_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)slot_no;
    inv_y[1] = (unsigned char)hung_no;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)slot_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)hung_no;
    inv_y[4] = (unsigned char)slot_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)year_no;
    inv_y[5] = (unsigned char)slot_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)cursor_y;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)slot_no;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
    sel_x = sel_no ? sel_sx : cursor_x;
    sel_y = sel_no ? sel_sy : cursor_y;
    time_left = limit_no - hung_no;
}

static int try_place(int wi, int x, int y, int d, int len)
{
    int i, cx, cy, dx, dy, v;
    const char *w;
    w = pool[word_idx[wi]];
    dx = dirx[d];
    dy = diry[d];
    cx = x + dx * (len - 1);
    cy = y + dy * (len - 1);
    if (cx < 0 || cx >= gw() || cy < 0 || cy >= gh())
        return 0;
    for (i = 0; i < len; i++) {
        v = get_cell(x + dx * i, y + dy * i);
        if (v != 0 && v != w[i] - 'A' + 1)
            return 0;
    }
    for (i = 0; i < len; i++)
        set_cell(x + dx * i, y + dy * i,
                 w[i] - 'A' + 1);
    board_no[wi * 4] = x;
    board_no[wi * 4 + 1] = y;
    board_no[wi * 4 + 2] = d;
    board_no[wi * 4 + 3] = len;
    return 1;
}

static void place_word(int wi)
{
    int len, t, d, x, y;
    len = slen(pool[word_idx[wi]]);
    for (t = 0; t < 300; t++) {
        d = rnd(4);
        x = rnd(gw());
        y = rnd(gh());
        if (try_place(wi, x, y, d, len))
            return;
    }
    for (d = 0; d < 4; d++)
        for (y = 0; y < gh(); y++)
            for (x = 0; x < gw(); x++)
                if (try_place(wi, x, y, d, len))
                    return;
}

static void setup_round(void)
{
    int i, x, y, off, v;
    pat[11]++;
    year_no++;
    if (opt_speed == 0) {
        round_timer = 12; budget_no = 8;
        ncats_no = 4; limit_no = 8;
    } else if (opt_speed == 2) {
        round_timer = 16; budget_no = 10;
        ncats_no = 6; limit_no = 12;
    } else {
        round_timer = 14; budget_no = 9;
        ncats_no = 5; limit_no = 10;
    }
    for (i = 0; i < 200; i++) grid[i] = 0;
    for (i = 0; i < 160; i++) {
        board_no[i] = 0;
        card_state[i] = 0;
    }
    off = rnd(18);
    for (i = 0; i < ncats_no; i++) {
        word_idx[i] = (off + i) % 18;
        word_found[i] = 0;
    }
    for (i = 0; i < ncats_no; i++)
        place_word(i);
    for (y = 0; y < gh(); y++)
        for (x = 0; x < gw(); x++)
            if (get_cell(x, y) == 0) {
                if (rnd(3) == 0) {
                    v = "AEIOU"[rnd(5)] - 'A' + 1;
                } else {
                    v = rnd(26) + 1;
                }
                set_cell(x, y, v);
            }
    slot_no = 0;
    weight_no = 0;
    cursor_x = 0;
    cursor_y = 0;
    sel_no = 0;
    sel_sx = 0;
    sel_sy = 0;
    best_no = 0;
    hung_no = 0;
    phase_no = 1;
    view_left = 0;
    act_cool = 0;
    sb_shown = -1;
    sync_pat();
    set_msg("ACHE AS PALAVRAS");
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
    pcursor_x = 0;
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
    total_pts += 300 + (limit_no - hung_no) * 10;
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
    int nx, ny, ox, oy;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    if (nx < 0 || nx >= gw() || ny < 0 || ny >= gh()) {
        pat[15] = 3;
        set_msg("FIM DO QUADRO!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    ox = cursor_x;
    oy = cursor_y;
    cursor_x = nx;
    cursor_y = ny;
    draw_cell(ox, oy);
    draw_cell(nx, ny);
    pcursor_x = nx;
    pcursor_y = ny;
    sync_pat();
    hud_dirty = 1;
}

static void refuse(const char *msg)
{
    pat[15] = 3;
    set_msg(msg);
    sfx_bad();
    hud_dirty = 1;
}

static void after_touch(void)
{
    sync_pat();
    hud_dirty = 1;
    if (slot_no >= ncats_no) {
        win_round("QUADRO LIMPO!");
        return;
    }
    if (hung_no >= limit_no) {
        lose_life("SEM ERROS!", 8);
        return;
    }
}

static int word_matches(int wi, const char *s, int len)
{
    const char *w;
    int i, wl, ok;
    w = pool[word_idx[wi]];
    wl = slen(w);
    if (wl != len) return 0;
    ok = 1;
    for (i = 0; i < len; i++)
        if (s[i] != w[i]) ok = 0;
    if (ok) return 1;
    ok = 1;
    for (i = 0; i < len; i++)
        if (s[i] != w[len - 1 - i]) ok = 0;
    return ok;
}

static void mark_press(void)
{
    int dx, dy, adx, ady, len, sx, sy, i, wi, v;
    char s[17];
    if (!sel_no) {
        sel_no = 1;
        sel_sx = cursor_x;
        sel_sy = cursor_y;
        pat[15] = 4;
        set_msg("MARQUE O FIM");
        sfx_flag();
        draw_cell(cursor_x, cursor_y);
        sync_pat();
        hud_dirty = 1;
        return;
    }
    if (cursor_x == sel_sx && cursor_y == sel_sy) {
        sel_no = 0;
        pat[15] = 9;
        set_msg("MARCA CANCELADA");
        sfx_ok();
        draw_cell(cursor_x, cursor_y);
        sync_pat();
        hud_dirty = 1;
        return;
    }
    dx = cursor_x - sel_sx;
    dy = cursor_y - sel_sy;
    adx = dx < 0 ? -dx : dx;
    ady = dy < 0 ? -dy : dy;
    if (adx != 0 && ady != 0 && adx != ady) {
        refuse("LINHA RETA!");
        return;
    }
    len = adx > ady ? adx + 1 : ady + 1;
    sx = dx > 0 ? 1 : (dx < 0 ? -1 : 0);
    sy = dy > 0 ? 1 : (dy < 0 ? -1 : 0);
    for (i = 0; i < len; i++) {
        v = get_cell(sel_sx + sx * i, sel_sy + sy * i);
        s[i] = (char)('A' + v - 1);
    }
    s[len] = 0;
    ore_no++;
    turns_no++;
    wi = -1;
    for (i = 0; i < ncats_no; i++)
        if (!word_found[i] && word_matches(i, s, len))
            wi = i;
    sel_no = 0;
    if (wi < 0) {
        hung_no++;
        draw_cell(sel_sx, sel_sy);
        draw_cell(cursor_x, cursor_y);
        refuse("NAO E PALAVRA!");
        after_touch();
        return;
    }
    word_found[wi] = 1;
    slot_no++;
    weight_no = slot_no;
    for (i = 0; i < len; i++) {
        set_found(sel_sx + sx * i, sel_sy + sy * i, 1);
    }
    for (i = 0; i < len; i++)
        draw_cell(sel_sx + sx * i, sel_sy + sy * i);
    draw_cell(cursor_x, cursor_y);
    pat[15] = 6;
    total_pts += 20 * len + 50;
    if (slot_no > best_no) best_no = slot_no;
    set_msg("PALAVRA ACHADA!");
    sfx_ok();
    sync_score();
    after_touch();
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
            mark_press();
        fire_prev = fire;
    }
    now_sb = slot_no * 100 + hung_no;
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
    panel_line(0, "HIDDEN", C_ACC);
    panel_line(1, "WORDS", C_TXT);
    panel_line(2, "CACA PALAVRAS", C_ACC);
    panel_line(3, "DE ANIMAIS", C_TXT);
    panel_line(4, "O/P A/Z MOVE", C_ACC);
    panel_line(5, "M MARCA PALAVRA", C_TXT);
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
    panel_line(1, "ACHE OS ANIMAIS", C_TXT);
    panel_line(2, "ESCONDIDOS NA", C_ACC);
    panel_line(3, "GRADE DE LETRAS", C_TXT);
    panel_line(4, "M MARCA INICIO", C_ACC);
    panel_line(5, "E DEPOIS O FIM", C_TXT);
    panel_line(6, "RETA OU DIAGONAL", C_ACC);
    panel_line(7, "VALE AO CONTRARIO", C_TXT);
    panel_line(8, "ERRO GASTA LIMITE", C_ACC);
    panel_line(9, "TORTO NAO GASTA", C_TXT);
    panel_line(10, "SEM ERROS VIDA -1", C_ACC);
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
    round_no = 30901;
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
