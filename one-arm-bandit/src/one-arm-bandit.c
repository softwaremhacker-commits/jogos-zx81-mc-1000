/* ONE-ARM BANDIT ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Man and the Weasel nao
 * tem edicao ZX81/TS1000
 * distinta confirmada nas
 * buscas: e fabula classica,
 * sem jogo ZX81 localizado.
 * Substituto: One-Arm Bandit,
 * de Andrew Jackson e Paul
 * Jenner, type-in ZX81 16K em
 * Sinclair Programs, nov/dez
 * de 1982, p. 33; o corpo da
 * edicao confere: alinhar as
 * letras dos tres rolos;
 * jackpot da a aposta 50-50
 * (ganhar 5p ou perder 10);
 * diagonal vale 5 pontos;
 * de vez em quando vem a
 * opcao de empurrar (nudge)
 * tres letras, 1/2/3 sobe o
 * rolo, Q/W/E desce, N nao
 * empurra.
 * Slug one-arm-bandit livre
 * no catalogo, repo e todas
 * as sequencias (Bandit do
 * Hartnell, Slot Machine e
 * Fruit Machine ja convertidos
 * sao outros jogos).
 * Candidatos descartados na
 * varredura da mesma edicao:
 * Prime Numbers (no corpo e
 * Prime Factors, ZX80 sem
 * expansao), City Bomber e
 * Music Machine nao usados.
 * Pasta reservada
 * the-man-and-the-weasel/
 * renomeada p/ one-arm-bandit/
 * apos confirmar destino
 * livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada da descricao
 * publica, adaptacoes: rolos
 * A-E com 3 linhas visiveis
 * (diagonais dos 3x3), nudge
 * em todo giro com orcamento
 * por nivel (facil 5, normal
 * 3, dificil 2) escolhendo o
 * rolo com O/P e empurrando
 * com A/Z (Q inerte: baixo do
 * joystick 1), giro custa 5
 * (dificil 10) de banca que
 * comeca em 50, jackpot +30
 * com aposta +50/-30,
 * diagonal +10, par +5,
 * banca de 200 fecha uma
 * banca, falencia custa vida.
 * Cota 2/3 bancas (B). 3
 * vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida.
 * ESPACO pausa (ENTER/R/T),
 * H ajuda. Quem comeca
 * escolhe controle, sem
 * misturar. pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 313, ZX 81. Modo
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
/* CG6: fundo azul, maquina
 * vermelha, janela amarela,
 * letras azuis, verde sel. */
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
/* One-Arm Bandit: tres rolos
 * de letras A-E, como no
 * type-in. M/fogo puxa a
 * alavanca (giro custa 5,
 * dificil 10); os rolos param
 * um a um e vem a fase de
 * empurrar (nudge do
 * original): O/P escolhe o
 * rolo, A/Z empurra a letra
 * um passo, M/fogo avalia.
 * Orcamento de empurroes por
 * nivel: facil 5, normal 3
 * (o do original), dificil 2.
 * Premios na linha central e
 * nas diagonais dos 3x3:
 * jackpot (3 iguais) +30 de
 * banca e 100 pontos, com a
 * aposta 50-50 do original
 * (+50 ou -30 de banca);
 * diagonal +10 e 50 pontos
 * (os 5p do original x10);
 * par central +5 e 20 pontos
 * (acrescimo). Banca comeca
 * em 50; chegar a 200 fecha
 * uma banca (banca volta a
 * 50) e sem banca p/ girar
 * custa uma vida. Cota (B):
 * 2/3 bancas. 3 vidas, metade
 * da cota da vida extra,
 * bonus 300 da cota e 100
 * por vida restante.
 * board_no[0..2]=letra central
 * de cada rolo (0..4 = A..E),
 * board_no[3]=premio avaliado
 * (0 nada 1 par 2 diagonal
 * 3 jackpot), board_no[4]=
 * custo do giro.
 * card_state[0]=escolha da
 * aposta (0 coletar 1 apostar)
 * grid: celulas dos rolos
 * guardam letra+1 (3x3).
 * pat0 bancas pat1 giros
 * pat2 metade pat3 cota
 * pat4 baixo joy pat5 cota ok
 * pat6 rolo escolhido
 * pat7 fase pat8 faltam
 * pat9 banco/10 pat10 cena
 * pat11 premios pat12 vidas
 * perdidas pat13 empurroes
 * pat14 faltam
 * pat15 evento 1 premio
 * 2 giro 3 empurrou
 * 4 avaliou 5 metade
 * 6 aposta ganhou
 * 7 cota 8 perdeu vida
 * 9 moveu escolha
 * 10 sem premio
 * 11 aposta perdeu
 * 12 jackpot 13 diagonal
 * 14 par 15 banca fechada
 * inv0 letras rolo 0/1
 * inv1 letra rolo 2/premio
 * inv2 empurroes/vidas
 * inv3 faltam/cota ok
 * inv4 premios/orcamento
 * inv5 giros/banco
 * matches=bancas nsym=cota
 * ore=giros ore_price=vidas
 * perdidas weight=empurroes
 * restantes limit=orcamento
 * hung=premios year=banco
 * slot=rolo escolhido
 * round_timer=banco
 * ncats=3 rolos */
