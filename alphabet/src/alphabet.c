/* ALPHABET ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Wife and Her Husband
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: Alphabet, de
 * P. Styles, type-in ZX81
 * expandido em Sinclair
 * Programs, setembro/outubro
 * de 1982, p. 29; corpo da
 * edicao confere: ajuda de
 * ensino, alfabeto exibido
 * em ordem aleatoria, base
 * laser embaixo, detonar as
 * letras na ordem correta
 * A ate Z, distancia do laser
 * as letras conforme o nivel
 * escolhido, teclas 5 e 8
 * movem a base, errar a
 * letra encerra a tentativa
 * mostrando quantas acertou.
 * Slug alphabet livre no
 * catalogo, repo e todas
 * sequencias (variantes com/
 * sem hifen e titulo
 * conferidos; Alphabet
 * Invaders, Alphabet Game,
 * Alphabet Chart, Alphabet
 * Timer e Alphabetical
 * Sorting sao outros jogos,
 * este ultimo e o Alphabet
 * Sort da p. 46 da mesma
 * edicao; Paintpad, da p. 10
 * da mesma edicao, e
 * Spectrum no corpo).
 * Pasta reservada
 * cogitado-wife-husband/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do corpo da
 * edicao, com adaptacoes
 * declaradas: 26 letras
 * embaralhadas em 2 fileiras
 * de 13, A/Z (ou cima/baixo
 * do joystick) mira a
 * fileira, O/P move a base,
 * M/fogo atira, proxima
 * letra indicada no painel,
 * acerto vale 10, alfabeto
 * completo vale 100 mais o
 * tempo restante, letra
 * errada custa vida mas
 * mantem o progresso, tempo
 * esgotado custa vida e
 * reembaralha, nivel (A)
 * muda a distancia das
 * fileiras e o tempo
 * (120/90/60 s), cota 2/3
 * alfabetos (B). 3 vidas,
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
 * Sequencia 322, ZX 81. Modo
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
         * M lanca luz.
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
/* Taipan: comercio no junco.
/* Alphabet: base laser e as
 * 26 letras embaralhadas em
 * 2 fileiras de 13. O/P move
 * a base, A/Z mira a fileira
 * de cima/baixo, M/fogo
 * atira. Detonar na ordem
 * A ate Z; letra errada
 * custa vida, tempo esgotado
 * custa vida e reembaralha.
 * Nivel (A): distancia das
 * fileiras e tempo 120/90/60.
 * Cota (B): 2/3 alfabetos.
 * pat0=alfabetos pat1=rodada
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=base pat7=proxima
 * pat8=faltam pat9=vivas
 * pat10=cena pat11=rodadas
 * pat12=vidas perdidas
 * pat13=tempo pat14=faltam
 * pat15=evento 1 alfabeto
 * 2 errada 3 acerto 4 tiro
 * 5 metade 6 sem letra
 * 7 cota 8 derrota 9 tempo
 * inv0 base/proxima
 * inv1 alfabetos/tempo
 * inv2 vivas/vidas
 * inv3 faltam/cota ok
 * inv4 proxima/vivas
 * inv5 base/vivas
 * matches=alfabetos
 * nsym=cota ore=acertos
 * ore_price=erros
 * turns=tiros sel_x=base
 * sel_y=proxima
 * grid[pos]=letra+1 se viva */
