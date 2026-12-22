/* RISK ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Spraymen Apprentice Rat
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas, sem
 * jogo ZX81 localizado com
 * esse titulo.
 * Substituto: Risk, de
 * Anthony Hill, type-in para
 * ZX81 16K na secao Beginners
 * da Sinclair Programs de
 * julho de 1985 (pagina nao
 * localizada com seguranca
 * no OCR da edicao; corpo
 * conferido: nao e Spectrum
 * nem ZX80, e distinto do
 * Risk de tabuleiro/Spectrum
 * e de Risky Business).
 * Slug risk livre nos
 * 3 catalogos, repo e todas
 * as sequencias, variantes
 * com e sem hifen.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada da
 * descricao publica, com
 * adaptacoes declaradas:
 * cada tela tem 3 paredes
 * verticais com portao numa
 * de 6 faixas; o portao da
 * parede atual abre e fecha
 * em ciclo, A/Z mudam de
 * faixa, O/P aproximam,
 * M/fogo pula: alinhado e
 * aberto passa (+25), fora
 * disso bate na parede e
 * perde 1 das 3 vidas; tela
 * atravessada vale +75 e a
 * seguinte abre por menos
 * tempo, nivel (A) muda o
 * ciclo do portao, cota
 * 6/10 telas (B), metade da
 * cota vida extra, bonus 300
 * da cota e 100/vida. Q
 * inerte no teclado (baixo do
 * joystick 1). ESPACO pausa
 * (ENTER/R/T), H ajuda com
 * exemplo. Quem comeca
 * escolhe controle, sem
 * misturar. Credito:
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
#define C_BG      2
#define C_FIELD   2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     1
#define C_EYE     2
#define C_SUIT    0
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    1
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  1
#define C_PAREDE    0
#define C_FRIGHT  3
#define C_DIRTY   3
#define C_PIGEON   0
#define C_MAN  3
#define C_GOLD    1
#define C_FRAME  1
#define C_SQUEEGEE  0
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
         * M atira.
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
int bingo_card[40];
unsigned char bingo_mark[40];
int call_list[40];
int call_idx, called_no;
int remain_no[4];
static void present_call(void);
static void round_won(void);
static void round_lost_cpu(void);
static void end_round_pending(int code);
unsigned char grid[200];
unsigned char target[126];
unsigned char painted[126];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int px, py;
static int gx, gy, ex;
static int hp_no, spells_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_x, spar_timer;
int base_no, faixa_no;
int quest_kind, quest_arg, quest_ans;
int var_a, var_b, var_k, var_k2;
int var_c;
int correct_no, kind_offset;
int card_val[4];
char prog[4][24];
char card_str[4][8];
char correct_str[8];
static char hud_old[3][24];
static int hud_force;
static int grid_dirty;
int rect_x, rect_y;
int rect_w, rect_h;
static int target_j;
static int target_k;
static int quest_no;
static int table_dirty;
static int cards_dirty;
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
static void fmt_dec(char *buf, int v)
{
    if (v < 0) {
        buf[0] = '-';
        num_to_str(buf + 1, -v);
    } else
        num_to_str(buf, v);
}
/* Risk: 3 paredes verticais
 * por tela, portao numa de
 * 6 faixas em cada parede.
 * cursor_y = faixa do jogador
 * cursor_x = aproximacao 0..2
 * matches_no = telas cruzadas
 * nsym_no = cota 6/10 telas
 * done_no = pulos lancados
 * ore_price = batidas
 * weight_no = portoes cruzados
 * hung_no = batidas
 * year_no = segundos de jogo
 * quest_kind = parede atual+1
 * quest_arg = ciclo do portao
 *   / 10
 * var_a = x do pulo
 * var_b = 3 paredes
 * var_c = cota
 * var_k = telas+1, var_k2=cota
 * grid[0]=faixa, grid[1]=pulando
 * grid[2]=aproximacao
 * grid[3]=faixa do portao
 * grid[4]=portao aberto
 * grid[10]=parede atual+1
 * grid[11]=x pulo, grid[20]=3
 * grid[21]=cota, grid[22]=6
 * card_val[0]=faixa do portao
 * card_val[1]=portao aberto
 * card_val[2]=telas cruzadas
 * card_val[3]=batidas. */
