/* WISE MOVES ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Venetamen Apprentice Rat
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas, sem
 * jogo ZX81 localizado com
 * esse titulo.
 * Substituto: Wise Moves, de
 * Michael Spencer, type-in
 * ZX81 em ZX Computing,
 * dezembro de 1985/janeiro
 * de 1986, p. 32; corpo da
 * edicao conferido: artigo
 * sobre animacao no ZX81,
 * maneiras de fazer as
 * coisas se moverem pela
 * tela; nao Spectrum nem
 * ZX80 (o Tourist Trap da
 * mesma revista e ZX80/
 * Spectrum e foi rejeitado).
 * Slug wise-moves livre nos
 * tres catalogos, repo e
 * todas as sequencias,
 * variantes com e sem hifen
 * (wisemoves), e fonte+
 * edicao+pagina livres;
 * paralelas da sequencia
 * 589/590 reconferidas.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada do
 * titulo/descricao publica,
 * adaptacoes declaradas: o
 * artigo de animacao vira
 * jogo de estudio: guie a
 * figura pelo palco 10x6
 * ate o fantasma de cada
 * quadro e fixe com M (ou
 * fogo do joystick 1);
 * cenarios bloqueiam, um
 * borrao persegue a figura
 * e pegar custa vida, fixar
 * fora do fantasma custa
 * vida, tempo da cena
 * esgotado custa vida;
 * nivel (A) muda quadros,
 * tempo e velocidade do
 * borrao, cota 2/3 cenas
 * (B), 3 vidas, metade da
 * cota vida extra, bonus
 * 300 da cota e 100/vida.
 * Q inerte no teclado
 * (baixo do joystick 1).
 * ESPACO pausa (ENTER/R/T),
 * H ajuda com exemplo. Quem
 * comeca escolhe controle,
 * sem misturar. Credito:
 * Preparado por Marcelo
 * Coelho Silva.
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
/* CG6: fundo verde, grade
 * e textos amarelos,
 * destaque vermelho */
#define C_BG      0
#define C_FIELD   0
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

static const unsigned int font[50] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38, 0x72C2, 0x2F9F, 0x1491, 0x4494, 0x1511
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
    if (ch == '$') return font[46];
    if (ch == '(') return font[47];
    if (ch == ')') return font[48];
    if (ch == '<') return font[49];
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
        if (*s == '=') {
            sg_plot_el(x, y + 1, c);
            sg_plot_el(x + 1, y + 1, c);
            sg_plot_el(x + 2, y + 1, c);
            x += 4;
            continue;
        }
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
         * M confirma o cartao.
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

/* som sem bloquear o jogo */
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
/* matches=cenas vencidas
 * nsym=cota 2/3 cenas
 * cursor=figura no palco
 * sel=fantasma do quadro
 * spar=borrao perseguidor
 * quest_kind=quadro atual
 * quest_arg=quadros da cena
 * correct_no=faltam na cena
 * grid[0..1]=figura
 * grid[10..11]=fantasma
 * grid[20]=10 grid[21]=6
 * grid[22]=quadros da cena
 * grid[30..89]=cenarios 10x6
 */
unsigned char grid[200];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int px, py;
static int gx, gy, ex;
static int hp_no, spells_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_x, spar_y, spar_timer;
int base_no, faixa_no;
int quest_kind, quest_arg, quest_ans;
int var_a, var_b, var_k, var_k2;
int var_c;
int correct_no, kind_offset;
int card_val[4];
char prog[4][24];
static char hud_old[3][24];
static int hud_force;
static int grid_dirty;
int rect_x, rect_y;
int rect_w, rect_h;
static int target_j;
static int target_k;
static int quest_no;
static int frames_total;
static int table_dirty;
static int cards_dirty;
static int pbor_x, pbor_y;
static int pghost_x, pghost_y;
static int stage_dirty;
static void present_frame(void);
static void scene_won(void);
static void end_round_pending(int code);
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
#ifdef SG6
        text_at(40, msg_buf, C_TXT);
#else
        panel_line(10, msg_buf, C_TXT);