unsigned char grid[200];
int ore_no, ore_price, year_no;
int letter_no[26];
int alive_no[26];
int base_no, aim_no, next_no;
static int shown_alive[26];
static int shown_base, shown_aim;
static int shot_on, shot_col, shot_row;
static int shot_y, shot_old_y;
static int sec_tick;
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
    if (hud_force) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    } else if (!hud_same(buf, hud_old[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    }
    if (hud_force) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    } else if (!hud_same(msg_buf, hud_old[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}

static int letter_x(int col)
{
#ifdef SG6
    return 1 + col * 5;
#else
    return 5 + col * 9;
#endif
}

static int letter_y(int row)
{
#ifdef SG6
    if (opt_speed == 0) return 16 + row * 8;
    if (opt_speed == 2) return 12 + row * 8;
    return 14 + row * 8;
#else
    if (opt_speed == 0) return 64 + row * 24;
    if (opt_speed == 2) return 48 + row * 24;
    return 56 + row * 24;
#endif
}

static int base_y(void)
{
#ifdef SG6
    return 35;
#else
    return 132;
#endif
}

static void draw_letter(int pos)
{
    int col, row, x, y, alive, letter;
    char buf[2];
    col = pos;
    row = 0;
    if (col >= 13) { col -= 13; row = 1; }
    x = letter_x(col);
    y = letter_y(row);
    alive = alive_no[pos];
    letter = letter_no[pos];
#ifdef SG6
    fillr(x, y, 4, 7, C_BG);
    if (alive) {
        buf[0] = (char)('A' + letter);
        buf[1] = 0;
        draw_text_xy(x, y, buf, C_TXT, 1);
        fillr(x, y + 6, 3, 1, C_GHOST);
    }
#else
    fillr(x, y, 8, 14, C_BG);
    if (alive) {
        buf[0] = (char)('A' + letter);
        buf[1] = 0;
        draw_text_xy(x + 1, y + 1, buf, C_TXT, 2);
        fillr(x + 1, y + 12, 6, 2, C_GHOST);
    }
#endif
    shown_alive[pos] = alive;
}

static void draw_base_at(int col, int on)
{
    int x, y;
    x = letter_x(col);
    y = base_y();
#ifdef SG6
    fillr(x, y - 2, 4, 5, C_BG);
    if (on) {
        fillr(x + 1, y - 2, 2, 2, C_ACC);
        fillr(x, y, 4, 2, C_ACC);
        fillr(x, y + 2, 4, 1, C_TXT);
    }
#else
    fillr(x, y - 4, 8, 12, C_BG);
    if (on) {
        fillr(x + 3, y - 4, 2, 4, C_ACC);
        fillr(x + 1, y, 6, 4, C_ACC);
        fillr(x, y + 4, 8, 4, C_TXT);
    }
#endif
}

static void draw_bolt(int y, int on)
{
    int x;
    x = letter_x(shot_col);
#ifdef SG6
    fillr(x + 1, y, 1, 2, on ? C_TXT : C_BG);
#else
    fillr(x + 3, y, 2, 6, on ? C_TXT : C_BG);
#endif
}

static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "PROX ");
    if (next_no < 26) {
        buf[5] = (char)('A' + next_no);
        buf[6] = 0;
    } else {
        scat(buf, "-");
    }
    pair(buf, " TEMPO ", time_left);
    panel_line(1, buf, C_ACC);
    panel_line(2, aim_no ? "MIRA BAIXO" : "MIRA CIMA",
               C_ACC);
    sb_shown = next_no * 1000 + time_left * 2 + aim_no;
}

static void sync_grid(void)
{
    int i, alive, letter;
    for (i = 0; i < 200; i++) grid[i] = 0;
    for (i = 0; i < 26; i++) {
        alive = alive_no[i];
        letter = letter_no[i];
        if (alive)
            grid[i] = (unsigned char)(letter + 1);
    }
}

static void draw_entities(void)
{
    int i, alive;
    for (i = 0; i < 26; i++) {
        alive = alive_no[i];
        if (shown_alive[i] != alive)
            draw_letter(i);
    }
    if (shown_base != base_no) {
        draw_base_at(shown_base, 0);
        draw_base_at(base_no, 1);
        shown_base = base_no;
    }
    if (sb_shown != next_no * 1000 + time_left * 2 + aim_no)
        draw_info_lines();
}

static void draw_arena(void)
{
    int i;
#ifdef SG6
    fillr(0, 31, 64, 1, C_TXT);
#else
    fillr(2, 46, 124, 2, C_TXT);
    fillr(2, 148, 124, 2, C_TXT);
#endif
    sync_grid();
    for (i = 0; i < 26; i++) draw_letter(i);
    draw_base_at(base_no, 1);
    shown_base = base_no;
    shown_aim = aim_no;
    draw_info_lines();
    panel_line(11, "O/P A/Z M TIRO", C_TXT);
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
    if (won) {
        total_pts += 300 + 100 * lives_no;
        pat[15] = 7;
    }
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "ALFABETO FEITO!", C_ACC);
    else
        panel_line(1, "SEM VIDAS!", C_ACC);
    panel_line(2, "ALPHABET", C_TXT);
    panel_line(3, "ALFABETOS", C_TXT);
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
    int faltam, vivas, i, alive;
    vivas = 0;
    for (i = 0; i < 26; i++) {
        alive = alive_no[i];
        if (alive) vivas++;
    }
    cursor_x = base_no;
    cursor_y = aim_no;
    sel_x = base_no;
    sel_y = next_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)base_no;
    inv_y[0] = (unsigned char)next_no;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)matches_no;
    inv_y[1] = (unsigned char)time_left;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)vivas;
    inv_y[2] = (unsigned char)lives_no;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_on[3] = 1;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)next_no;
    inv_y[4] = (unsigned char)vivas;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)base_no;
    inv_y[5] = (unsigned char)vivas;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[3] = (unsigned char)nsym_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[6] = (unsigned char)base_no;
    pat[7] = (unsigned char)next_no;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)vivas;
    pat[13] = (unsigned char)time_left;
    pat[14] = (unsigned char)faltam;
    sync_grid();
}

