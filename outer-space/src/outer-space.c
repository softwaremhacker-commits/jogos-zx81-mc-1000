/* OUTER SPACE ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Carver and the Rat
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * conto/fabula, sem jogo ZX81
 * localizado. Substituto:
 * Outer Space, de Ian Rogers,
 * type-in ZX81 na coluna
 * The 1K Corral da revista
 * ZX Computing, junho/julho
 * de 1984, p. 39. O sumario
 * da edicao confere programa
 * ZX81 (codigo G/1/B na lista
 * de type-ins da revista).
 * Slug outer-space livre no
 * catalogo, repo e todas as
 * sequencias (variantes
 * outer space, outerspace e
 * outer-space sem ocorrencia;
 * fonte revista+edicao+pagina
 * livre). Pasta reservada
 * cogitado-carver-rat/
 * renomeada apos confirmar
 * destino livre; irma da 390
 * reivindicou sine-curves,
 * sem colisao. Candidatos
 * descartados por variante ja
 * convertida: 3-Dimensional
 * Cubes (three-dimensional-
 * cubes), Calculating VAT
 * (vat), House Name File
 * (house-names), Lissajous
 * Sketchpad (auto-lissajous,
 * mesma pagina), Four in a
 * Row (connect-four), Moon
 * Lander (moonlander) e
 * Number Guess (guess-the-
 * number).
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo, com
 * adaptacoes declaradas:
 * nave A em arena 16x8 de
 * estrelas recolhe cristais
 * que caem, desvia de
 * asteroides e dispara pulso
 * na coluna com M/fogo; 6
 * cristais fecham o setor,
 * asteroide ou tempo esgotado
 * custa vida; cota 3/5
 * setores (B), nivel (A) muda
 * asteroides, velocidade e
 * tempo; 3 vidas, metade da
 * cota da vida extra, bonus
 * 300 da cota e 100/vida.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 390, ZX 81. Modo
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
/* CG6: fundo azul do espaco,
 * texto amarelo, destaque
 * vermelho */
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
    ld      (hl), 0xAA  /* azul CG6 */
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
         * M pulso.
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
/* Outer Space: nave A numa
 * arena 16x8 de estrelas;
 * cristais + caem devagar e
 * asteroides O caem mais
 * rapido. O/P e A/Z (ou
 * joystick 1) movem a nave,
 * M/fogo dispara pulso na
 * coluna. Recolher 6 cristais
 * fecha o setor; bater em
 * asteroide ou o tempo acabar
 * custa vida. Nivel A muda
 * asteroides, velocidade e
 * tempo; cota 3/5 setores
 * (B), 3 vidas, metade da
 * cota da vida extra, bonus
 * 300 + 100/vida.
 * pat0 setores pat1 setor
 * pat2 metade pat3 cota
 * pat4 baixo joy pat5 cota ok
 * pat6 sequencia pat7/8 faltam
 * pat9 tempo pat10 cena
 * pat11 setor pat12 batidas
 * pat13 nave x pat14 faltam
 * pat15 evento 1 setor
 * 3 tempo 4 asteroide
 * 5 metade 7 cota 8 sem vidas
 * inv0 setores/faltam
 * inv1 nave x/y
 * inv2 setores/vidas
 * inv3 faltam/cota
 * inv4 batidas/setores
 * inv5 cristal perto x/y
 * matches setores nsym cota
 * ore setores ore_price bat.
 * sel nave x limit tempo
 * slot faltam weight seq.
 * hung tentativas base meta
 * faixa setor-1 rect_x nave x
 * rect_y nave y rect_w meta
 * rect_h cristais do setor
 * grid[y*20+x] arena: 0 vazio
 * 1 nave 2 asteroide 3 cristal
 * grid[160] meta grid[161]
 * cristais grid[162] asteroides
 * grid[163] segundos */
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
static char hud_old[3][24];
static int hud_force;
static int grid_dirty;
int rect_x, rect_y;
int rect_w, rect_h;
static int dist_no;
static int need_no;
static int ast_no;
static int invuln_no;
static int ast_cool;
static int cry_cool;
static int track_dirty;
static int ast_x[6];
static int ast_y[6];
static int ast_on[6];
static int cry_x[4];
static int cry_y[4];
static int cry_on[4];
static char row_cache[8][17];
static void set_cell(int col, int row, unsigned char code)
{
    int idx;
    idx = row * 20;
    idx = idx + col;
    grid[idx] = code;
}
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
    char buf[24];
    int sec;
    sec = round_timer / 30;
    buf[0] = 0;
    pair(buf, "SETOR", year_no);
    pair(buf, " T", sec);
    pair(buf, " C", dist_no);
    pair(buf, "/", need_no);
    panel_line(1, buf, C_ACC);
    sb_shown = sec + dist_no * 128 + year_no * 8192;
    sb_cursor = sel_no;
}
static void draw_arena_rows(void)
{
    char buf[24];
    int row, col, ch, i, s, on, exx, eyy;
    for (row = 0; row < 8; row++) {
        for (col = 0; col < 16; col++) {
            ch = ' ';
            s = col + row + row;
            if (s == 4) ch = '.';
            if (s == 11) ch = '.';
            if (s == 18) ch = '.';
            if (s == 25) ch = '.';
            buf[col] = (char)ch;
        }
        for (i = 0; i < 4; i++) {
            on = cry_on[i];
            if (on) {
                eyy = cry_y[i];
                if (eyy == row) {
                    exx = cry_x[i];
                    buf[exx] = '+';
                }
            }
        }
        for (i = 0; i < 6; i++) {
            on = ast_on[i];
            if (on) {
                eyy = ast_y[i];
                if (eyy == row) {
                    exx = ast_x[i];
                    buf[exx] = 'O';
                }
            }
        }
        if (cursor_y == row) {
            if (cursor_x >= 0) {
                if (cursor_x < 16)
                    buf[cursor_x] = 'A';
            }
        }
        buf[16] = 0;
        if (!hud_same(buf, row_cache[row])) {
            panel_line(2 + row, buf, C_TXT);
            scopy(row_cache[row], buf);
        }
    }
    track_dirty = 0;
}
static void draw_entities(void)
{
    int sec, shown;
    if (track_dirty)
        draw_arena_rows();
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    sec = round_timer / 30;
    shown = sec + dist_no * 128 + year_no * 8192;
    if (sb_shown != shown)
        draw_info_lines();
    else if (sb_cursor != sel_no)
        draw_info_lines();
}
static void draw_arena(void)
{
    int i;
    for (i = 0; i < 8; i++)
        row_cache[i][0] = 0;
    draw_arena_rows();
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    draw_info_lines();
#ifdef SG6
    text_at(44, "O/P A/Z M TIRO", C_TXT);
#else
    panel_line(11, "O/P A/Z M TIRO", C_TXT);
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
        panel_line(1, "COTA CUMPRIDA!", C_ACC);
    else
        panel_line(1, "SEM VIDAS!", C_ACC);
    panel_line(2, "OUTER SPACE", C_TXT);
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
    int faltam, sec, i, col, row, on, exx, eyy, best, d;
    sec = round_timer / 30;
    px = cursor_x;
    py = cursor_y;
    gx = matches_no;
    gy = slot_no;
    ex = ore_price;
    hp_no = weight_no;
    peeks_no = hung_no;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    slot_no = faltam;
    rect_x = cursor_x;
    rect_y = cursor_y;
    rect_w = need_no;
    rect_h = dist_no;
    base_no = need_no;
    sel_no = cursor_x;
    spar_timer = invuln_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)matches_no;
    inv_y[0] = (unsigned char)slot_no;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)cursor_x;
    inv_y[1] = (unsigned char)cursor_y;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)matches_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    inv_x[3] = (unsigned char)faltam;
    if (matches_no >= nsym_no)
        inv_y[3] = 1;
    else
        inv_y[3] = 0;
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)ore_price;
    inv_y[4] = (unsigned char)matches_no;
    best = 99;
    spar_x = cursor_x;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)cursor_x;
    inv_y[5] = (unsigned char)cursor_y;
    for (i = 0; i < 4; i++) {
        on = cry_on[i];
        if (on) {
            exx = cry_x[i];
            eyy = cry_y[i];
            d = exx - cursor_x;
            if (d < 0) d = -d;
            if (eyy > cursor_y)
                d = d + eyy - cursor_y;
            else
                d = d + cursor_y - eyy;
            if (d < best) {
                best = d;
                spar_x = exx;
                inv_x[5] = (unsigned char)exx;
                inv_y[5] = (unsigned char)eyy;
            }
        }
    }
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    if (matches_no >= nsym_no)
        pat[5] = 1;
    else
        pat[5] = 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)weight_no;
    pat[7] = (unsigned char)faltam;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)sec;
    pat[11] = (unsigned char)year_no;
    pat[12] = (unsigned char)ore_price;
    pat[13] = (unsigned char)cursor_x;
    pat[14] = (unsigned char)faltam;
    sel_x = cursor_x;
    sel_y = cursor_y;
    time_left = sec;
    for (row = 0; row < 8; row++) {
        for (col = 0; col < 16; col++)
            set_cell(col, row, 0);
    }
    for (i = 0; i < 4; i++) {
        on = cry_on[i];
        if (on) {
            exx = cry_x[i];
            eyy = cry_y[i];
            set_cell(exx, eyy, 3);
        }
    }
    for (i = 0; i < 6; i++) {
        on = ast_on[i];
        if (on) {
            exx = ast_x[i];
            eyy = ast_y[i];
            set_cell(exx, eyy, 2);
        }
    }
    set_cell(cursor_x, cursor_y, 1);
    grid[160] = (unsigned char)need_no;
    grid[161] = (unsigned char)dist_no;
    grid[162] = (unsigned char)ast_no;
    grid[163] = (unsigned char)sec;
}
static int level_period(void)
{
    if (opt_speed == 0) return 18;
    if (opt_speed == 2) return 10;
    return 14;
}
static void spawn_ast(int i)
{
    int x;
    x = rnd(16);
    ast_x[i] = x;
    ast_y[i] = 0;
    ast_on[i] = 1;
    if (x == cursor_x) {
        if (cursor_y == 0) {
            x = x + 5;
            if (x > 15) x = x - 16;
            ast_x[i] = x;
        }
    }
}
static void spawn_cry(int i)
{
    int x, y;
    x = rnd(16);
    y = rnd(4);
    cry_x[i] = x;
    cry_y[i] = y;
    cry_on[i] = 1;
    if (x == cursor_x) {
        if (y == cursor_y) {
            x = x + 5;
            if (x > 15) x = x - 16;
            cry_x[i] = x;
        }
    }
}
static void setup_round(void)
{
    int i;
    char buf[24];
    pat[11]++; year_no++; faixa_no = year_no - 1;
    if (opt_speed == 0) { round_timer = 1500; ast_no = 3; }
    else if (opt_speed == 2) { round_timer = 1200; ast_no = 5; }
    else { round_timer = 1350; ast_no = 4; }
    limit_no = round_timer / 30;
    spells_no = round_timer;
    need_no = 6;
    dist_no = 0;
    cursor_x = 8;
    cursor_y = 7;
    for (i = 0; i < 6; i++) {
        if (i < ast_no) {
            spawn_ast(i);
            ast_y[i] = i;
            if (ast_y[i] > 5) ast_y[i] = 5;
        } else {
            ast_on[i] = 0;
            ast_x[i] = 0;
            ast_y[i] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (i < 3) {
            spawn_cry(i);
            cry_y[i] = i;
        } else {
            cry_on[i] = 0;
            cry_x[i] = 0;
            cry_y[i] = 0;
        }
    }
    invuln_no = 60;
    ast_cool = level_period();
    cry_cool = 28;
    spar_timer = 6; boom_left = 0; sb_shown = -1;
    act_cool = 0; move_cool = 0;
    track_dirty = 1; grid_dirty = 1;
    buf[0] = 0; pair(buf, "SETOR ", year_no);
    scat(buf, "!");
    set_msg(buf);
    sync_pat(); hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_x = 0;
    sel_y = 0;
    if (opt_lives)
        nsym_no = 3;
    else
        nsym_no = 5;
    rect_x = 0;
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
    cursor_x = 8;
    cursor_y = 7;
    pcursor_x = cursor_x;
    pcursor_y = 7;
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
static void lose_life(int ev)
{
    lives_no--;
    pat[12]++;
    pat[15] = (unsigned char)ev;
    weight_no = 0;
    ore_price++;
    hung_no++;
    turns_no++;
    sfx_boom();
    last_result = 0;
    if (ev == 3)
        set_msg("TEMPO ESGOTADO!");
    else
        set_msg("ASTEROIDE!");
    sync_pat();
    if (lives_no <= 0)
        end_round_pending(2);
    else
        end_round_pending(1);
}
static void sector_ok(void)
{
    int sec;
    sec = round_timer / 30;
    matches_no++;
    done_no++;
    ore_no++;
    hung_no++;
    turns_no++;
    weight_no++;
    pat[15] = 1;
    last_result = 1;
    total_pts += 100 + sec * 2;
    set_msg("SETOR PRONTO!");
    sfx_ok();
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
    setup_round();
    phase_no = 0;
    view_left = 15;
    draw_field();
}
static void apply_pending(void)
{
    int i;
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
        cursor_x = 8;
        cursor_y = 7;
        invuln_no = 90;
        if (opt_speed == 0) round_timer = 1500;
        else if (opt_speed == 2) round_timer = 1200;
        else round_timer = 1350;
        for (i = 0; i < 6; i++) {
            if (i < ast_no) {
                spawn_ast(i);
                ast_y[i] = i;
                if (ast_y[i] > 5) ast_y[i] = 5;
            }
        }
        ast_cool = level_period();
        cry_cool = 28;
        track_dirty = 1;
        phase_no = 0;
        view_left = 15;
        set_msg("DE NOVO!");
        sync_pat();
        draw_field();
    }
}
static int check_collect(void)
{
    int i, on, exx, eyy;
    for (i = 0; i < 4; i++) {
        on = cry_on[i];
        if (on) {
            exx = cry_x[i];
            eyy = cry_y[i];
            if (exx == cursor_x) {
                if (eyy == cursor_y) {
                    dist_no++;
                    total_pts += 50;
                    sfx_flag();
                    set_msg("CRISTAL +50");
                    spawn_cry(i);
                    sync_score();
                    sync_pat();
                    track_dirty = 1;
                    hud_dirty = 1;
                    if (dist_no >= need_no) {
                        sector_ok();
                        return 1;
                    }
                }
            }
        }
    }
    if (invuln_no == 0) {
        for (i = 0; i < 6; i++) {
            on = ast_on[i];
            if (on) {
                exx = ast_x[i];
                eyy = ast_y[i];
                if (exx == cursor_x) {
                    if (eyy == cursor_y) {
                        spawn_ast(i);
                        sync_pat();
                        lose_life(4);
                        return 2;
                    }
                }
            }
        }
    }
    return 0;
}
static void fire_pulse(void)
{
    int i, on, exx, eyy, best, besty;
    best = -1;
    besty = -1;
    for (i = 0; i < 6; i++) {
        on = ast_on[i];
        if (on) {
            exx = ast_x[i];
            eyy = ast_y[i];
            if (exx == cursor_x) {
                if (eyy < cursor_y) {
                    if (eyy > besty) {
                        besty = eyy;
                        best = i;
                    }
                }
            }
        }
    }
    if (best >= 0) {
        total_pts += 20;
        sfx_ok();
        set_msg("PULSO +20");
        spawn_ast(best);
        sync_score();
        sync_pat();
        track_dirty = 1;
        hud_dirty = 1;
    }
}
static void step_asteroids(void)
{
    int i, on, y, drift;
    for (i = 0; i < 6; i++) {
        on = ast_on[i];
        if (on) {
            y = ast_y[i];
            y = y + 1;
            ast_y[i] = y;
            drift = rnd(4);
            if (drift == 0) {
                if (ast_x[i] > 0) ast_x[i] = ast_x[i] - 1;
            } else if (drift == 1) {
                if (ast_x[i] < 15) ast_x[i] = ast_x[i] + 1;
            }
            if (y > 7) {
                total_pts += 5;
                spawn_ast(i);
            }
        }
    }
    sync_score();
    sync_pat();
    track_dirty = 1;
    hud_dirty = 1;
}
static void step_crystals(void)
{
    int i, on, y;
    for (i = 0; i < 4; i++) {
        on = cry_on[i];
        if (on) {
            y = cry_y[i];
            y = y + 1;
            cry_y[i] = y;
            if (y > 7)
                spawn_cry(i);
        }
    }
    sync_pat();
    track_dirty = 1;
}
static void play_frame(int input)
{
    int fire, moved, code;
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
        if (move_cool > 0) move_cool--;
        if (act_cool > 0) act_cool--;
        if (invuln_no > 0) invuln_no--;
        moved = 0;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                if (cursor_x > 0) cursor_x--;
                moved = 1;
            } else if (input & MOVE_RIGHT) {
                if (cursor_x < 15) cursor_x++;
                moved = 1;
            } else if (input & MOVE_UP) {
                if (cursor_y > 0) cursor_y--;
                moved = 1;
            } else if (input & MOVE_DOWN) {
                if (cursor_y < 7) cursor_y++;
                moved = 1;
            }
            if (moved) {
                move_cool = 3;
                track_dirty = 1;
                sync_pat();
                code = check_collect();
                if (code != 0) {
                    draw_entities();
                    if (hud_dirty) draw_hud();
                    return;
                }
            }
        }
        if (fire) {
            if (act_cool == 0) {
                act_cool = 12;
                fire_pulse();
            }
        }
        fire_prev = fire;
        if (phase_no == 1) {
            if (ast_cool > 0) ast_cool--;
            if (ast_cool == 0) {
                ast_cool = level_period();
                step_asteroids();
                code = check_collect();
                if (code != 0) {
                    draw_entities();
                    if (hud_dirty) draw_hud();
                    return;
                }
            }
        }
        if (phase_no == 1) {
            if (cry_cool > 0) cry_cool--;
            if (cry_cool == 0) {
                cry_cool = 28;
                step_crystals();
                code = check_collect();
                if (code != 0) {
                    draw_entities();
                    if (hud_dirty) draw_hud();
                    return;
                }
            }
        }
        if (phase_no == 1) {
            if (round_timer > 0) round_timer--;
            if (round_timer == 0)
                lose_life(3);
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
    scat(buf, opt_lives ? "3" : "5");
    scat(buf, " SETOR");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "OUTER SPACE", C_ACC);
    panel_line(1, "ESPACO PROFUNDO", C_TXT);
    panel_line(2, "RECOLHA CRISTAL", C_ACC);
    panel_line(3, "FUJA ASTEROIDES", C_TXT);
    panel_line(4, "6 POR SETOR", C_ACC);
    panel_line(5, "M/FOGO PULSO", C_TXT);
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
    panel_line(2, "M/FOGO PULSO", C_ACC);
    panel_line(3, "CRISTAL VALE 50", C_TXT);
    panel_line(4, "PULSO VALE 20", C_ACC);
    panel_line(5, "ASTEROIDE TIRA", C_TXT);
    panel_line(6, "UMA VIDA", C_ACC);
    panel_line(7, "METADE VIDA +1", C_TXT);
    panel_line(8, "COTA BONUS 300", C_ACC);
    panel_line(9, "E 100 POR VIDA", C_TXT);
    panel_line(10, "Q SO JOYSTICK", C_ACC);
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
    round_no = 3904;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 3;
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