#endif
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static int sb_shown;
static int sb_cursor;
static void draw_info_lines(void)
{
    int sec;
    sec = round_timer / 30;
    prog[0][0] = 0;
    pair(prog[0], "CENA ", year_no);
    prog[1][0] = 0;
    pair(prog[1], "QUADRO ", quest_no);
    pair(prog[1], "/", frames_total);
    prog[2][0] = 0;
    pair(prog[2], "TEMPO ", sec);
    panel_line(1, prog[1], C_ACC);
    {
        char buf[24];
        buf[0] = 0;
        pair(buf, "CENA ", year_no);
        pair(buf, " T", sec);
        panel_line(2, buf, C_TXT);
    }
    sb_shown = sec + quest_no * 128 + year_no * 8192;
    sb_cursor = sel_no;
}
static void fmt_milli(char *buf, int v)
{
    char num[10];
    int a, ip, fp, d;
    buf[0] = 0;
    a = v;
    if (a < 0) { scat(buf, "-"); a = -a; }
    ip = a / 1000;
    fp = a - ip * 1000;
    num_to_str(num, ip);
    scat(buf, num);
    if (fp) {
        scat(buf, ".");
        d = fp / 100;
        num[0] = (char)('0' + d); num[1] = 0;
        scat(buf, num);
        fp = fp - d * 100;
        if (fp) {
            d = fp / 10;
            num[0] = (char)('0' + d); num[1] = 0;
            scat(buf, num);
            fp = fp - d * 10;
            if (fp) {
                num[0] = (char)('0' + fp); num[1] = 0;
                scat(buf, num);
            }
        }
    }
}
static void fmt_centi(char *buf, int v)
{
    fmt_milli(buf, v * 10);
}
static const char *kind_name(void)
{
    return "QUADRO";
}
char card_str[4][8];
char correct_str[8];
static char hex_digit(int v)
{
    if (v < 10) return (char)('0' + v);
    return (char)('A' + v - 10);
}
static void fmt_hex2(char *buf, int v)
{
    buf[0] = hex_digit(v / 16);
    buf[1] = hex_digit(v - (v / 16) * 16);
    buf[2] = 0;
}
static void fmt_dec(char *buf, int v)
{
    if (v < 0) {
        buf[0] = '-';
        num_to_str(buf + 1, -v);
    } else
        num_to_str(buf, v);
}
static void fmt_udec(char *buf, unsigned int v)
{
    char tmp[8];
    int i, j;
    i = 0; j = 0;
    if (v == 0)
        tmp[i++] = '0';
    while (v > 0) {
        tmp[i++] = (char)('0' + (int)(v % 10U));
        v /= 10U;
    }
    while (i > 0)
        buf[j++] = tmp[--i];
    buf[j] = 0;
}
static void fmt_hex4(char *buf, int hi, int lo)
{
    fmt_hex2(buf, hi);
    fmt_hex2(buf + 2, lo);
}
static void fmt_value(char *buf, int v)
{
    fmt_dec(buf, v);
}
/* ---- palco 10x6: desenho por celula ---- */
#if defined(SG6)
#define COL_EMPTY 4
#define COL_OBS   2
#define COL_GHOST 1
#define COL_FIG   3
#define COL_BOR   0
#define COL_HEAD  1
#define COL_EYE   1
#define CELL_W 6
#define CELL_H 4
#define STAGE_X 2
#define STAGE_Y 12
#elif defined(MONO)
#define COL_EMPTY 1
#define COL_OBS   0
#define COL_GHOST 0
#define COL_FIG   0
#define COL_BOR   0
#define COL_HEAD  0
#define COL_EYE   1
#define CELL_W 12
#define CELL_H 12
#define STAGE_X 4
#define STAGE_Y 48
#else
#define COL_EMPTY 2
#define COL_OBS   0
#define COL_GHOST 1
#define COL_FIG   3
#define COL_BOR   0
#define COL_HEAD  1
#define COL_EYE   1
#define CELL_W 12
#define CELL_H 12
#define STAGE_X 4
#define STAGE_Y 48
#endif
static int cell_index(int col, int row)
{
    int idx;
    idx = row * 10;
    idx = idx + col;
    idx = idx + 30;
    return idx;
}
static int cell_blocked(int col, int row)
{
    int idx;
    unsigned char v;
    if (col < 0 || col > 9 || row < 0 || row > 5)
        return 1;
    idx = cell_index(col, row);
    v = grid[idx];
    return v != 0;
}
static void cell_rect(int col, int row, int inset,
                      unsigned char c)
{
    int x, y, w, h;
    x = STAGE_X + col * CELL_W + inset;
    y = STAGE_Y + row * CELL_H + inset;
    w = CELL_W - inset * 2;
    h = CELL_H - inset * 2;
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x, y, w, h, c);
#endif
}
static void draw_cell(int col, int row)
{
    int x, y;
    x = STAGE_X + col * CELL_W;
    y = STAGE_Y + row * CELL_H;
#ifdef SG6
    rect_el(x, y, CELL_W, CELL_H, COL_EMPTY);
#else
    rect(x, y, CELL_W, CELL_H, COL_EMPTY);
#endif
    if (cell_blocked(col, row)) {
        /* cenario: bloco com miolo */
        cell_rect(col, row, 0, COL_OBS);
#ifdef SG6
        cell_rect(col, row, 1, COL_GHOST);
#else
        cell_rect(col, row, 2, COL_GHOST);
#endif
        return;
    }
    if (col == sel_x && row == sel_y) {
        /* fantasma: moldura do quadro */
#ifdef SG6
        rect_el(x, y, CELL_W, 1, COL_GHOST);
        rect_el(x, y + CELL_H - 1, CELL_W, 1, COL_GHOST);
        rect_el(x, y, 1, CELL_H, COL_GHOST);
        rect_el(x + CELL_W - 1, y, 1, CELL_H, COL_GHOST);
#else
        rect(x, y, CELL_W, 2, COL_GHOST);
        rect(x, y + CELL_H - 2, CELL_W, 2, COL_GHOST);
        rect(x, y, 2, CELL_H, COL_GHOST);
        rect(x + CELL_W - 2, y, 2, CELL_H, COL_GHOST);
#endif
    }
    if (col == spar_x && row == spar_y) {
        /* borrao: mancha com olhos */
        cell_rect(col, row, 1, COL_BOR);
#ifdef SG6
        rect_el(x + 1, y + 1, 1, 1, COL_EYE);
        rect_el(x + 4, y + 1, 1, 1, COL_EYE);
#else
        rect(x + 3, y + 4, 2, 2, COL_EYE);
        rect(x + 7, y + 4, 2, 2, COL_EYE);
#endif
    }
    if (col == cursor_x && row == cursor_y) {
        /* figura: corpo e cabeca */
#ifdef SG6
        rect_el(x + 2, y, 2, 1, COL_HEAD);
        rect_el(x + 1, y + 1, 4, 3, COL_FIG);
#else
        rect(x + 4, y + 1, 4, 4, COL_HEAD);
        rect(x + 2, y + 5, 8, 6, COL_FIG);
#endif
    }
}
static void draw_stage(void)
{
    int col, row;
    for (row = 0; row < 6; row++)
        for (col = 0; col < 10; col++)
            draw_cell(col, row);
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    pbor_x = spar_x;
    pbor_y = spar_y;
    pghost_x = sel_x;
    pghost_y = sel_y;
    stage_dirty = 0;
}
static void draw_entities(void)
{
    int sec, shown;
    if (stage_dirty) {
        draw_stage();
    } else {
        if (pcursor_x != cursor_x
            || pcursor_y != cursor_y) {
            draw_cell(pcursor_x, pcursor_y);
            draw_cell(cursor_x, cursor_y);
            pcursor_x = cursor_x;
            pcursor_y = cursor_y;
        }
        if (pbor_x != spar_x || pbor_y != spar_y) {
            draw_cell(pbor_x, pbor_y);
            draw_cell(spar_x, spar_y);
            pbor_x = spar_x;
            pbor_y = spar_y;
        }
        if (pghost_x != sel_x || pghost_y != sel_y) {
            draw_cell(pghost_x, pghost_y);
            draw_cell(sel_x, sel_y);
            pghost_x = sel_x;
            pghost_y = sel_y;
        }
    }
    sec = round_timer / 30;
    shown = sec + quest_no * 128 + year_no * 8192;
    if (sb_shown != shown)
        draw_info_lines();
}
static void draw_arena(void)
{
    draw_stage();
    draw_info_lines();
    panel_line(9, "M FIXA O QUADRO", C_ACC);
#ifdef SG6
    text_at(44, "OPAZ MOVE", C_TXT);
#else
    panel_line(11, "OPAZ MOVE", C_TXT);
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
static void finish_game(int won)
{
    last_result = won;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "FILME PRONTO!", C_ACC);
    else
        panel_line(1, "SEM VIDAS!", C_ACC);
    panel_line(2, "WISE MOVES", C_TXT);
    panel_line(3, "SPENCER 1985", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
        buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "PLACAR ", total_pts);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(7, buf, C_ACC);
    }
    panel_line(8, "ENTER VOLTA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void sync_pat(void)
{
    int faltam, faltam_q, sec;
    sec = round_timer / 30;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    faltam_q = frames_total - quest_no + 1;
    if (faltam_q < 0) faltam_q = 0;
    px = cursor_x;
    py = cursor_y;
    gx = sel_x;
    gy = sel_y;
    ex = ore_price;
    hp_no = weight_no;
    peeks_no = hung_no;
    slot_no = faltam;
    base_no = quest_no;
    sel_no = cursor_y * 10 + cursor_x;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)sel_x;
    inv_y[1] = (unsigned char)sel_y;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)spar_x;
    inv_y[2] = (unsigned char)spar_y;
    inv_on[3] = 1;
    inv_x[3] = (unsigned char)faltam;
    if (matches_no >= nsym_no)
        inv_y[3] = 1;
    else
        inv_y[3] = 0;
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)ore_price;
    inv_y[4] = (unsigned char)matches_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)cursor_x;
    inv_y[5] = (unsigned char)quest_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    if (matches_no >= nsym_no)
        pat[5] = 1;
    else
        pat[5] = 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)weight_no;
    pat[7] = (unsigned char)faltam_q;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)sec;
    pat[13] = (unsigned char)cursor_x;
    pat[14] = (unsigned char)faltam;
    quest_kind = quest_no;
    quest_arg = frames_total;
    quest_ans = faltam_q;
    correct_no = faltam_q;
    var_a = sel_x;
    var_b = 10;
    var_c = 6;
    var_k = quest_no;
    var_k2 = frames_total;
    rect_x = sel_x;
    rect_y = sel_y;
    rect_w = quest_no;
    rect_h = frames_total;
    card_val[0] = sel_x;
    card_val[1] = sel_y;
    card_val[2] = quest_no;
    card_val[3] = faltam_q;
    fmt_dec(card_str[0], sel_x);
    fmt_dec(card_str[1], sel_y);
    fmt_dec(card_str[2], quest_no);
    fmt_dec(card_str[3], faltam_q);
    scopy(correct_str, card_str[3]);
    time_left = sec;
    grid[0] = (unsigned char)cursor_x;
    grid[1] = (unsigned char)cursor_y;
    grid[10] = (unsigned char)sel_x;
    grid[11] = (unsigned char)sel_y;
    grid[20] = 10;
    grid[21] = 6;
    grid[22] = (unsigned char)frames_total;
}
static void present_frame(void)
{
    int tries, col, row, ok;
    tries = 0;
    col = sel_x;
    row = sel_y;
    ok = 0;
    while (!ok && tries < 200) {
        tries++;
        col = rnd(10);
        row = rnd(6);
        ok = 1;
        if (cell_blocked(col, row)) ok = 0;
        if (col == cursor_x && row == cursor_y) ok = 0;
        if (col == spar_x && row == spar_y) ok = 0;
        if (col == sel_x && row == sel_y) ok = 0;
    }
    sel_x = col;
    sel_y = row;
    sb_shown = -1;
    sync_pat();
    hud_dirty = 1;
}
static void setup_round(void)
{
    int i, j, tmp, idx;
    int cols[8];
    pat[11]++;
    year_no++;
    faixa_no = year_no - 1;
    for (i = 0; i < 60; i++) {
        idx = 30 + i;
        grid[idx] = 0;
        prev_grid[idx] = 0;
    }
    for (i = 0; i < 8; i++)
        cols[i] = i + 1;
    for (i = 7; i > 0; i--) {
        j = rnd(i + 1);
        tmp = cols[i];
        cols[i] = cols[j];
        cols[j] = tmp;
    }
    /* um cenario por fileira e
     * por coluna: nunca fecha
     * o palco numa parede */
    for (i = 0; i < 6; i++) {
        idx = cell_index(cols[i], i);
        grid[idx] = 1;
    }
    if (opt_speed == 0) {
        frames_total = 4;
        round_timer = 50 * 30;
        spar_timer = 48;
    } else if (opt_speed == 2) {
        frames_total = 6;
        round_timer = 30 * 30;
        spar_timer = 26;
    } else {
        frames_total = 5;
        round_timer = 40 * 30;
        spar_timer = 36;
    }
    limit_no = round_timer / 30;
    spells_no = round_timer;
    quest_no = 1;
    target_k = 0;
    cursor_x = 0;
    cursor_y = 5;
    spar_x = 9;
    spar_y = 0;
    sel_x = 5;
    sel_y = 2;
    boom_left = 0;
    sb_shown = -1;
    act_cool = 0;
    move_cool = 0;
    stage_dirty = 1;
    grid_dirty = 1;
    set_msg("SIGA O FANTASMA");
    present_frame();
    sync_pat();
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_x = 0;
    sel_y = 0;
    if (opt_lives)
        nsym_no = 2;
    else
        nsym_no = 3;
    rect_x = 0;
    rect_y = 0;
    rect_w = 0;
    rect_h = 0;
    base_no = 0;
    faixa_no = 0;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    weight_no = 0;
    hung_no = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    cursor_x = 0;
    cursor_y = 5;
    kind_offset = 0;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    setup_round();
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 15;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_round_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 50;
    sync_pat();
    hud_dirty = 1;
}
static void lose_life_soft(int ev)
{
    lives_no--;
    pat[12]++;
    pat[15] = (unsigned char)ev;
    weight_no = 0;
    ore_price++;
    sfx_boom();
    last_result = 0;
    if (ev == 3)
        set_msg("BORRAO PEGOU!");
    else if (ev == 5)
        set_msg("TEMPO ESGOTADO");
    else
        set_msg("QUADRO BORRADO");
    sync_pat();
    hud_dirty = 1;
    if (lives_no <= 0)
        end_round_pending(2);
}
static void scene_won(void)
{
    int sec;
    sec = round_timer / 30;
    matches_no++;
    ore_no++;
    hung_no++;
    turns_no++;
    pat[15] = 1;
    last_result = 1;
    total_pts += 200 + sec * 2;
    set_msg("CENA FILMADA!");
    sfx_fanfare();
    if (matches_no * 2 >= nsym_no) {
        if (!pat[2]) {
            pat[2] = 1;
            if (lives_no < 9) lives_no++;
            pat[15] = 5;
            set_msg("METADE! VIDA +1");
            sfx_flag();
        }
    }
    sync_score();
    if (matches_no >= nsym_no) {
        total_pts += 300;
        pat[15] = 7;
        sync_score();
        sfx_fanfare();
        set_msg("COTA CUMPRIDA!");
        sync_pat();
        end_round_pending(3);
        return;
    }
    sync_pat();
    end_round_pending(6);
}
static void scene_timeout(void)
{
    hung_no++;
    turns_no++;
    lose_life_soft(5);
    if (lives_no > 0)
        end_round_pending(1);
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
        phase_no = 0;
        view_left = 15;
        draw_field();
    }
}
static void capture_frame(void)
{
    int sec;
    sec = round_timer / 30;
    done_no++;
    weight_no++;
    total_pts += 50 + sec;
    if (weight_no >= 2)
        total_pts += 10 * weight_no;
    pat[15] = 1;
    last_result = 1;
    set_msg("QUADRO FIXADO!");
    sfx_ok();
    sync_score();
    if (quest_no >= frames_total) {
        scene_won();
        sync_pat();
        hud_dirty = 1;
        return;
    }
    quest_no++;
    present_frame();
    sync_pat();
    hud_dirty = 1;
}
static void fix_attempt(void)
{
    if (cursor_x == sel_x && cursor_y == sel_y) {
        capture_frame();
    } else {
        lose_life_soft(4);
    }
    sync_pat();
    hud_dirty = 1;
}
static void borrao_catch(void)
{
    lose_life_soft(3);
    if (lives_no > 0 && phase_no == 1) {
        cursor_x = 0;
        cursor_y = 5;
        spar_x = 9;
        spar_y = 0;
        if (opt_speed == 0)
            spar_timer = 48;
        else if (opt_speed == 2)
            spar_timer = 26;
        else
            spar_timer = 36;
        sync_pat();
    }
}
static void move_figure(int input)
{
    int nx, ny;
    if (move_cool > 0) {
        move_cool--;
        return;
    }
    nx = cursor_x;
    ny = cursor_y;
    if (input & MOVE_LEFT) nx = cursor_x - 1;
    else if (input & MOVE_RIGHT) nx = cursor_x + 1;
    else if (input & MOVE_UP) ny = cursor_y - 1;
    else if (input & MOVE_DOWN) ny = cursor_y + 1;
    else return;
    move_cool = 6;
    if (cell_blocked(nx, ny))
        return;
    cursor_x = nx;
    cursor_y = ny;
    sync_pat();
    if (cursor_x == spar_x && cursor_y == spar_y)
        borrao_catch();
}
static void move_borrao(void)
{
    int dx, dy, nx, ny, moved;
    if (opt_speed == 0)
        spar_timer = 48;
    else if (opt_speed == 2)
        spar_timer = 26;
    else
        spar_timer = 36;
    dx = cursor_x - spar_x;
    dy = cursor_y - spar_y;
    moved = 0;
    nx = spar_x;
    ny = spar_y;
    /* eixo de maior distancia
     * primeiro, em passos
     * simples (sccz80) */
    if (dx > 0 && dx >= dy && dx >= -dy) {
        nx = spar_x + 1;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (!moved && dx < 0 && -dx >= dy && -dx >= -dy) {
        nx = spar_x - 1;
        ny = spar_y;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (!moved && dy > 0) {
        nx = spar_x;
        ny = spar_y + 1;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (!moved && dy < 0) {
        nx = spar_x;
        ny = spar_y - 1;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (!moved && dx > 0) {
        nx = spar_x + 1;
        ny = spar_y;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (!moved && dx < 0) {
        nx = spar_x - 1;
        ny = spar_y;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (!moved) {
        /* encurralado pelo cenario:
         * desvia por qualquer lado
         * livre em vez de travar */
        nx = spar_x;
        ny = spar_y - 1;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (!moved) {
        nx = spar_x;
        ny = spar_y + 1;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (!moved) {
        nx = spar_x - 1;
        ny = spar_y;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (!moved) {
        nx = spar_x + 1;
        ny = spar_y;
        if (!cell_blocked(nx, ny)) moved = 1;
    }
    if (moved) {
        spar_x = nx;
        spar_y = ny;
    }
    sync_pat();
    if (spar_x == cursor_x && spar_y == cursor_y)
        borrao_catch();
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (boom_left > 0) boom_left--;
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else {
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire) {
            if (!fire_prev)
                fix_attempt();
        }
        fire_prev = fire;
        if (phase_no == 1) {
            if (round_timer > 0) round_timer--;
            if (round_timer == 0) {
                scene_timeout();
            } else {
                move_figure(input);
                if (phase_no == 1) {
                    if (spar_timer > 0)
                        spar_timer--;
                    if (spar_timer == 0)
                        move_borrao();
                }
            }
        }
    }
    draw_entities();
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
    panel_line(0, "WISE MOVES", C_ACC);
    panel_line(1, "ZX COMPUTING", C_TXT);
    panel_line(2, "DEZ85/JAN86 P32", C_ACC);
    panel_line(3, "ANIMACAO ZX81", C_TXT);
    panel_line(4, "GUIE A FIGURA", C_ACC);
    panel_line(5, "FIXE OS QUADROS", C_TXT);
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
    panel_line(1, "WISE MOVES", C_TXT);
    panel_line(2, "FANTASMA MARCA", C_ACC);
    panel_line(3, "O QUADRO NOVO", C_TXT);
    panel_line(4, "EX VA ATE O", C_ACC);
    panel_line(5, "FANTASMA E", C_TXT);
    panel_line(6, "FIXE COM M", C_ACC);
    panel_line(7, "FORA DO ALVO", C_TXT);
    panel_line(8, "CUSTA UMA VIDA", C_ACC);
    panel_line(9, "FUJA DO BORRAO", C_TXT);
    panel_line(10, "CENARIO BLOQUEIA", C_ACC);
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
    round_no = 5891;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 5;
    pcursor_x = 0; pcursor_y = 5;
    lives_no = 3; nsym_no = 2;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("VAMOS LA!");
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