unsigned char grid[200];
int ore_no, ore_price, year_no;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int ncats_no;
int board_no[100];
int card_state[100];
static int spin_left;
static int lever_on;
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
        panel_line(11, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
#if defined(SG6)
#define K_BODY   3
#define K_WIN    1
#define K_LETTER 0
#define K_CENTER 2
#define K_SEL    3
#define K_LEVER  1
#define K_KNOB   3
#define K_BAR    0
#define REEL_X0  4
#define REEL_DX  20
#define REEL_W   16
#define REEL_Y   13
#define ROW_H    8
#define LET_DX   6
#define LET_DY   1
#elif defined(MONO)
#define K_BODY   0
#define K_WIN    1
#define K_LETTER 0
#define K_CENTER 0
#define K_SEL    0
#define K_LEVER  0
#define K_KNOB   0
#define K_BAR    0
#define REEL_X0  6
#define REEL_DX  38
#define REEL_W   30
#define REEL_Y   52
#define ROW_H    24
#define LET_DX   9
#define LET_DY   2
#else
#define K_BODY   3
#define K_WIN    1
#define K_LETTER 2
#define K_CENTER 3
#define K_SEL    0
#define K_LEVER  1
#define K_KNOB   3
#define K_BAR    0
#define REEL_X0  6
#define REEL_DX  38
#define REEL_W   30
#define REEL_Y   52
#define ROW_H    24
#define LET_DX   9
#define LET_DY   2
#endif
static int spin_cost(void)
{
    return opt_speed == 2 ? 10 : 5;
}
static int reel_letter(int reel, int row)
{
    int v;
    v = board_no[reel] + row - 1;
    v = v % 5;
    if (v < 0) v += 5;
    return v;
}
static void set_grid_reel(int reel, int row, unsigned char v)
{
    int idx;
    idx = row * 20 + reel;
    grid[idx] = v;
}
static void draw_reel_cell(int reel, int row)
{
    int px, py, letra;
    char buf[2];
    px = REEL_X0 + reel * REEL_DX;
    py = REEL_Y + row * ROW_H;
    letra = reel_letter(reel, row);
    set_grid_reel(reel, row, (unsigned char)(letra + 1));
    fillr(px, py, REEL_W, ROW_H, K_WIN);
    if (row == 1) {
        /* linha de premio */
#ifdef SG6
        fillr(px, py, REEL_W, 1, K_CENTER);
        fillr(px, py + ROW_H - 1, REEL_W, 1, K_CENTER);
#else
        fillr(px, py, REEL_W, 2, K_CENTER);
        fillr(px, py + ROW_H - 2, REEL_W, 2, K_CENTER);
#endif
    }
    if (reel == cursor_x && phase_no == 3) {
#ifdef SG6
        fillr(px, py, 1, ROW_H, K_SEL);
        fillr(px + REEL_W - 1, py, 1, ROW_H, K_SEL);
#else
        fillr(px, py, 2, ROW_H, K_SEL);
        fillr(px + REEL_W - 2, py, 2, ROW_H, K_SEL);
#endif
    }
    buf[0] = (char)('A' + letra);
    buf[1] = 0;
#ifdef SG6
    draw_text_xy(px + LET_DX, py + LET_DY, buf, K_LETTER, 1);
#else
    draw_text_xy(px + LET_DX, py + LET_DY, buf, K_LETTER, 4);
#endif
}
static void draw_reel(int reel)
{
    int row;
    for (row = 0; row < 3; row++)
        draw_reel_cell(reel, row);
}
static void draw_reels(void)
{
    int reel;
    for (reel = 0; reel < 3; reel++)
        draw_reel(reel);
}
static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "BANCO ", year_no);
    pair(buf, " GIRO ", ore_no);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    if (phase_no == 4) {
        scat(buf, card_state[0] ? "> APOSTAR" : "> COLETAR");
    } else if (phase_no == 3) {
        pair(buf, "EMPURRA ", weight_no);
        pair(buf, " ROLO ", cursor_x + 1);
    } else if (phase_no == 2) {
        scat(buf, "GIRANDO...");
    } else {
        pair(buf, "GIRO CUSTA ", spin_cost());
    }
    panel_line(2, buf, C_TXT);
    sb_shown = year_no * 1000 + ore_no * 10 + phase_no;
    sb_shown = sb_shown * 100 + weight_no * 10 + cursor_x;
    sb_shown = sb_shown * 10 + card_state[0];
}
static void draw_machine(void)
{
    int i;
#ifdef SG6
    fillr(2, 12, 60, 27, K_BODY);
    fillr(2, 12, 60, 1, K_LEVER);
    /* alavanca a direita */
    fillr(61, 14, 2, 16, K_LEVER);
    fillr(60, lever_on ? 28 : 12, 4, 4, K_KNOB);
    /* barra da banca: 200 = cheia */
    fillr(2, 40, 60, 2, K_WIN);
    i = year_no * 60 / 200;
    if (i > 60) i = 60;
    if (i < 0) i = 0;
    fillr(2, 40, i, 2, K_BAR);
#else
    fillr(4, 44, 112, 88, K_BODY);
    fillr(4, 44, 112, 4, K_LEVER);
    fillr(4, 128, 112, 4, K_LEVER);
    /* alavanca a direita */
    fillr(119, 56, 3, 56, K_LEVER);
    fillr(116, lever_on ? 108 : 48, 9, 9, K_KNOB);
    /* barra da banca: 200 = cheia */
    fillr(4, 140, 112, 6, K_WIN);
    i = year_no * 112 / 200;
    if (i > 112) i = 112;
    if (i < 0) i = 0;
    fillr(4, 140, i, 6, K_BAR);
#endif
    draw_reels();
    sb_shown = -1;
    draw_info_lines();
    pat[10] = 1;
    hud_force = 1;
    hud_dirty = 1;
}
static void draw_field(void)
{
    clear_screen();
    draw_machine();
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
        panel_line(0, "BANCAS FECHADAS", C_ACC);
    else
        panel_line(0, "SEM BANCA", C_ACC);
    panel_line(1, "ONE-ARM BANDIT", C_TXT);
    panel_line(2, "BANCAS", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(3, buf, C_TXT);
        buf[0] = 0; pair(buf, "GIROS ", ore_no);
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
    sel_y = board_no[1];
    cursor_y = board_no[2];
    round_timer = year_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)board_no[0];
    inv_y[0] = (unsigned char)board_no[1];
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)board_no[2];
    inv_y[1] = (unsigned char)board_no[3];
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
    inv_x[5] = (unsigned char)ore_no;
    inv_y[5] = (unsigned char)(year_no / 10);
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)ore_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)phase_no;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)(year_no / 10);
    pat[11] = (unsigned char)hung_no;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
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
    for (i = 0; i < 100; i++) {
        board_no[i] = 0;
        card_state[i] = 0;
    }
    for (i = 0; i < 200; i++) grid[i] = 0;
    nsym_no = opt_lives ? 2 : 3;
    if (opt_speed == 0)
        limit_no = 5;
    else if (opt_speed == 2)
        limit_no = 2;
    else
        limit_no = 3;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    hung_no = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 50;
    turns_no = 0;
    weight_no = limit_no;
    ncats_no = 3;
    cursor_x = 0;
    pcursor_x = 0;
    pcursor_y = 0;
    board_no[0] = 0;
    board_no[1] = 1;
    board_no[2] = 2;
    board_no[3] = 0;
    board_no[4] = spin_cost();
    lever_on = 0;
    spin_left = 0;
    phase_no = 1;
    view_left = 0;
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    sync_pat();
    set_msg("PUXA A ALAVANCA");
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 5;
    view_left = 45;
    act_cool = 15;
    sync_pat();
    hud_dirty = 1;
}
static void after_prize(void)
{
    /* banca fechada? falencia?
     * senao volta p/ o giro */
    if (year_no >= 200) {
        matches_no++;
        done_no = matches_no;
        turns_no++;
        total_pts += 200 + (year_no - 200);
        year_no = 50;
        pat[15] = 15;
        set_msg("BANCA FECHADA!");
        sfx_fanfare();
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
            set_msg("COTA CUMPRIDA!");
            end_pending(3);
            return;
        }
        end_pending(1);
        return;
    }
    if (year_no < spin_cost()) {
        lives_no--;
        ore_price++;
        pat[12]++;
        pat[15] = 8;
        sfx_boom();
        last_result = 0;
        if (lives_no <= 0) {
            set_msg("SEM BANCA!");
            sync_pat();
            end_pending(2);
        } else {
            year_no = 50;
            set_msg("FALIU! BANCA 50");
            sync_pat();
            end_pending(1);
        }
        hud_dirty = 1;
        return;
    }
    end_pending(1);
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
        phase_no = 1;
        lever_on = 0;
        weight_no = limit_no;
        board_no[3] = 0;
        card_state[0] = 0;
        set_msg("PUXA A ALAVANCA");
        sync_pat();
        draw_field();
    }
}
static int prize_kind(void)
{
    int a, b, c;
    a = board_no[0];
    b = board_no[1];
    c = board_no[2];
    if (a == b && b == c)
        return 3;
    /* diagonais dos 3x3:
     * topo-esq, centro, baixo-dir
     * e baixo-esq, centro, topo-dir */
    if (reel_letter(0, 0) == b && reel_letter(2, 2) == b)
        return 2;
    if (reel_letter(0, 2) == b && reel_letter(2, 0) == b)
        return 2;
    if (a == b || b == c || a == c)
        return 1;
    return 0;
}
static void evaluate(void)
{
    int kind;
    kind = prize_kind();
    board_no[3] = kind;
    pat[15] = 4;
    if (kind == 3) {
        hung_no++;
        year_no += 30;
        total_pts += 100;
        pat[15] = 12;
        card_state[0] = 0;
        phase_no = 4;
        set_msg("JACKPOT! APOSTA?");
        sfx_fanfare();
        sync_score();
        sync_pat();
        draw_machine();
        hud_dirty = 1;
        return;
    }
    if (kind == 2) {
        hung_no++;
        year_no += 10;
        total_pts += 50;
        pat[15] = 13;
        set_msg("DIAGONAL! +10");
        sfx_ok();
    } else if (kind == 1) {
        hung_no++;
        year_no += 5;
        total_pts += 20;
        pat[15] = 14;
        set_msg("PAR! +5");
        sfx_ok();
    } else {
        pat[15] = 10;
        set_msg("SEM PREMIO");
        sfx_bad();
    }
    sync_score();
    sync_pat();
    draw_machine();
    hud_dirty = 1;
    after_prize();
}
static void gamble(void)
{
    if (card_state[0] == 0) {
        pat[15] = 1;
        set_msg("COLETOU JACKPOT");
        sfx_ok();
    } else if (rnd(2) == 0) {
        year_no += 50;
        total_pts += 50;
        pat[15] = 6;
        set_msg("APOSTA GANHA +50");
        sfx_fanfare();
    } else {
        year_no -= 30;
        pat[15] = 11;
        set_msg("APOSTA PERDE -30");
        sfx_boom();
    }
    sync_score();
    sync_pat();
    draw_machine();
    hud_dirty = 1;
    after_prize();
}
static void start_spin(void)
{
    year_no -= spin_cost();
    board_no[4] = spin_cost();
    ore_no++;
    pat[15] = 2;
    lever_on = 1;
    phase_no = 2;
    spin_left = 24;
    weight_no = limit_no;
    board_no[3] = 0;
    set_msg("GIRANDO...");
    sfx_flag();
    sync_pat();
    draw_machine();
    hud_dirty = 1;
}
static void nudge(int d)
{
    int v;
    if (weight_no <= 0) {
        set_msg("SEM EMPURROES!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    weight_no--;
    v = board_no[cursor_x] + d;
    v = v % 5;
    if (v < 0) v += 5;
    board_no[cursor_x] = v;
    pat[15] = 3;
    sfx_ok();
    sync_pat();
    draw_reel(cursor_x);
    draw_info_lines();
    hud_dirty = 1;
}
static void move_sel(int d)
{
    int old;
    old = cursor_x;
    cursor_x += d;
    if (cursor_x < 0) cursor_x = 2;
    if (cursor_x > 2) cursor_x = 0;
    pat[15] = 9;
    draw_reel(old);
    draw_reel(cursor_x);
    draw_info_lines();
    sync_pat();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, now_sb, reel;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    fire = (input & MOVE_FIRE) ? 1 : 0;
    if (phase_no == 5) {
        fire_prev = fire;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else if (phase_no == 2) {
        /* rolos giram e param um a
         * um: reel i para quando
         * spin_left <= 24-8*(i+1) */
        spin_left--;
        for (reel = 0; reel < 3; reel++) {
            if (spin_left > 16 - reel * 8) {
                if ((frame_no + reel) % 2 == 0) {
                    board_no[reel] =
                        (board_no[reel] + 1) % 5;
                    draw_reel(reel);
                }
            }
        }
        if (spin_left == 16 || spin_left == 8 ||
            spin_left == 0)
            sfx_ok();
        if (spin_left <= 0) {
            phase_no = 3;
            lever_on = 0;
            cursor_x = 0;
            weight_no = limit_no;
            set_msg("EMPURRE E AVALIE");
            sync_pat();
            draw_machine();
            hud_dirty = 1;
        }
        fire_prev = fire;
    } else if (phase_no == 1) {
        if (fire && !fire_prev)
            start_spin();
        fire_prev = fire;
    } else if (phase_no == 3) {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                move_sel(-1);
                move_cool = 8;
            } else if (input & MOVE_RIGHT) {
                move_sel(1);
                move_cool = 8;
            } else if (input & MOVE_UP) {
                nudge(-1);
                move_cool = 8;
            } else if (input & MOVE_DOWN) {
                nudge(1);
                move_cool = 8;
            }
        }
        if (fire && !fire_prev)
            evaluate();
        fire_prev = fire;
    } else if (phase_no == 4) {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                card_state[0] = card_state[0] ? 0 : 1;
                pat[15] = 9;
                draw_info_lines();
                move_cool = 8;
            } else if (input & MOVE_RIGHT) {
                card_state[0] = card_state[0] ? 0 : 1;
                pat[15] = 9;
                draw_info_lines();
                move_cool = 8;
            } else if (input & MOVE_UP) {
                card_state[0] = card_state[0] ? 0 : 1;
                pat[15] = 9;
                draw_info_lines();
                move_cool = 8;
            } else if (input & MOVE_DOWN) {
                card_state[0] = card_state[0] ? 0 : 1;
                pat[15] = 9;
                draw_info_lines();
                move_cool = 8;
            }
        }
        if (fire && !fire_prev)
            gamble();
        fire_prev = fire;
    }
    now_sb = year_no * 1000 + ore_no * 10 + phase_no;
    now_sb = now_sb * 100 + weight_no * 10 + cursor_x;
    now_sb = now_sb * 10 + card_state[0];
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
    scat(buf, " BANCAS");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "ONE-ARM BANDIT", C_ACC);
    panel_line(1, "ROLOS DE LETRAS", C_TXT);
    panel_line(2, "A ATE E", C_ACC);
    panel_line(3, "EMPURRE OS ROLOS", C_TXT);
    panel_line(4, "O/P A/Z EMPURRA", C_ACC);
    panel_line(5, "M GIRA E AVALIA", C_TXT);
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
    panel_line(1, "M PUXA ALAVANCA", C_TXT);
    panel_line(2, "O/P ESCOLHE ROLO", C_ACC);
    panel_line(3, "A/Z EMPURRA", C_TXT);
    panel_line(4, "M AVALIA PREMIO", C_ACC);
    panel_line(5, "JACKPOT +30", C_TXT);
    panel_line(6, "APOSTA +50/-30", C_ACC);
    panel_line(7, "DIAG +10 PAR +5", C_TXT);
    panel_line(8, "BANCO 200 FECHA", C_ACC);
    panel_line(9, "UMA BANCA", C_TXT);
    panel_line(10, "SEM BANCA VIDA -1", C_ACC);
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
    round_no = 31301;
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
