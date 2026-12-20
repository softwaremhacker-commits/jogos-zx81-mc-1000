/* SEVENTH HEAVEN ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Deer and the Lion nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado. (O primeiro
 * substituto cogitado, Dodge
 * City, foi abandonado: outro
 * conversor da mesma
 * sequencia ja o ocupava.)
 * Substituto: Seventh Heaven,
 * listagem ZX81 de Tim
 * Hartnell em Getting
 * Acquainted With Your ZX81
 * (Creative Computing Press,
 * 1982; copyright UK 1981),
 * pp. 79-80, secao Random
 * Numbers: Under and Over 7,
 * banca inicial 30, aposta
 * de 1 a 6 em soma menor
 * que 7, igual a 7 ou maior
 * que 7; menor/maior pagam
 * o valor da aposta e o 7
 * paga 4 vezes a aposta
 * (5 por 1). O corpo do
 * livro confere titulo e
 * mecanica.
 * Slug seventh-heaven livre
 * no catalogo, repo e todas
 * sequencias (com/sem hifen,
 * titulo e fonte conferidos).
 * Pasta reservada the-deer-
 * and-the-lion/ renomeada
 * apos confirmar destino
 * livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada da descricao
 * publica, com adaptacoes
 * declaradas: os dois dados
 * giram e o jogador trava
 * cada um com M/fogo (o
 * segundo mais rapido e ao
 * contrario), aposta 0 passa
 * a mao, cada mesa tem meta
 * de fichas (60/72/84 por
 * nivel) e limite de maos
 * (12/10/8); mesa perdida
 * (banca zero ou maos
 * acabadas) custa vida.
 * Cota B de 2 ou 3 mesas,
 * 3 vidas, metade da cota
 * da vida extra, bonus 300
 * da cota e 100 por vida.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H
 * ajuda. Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 300, ZX 81. Modo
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
/* CG6: fundo azul, mesa
 * verde, dados amarelos,
 * fichas vermelhas */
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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
        /* teclado: O/P aposta
         * +-1, A/Z +-5, M vai.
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
static char msg_buf[20];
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
/* Seventh Heaven: apostar
 * de 1 a 6 fichas que a soma
 * de dois dados fica menor
 * que 7, igual a 7 ou maior
 * que 7. Menor/maior pagam
 * a aposta, o 7 paga 4x a
 * aposta, erro perde a
 * aposta (como no livro,
 * banca inicial 30).
 * Adaptacoes declaradas:
 * dados girando travados
 * com M/fogo (segundo mais
 * rapido e ao contrario),
 * aposta 0 passa a mao,
 * mesas com meta (60/72/84)
 * e limite de maos (12/10/8)
 * por nivel; mesa perdida
 * custa vida. Cota B de 2
 * ou 3 mesas, 3 vidas,
 * metade da cota da vida
 * extra, bonus 300 da cota
 * e 100 por vida. Q inerte
 * no teclado (baixo do
 * joystick 1). ESPACO pausa
 * (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * grid 20x10: 0 fundo,
 * 1 mesa, 2 dado parado,
 * 3 lampada, 5 medidor
 * aceso, 6 medidor apagado,
 * 7 borda, 9 explosao,
 * 11 dado 1, 12 dado 2,
 * 13 ficha, 14 dado girando,
 * 15 X, 16 cadeira,
 * 17 planta, 18 ficha da
 * aposta, 19 marcador,
 * 20 zona escolhida.
 * pat0=mesas pat1=mesa atual
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=aposta pat7=categoria
 * pat8=faltam pat9=maos
 * pat10=cena pat11=mesas ini
 * pat12=vidas perdidas
 * pat13=meta pat14=faltam
 * pat15=evento 1 mesa
 * 2 perdeu 3 tempo 4 aviso
 * 5 metade 6 acertou 7 cota
 * 8 vida perdida 9 passou
 * inv0 aposta/categoria
 * inv1 categoria/banca
 * inv2 vidas/banca
 * inv3 faltam/cota ok
 * inv4 mesas/maos
 * inv5 nivel/categoria
 * matches=mesas nsym=cota
 * ore=mesas
 * ore_price=vidas perdidas
 * slot=aposta
 * bomb_x=banca bomb_y=tempo
 * hung=maos q_off=erros
 * ex=sequencia de acertos
 * q_entry=categoria
 * q_correct=acertou(0/1)
 * q_pic=aposta q_cat=ganho
 * q_step=girando
 * slot_item0/1/2=categoria/
 * aposta/dado girando
 * slot_item3/4/5=banca/
 * meta/aviso
 * slot_item6/7/8=banca/
 * tempo/meta
 * stock0/1/2=dado1/dado2/
 * ganho da mao
 */