static void setup_round(void)
{
    int i, j, tmp;
    pat[11]++;
    year_no++;
    for (i = 0; i < 26; i++) {
        letter_no[i] = i;
        alive_no[i] = 1;
        shown_alive[i] = -1;
    }
    for (i = 25; i > 0; i--) {
        j = rnd(i + 1);
        tmp = letter_no[i];
        letter_no[i] = letter_no[j];
        letter_no[j] = tmp;
    }
    next_no = 0;
    base_no = 6;
    aim_no = 1;
    shot_on = 0;
    sec_tick = 0;
    if (opt_speed == 0)
        time_left = 120;
    else if (opt_speed == 2)
        time_left = 60;
    else
        time_left = 90;
    sb_shown = -1;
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
    nsym_no = opt_lives ? 2 : 3;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    turns_no = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    cursor_x = 0;
    cursor_y = 0;
    pcursor_x = 0;
    pcursor_y = 0;
    setup_round();
    last_result = 0;
    fire_prev = 1;
    move_cool = 0;
    phase_no = 0;
    view_left = 30;
    set_msg("PREPARE!");
    sync_score();
    game_state = 2;
    draw_field();
}

/* pendente em stun_no[5]:
 * 1 retoma igual, 2 derrota,
 * 3 nova rodada, 4 alfabeto
 * feito, 5 vitoria */
static void end_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 50;
    sync_pat();
    hud_dirty = 1;
}

static void lose_life(const char *msg, int ev, int code)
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
        end_pending(2);
    else
        end_pending(code);
}

static void win_round(void)
{
    matches_no++;
    done_no++;
    pat[15] = 1;
    last_result = 1;
    total_pts += 100 + time_left;
    sfx_fanfare();
    set_msg("COMPLETO!");
    if (pat[2] == 0) {
        if (matches_no * 2 >= nsym_no) {
            pat[2] = 1;
            lives_no++;
            pat[15] = 5;
            set_msg("VIDA EXTRA!");
        }
    }
    sync_score();
    sync_pat();
    if (matches_no >= nsym_no)
        end_pending(5);
    else
        end_pending(4);
}

static void apply_pending(void)
{
    int code;
    code = stun_no[5];
    if (code == 2) {
        finish_game(0);
        return;
    }
    if (code == 5) {
        finish_game(1);
        return;
    }
    if (code == 1) {
        phase_no = 1;
        hud_dirty = 1;
        return;
    }
    setup_round();
    phase_no = 0;
    view_left = 30;
    set_msg("PREPARE!");
    draw_field();
}

