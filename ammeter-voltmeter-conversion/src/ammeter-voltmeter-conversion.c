/* AMMETER & VOLTMETER
 * CONVERSION ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Nurse and the Wolf nao
 * tem edicao ZX81/TS1000
 * confirmada conhecida: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado nas buscas.
 * Substituto: Ammeter &
 * Voltmeter Conversion,
 * type-in ZX81 1K em Sinclair
 * User n. 6, setembro de
 * 1982, p. 30; o corpo da
 * edicao confere: programa
 * p/ o ZX81 de 1K que calcula
 * o resistor p/ converter um
 * medidor em voltimetro ou
 * amperimetro de faixa
 * conhecida, a partir da
 * resistencia do medidor e da
 * corrente de fundo de escala
 * (FSD); voltimetro pede o
 * resistor multiplicador em
 * serie, amperimetro o shunt
 * em paralelo.
 * Slug ammeter-voltmeter-
 * conversion livre no
 * catalogo, repo e todas as
 * sequencias, variantes com
 * e sem hifen; ammeter e
 * voltmeter tambem livres.
 * Candidato descartado:
 * Helicopter Landing, da
 * mesma edicao, reivindicado
 * por outro conversor da
 * sequencia 314 (e com
 * registro ZX80 em indice).
 * Pasta reservada
 * cogitado-nurse-wolf/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada da
 * descricao publica,
 * adaptacoes: medidor com
 * agulha piscando e resistor
 * extra; dados Rm, corrente
 * de fundo de escala e faixa
 * alvo, escolher o resistor
 * certo entre 4 opcoes em
 * ohms (O/P e A/Z escolhem,
 * M/fogo confirma), valores
 * inteiros gerados das
 * formulas, contra o relogio,
 * 2 tentativas por conversao,
 * nivel (A) facil 30 s com
 * a formula, normal 22 s com
 * dica serie/shunt, dificil
 * 15 s sem dica e opcoes
 * proximas. Cota 8/12
 * conversoes (B). 3 vidas,
 * metade da cota da vida
 * extra, bonus 300 da cota
 * e 100 por vida. Q inerte
 * no teclado (baixo do
 * joystick 1). ESPACO pausa
 * (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 314, ZX 81. Modo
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
/* CG6: fundo azul, fio e
 * texto amarelos, medidor e
 * resistor extra vermelhos,
 * resistor verde */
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
 * row 0..11 nas telas; no jogo, pos e o y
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
         * M confirma.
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
/* AMMETER & VOLTMETER
 * CONVERSION: medidor com
 * agulha piscando e resistor
 * extra. Modo 0 voltimetro:
 * multiplicador em serie
 * R = Vmax/Ifs - Rm (Ifs em
 * mA, Vmax em V). Modo 1
 * amperimetro: shunt em
 * paralelo R = Rm X Ifs /
 * (Imax - Ifs) (mA). Dados
 * Rm, Ifs e faixa alvo,
 * escolher R entre 4 opcoes
 * em ohms. O/P e A/Z movem
 * a escolha, M/fogo
 * confirma. Nivel (A): facil
 * 30 s e formula, normal
 * 22 s e dica serie/shunt,
 * dificil 15 s, sem dica e
 * opcoes proximas. Duas
 * tentativas por conversao:
 * o 2o erro, ou o tempo
 * esgotado, custa uma vida.
 * Acerto vale 50 mais 2 por
 * segundo restante. Cota
 * (B): 8/12 conversoes.
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida.
 * board_no[0]=modo (0 volt,
 * 1 amp), board_no[1..4]=
 * opcoes, board_no[5]=certo,
 * board_no[6]=Rm,
 * board_no[7]=Ifs mA,
 * board_no[8]=alvo (V ou mA),
 * board_no[9]=certo,
 * board_no[10]=modo,
 * board_no[11]=razao alvo/Ifs,
 * card_state[0]=opcao certa,
 * card_state[1..4]=eliminada.
 * grid: 1 fio, 3 resistor,
 * 6 medidor.
 * pat0 acertos pat1 pergunta
 * pat2 metade pat3 cota
 * pat4 baixo joy pat5 cota ok
 * pat6 escolha pat7 pisca
 * pat8 faltam pat9 modo
 * pat10 cena pat11 perguntas
 * pat12 vidas perdidas
 * pat13 limite tempo
 * pat14 faltam
 * pat15 evento 1 acertou
 * 4 confirmou 5 metade
 * 7 cota 8 perdeu vida
 * 9 moveu escolha 10 errou
 * 11 tempo esgotado
 * inv0 modo/opcao certa
 * inv1 escolha/certa
 * inv2 tentativas/vidas
 * inv3 faltam/cota ok
 * inv4 perguntas/limite
 * inv5 pergunta/tempo
 * matches=acertos nsym=cota
 * ore=respostas
 * ore_price=vidas perdidas
 * weight=tentativas
 * limit=tempo por conversao
 * hung=perguntas
 * slot=escolha
 * round_timer=tempo restante
 * ncats=4 opcoes */