unsigned char grid[200];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int ex, row_y;
static int bomb_on, bomb_x, bomb_y;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_state, spar_x, spar_timer, spar_target;
int stock_no[3];
int slot_item[9];
static int q_entry, q_pic, q_correct, q_off;
static int q_step, q_cat;
static int opt_dirty;
static int bank_v, meta_v, bet_v, between_k;
static int num_a, num_b, num_c, mao_in;
static int maos_max, spin_div, spin_tick;
static int last_gain, anim_state;
static int rounds_left, rounds_max;
static char hud_old[3][20];
static int hud_force;
static int hud_same(const char *a, const char *b)
{
    int i;
    for (i = 0; i < 20; i++) {
        if (a[i] != b[i]) return 0;
        if (a[i] == 0) return 1;
    }
    return 1;
}
static void panel_pair(int row, const char *label,
                       int v, unsigned char c)
{
    char buf[20];
    buf[0] = 0;
    pair(buf, label, v);
    panel_line(row, buf, c);
}
static void msg_pair(const char *label, int v)
{
    char buf[20];
    buf[0] = 0;
    pair(buf, label, v);
    set_msg(buf);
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
#ifdef SG6
        text_at(34, msg_buf, C_TXT);
#else
        panel_line(10, msg_buf, C_TXT);
#endif
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static unsigned char cell_color(int code)
{
#ifdef MONO
    if (code == 0) return 1;
    return 0;
#else
    static const unsigned char tab[21] = {
#ifdef SG6
        4,0,1,1,2,3,2,0,2,3,2,
        1,1,3,3,3,0,0,3,3,1
#else
        2,0,1,1,1,3,1,3,2,3,2,
        1,1,3,3,3,3,0,3,3,1
#endif
    };
    unsigned char v;
    v = tab[code];
    return v;
#endif
}
static void draw_cell(int col, int row)
{
    int code, x, y, idx;
    unsigned char cc;
    idx = row * 20;
    idx += col;
    code = grid[idx];
    cc = cell_color(code);
#ifdef SG6
    x = 2 + col * 3;
    y = 11 + row;
    fillr(x, y, 3, 1, C_BG);
    if (code != 0) {
        fillr(x, y, 3, 1, cc);
    }
#else
    x = 4 + col * 6;
    y = 48 + row * 8;
    fillr(x, y, 6, 8, C_BG);
    if (code == 1) {
        /* mesa */
        fillr(x, y, 6, 8, cc);
    } else if (code == 2) {
        /* dado parado */
        fillr(x, y, 6, 8, cc);
        fillr(x + 1, y + 1, 4, 6, C_BG);
    } else if (code == 3) {
        /* lampada */
        fillr(x + 1, y + 1, 4, 5, cc);
        fillr(x + 2, y, 2, 8, cc);
        fillr(x, y + 3, 6, 2, cc);
    } else if (code == 5) {
        fillr(x, y, 6, 7, cc);
    } else if (code == 6) {
        fillr(x, y, 6, 7, cc);
        fillr(x + 1, y + 1, 4, 5, C_BG);
    } else if (code == 7) {
        /* borda da mesa */
        fillr(x, y + 3, 6, 2, cc);
    } else if (code == 9) {
        fillr(x, y, 6, 8, cc);
        fillr(x + 2, y + 2, 2, 4, C_TXT);
    } else if (code == 11 || code == 12) {
        /* dado 1/2: pontos */
        fillr(x, y, 6, 8, cc);
        fillr(x + 2, y + 2, 2, 4, C_ACC);
        if (code == 11)
            fillr(x + 1, y + 1, 1, 2, C_ACC);
        else
            fillr(x + 4, y + 5, 1, 2, C_ACC);
    } else if (code == 13 || code == 18) {
        /* ficha */
        fillr(x + 1, y + 2, 4, 4, cc);
        fillr(x + 2, y + 3, 2, 2, C_TXT);
    } else if (code == 14) {
        /* numero girando */
        fillr(x, y, 6, 8, cc);
        fillr(x + 1, y + 1, 4, 6, C_TXT);
        fillr(x + 2, y + 3, 2, 2, cc);
    } else if (code == 15) {
        fillr(x, y + 1, 2, 2, cc);
        fillr(x + 4, y + 1, 2, 2, cc);
        fillr(x + 2, y + 3, 2, 2, cc);
        fillr(x, y + 5, 2, 2, cc);
        fillr(x + 4, y + 5, 2, 2, cc);
    } else if (code == 16) {
        /* cadeira */
        fillr(x + 2, y, 2, 8, cc);
        fillr(x, y + 4, 6, 2, cc);
    } else if (code == 17) {
        /* planta */
        fillr(x, y + 2, 6, 4, cc);
        fillr(x + 1, y, 4, 8, cc);
    } else if (code == 19) {
        fillr(x + 2, y, 2, 8, cc);
        fillr(x, y + 2, 6, 2, cc);
    } else if (code == 20) {
        fillr(x, y + 2, 6, 4, cc);
    } else if (code != 0) {
        fillr(x, y, 6, 8, cc);
    }
#endif
}
static void set_cell(int col, int row, int code)
{
    int idx;
    idx = row * 20;
    idx += col;
    grid[idx] = (unsigned char)code;
}
static int disp_v0(void);
static void build_grid(void)
{
    int i, c, r, code, bars, n;
    for (i = 0; i < 200; i++) grid[i] = 0;
    /* medidores laterais: esquerda
     * banca/meta, direita maos */
    bars = 0;
    if (meta_v > 0) bars = bank_v * 5 / meta_v;
    if (bars < 0) bars = 0;
    if (bars > 5) bars = 5;
    for (r = 0; r < 5; r++) {
        code = (4 - r) < bars ? 5 : 6;
        set_cell(0, r, code);
        set_cell(1, r, code);
    }
    bars = maos_max - mao_in + 1;
    if (bars > 5) bars = 5;
    if (bars < 0) bars = 0;
    for (r = 0; r < 5; r++) {
        code = (4 - r) < bars ? 5 : 6;
        set_cell(18, r, code);
        set_cell(19, r, code);
    }
    /* lampadas e dados 1 e 2 */
    set_cell(9, 0, 3);
    set_cell(10, 0, 3);
    set_cell(4, 1, 11);
    set_cell(5, 1, 11);
    set_cell(4, 2, 11);
    set_cell(5, 2, 11);
    set_cell(14, 1, 12);
    set_cell(15, 1, 12);
    set_cell(14, 2, 12);
    set_cell(15, 2, 12);
    /* altar do 7 no meio */
    code = anim_state == 1 || anim_state == 3
        ? 14 : 3;
    if (q_correct && anim_state == 2) code = 14;
    set_cell(9, 1, code);
    set_cell(10, 1, code);
    set_cell(9, 2, code);
    set_cell(10, 2, code);
    /* escala das somas 2 a 12:
     * zona escolhida acesa */
    for (i = 0; i < 11; i++) {
        int zone;
        zone = i + 2 < 7 ? 0 : i + 2 == 7 ? 1 : 2;
        code = zone == between_k ? 20 : 6;
        if (anim_state == 2
            && num_a + num_b == i + 2)
            code = 19;
        set_cell(4 + i, 3, code);
    }
    set_cell(2, 3, 15);
    set_cell(17, 3, 15);
    /* barra de tempo */
    bars = 0;
    if (rounds_max > 0)
        bars = rounds_left * 18 / rounds_max;
    if (bars < 0) bars = 0;
    if (bars > 18) bars = 18;
    for (c = 1; c <= 18; c++)
        set_cell(c, 4, c <= bars ? 5 : 6);
    /* fichas da banca */
    n = bank_v;
    if (n > 18) n = 18;
    if (n < 0) n = 0;
    for (i = 0; i < n; i++)
        set_cell(1 + i, 5, 13);
    /* borda da mesa, plantas */
    for (c = 0; c < 20; c++)
        set_cell(c, 6, 7);
    set_cell(0, 5, 17);
    set_cell(19, 5, 17);
    set_cell(0, 6, 16);
    set_cell(19, 6, 16);
    /* barra da meta e marcador
     * da banca inicial 30 */
    bars = 0;
    if (meta_v > 0) bars = bank_v * 18 / meta_v;
    if (bars > 18) bars = 18;
    if (bars < 0) bars = 0;
    for (c = 1; c <= bars; c++)
        set_cell(c, 7, 20);
    c = 1;
    if (meta_v > 0) c = 1 + 30 * 18 / meta_v;
    if (c > 19) c = 19;
    set_cell(c, 7, 19);
    /* fichas da aposta */
    n = bet_v;
    if (n > 18) n = 18;
    if (n < 0) n = 0;
    for (i = 0; i < n; i++)
        set_cell(1 + i, 8, 18);
    for (c = 0; c < 20; c++)
        set_cell(c, 9, 1);
    if (boom_left > 0)
        set_cell(boom_x, boom_y, 9);
}
static void draw_options(void)
{
    int i, col, row;
    char buf[16];
#ifdef SG6
    rect_el(0, 22, 64, 5, C_BG);
    rect_el(0, 28, 64, 5, C_BG);
#else
    rect(0, 130, 128, 14, C_BG);
    rect(0, 144, 128, 14, C_BG);
#endif
    for (i = 0; i < 4; i++) {
        col = i % 2;
        row = i / 2;
        buf[0] = 0;
        if (i == 0) {
            scat(buf, "D1 ");
            pair(buf, "", anim_state == 1
                 ? num_c : num_a);
        } else if (i == 1) {
            scat(buf, "D2 ");
            pair(buf, "", anim_state == 3
                 ? num_c : num_b);
        } else if (i == 2) {
            scat(buf, "APOSTA");
            pair(buf, "", bet_v);
        } else if (anim_state == 2) {
            scat(buf, "SOMA ");
            pair(buf, "", num_a + num_b);
        } else if (between_k == 0) {
            scat(buf, "MENOR7");
        } else if (between_k == 1) {
            scat(buf, "SETE4X");
        } else {
            scat(buf, "MAIOR7");
        }
#ifdef SG6
        draw_text_xy(1 + col * 32, 22 + row * 6, buf,
                     i == 2 ? C_ACC : C_TXT, 1);
#else
        draw_text_xy(2 + col * 64, 132 + row * 14,
                     buf, i == 2 ? C_ACC : C_TXT, 2);
#endif
    }
    opt_dirty = 0;
}
static int sb_shown;
static int info_key(void)
{
    return bank_v + bet_v * 100
        + matches_no * 10000 + opt_speed * 100000
        + bomb_on * 1000000 + mao_in * 1000
        + between_k * 10000000;
}
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "MESA");
    pair(buf, "", year_no);
    pair(buf, "/", nsym_no);
    pair(buf, " MAO", mao_in);
    pair(buf, "/", maos_max);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    if (bomb_on && rounds_left <= 5) {
        scat(buf, "TEMPO BAIXO");
    } else if (bomb_on) {
        scat(buf, "BANCA BAIXA");
    } else {
        scat(buf, "META");
        pair(buf, "", meta_v);
        if (between_k == 0) scat(buf, " <7");
        else if (between_k == 1) scat(buf, " =7");
        else scat(buf, " >7");
    }
    panel_line(2, buf, C_ACC);
    sb_shown = info_key();
}
static void draw_entities(void)
{
    int i, col, row, key;
    build_grid();
    for (i = 0; i < 200; i++) {
        if (prev_grid[i] != grid[i]) {
            col = i;
            row = 0;
            while (col >= 20) { col -= 20; row++; }
            draw_cell(col, row);
            prev_grid[i] = grid[i];
        }
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    key = info_key();
    if (sb_shown != key) {
        draw_info_lines();
        opt_dirty = 1;
    }
    if (opt_dirty)
        draw_options();
}
static void draw_arena(void)
{
    int i, col, row;
#ifdef SG6
    fillr(0, 21, 64, 1, C_TXT);
#else
    fillr(2, 46, 124, 2, C_TXT);
    fillr(2, 128, 124, 2, C_TXT);
#endif
    build_grid();
    for (i = 0; i < 200; i++) {
        col = i;
        row = 0;
        while (col >= 20) { col -= 20; row++; }
        draw_cell(col, row);
        prev_grid[i] = grid[i];
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    draw_info_lines();
    draw_options();
#ifdef SG6
    text_at(38, "O/P CAT A/Z AP", C_TXT);
#else
    panel_line(11, "O/P CAT A/Z AP", C_TXT);
#endif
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
static void draw_credit(int row);
static void finish_game(int won)
{
    last_result = won;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "COTA CUMPRIDA!", C_ACC);
    else
        panel_line(1, "SEM VIDAS!", C_ACC);
    panel_line(2, "SEVENTH HEAVEN", C_TXT);
    {
        char buf[24];
        buf[0] = 0; scat(buf, "MESAS ");
        pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
        panel_pair(5, "MAOS ", hung_no, C_TXT);
        panel_pair(6, "PLACAR ", total_pts, C_TXT);
        panel_pair(7, "RECORD ", (int)hi_score,
                   C_ACC);
    }
    panel_line(8, "ENTER VOLTA", C_ACC);
    draw_credit(9);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void sync_pat(void)
{
    int faltam, i;
    q_entry = between_k;
    q_pic = bet_v;
    q_cat = last_gain;
    q_step = anim_state == 1 || anim_state == 3
        ? 1 : 0;
    round_timer = rounds_left;
    cursor_x = bet_v;
    cursor_y = between_k;
    slot_no = bet_v;
    bomb_x = bank_v;
    bomb_y = rounds_left;
    row_y = mao_in;
    stock_no[0] = num_a;
    stock_no[1] = num_b;
    stock_no[2] = last_gain;
    for (i = 0; i < 6; i++) inv_on[i] = 1;
    inv_x[0] = (unsigned char)bet_v;
    inv_y[0] = (unsigned char)between_k;
    inv_x[1] = (unsigned char)between_k;
    inv_y[1] = (unsigned char)bank_v;
    inv_x[2] = (unsigned char)lives_no;
    inv_y[2] = (unsigned char)bank_v;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_x[4] = (unsigned char)matches_no;
    inv_y[4] = (unsigned char)hung_no;
    inv_x[5] = (unsigned char)opt_speed;
    inv_y[5] = (unsigned char)between_k;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)bet_v;
    pat[7] = (unsigned char)between_k;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)hung_no;
    pat[13] = (unsigned char)meta_v;
    pat[14] = (unsigned char)faltam;
    slot_item[0] = between_k;
    slot_item[1] = bet_v;
    slot_item[2] = num_c;
    slot_item[3] = bank_v;
    slot_item[4] = meta_v;
    slot_item[5] = bomb_on;
    spar_state = anim_state;
    spar_x = num_a;
    spar_target = num_b;
    slot_item[6] = bank_v;
    slot_item[7] = rounds_left;
    slot_item[8] = meta_v;
}
static int disp_v0(void)
{
    int v;
    v = stock_no[0];
    return v;
}
static void new_mao(void)
{
    num_a = 1 + rnd(6);
    num_b = 1 + rnd(6);
    between_k = 1;
    bet_v = 1;
    if (bank_v < 1) bet_v = 0;
    num_c = num_a;
    rounds_left = rounds_max;
    anim_state = 0;
    spin_tick = 0;
    last_gain = 0;
    q_correct = 0;
    bomb_on = bank_v <= 6 ? 1 : 0;
    sync_pat();
    set_msg("APOSTE!");
    opt_dirty = 1;
    hud_dirty = 1;
}
static void setup_round(int fresh)
{
    pat[11]++;
    if (opt_speed == 0) {
        meta_v = 60;
        maos_max = 12;
        rounds_max = 30;
        spin_div = 6;
    } else if (opt_speed == 2) {
        meta_v = 84;
        maos_max = 8;
        rounds_max = 20;
        spin_div = 3;
    } else {
        meta_v = 72;
        maos_max = 10;
        rounds_max = 25;
        spin_div = 4;
    }
    limit_no = meta_v;
    if (fresh)
        year_no = 1;
    bank_v = 30;
    mao_in = 1;
    boom_left = 0;
    act_cool = 0;
    sb_shown = -1;
    opt_dirty = 1;
    new_mao();
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    nsym_no = opt_lives ? 2 : 3;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    lives_no = 3;
    total_pts = 0;
    year_no = 0;
    hung_no = 0;
    q_off = 0;
    ex = 0;
    setup_round(1);
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 20;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 36;
    act_cool = 20;
    sync_pat();
    hud_dirty = 1;
}
static void end_mao(void)
{
    int mesa_pts;
    anim_state = 2;
    bomb_on = bank_v <= 6 ? 1 : 0;
    if (bomb_on && pat[15] == 6)
        pat[15] = 4;
    sync_score();
    sync_pat();
    opt_dirty = 1;
    hud_dirty = 1;
    if (bank_v >= meta_v) {
        /* mesa vencida */
        matches_no++;
        done_no++;
        ore_no++;
        turns_no++;
        mesa_pts = 150 + bank_v;
        total_pts += mesa_pts;
        last_gain += mesa_pts;
        year_no = matches_no + 1;
        if (year_no > nsym_no) year_no = nsym_no;
        pat[15] = 1;
        msg_pair("MESA! +", mesa_pts);
        sfx_flag();
        if (matches_no * 2 >= nsym_no && !pat[2]) {
            pat[2] = 1;
            if (lives_no < 9) lives_no++;
            pat[15] = 5;
            set_msg("METADE VIDA+1");
        }
        sync_score();
        if (matches_no >= nsym_no) {
            total_pts += 300;
            pat[15] = 7;
            sync_score();
            sfx_fanfare();
            set_msg("COTA CUMPRIDA!");
            sync_pat();
            end_pending(3);
        } else {
            sync_pat();
            end_pending(1);
        }
    } else if (bank_v <= 0 || mao_in >= maos_max) {
        /* mesa perdida custa vida */
        lives_no--;
        ore_price++;
        pat[12]++;
        pat[15] = 8;
        boom_x = 10;
        boom_y = 2;
        boom_left = 36;
        set_msg("MESA PERDIDA");
        sfx_boom();
        sync_pat();
        if (lives_no <= 0)
            end_pending(2);
        else
            end_pending(1);
    } else {
        mao_in++;
        end_pending(4);
    }
    opt_dirty = 1;
    hud_dirty = 1;
}
static void settle_spin(void)
{
    int pts, total, zone;
    hung_no++;
    total = num_a + num_b;
    zone = total < 7 ? 0 : total == 7 ? 1 : 2;
    if (zone == between_k) {
        q_correct = 1;
        ex++;
        last_gain = between_k == 1
            ? bet_v * 4 : bet_v;
        bank_v += last_gain;
        pts = 50 + bet_v * 5 + ex * 10;
        if (between_k == 1) pts += 100;
        total_pts += pts;
        pat[15] = 6;
        msg_pair("ACERTOU! +", last_gain);
        sfx_fanfare();
    } else {
        q_correct = 0;
        ex = 0;
        q_off++;
        last_gain = -bet_v;
        bank_v -= bet_v;
        if (bank_v < 0) bank_v = 0;
        pat[15] = 2;
        msg_pair("ERROU! -", bet_v);
        sfx_bad();
        boom_x = 10;
        boom_y = 2;
        boom_left = 36;
    }
    end_mao();
}
static void settle_pass(int timeout)
{
    hung_no++;
    ex = 0;
    q_correct = 0;
    last_gain = 0;
    if (timeout) {
        pat[15] = 3;
        set_msg("TEMPO PASSOU");
    } else {
        pat[15] = 9;
        set_msg("PASSOU");
    }
    sfx_ok();
    end_mao();
}
static void spin_start(void)
{
    anim_state = 1;
    spin_tick = 0;
    pat[15] = 0;
    set_msg("TRAVE DADO 1!");
    sfx_flag();
    sync_pat();
    opt_dirty = 1;
    hud_dirty = 1;
}
static void move_choice(int dx, int dy)
{
    between_k += dx;
    if (between_k < 0) between_k = 0;
    if (between_k > 2) between_k = 2;
    bet_v -= dy;
    if (bet_v < 0) bet_v = 0;
    if (bet_v > 6) bet_v = 6;
    if (bet_v > bank_v) bet_v = bank_v;
    ay_tone(0, 160 + bet_v * 8
            + between_k * 40, 8);
    sfx_left = 2;
    sync_pat();
    opt_dirty = 1;
    hud_dirty = 1;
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
    } else if (p == 4) {
        new_mao();
        phase_no = 1;
        hud_dirty = 1;
    } else {
        setup_round(0);
        phase_no = 0;
        view_left = 20;
        draw_field();
    }
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (boom_left > 0) boom_left--;
    fire = (input & MOVE_FIRE) ? 1 : 0;
    if (phase_no == 0) {
        fire_prev = fire;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
            sync_pat();
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else if (phase_no == 4) {
        /* dados girando: M/fogo
         * trava o dado 1 e depois
         * o dado 2 (mais rapido,
         * ao contrario) */
        int div;
        spin_tick++;
        div = anim_state == 3
            ? spin_div - 1 : spin_div;
        if (div < 1) div = 1;
        if ((spin_tick % div) == 0) {
            if (anim_state == 3) {
                num_c--;
                if (num_c < 1) num_c = 6;
            } else {
                num_c++;
                if (num_c > 6) num_c = 1;
            }
            ay_tone(0, 200 + num_c * 40, 8);
            sfx_left = 2;
            sync_pat();
            opt_dirty = 1;
        }
        if (fire && !fire_prev) {
            fire_prev = fire;
            if (anim_state == 1) {
                num_a = num_c;
                anim_state = 3;
                num_c = num_b;
                spin_tick = 0;
                set_msg("TRAVE DADO 2!");
                sfx_flag();
                sync_pat();
                opt_dirty = 1;
                hud_dirty = 1;
            } else {
                num_b = num_c;
                settle_spin();
            }
        } else if (spin_tick >= 360) {
            fire_prev = fire;
            if (anim_state == 1) num_a = num_c;
            else num_b = num_c;
            settle_spin();
        } else {
            fire_prev = fire;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                move_cool = 6;
                move_choice(-1, 0);
            } else if (input & MOVE_RIGHT) {
                move_cool = 6;
                move_choice(1, 0);
            } else if (input & MOVE_UP) {
                move_cool = 6;
                move_choice(0, -1);
            } else if (input & MOVE_DOWN) {
                move_cool = 6;
                move_choice(0, 1);
            }
        }
        if (fire && !fire_prev && phase_no == 1) {
            if (bet_v <= 0) {
                settle_pass(0);
            } else {
                phase_no = 4;
                spin_start();
            }
        }
        fire_prev = fire;
        if (phase_no == 1) {
            if ((frame_no % 30) == 0
                && rounds_left > 0) {
                rounds_left--;
                bomb_on = rounds_left <= 5
                    || bank_v <= 6 ? 1 : 0;
                sync_pat();
                opt_dirty = 1;
                hud_dirty = 1;
                if (rounds_left <= 0) {
                    settle_pass(1);
                }
            } else {
                sync_pat();
            }
        }
    }
    draw_entities();
    if (msg_tick > 0) msg_tick--;
    if (hud_dirty) draw_hud();
}
static const char *speed_name(void)
{
    static const char *names[3] = {
        "FACIL", "NORMAL", "DIFICIL"
    };
    const char *t;
    t = names[opt_speed];
    return t;
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A NIVEL ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B COTA ");
    scat(buf, opt_lives ? "2" : "3");
    scat(buf, " MESAS");
    panel_line(7, buf, C_TXT);
}
static const char *credit_lines[3] = {
    "PREPARADO POR", "MARCELO COELHO", "SILVA"
};
static void draw_credit(int row)
{
    int i;
    const char *t;
    for (i = 0; i < 3; i++) {
        t = credit_lines[i];
        panel_line(row + i, t, C_TXT);
    }
}
static void draw_title(void)
{
    static const char *lines[6] = {
        "SEVENTH", "HEAVEN",
        "APOSTE NA SOMA",
        "MENOR SETE MAIOR",
        "SETE PAGA 4X",
        "O/P CAT A/Z AP"
    };
    int i;
    const char *t;
    hud_force = 1;
    clear_screen();
    for (i = 0; i < 6; i++) {
        t = lines[i];
        panel_line(i, t, i % 2 ? C_TXT : C_ACC);
    }
    draw_title_status();
    panel_line(8, "ENTER JOGA", C_ACC);
    draw_credit(9);
}
static void draw_help(void)
{
    static const char *lines[12] = {
        "AJUDA", "O/P CATEGORIA",
        "A/Z APOSTA 0 A 6",
        "M GIRA OS DADOS",
        "TRAVE DADO 1 E 2",
        "MENOR/MAIOR PAGA",
        "O VALOR APOSTADO",
        "SETE PAGA 4X",
        "ERRO PERDE",
        "APOSTA 0 PASSA",
        "METADE VIDA+1",
        "ENTER VOLTA"
    };
    int i;
    const char *t;
    hud_force = 1;
    clear_screen();
    for (i = 0; i < 12; i++) {
        t = lines[i];
        panel_line(i, t, i % 2 ? C_TXT : C_ACC);
    }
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
    round_no = 30004;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 0; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 1; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 2;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("APOSTE!");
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