static void resolve_shot(void)
{
    int pos, alive, letter;
    char buf[24];
    pos = shot_row * 13 + shot_col;
    alive = alive_no[pos];
    letter = letter_no[pos];
    if (!alive) {
        pat[15] = 6;
        set_msg("SEM LETRA AI");
        sfx_bad();
        sync_pat();
        return;
    }
    if (letter == next_no) {
        alive_no[pos] = 0;
        next_no++;
        ore_no++;
        total_pts += 10;
        pat[15] = 3;
        sfx_ok();
        buf[0] = 0;
        scat(buf, "CERTO! ");
        buf[7] = (char)('A' + letter);
        buf[8] = 0;
        set_msg(buf);
        sync_score();
        sync_pat();
        if (next_no >= 26)
            win_round();
        return;
    }
    buf[0] = 0;
    scat(buf, "ERRADA! ERA ");
    buf[12] = (char)('A' + next_no);
    buf[13] = 0;
    lose_life(buf, 2, 1);
}

static void play_frame(int input)
{
    int fire, target_y;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            set_msg("ATIRE ATE Z!");
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else {
        sec_tick++;
        if (sec_tick >= 30) {
            sec_tick = 0;
            time_left--;
            if (time_left <= 0) {
                time_left = 0;
                lose_life("TEMPO ESGOTADO!", 9, 3);
            }
        }
        if (phase_no == 1) {
            if (move_cool > 0) move_cool--;
            if (move_cool == 0) {
                if (input & MOVE_LEFT) {
                    base_no--;
                    if (base_no < 0) base_no = 0;
                    move_cool = 4;
                    sync_pat();
                } else if (input & MOVE_RIGHT) {
                    base_no++;
                    if (base_no > 12) base_no = 12;
                    move_cool = 4;
                    sync_pat();
                } else if (input & MOVE_UP) {
                    aim_no = 0;
                    move_cool = 6;
                    sync_pat();
                } else if (input & MOVE_DOWN) {
                    aim_no = 1;
                    move_cool = 6;
                    sync_pat();
                }
            }
            fire = (input & MOVE_FIRE) ? 1 : 0;
            if (fire) {
                if (!fire_prev) {
                    if (!shot_on) {
                        shot_on = 1;
                        shot_col = base_no;
                        shot_row = aim_no;
#ifdef SG6
                        shot_y = 32;
#else
                        shot_y = 122;
#endif
                        shot_old_y = shot_y;
                        turns_no++;
                        pat[15] = 4;
                        sfx_flag();
                        draw_bolt(shot_y, 1);
                    }
                }
            }
            fire_prev = fire;
            if (shot_on) {
                draw_bolt(shot_old_y, 0);
#ifdef SG6
                shot_y -= 1;
                target_y = letter_y(shot_row) + 6;
#else
                shot_y -= 6;
                target_y = letter_y(shot_row) + 12;
#endif
                if (shot_y <= target_y) {
                    shot_on = 0;
                    draw_letter(shot_row * 13 + shot_col);
                    resolve_shot();
                } else {
                    draw_bolt(shot_y, 1);
                    shot_old_y = shot_y;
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
    panel_line(0, "ALPHABET", C_ACC);
    panel_line(1, "LASER DAS LETRAS", C_TXT);
    panel_line(2, "ATIRE ATE Z", C_ACC);
    panel_line(3, "O/P MOVE BASE", C_TXT);
    panel_line(4, "A/Z MIRA", C_ACC);
    panel_line(5, "M ATIRA", C_TXT);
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
    panel_line(1, "MISTURADAS", C_TXT);
    panel_line(2, "DETONAR NA ORDEM", C_ACC);
    panel_line(3, "A B C ATE Z", C_TXT);
    panel_line(4, "ERRADA CUSTA VIDA", C_ACC);
    panel_line(5, "TEMPO CUSTA VIDA", C_TXT);
    panel_line(6, "NIVEL DISTANCIA", C_ACC);
    panel_line(7, "E O TEMPO", C_TXT);
    panel_line(8, "METADE VIDA +1", C_ACC);
    panel_line(9, "BONUS DA COTA", C_TXT);
    panel_line(10, "H AJUDA", C_ACC);
    panel_line(11, "ENTER VOLTA", C_ACC);
}

static void redraw_play(void)
{
    int i;
    for (i = 0; i < 26; i++) shown_alive[i] = -1;
    sb_shown = -1;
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
    round_no = 32201;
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