#define NWALL 3
static int gate_row[NWALL];
static int stage_no, gate_timer, gate_open, jump_ok;
static int target_lane, target_col, enemy_dist, flying;
static int arrow_x, arrow_px;
static int dist_timer, player_dirty, sb_shown, half_given;
static int lane_y(int lane)
{
#ifdef SG6
    return 9 + lane * 5;
#else
    return 36 + lane * 20;
#endif
}
static int gate_period(void)
{
    if (opt_speed == 0) return 60;
    if (opt_speed == 2) return 30;
    return 45;
}
static int gate_open_len(void)
{
    int n;
    n = gate_period() / 2;
    n = n - matches_no;
    if (n < 8) n = 8;
    return n;
}
static int jump_speed(void)
{
    if (opt_speed == 0) return 3;
    if (opt_speed == 2) return 5;
    return 4;
}
static int wall_x(int stage)
{
    return 48 + stage * 32;
}
static int player_x(void)
{
    int x;
    x = stage_no * 32;
    x = x + cursor_x * 6;
    return x + 6;
}
static void draw_wall(int stage)
{
    int row;
    row = gate_row[stage];
#ifdef SG6
    {
        int ex, ey;
        ex = 24 + stage * 16;
        ey = lane_y(row);
        rect_el(ex - 1, 9, 1, 30, C_BG);
        rect_el(ex + 2, 9, 1, 30, C_BG);
        rect_el(ex, 9, 2, 30, C_PAREDE);
        if (stage == stage_no && gate_open) {
            rect_el(ex, ey, 2, 4, C_BG);
            rect_el(ex - 1, ey, 1, 4, C_ACC);
            rect_el(ex + 2, ey, 1, 4, C_ACC);
        } else {
            rect_el(ex, ey, 2, 4, C_ACC);
        }
    }
#else
    {
        int x, y;
        x = wall_x(stage);
        y = lane_y(row) + 2;
        rect(x - 1, 36, 1, 120, C_BG);
        rect(x + 4, 36, 1, 120, C_BG);
        rect(x, 36, 4, 120, C_PAREDE);
        if (stage == stage_no && gate_open) {
            rect(x, y, 4, 16, C_BG);
            rect(x - 1, y, 1, 16, C_ACC);
            rect(x + 4, y, 1, 16, C_ACC);
        } else {
            rect(x, y, 4, 16, C_ACC);
        }
    }
#endif
}
static void draw_all_walls(void)
{
    int stage;
    for (stage = 0; stage < NWALL; stage++)
        draw_wall(stage);
}
static void draw_player(int on)
{
#ifdef SG6
    {
        int ex, ey;
        ex = 2 + stage_no * 16 + cursor_x * 3;
        ey = lane_y(cursor_y);
        if (!on) {
            rect_el(ex, ey, 6, 4, C_BG);
            return;
        }
        rect_el(ex + 2, ey, 2, 1, C_TXT);
        rect_el(ex + 1, ey + 1, 4, 2, C_ACC);
        rect_el(ex + 1, ey + 3, 1, 1, C_TXT);
        rect_el(ex + 4, ey + 3, 1, 1, C_TXT);
    }
#else
    {
        int x, y;
        x = player_x();
        y = lane_y(cursor_y) + 2;
        if (!on) {
            rect(x, y, 12, 16, C_BG);
            return;
        }
        rect(x + 4, y, 4, 4, C_SKIN);
        rect(x + 3, y + 4, 6, 7, C_MAN);
        rect(x + 1, y + 11, 3, 5, C_TXT);
        rect(x + 8, y + 11, 3, 5, C_TXT);
        rect(x + 9, y + 5, 3, 2, C_TXT);
    }
#endif
    if (on) player_dirty = 0;
}
static void draw_aim(int on)
{
    int x, xend;
    xend = wall_x(stage_no);
    for (x = player_x() + 14; x < xend - 2; x += 8) {
#ifdef SG6
        rect_el(x / 2, lane_y(cursor_y) + 2, 2, 1,
                on ? C_TXT : C_BG);
#else
        rect(x, lane_y(cursor_y) + 9, 4, 2,
                on ? C_TXT : C_BG);
#endif
    }
}
static void erase_jump(int x, int lane)
{
#ifdef SG6
    rect_el(x / 2, lane_y(lane), 6, 4, C_BG);
#else
    rect(x, lane_y(lane) + 2, 12, 16, C_BG);
#endif
}
static void draw_jump(void)
{
#ifdef SG6
    {
        int ex, ey;
        ex = arrow_x / 2;
        ey = lane_y(cursor_y);
        rect_el(ex + 2, ey, 2, 1, C_TXT);
        rect_el(ex + 1, ey + 1, 4, 2, C_ACC);
        rect_el(ex, ey + 3, 2, 1, C_TXT);
        rect_el(ex + 4, ey + 3, 2, 1, C_TXT);
    }
#else
    {
        int y;
        y = lane_y(cursor_y) + 2;
        rect(arrow_x + 4, y, 4, 4, C_SKIN);
        rect(arrow_x + 3, y + 4, 6, 7, C_MAN);
        rect(arrow_x, y + 11, 4, 3, C_TXT);
        rect(arrow_x + 8, y + 11, 4, 3, C_TXT);
    }
#endif
}
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "T", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " P", stage_no + 1);
    pair(buf, " B", ore_price);
    panel_line(1, buf, C_ACC);
    sb_shown = done_no + matches_no * 512
        + stage_no * 8192;
}
static void draw_arena(void)
{
    int lane, x;
#ifdef SG6
    rect_el(0, 8, 64, 1, C_PAREDE);
    rect_el(0, 38, 64, 1, C_PAREDE);
    for (lane = 1; lane < 6; lane++)
        for (x = 0; x < 64; x += 8)
            rect_el(x, 8 + lane * 5, 4, 1, C_PAREDE);
    text_at(44, "A/Z O/P M PULA", C_TXT);
#else
    rect(0, 32, 128, 3, C_PAREDE);
    rect(0, 157, 128, 3, C_PAREDE);
    for (lane = 1; lane < 6; lane++)
        for (x = 0; x < 128; x += 16)
            rect(x, 35 + lane * 20, 8, 1, C_PAREDE);
    panel_line(11, "A/Z O/P M PULA", C_TXT);
#endif
    draw_all_walls();
    draw_player(1);
    if (!flying)
        draw_aim(1);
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
        panel_line(1, "TELAS VENCIDAS!", C_ACC);
    else
        panel_line(1, "BATEU DEMAIS!", C_ACC);
    panel_line(2, "RISK", C_TXT);
    panel_line(3, "SINCLAIR PROGS", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "TELAS ", matches_no);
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
    int faltam, i;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    target_lane = gate_row[stage_no];
    target_col = stage_no;
    enemy_dist = stage_no + 1;
    px = cursor_x;
    py = cursor_y;
    gx = matches_no;
    gy = faltam;
    ex = ore_price;
    hp_no = weight_no;
    peeks_no = hung_no;
    slot_no = faltam;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)matches_no;
    inv_y[0] = (unsigned char)faltam;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)cursor_y;
    inv_y[1] = (unsigned char)gate_open;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)matches_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = matches_no >= nsym_no ? 1 : 0;
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)ore_price;
    inv_y[4] = (unsigned char)matches_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)cursor_x;
    inv_y[5] = (unsigned char)stage_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)done_no;
    pat[2] = (unsigned char)half_given;
    pat[3] = (unsigned char)nsym_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[6] = (unsigned char)weight_no;
    pat[7] = (unsigned char)faltam;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)(gate_period() / 10);
    pat[12] = (unsigned char)ore_price;
    pat[13] = (unsigned char)cursor_y;
    pat[14] = (unsigned char)faltam;
    sel_x = cursor_x;
    sel_y = cursor_y;
    sel_no = cursor_y;
    time_left = round_timer;
    quest_kind = enemy_dist;
    correct_no = quest_kind;
    quest_ans = correct_no;
    quest_arg = gate_period() / 10;
    var_a = arrow_x;
    var_b = NWALL;
    var_c = nsym_no;
    var_k = matches_no + 1;
    var_k2 = nsym_no;
    spar_x = arrow_x;
    base_no = cursor_y;
    faixa_no = turns_no;
    limit_no = jump_speed();
    spells_no = flying;
    rect_x = arrow_x;
    rect_y = cursor_y;
    rect_w = stage_no + 1;
    rect_h = 6;
    card_val[0] = gate_row[stage_no];
    card_val[1] = gate_open;
    card_val[2] = matches_no;
    card_val[3] = ore_price;
    fmt_dec(card_str[0], gate_row[stage_no]);
    fmt_dec(card_str[1], gate_open);
    fmt_dec(card_str[2], matches_no);
    fmt_dec(card_str[3], ore_price);
    scopy(prog[0], "");
    pair(prog[0], "TELAS ", matches_no);
    pair(prog[0], "/", nsym_no);
    scopy(prog[1], "");
    pair(prog[1], "PULOS ", done_no);
    scopy(prog[2], "");
    pair(prog[2], "BATIDAS ", ore_price);
    for (i = 0; i < 18; i++) {
        bingo_card[i] = gate_row[i % NWALL];
        call_list[i] = i % 6;
        bingo_mark[i] = (unsigned char)gate_open;
    }
    grid[0] = (unsigned char)cursor_y;
    grid[1] = (unsigned char)flying;
    grid[2] = (unsigned char)cursor_x;
    grid[3] = (unsigned char)gate_row[stage_no];
    grid[4] = (unsigned char)gate_open;
    grid[5] = (unsigned char)weight_no;
    grid[10] = (unsigned char)enemy_dist;
    grid[11] = (unsigned char)arrow_x;
    grid[20] = NWALL;
    grid[21] = (unsigned char)nsym_no;
    grid[22] = 6;
}
static void end_round_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 50;
    sync_pat();
    hud_dirty = 1;
}
static void quota_won(void)
{
    total_pts += 300;
    pat[15] = 7;
    sync_score();
    sfx_fanfare();
    set_msg("COTA CUMPRIDA!");
    sync_pat();
    end_round_pending(3);
}
static void new_sheet(void)
{
    int i;
    for (i = 0; i < NWALL; i++)
        gate_row[i] = rnd(6);
    stage_no = 0;
    gate_timer = 0;
    gate_open = 1;
    target_lane = gate_row[0];
    target_col = 0;
    enemy_dist = 1;
}
static void setup_round(void)
{
    pat[11]++;
    new_sheet();
    flying = 0;
    cursor_x = 1;
    cursor_y = 2;
    arrow_x = player_x();
    arrow_px = arrow_x;
    dist_timer = 0;
    round_timer = 0;
    boom_left = 0;
    sb_shown = -1;
    act_cool = 0;
    move_cool = 0;
    player_dirty = 1;
    set_msg("PULE OS PORTOES!");
    sync_pat();
    hud_dirty = 1;
}
static void resolve_jump(void)
{
    flying = 0;
    erase_jump(arrow_px, cursor_y);
    if (jump_ok) {
        weight_no++;
        total_pts += 25;
        pat[15] = 1;
        last_result = 1;
        sfx_ok();
        stage_no++;
        if (stage_no >= NWALL) {
            matches_no++;
            total_pts += 75;
            setup_round();
            draw_arena();
            set_msg("TELA CRUZADA!");
            sync_score();
            sync_pat();
            hud_dirty = 1;
            if (matches_no >= nsym_no)
                quota_won();
            return;
        }
        gate_timer = 0;
        gate_open = 1;
        set_msg("PASSOU! +25");
        draw_arena();
        sync_score();
        sync_pat();
        hud_dirty = 1;
        return;
    }
    lives_no--;
    ore_price++;
    hung_no++;
    pat[15] = 8;
    last_result = 0;
    sfx_boom();
    setup_round();
    draw_arena();
    set_msg("BATEU NA PAREDE!");
    sync_pat();
    hud_dirty = 1;
    if (lives_no <= 0)
        end_round_pending(2);
}
static void launch(void)
{
    if (flying)
        return;
    flying = 1;
    done_no++;
    turns_no++;
    jump_ok = 0;
    if (gate_open) {
        int row;
        row = gate_row[stage_no];
        if (cursor_y == row)
            jump_ok = 1;
    }
    arrow_x = player_x();
    arrow_px = arrow_x;
    draw_aim(0);
    draw_player(0);
    pat[15] = 3;
    set_msg("PULANDO!");
    sfx_flag();
    draw_jump();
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
        nsym_no = 6;
    else
        nsym_no = 10;
    matches_no = 0;
    half_given = 0;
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
    kind_offset = 0;
    pcursor_x = 1;
    pcursor_y = 2;
    setup_round();
    sync_pat();
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 15;
    sync_score();
    game_state = 2;
    draw_field();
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
static void step_jump(void)
{
    if (!flying)
        return;
    erase_jump(arrow_px, cursor_y);
    arrow_x += jump_speed();
    arrow_px = arrow_x;
    if (arrow_x + 12 >= wall_x(stage_no)) {
        resolve_jump();
        return;
    }
    draw_jump();
    sync_pat();
}
static void play_frame(int input)
{
    int fire, shown, novo;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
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
        if (move_cool > 0)
            move_cool--;
        if (!flying && move_cool <= 0) {
            if (input & MOVE_UP) {
                if (cursor_y > 0) {
                    draw_aim(0);
                    draw_player(0);
                    cursor_y--;
                    draw_player(1);
                    draw_aim(1);
                    move_cool = 5;
                    sync_pat();
                }
            } else if (input & MOVE_DOWN) {
                if (cursor_y < 5) {
                    draw_aim(0);
                    draw_player(0);
                    cursor_y++;
                    draw_player(1);
                    draw_aim(1);
                    move_cool = 5;
                    sync_pat();
                }
            } else if (input & MOVE_LEFT) {
                if (cursor_x > 0) {
                    draw_aim(0);
                    draw_player(0);
                    cursor_x--;
                    draw_player(1);
                    draw_aim(1);
                    move_cool = 5;
                    sync_pat();
                }
            } else if (input & MOVE_RIGHT) {
                if (cursor_x < 2) {
                    draw_aim(0);
                    draw_player(0);
                    cursor_x++;
                    draw_player(1);
                    draw_aim(1);
                    move_cool = 5;
                    sync_pat();
                }
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev)
            launch();
        fire_prev = fire;
        if (phase_no == 1) {
            dist_timer++;
            if (dist_timer >= 30) {
                dist_timer = 0;
                year_no++;
            }
            if (!flying) {
                gate_timer++;
                if (gate_timer >= gate_period())
                    gate_timer = 0;
                novo = gate_timer < gate_open_len() ? 1 : 0;
                if (novo != gate_open) {
                    gate_open = novo;
                    draw_wall(stage_no);
                    sync_pat();
                    hud_dirty = 1;
                }
            }
            step_jump();
            if (phase_no != 1) {
                if (hud_dirty) draw_hud();
                return;
            }
            if (!half_given && matches_no > 0) {
                int dobro;
                dobro = matches_no + matches_no;
                if (dobro >= nsym_no) {
                    half_given = 1;
                    pat[2] = 1;
                    if (lives_no < 9) lives_no++;
                    pat[15] = 5;
                    set_msg("METADE! VIDA +1");
                    sfx_flag();
                    sync_pat();
                    hud_dirty = 1;
                }
            }
        }
    }
    shown = done_no + matches_no * 512
        + stage_no * 8192;
    if (sb_shown != shown)
        draw_info_lines();
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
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
    scat(buf, opt_lives ? "6" : "10");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "RISK", C_ACC);
    panel_line(1, "SINCLAIR PROGS", C_TXT);
    panel_line(2, "ZX81 16K 1985", C_ACC);
    panel_line(3, "PAREDES/PORTOES", C_TXT);
    panel_line(4, "ABRE POR POUCO", C_ACC);
    panel_line(5, "M PULA O PORTAO", C_TXT);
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
    panel_line(1, "RISK", C_TXT);
    panel_line(2, "EX PORTAO ABRE", C_ACC);
    panel_line(3, "A/Z MUDA FAIXA", C_TXT);
    panel_line(4, "O/P APROXIMA", C_ACC);
    panel_line(5, "M PULA PORTAO", C_TXT);
    panel_line(6, "FECHADO BATE", C_ACC);
    panel_line(7, "PAREDE -1 VIDA", C_TXT);
    panel_line(8, "3 PORTOES/TELA", C_ACC);
    panel_line(9, "METADE VIDA +1", C_TXT);
    panel_line(10, "BONUS 300+100", C_ACC);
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
    round_no = 5661;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 6;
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