unsigned char grid[200];
int ore_no, ore_price, year_no;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int ncats_no;
int board_no[100];
int card_state[100];
static int prev_target;
static int flash_on;
static char hud_old[3][24];
static int hud_force;
static const char *circ_row[6] = {
    "                    ",
    "  +----RRRR-----+   ",
    "  MM            RR  ",
    "  MM            RR  ",
    "  +-------------+   ",
    "                    "
};
/* pares Ifs (mA) e faixa:
 * voltimetro Vmax (V) e
 * amperimetro Imax (mA),
 * razoes inteiras p/ R exato */
static const int volt_ifs[6] = { 1, 2, 5, 10, 1, 5 };
static const int volt_max[6] = { 3, 10, 15, 30, 10, 50 };
static const int amp_ifs[6] = { 1, 2, 5, 10, 1, 5 };
static const int amp_max[6] = {
    100, 200, 500, 1000, 1000, 5000
};
static const int shunt_tab[4] = { 1, 2, 5, 10 };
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
        panel_line(11, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
#if defined(SG6)
#define K_WIRE   1
#define K_BATT   3
#define K_RES    0
#define K_LAMP   3
#define K_FLASH  1
#define ARENA_X0 2
#define COLW     3
#define MAP_Y    16
#define ROWH     2
#elif defined(MONO)
#define K_WIRE   0
#define K_BATT   0
#define K_RES    0
#define K_LAMP   0
#define K_FLASH  1
#define ARENA_X0 4
#define COLW     6
#define MAP_Y    64
#define ROWH     8
#else
#define K_WIRE   1
#define K_BATT   3
#define K_RES    0
#define K_LAMP   3
#define K_FLASH  1
#define ARENA_X0 4
#define COLW     6
#define MAP_Y    64
#define ROWH     8
#endif
static void set_cell(int x, int y, unsigned char v)
{
    int idx;
    idx = y * 20 + x;
    grid[idx] = v;
}
static char circ_char(int x, int y)
{
    const char *row;
    row = circ_row[y];
    return row[x];
}
static void draw_cell(int x, int y)
{
    int px, py;
    char ch;
    px = ARENA_X0 + x * COLW;
    py = MAP_Y + y * ROWH;
    ch = circ_char(x, y);
    fillr(px, py, COLW, ROWH, C_BG);
    if (ch == ' ') {
        set_cell(x, y, 0);
        return;
    }
    if (ch == 'M') {
        set_cell(x, y, 6);
#ifdef SG6
        fillr(px, py, COLW, ROWH, K_BATT);
        if (flash_on)
            fillr(px + 1, py, 1, ROWH, K_FLASH);
#else
        fillr(px, py, 6, 8, K_BATT);
        fillr(px + 1, py + 1, 4, 6, K_FLASH);
        if (flash_on)
            fillr(px + 3, py + 1, 1, 4, K_BATT);
        else
            fillr(px + 1, py + 4, 3, 1, K_BATT);
#endif
        return;
    }
    if (ch == 'R') {
        set_cell(x, y, 3);
        if (x >= 16) {
            /* resistor extra pisca */
#ifdef SG6
            fillr(px, py, COLW, ROWH,
                  flash_on ? K_LAMP : K_FLASH);
#else
            fillr(px + 1, py, 4, 8,
                  flash_on ? K_LAMP : K_FLASH);
            fillr(px + 2, py + 2, 2, 4,
                  flash_on ? K_FLASH : K_LAMP);
#endif
            return;
        }
#ifdef SG6
        fillr(px, py, 1, 1, K_RES);
        fillr(px + 1, py + 1, 1, 1, K_RES);
        fillr(px + 2, py, 1, 1, K_RES);
#else
        fillr(px, py + 1, 2, 2, K_RES);
        fillr(px + 2, py + 4, 2, 2, K_RES);
        fillr(px + 4, py + 1, 2, 2, K_RES);
#endif
        return;
    }
    set_cell(x, y, 1);
    if (ch == '-') {
#ifdef SG6
        fillr(px, py, COLW, 1, K_WIRE);
#else
        fillr(px, py + 3, COLW, 2, K_WIRE);
#endif
    } else if (ch == '|') {
#ifdef SG6
        fillr(px + 1, py, 1, ROWH, K_WIRE);
#else
        fillr(px + 2, py, 2, ROWH, K_WIRE);
#endif
    } else {
#ifdef SG6
        fillr(px, py, COLW, 1, K_WIRE);
        fillr(px + 1, py, 1, ROWH, K_WIRE);
#else
        fillr(px, py + 3, COLW, 2, K_WIRE);
        fillr(px + 2, py, 2, ROWH, K_WIRE);
#endif
    }
}
static void draw_target(void)
{
    draw_cell(17, 2);
    draw_cell(17, 3);
    draw_cell(16, 2);
    draw_cell(16, 3);
    draw_cell(2, 2);
    draw_cell(2, 3);
    draw_cell(3, 2);
    draw_cell(3, 3);
}
static void draw_options(void)
{
    int i, opt, elim;
    char buf[24];
    for (i = 0; i < 4; i++) {
        opt = board_no[i + 1];
        elim = card_state[i + 1];
        buf[0] = 0;
        if (elim)
            scat(buf, "X ");
        else if (i == cursor_x)
            scat(buf, "> ");
        else
            scat(buf, "  ");
        pair(buf, "", opt);
        scat(buf, " ");
        scat(buf, "OHM");
        panel_line(7 + i, buf,
                   i == cursor_x ? C_ACC : C_TXT);
    }
}
static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "P", year_no);
    pair(buf, " TEMPO ", round_timer);
    pair(buf, " T", weight_no);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    if (board_no[0] == 0) {
        scat(buf, "VOLT ");
        pair(buf, "", board_no[8]);
        scat(buf, "V R=?");
    } else {
        scat(buf, "AMP ");
        pair(buf, "", board_no[8]);
        scat(buf, "MA R=?");
    }
    panel_line(2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RM=", board_no[6]);
    pair(buf, " IFS=", board_no[7]);
    scat(buf, "MA");
    panel_line(3, buf, C_ACC);
    sb_shown = year_no * 10000 + round_timer * 100
        + weight_no * 10 + opt_speed;
}
static void draw_arena(void)
{
    int x, y;
    for (x = 0; x < 20; x++)
        for (y = 0; y < 6; y++)
            draw_cell(x, y);
    draw_options();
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
        panel_line(0, "MEDIDORES CERTOS", C_ACC);
    else
        panel_line(0, "SEM VIDAS", C_ACC);
    panel_line(1, "CONVERSION", C_TXT);
    panel_line(2, "CONVERSOES", C_TXT);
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
    slot_no = cursor_x;
    sel_x = board_no[0];
    sel_y = card_state[0];
    cursor_y = card_state[0];
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)board_no[0];
    inv_y[0] = (unsigned char)card_state[0];
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)cursor_x;
    inv_y[1] = (unsigned char)card_state[0];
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
    inv_y[4] = (unsigned char)limit_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)year_no;
    inv_y[5] = (unsigned char)round_timer;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)(flash_on ? 1 : 0);
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)board_no[0];
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
}
static int opt_used(int v, int n)
{
    int i, o;
    for (i = 0; i < n; i++) {
        o = board_no[i + 1];
        if (o == v)
            return 1;
    }
    return 0;
}
static const char *formula_hint(void)
{
    if (board_no[0] == 0)
        return "R = V/I - RM";
    return "R=RM X I/(F-I)";
}
static void setup_round(void)
{
    int i, placed, certa, tmp;
    int modo, par, certo;
    int rm, ifs, alvo, razao, total;
    int passo, cand, k, ini;
    pat[11]++;
    year_no++;
    hung_no++;
    ncats_no = 4;
    if (opt_speed == 0)
        limit_no = 30;
    else if (opt_speed == 2)
        limit_no = 15;
    else
        limit_no = 22;
    modo = rnd(2);
    par = rnd(6);
    if (modo == 0) {
        /* voltimetro: multiplicador
         * em serie R = V/Ifs - Rm */
        ifs = volt_ifs[par];
        alvo = volt_max[par];
        /* alvo divisivel por ifs:
         * dividir antes evita
         * overflow de int 16 bits */
        total = alvo / ifs;
        total = total * 1000;
        if (opt_speed == 2)
            rm = total / 5;
        else
            rm = total / 10;
        certo = total - rm;
        razao = total;
    } else {
        /* amperimetro: shunt em
         * paralelo, certo pequeno
         * e Rm = certo X (razao-1) */
        ifs = amp_ifs[par];
        alvo = amp_max[par];
        razao = alvo / ifs;
        tmp = rnd(4);
        certo = shunt_tab[tmp];
        rm = razao - 1;
        rm = rm * certo;
    }
    for (i = 0; i < 100; i++) {
        board_no[i] = 0;
        card_state[i] = 0;
    }
    board_no[0] = modo;
    board_no[5] = certo;
    board_no[6] = rm;
    board_no[7] = ifs;
    board_no[8] = alvo;
    board_no[9] = certo;
    board_no[10] = modo;
    board_no[11] = razao;
    prev_target = modo;
    board_no[1] = certo;
    placed = 1;
    if (opt_speed == 2)
        passo = certo / 20;
    else if (opt_speed == 1)
        passo = certo / 10;
    else
        passo = certo / 5;
    if (passo < 1) passo = 1;
    ini = rnd(8);
    k = 0;
    while (placed < 4 && k < 40) {
        int m;
        m = (ini + k) % 8;
        k++;
        if (m == 0) cand = certo + passo;
        else if (m == 1) cand = certo - passo;
        else if (m == 2) cand = certo + passo * 2;
        else if (m == 3) cand = certo - passo * 2;
        else if (m == 4) cand = certo + passo * 3;
        else if (m == 5)
            cand = opt_speed == 2
                ? certo - passo * 3 : certo * 2;
        else if (m == 6)
            cand = opt_speed == 2
                ? certo - passo * 4 : certo / 2;
        else cand = certo + passo * 4;
        if (cand > 0 && !opt_used(cand, placed)) {
            board_no[placed + 1] = cand;
            placed++;
        }
    }
    while (placed < 4) {
        cand = certo + placed * passo + placed;
        if (!opt_used(cand, placed)) {
            board_no[placed + 1] = cand;
            placed++;
        }
    }
    /* embaralha as 4 opcoes */
    for (i = 0; i < 4; i++) {
        int j;
        j = rnd(4);
        tmp = board_no[i + 1];
        board_no[i + 1] = board_no[j + 1];
        board_no[j + 1] = tmp;
    }
    certa = 0;
    for (i = 0; i < 4; i++) {
        tmp = board_no[i + 1];
        if (tmp == certo)
            certa = i;
    }
    card_state[0] = certa;
    weight_no = 2;
    time_left = limit_no * 30;
    round_timer = limit_no;
    cursor_x = 0;
    flash_on = 1;
    phase_no = 1;
    view_left = 0;
    act_cool = 0;
    sb_shown = -1;
    sync_pat();
    if (opt_speed == 0)
        set_msg(formula_hint());
    else if (opt_speed == 1)
        set_msg("SERIE OU SHUNT");
    else
        set_msg("SEM DICA CALCULE");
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
    nsym_no = opt_lives ? 8 : 12;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    hung_no = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    prev_target = -1;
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
static void answer(void)
{
    int elim;
    if (phase_no != 1)
        return;
    elim = card_state[cursor_x + 1];
    if (elim) {
        set_msg("JA ELIMINADA!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    ore_no++;
    pat[15] = 4;
    if (cursor_x == card_state[0]) {
        matches_no++;
        done_no = matches_no;
        turns_no++;
        total_pts += 50 + round_timer * 2;
        pat[15] = 1;
        set_msg("ACERTOU O VALOR!");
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
        hud_dirty = 1;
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
        return;
    }
    weight_no--;
    card_state[cursor_x + 1] = 1;
    draw_options();
    if (weight_no > 0) {
        pat[15] = 10;
        set_msg("ERROU! TENTE OUTRA");
        sfx_bad();
        /* move a escolha p/ a
         * proxima opcao livre */
        cursor_x = (cursor_x + 1) % 4;
        elim = card_state[cursor_x + 1];
        if (elim)
            cursor_x = (cursor_x + 1) % 4;
        draw_options();
        sync_pat();
        hud_dirty = 1;
    } else {
        lose_life("ERA OUTRO VALOR!", 8);
    }
}
static void move_sel(int d)
{
    int elim, passos;
    passos = 0;
    cursor_x += d;
    if (cursor_x < 0) cursor_x = 3;
    if (cursor_x > 3) cursor_x = 0;
    elim = card_state[cursor_x + 1];
    while (elim && passos < 4) {
        cursor_x += d;
        if (cursor_x < 0) cursor_x = 3;
        if (cursor_x > 3) cursor_x = 0;
        elim = card_state[cursor_x + 1];
        passos++;
    }
    pat[15] = 9;
    draw_options();
    sync_pat();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, now_sb, novo_flash;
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
        novo_flash = (frame_no % 30) < 15 ? 1 : 0;
        if (novo_flash != flash_on) {
            flash_on = novo_flash;
            draw_target();
            pat[7] = (unsigned char)flash_on;
        }
        if (time_left > 0) {
            time_left--;
            round_timer = (time_left + 29) / 30;
            if (time_left == 0) {
                round_timer = 0;
                lose_life("TEMPO ESGOTADO!", 11);
            }
        }
        if (phase_no == 1) {
            if (move_cool > 0) move_cool--;
            if (move_cool == 0) {
                if (input & MOVE_LEFT) {
                    move_sel(-1);
                    move_cool = 3;
                } else if (input & MOVE_RIGHT) {
                    move_sel(1);
                    move_cool = 3;
                } else if (input & MOVE_UP) {
                    move_sel(-1);
                    move_cool = 3;
                } else if (input & MOVE_DOWN) {
                    move_sel(1);
                    move_cool = 3;
                }
            }
            fire = (input & MOVE_FIRE) ? 1 : 0;
            if (fire && !fire_prev)
                answer();
            fire_prev = fire;
            sync_pat();
        }
    }
    now_sb = year_no * 10000 + round_timer * 100
        + weight_no * 10 + opt_speed;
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
    scat(buf, opt_lives ? "8" : "12");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "AMMETER", C_ACC);
    panel_line(1, "VOLTMETER", C_TXT);
    panel_line(2, "CONVERSION", C_ACC);
    panel_line(3, "SHUNT OU SERIE", C_TXT);
    panel_line(4, "O/P A/Z ESCOLHE", C_ACC);
    panel_line(5, "M CONFIRMA", C_TXT);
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
    panel_line(1, "VOLT R=V/I-RM", C_TXT);
    panel_line(2, "AMP R=RM.I/(F-I)", C_ACC);
    panel_line(3, "RM E IFS DADOS", C_TXT);
    panel_line(4, "ACHE O RESISTOR", C_ACC);
    panel_line(5, "4 OPCOES", C_TXT);
    panel_line(6, "2 TENTATIVAS", C_ACC);
    panel_line(7, "TEMPO ESGOTADO", C_TXT);
    panel_line(8, "CUSTA UMA VIDA", C_ACC);
    panel_line(9, "FACIL FORMULA", C_TXT);
    panel_line(10, "DIFICIL SEM DICA", C_ACC);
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
    round_no = 31401;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 8;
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
