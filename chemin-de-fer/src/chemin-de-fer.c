/* CHEMIN DE FER ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Wolf and the Ass nao tem
 * edicao ZX81/TS1000 confirmada
 * nas buscas: e fabula de
 * Esopo, sem jogo ZX81
 * localizado.
 * Substituto: Chemin de Fer,
 * de Tim Hartnell, listagem
 * ZX81 em Getting Acquainted
 * With Your ZX81 (Creative
 * Computing Press, 1982; Reino
 * Unido 1981), p. 49, no
 * sumario e no corpo do livro
 * de programas para o ZX81
 * sem expansao. Mecanica
 * recriada do titulo e da
 * descricao publica do jogo
 * de dados de Hartnell: cinco
 * dados, chegar o mais perto
 * de nove (vale o digito
 * final), natural 7/8/9 para,
 * sem natural os dados 2 e 5
 * sao relancados e 2/5 no
 * relancamento valem zero,
 * empate nao conta.
 * Slug chemin-de-fer livre no
 * catalogo, repo e todas as
 * sequencias (variantes com/
 * sem hifen e titulo
 * conferidos; wolf-goat-and-
 * cabbage ja convertido e
 * outro jogo). Pasta reservada
 * the-wolf-and-the-ass/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada, adaptacoes
 * declaradas: banca rola
 * sozinha primeiro, dados do
 * jogador giram um a um e
 * M/fogo para cada dado
 * (habilidade de tempo, no
 * lugar do acaso puro),
 * aposta de 1 a 5 fichas com
 * O/P valendo pontos, vitoria
 * avanca na cota, derrota
 * custa vida, empate repete
 * sem custo. Nivel A: giro
 * facil/normal/dificil.
 * Cota B: 6/10 vitorias.
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida. Q
 * inerte no teclado (baixo do
 * joystick 1). ESPACO pausa
 * (ENTER/R/T), H ajuda. Quem
 * comeca escolhe controle,
 * sem misturar. pt-BR sem
 * acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 297, ZX 81. Modo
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
/* CG6: mesa verde, texto e
 * dados amarelos, pips e
 * trilhos vermelhos, fichas
 * azuis */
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
    ld      (hl), 0x00  /* mesa verde CG6 */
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
         * M sorri de volta.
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
/* Chemin de Fer: mesa de dados
 * com trilhos de trem em cima
 * e embaixo. Fases:
 * 0 aposta O/P, M lanca banca
 * 1 banca rola 5 dados
 * 2 banca relanca 2 e 5
 * 3 jogador para dado a dado
 * 4 jogador relanca 2 e 5
 * 5 resultado
 * Natural: soma 7, 8 ou 9.
 * Sem natural, 2/5 relanca e
 * 2/5 no relancamento vale 0.
 * Vale o digito final da soma;
 * maior digito vence, empate
 * repete. Nivel A: giro a
 * cada 16/11/7 quadros.
 * Cota B: 6 ou 10 vitorias.
 * grid 20x10: 0 mesa,
 * 1 trilho, 2 dormente,
 * 3 dado banca, 4 pip banca,
 * 5 dado voce, 6 pip voce,
 * 7 dado girando, 8 pip giro,
 * 9 ficha, 10 dado zerado,
 * 11 pip zerado, 12 estrela,
 * 13 banca rolando, 14 pip
 * rolando, 15 separador,
 * 16 trem, 17 roda do trem.
 * pat0=vitorias pat1=rodada
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=digito banca
 * pat7=digito voce pat8=faltam
 * pat9=aposta pat10=cena
 * pat11=rodadas pat12=derrotas
 * pat13=giro (quadros)
 * pat14=faltam
 * pat15=evento 1 vitoria
 * 3 natural 4 aposta 5 metade
 * 6 empate 7 cota 8 derrota
 * 9 relancamento
 * inv0 fase/dado atual
 * inv1 digitos banca/voce
 * inv2 vidas/aposta
 * inv3 faltam/cota ok
 * inv4 vitorias/derrotas
 * inv5 nivel/face girando
 * matches=vitorias nsym=cota
 * ore=vitorias ore_price=
 * derrotas sel_x=aposta
 * sel_y=dado atual
 * weight=soma banca
 * limit=giro hung=derrotas
 * slot=digito banca
 * plat_w=giro drift=digito
 * voce q_entry=dados 2/5
 * q_correct=vitorias
 * q_step=fase q_cat=aposta
 * q_pic=dado atual
 * slot_item 0=fase 1=dig banca
 * 2=dig voce 3=aposta
 * 4=dado atual 5=face girando
 * 6=soma banca 7=soma voce
 * 8=pendente */
unsigned char grid[200];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_state, spar_x, spar_timer, spar_target;
int stock_no[3];
int slot_item[9];
static int q_off;
static char opt_word[4][10];
static int opt_dirty;
static int plat_w, drift_dir;
unsigned char dice_b[5];
unsigned char dice_p[5];
unsigned char zero_b[5];
unsigned char zero_p[5];
unsigned char rr_b[5];
unsigned char rr_p[5];
int bet_no, bank_digit, play_digit;
int bank_sum, play_sum, cur_die;
int spin_face, spin_tick;
static int grid_dirty;
static int train_pos;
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
    static const unsigned char tab[18] = {
#ifdef SG6
        4,2,3,1,3,1,0,3,1,2,2,1,1,2,1,3,3,1
#elif defined(MONO)
        1,0,0,1,0,1,0,1,0,0,1,0,0,1,0,0,0,0
#else
        0,3,1,1,3,1,0,3,1,2,2,1,1,2,1,3,3,1
#endif
    };
    unsigned char c;
    if (code < 0 || code > 17) return C_BG;
    c = tab[code];
    return c;
}
static int is_die_code(int code)
{
    if (code == 3) return 1;
    if (code == 5) return 1;
    if (code == 7) return 1;
    if (code == 10) return 1;
    if (code == 13) return 1;
    return 0;
}
static void draw_cell(int col, int row)
{
    int code, x, y, idx;
    idx = row * 20;
    idx += col;
    code = grid[idx];
#ifdef SG6
    x = 2 + col * 3;
    y = 11 + row;
    fillr(x, y, 3, 1, C_BG);
    if (code == 4 || code == 6) {
        fillr(x, y, 3, 1, cell_color(3));
        fillr(x + 1, y, 1, 1, cell_color(code));
    } else if (code == 8) {
        fillr(x, y, 3, 1, cell_color(7));
        fillr(x + 1, y, 1, 1, cell_color(code));
    } else if (code == 11 || code == 14) {
        fillr(x, y, 3, 1, cell_color(10));
        fillr(x + 1, y, 1, 1, cell_color(code));
    } else if (code == 2 || code == 9 || code == 12) {
        fillr(x + 1, y, 1, 1, cell_color(code));
    } else if (code != 0) {
        fillr(x, y, 3, 1, cell_color(code));
    }
#else
    x = 4 + col * 6;
    y = 48 + row * 8;
    fillr(x, y, 6, 8, C_BG);
#ifdef MONO
    if (is_die_code(code) || code == 4 || code == 6
        || code == 8 || code == 11 || code == 14) {
        int dx, dy;
        dx = col - 1;
        while (dx >= 4) dx -= 4;
        if (row < 4) dy = row - 1;
        else dy = row - 5;
        fillr(x, y, 6, 8, 1);
        if (dx == 0) fillr(x, y, 1, 8, 0);
        if (dx == 2) fillr(x + 5, y, 1, 8, 0);
        if (dy == 0) fillr(x, y, 6, 1, 0);
        if (dy == 2) fillr(x, y + 7, 6, 1, 0);
        if (!is_die_code(code))
            fillr(x + 2, y + 2, 2, 4, 0);
    } else if (0) {
#else
    if (is_die_code(code)) {
        fillr(x, y, 6, 8, cell_color(code));
    } else if (code == 4 || code == 6 || code == 8
               || code == 11 || code == 14) {
#endif
        /* pip sobre a face do dado:
         * cor da face vizinha */
        if (code == 4 || code == 6)
            fillr(x, y, 6, 8, cell_color(3));
        else if (code == 8)
            fillr(x, y, 6, 8, cell_color(7));
        else if (code == 11)
            fillr(x, y, 6, 8, cell_color(10));
        else
            fillr(x, y, 6, 8, cell_color(13));
#ifdef MONO
        fillr(x, y, 6, 8, 0);
        fillr(x + 1, y + 1, 4, 6, 1);
#endif
        fillr(x + 2, y + 2, 2, 4, cell_color(code));
    } else if (code == 1) {
        /* trilho: dois riscos */
        fillr(x, y + 2, 6, 1, cell_color(code));
        fillr(x, y + 5, 6, 1, cell_color(code));
    } else if (code == 2) {
        /* dormente */
        fillr(x + 2, y + 1, 2, 6, cell_color(code));
        fillr(x, y + 2, 6, 1, cell_color(1));
        fillr(x, y + 5, 6, 1, cell_color(1));
    } else if (code == 9) {
        /* ficha redonda */
        fillr(x + 1, y + 1, 4, 6, cell_color(code));
        fillr(x, y + 2, 6, 4, cell_color(code));
        fillr(x + 2, y + 3, 2, 2, C_TXT);
    } else if (code == 12) {
        /* estrela de vitoria */
        fillr(x + 2, y, 2, 8, cell_color(code));
        fillr(x, y + 3, 6, 2, cell_color(code));
    } else if (code == 15) {
        fillr(x, y + 3, 6, 2, cell_color(code));
    } else if (code == 16) {
        /* locomotiva no trilho */
        fillr(x, y + 1, 6, 4, cell_color(code));
        fillr(x + 4, y, 2, 2, cell_color(code));
        fillr(x + 1, y + 5, 1, 2, cell_color(17));
        fillr(x + 4, y + 5, 1, 2, cell_color(17));
    } else if (code == 17) {
        fillr(x + 1, y + 2, 4, 4, cell_color(code));
    } else if (code != 0) {
        fillr(x, y, 6, 8, cell_color(code));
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
static int pip_on(int face, int dx, int dy)
{
    static const unsigned int tab[7] = {
        0, 0x010, 0x101, 0x111, 0x145, 0x155, 0x16D
    };
    unsigned int m;
    int bit;
    if (face < 1 || face > 6) return 0;
    m = tab[face];
    bit = dy * 3;
    bit += dx;
    while (bit > 0) {
        m = m >> 1;
        bit--;
    }
    if (m & 1) return 1;
    return 0;
}
static void draw_die_grid(int die, int top_row,
                          int face, int base_code,
                          int pip_code)
{
    int dx, dy, col;
    col = 1 + die * 4;
    for (dy = 0; dy < 3; dy++) {
        for (dx = 0; dx < 3; dx++) {
            if (pip_on(face, dx, dy))
                set_cell(col + dx, top_row + dy,
                         pip_code);
            else
                set_cell(col + dx, top_row + dy,
                         base_code);
        }
    }
}
static void build_grid(void)
{
    int i, c, face, base, pip, tx;
    for (i = 0; i < 200; i++) grid[i] = 0;
    /* trilhos em cima e embaixo */
    for (c = 0; c < 20; c++) {
        if (c % 2) {
            set_cell(c, 0, 2);
            set_cell(c, 9, 2);
        } else {
            set_cell(c, 0, 1);
            set_cell(c, 9, 1);
        }
    }
    /* trem passando nos trilhos */
    tx = frame_no / 12;
    tx = tx % 20;
    set_cell(tx, 0, 16);
    tx = 19 - tx;
    set_cell(tx, 9, 16);
    /* dados da banca, linhas 1-3 */
    for (i = 0; i < 5; i++) {
        face = dice_b[i];
        if (phase_no == 1) {
            base = 13; pip = 14;
        } else if (phase_no == 2 && rr_b[i]) {
            base = 13; pip = 14;
        } else if (zero_b[i]) {
            base = 10; pip = 11;
        } else {
            base = 3; pip = 4;
        }
        draw_die_grid(i, 1, face, base, pip);
    }
    /* meio: separador e fichas */
    for (c = 0; c < 20; c++)
        set_cell(c, 4, 15);
    for (i = 0; i < bet_no; i++)
        set_cell(8 + i, 4, 9);
    /* dados do jogador, linhas 5-7 */
    for (i = 0; i < 5; i++) {
        face = dice_p[i];
        if (phase_no == 3 && i == cur_die) {
            face = spin_face;
            base = 7; pip = 8;
        } else if (phase_no == 4 && i == cur_die) {
            face = spin_face;
            base = 7; pip = 8;
        } else if (zero_p[i]) {
            base = 10; pip = 11;
        } else if (face == 0) {
            base = 10; pip = 11;
        } else {
            base = 5; pip = 6;
        }
        draw_die_grid(i, 5, face, base, pip);
    }
    /* linha 8: estrelas e vidas */
    for (i = 0; i < matches_no && i < 10; i++)
        set_cell(1 + i, 8, 12);
    for (i = 0; i < lives_no && i < 5; i++)
        set_cell(18 - i, 8, 9);
    if (boom_left > 0)
        set_cell(boom_x, boom_y, 12);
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
            scat(buf, "APOST ");
            pair(buf, "", bet_no);
        } else if (i == 1) {
            scat(buf, "BANCA ");
            if (phase_no >= 3) pair(buf, "", bank_digit);
            else scat(buf, "-");
        } else if (i == 2) {
            scat(buf, "VOCE ");
            if (phase_no >= 5) pair(buf, "", play_digit);
            else scat(buf, "-");
        } else {
            scat(buf, "NIV ");
            if (opt_speed == 0) scat(buf, "FAC");
            else if (opt_speed == 2) scat(buf, "DIF");
            else scat(buf, "NOR");
        }
        scopy(opt_word[i], buf);
#ifdef SG6
        draw_text_xy(1 + col * 32, 22 + row * 6, buf,
                     i == 0 ? C_ACC : C_TXT, 1);
#else
        draw_text_xy(2 + col * 64, 132 + row * 14,
                     buf, i == 0 ? C_ACC : C_TXT, 2);
#endif
    }
    opt_dirty = 0;
}
static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "VITORIAS");
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    if (phase_no == 0) scat(buf, "APOSTE O/P M");
    else if (phase_no == 1) scat(buf, "BANCA ROLA...");
    else if (phase_no == 2) scat(buf, "BANCA RELANCA");
    else if (phase_no == 3) scat(buf, "M PARA O DADO");
    else if (phase_no == 4) scat(buf, "RELANCE 2 E 5");
    else if (last_result == 1) scat(buf, "VOCE VENCEU!");
    else if (last_result == 2) scat(buf, "EMPATE!");
    else scat(buf, "BANCA VENCEU!");
    panel_line(2, buf, C_ACC);
    sb_shown = phase_no;
}
static void draw_entities(void)
{
    int i, col, row, tx;
    tx = frame_no / 12;
    tx = tx % 20;
    if (grid_dirty || tx != train_pos) {
        train_pos = tx;
        grid_dirty = 0;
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
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    if (opt_dirty) {
        draw_info_lines();
        draw_options();
    }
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
    grid_dirty = 0;
    train_pos = frame_no / 12;
    train_pos = train_pos % 20;
    draw_info_lines();
    draw_options();
#ifdef SG6
    text_at(38, "O/P APOSTA M", C_TXT);
#else
    panel_line(11, "O/P APOSTA M", C_TXT);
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
    panel_line(2, "CHEMIN DE FER", C_TXT);
    panel_line(3, "VITORIAS", C_TXT);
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
static int spin_limit(void)
{
    if (opt_speed == 0) return 16;
    if (opt_speed == 2) return 7;
    return 11;
}
static void sync_pat(void)
{
    int faltam, i, rr;
    rr = 0;
    for (i = 0; i < 5; i++) {
        if (rr_p[i]) rr++;
    }
    cursor_x = cur_die;
    cursor_y = phase_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)phase_no;
    inv_y[0] = (unsigned char)cur_die;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)bank_digit;
    inv_y[1] = (unsigned char)play_digit;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)lives_no;
    inv_y[2] = (unsigned char)bet_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)matches_no;
    inv_y[4] = (unsigned char)hung_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)opt_speed;
    inv_y[5] = (unsigned char)spin_face;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)bank_digit;
    pat[7] = (unsigned char)play_digit;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)bet_no;
    pat[13] = (unsigned char)spin_limit();
    pat[14] = (unsigned char)faltam;
    sel_x = bet_no;
    sel_y = cur_die;
    time_left = round_timer;
    weight_no = bank_sum;
    limit_no = spin_limit();
    sel_no = opt_speed;
    slot_no = bank_digit;
    spar_state = phase_no;
    spar_x = cur_die;
    spar_target = spin_limit();
    stock_no[0] = opt_speed;
    stock_no[1] = bet_no;
    stock_no[2] = bank_digit;
    slot_item[0] = phase_no;
    slot_item[1] = bank_digit;
    slot_item[2] = play_digit;
    slot_item[3] = bet_no;
    slot_item[4] = cur_die;
    slot_item[5] = spin_face;
    slot_item[6] = bank_sum;
    slot_item[7] = play_sum;
    slot_item[8] = stun_no[5];
}
static int sum_dice(unsigned char *dice,
                    unsigned char *zero)
{
    int i, s, f, z;
    s = 0;
    for (i = 0; i < 5; i++) {
        f = dice[i];
        z = zero[i];
        if (!z) s += f;
    }
    return s;
}
static int is_natural(int s)
{
    if (s == 7) return 1;
    if (s == 8) return 1;
    if (s == 9) return 1;
    return 0;
}
static void setup_round(int fresh)
{
    int i;
    pat[11]++;
    year_no++;
    for (i = 0; i < 5; i++) {
        dice_b[i] = 0;
        dice_p[i] = 0;
        zero_b[i] = 0;
        zero_p[i] = 0;
        rr_b[i] = 0;
        rr_p[i] = 0;
    }
    bank_digit = 0;
    play_digit = 0;
    bank_sum = 0;
    play_sum = 0;
    cur_die = 0;
    spin_face = 1;
    spin_tick = 0;
    phase_no = 0;
    last_result = 0;
    boom_left = 0;
    act_cool = 0;
    sb_shown = -1;
    opt_dirty = 1;
    grid_dirty = 1;
    sync_pat();
    set_msg("APOSTE O/P M");
    hud_dirty = 1;
    (void)fresh;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 6 : 10;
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
    weight_no = 0;
    bet_no = 1;
    q_off = rnd(18);
    pcursor_x = 0;
    pcursor_y = 0;
    setup_round(1);
    fire_prev = 1; act_cool = 0; move_cool = 0;
    view_left = 0;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_round_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 5;
    view_left = 55;
    act_cool = 20;
    opt_dirty = 1;
    sync_pat();
    hud_dirty = 1;
}
static void result_round(void)
{
    char buf[20];
    int pts;
    play_sum = sum_dice(dice_p, zero_p);
    play_digit = play_sum % 10;
    turns_no++;
    opt_dirty = 1;
    grid_dirty = 1;
    if (play_digit > bank_digit) {
        matches_no++;
        done_no++;
        ore_no++;
        last_result = 1;
        pts = 20 * bet_no;
        pts += 10 * play_digit;
        if (is_natural(play_sum)) {
            pts += 50;
            pat[15] = 3;
        } else {
            pat[15] = 1;
        }
        total_pts += pts;
        boom_x = 9;
        boom_y = 6;
        boom_left = 40;
        buf[0] = 0;
        pair(buf, "VENCEU! +", pts);
        set_msg(buf);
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
    } else if (play_digit == bank_digit) {
        last_result = 2;
        pat[15] = 6;
        set_msg("EMPATE! DE NOVO");
        sfx_flag();
        sync_pat();
        end_round_pending(1);
    } else {
        last_result = 0;
        lives_no--;
        ore_price++;
        hung_no++;
        pat[12]++;
        pat[15] = 8;
        sfx_boom();
        boom_x = 9;
        boom_y = 2;
        boom_left = 40;
        set_msg("BANCA VENCEU! -1");
        sync_pat();
        if (lives_no <= 0)
            end_round_pending(2);
        else
            end_round_pending(1);
    }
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
    } else {
        setup_round(0);
        draw_field();
    }
}
static void start_spin(void)
{
    spin_face = 1 + rnd(6);
    spin_tick = 0;
    sync_pat();
}
static void bank_done(void)
{
    bank_sum = sum_dice(dice_b, zero_b);
    bank_digit = bank_sum % 10;
    phase_no = 3;
    cur_die = 0;
    opt_dirty = 1;
    grid_dirty = 1;
    set_msg("M PARA O DADO");
    sfx_flag();
    start_spin();
    sync_pat();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, i, f, any;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (boom_left > 0) {
        boom_left--;
        if (boom_left == 0) grid_dirty = 1;
    }
    fire = (input & MOVE_FIRE) ? 1 : 0;
    if (phase_no == 0) {
        /* aposta: O/P ou esquerda/
         * direita do joystick */
        if ((input & MOVE_LEFT)
            && !(move_cool & MOVE_LEFT)) {
            if (bet_no > 1) bet_no--;
            pat[15] = 4;
            opt_dirty = 1;
            grid_dirty = 1;
            sfx_flag();
            sync_pat();
        }
        if ((input & MOVE_RIGHT)
            && !(move_cool & MOVE_RIGHT)) {
            if (bet_no < 5) bet_no++;
            pat[15] = 4;
            opt_dirty = 1;
            grid_dirty = 1;
            sfx_flag();
            sync_pat();
        }
        if (fire && !fire_prev) {
            phase_no = 1;
            round_timer = 45;
            opt_dirty = 1;
            grid_dirty = 1;
            set_msg("BANCA ROLA...");
            sfx_ok();
            sync_pat();
        }
    } else if (phase_no == 1) {
        if (round_timer % 5 == 0) {
            for (i = 0; i < 5; i++)
                dice_b[i] = (unsigned char)(1 + rnd(6));
            grid_dirty = 1;
        }
        if (round_timer > 0) round_timer--;
        if (round_timer == 0) {
            bank_sum = sum_dice(dice_b, zero_b);
            any = 0;
            if (!is_natural(bank_sum)) {
                for (i = 0; i < 5; i++) {
                    f = dice_b[i];
                    if (f == 2 || f == 5) {
                        rr_b[i] = 1;
                        any = 1;
                    }
                }
            }
            if (any) {
                phase_no = 2;
                round_timer = 30;
                pat[15] = 9;
                opt_dirty = 1;
                grid_dirty = 1;
                set_msg("BANCA RELANCA");
                sync_pat();
            } else {
                bank_done();
            }
        }
    } else if (phase_no == 2) {
        if (round_timer % 5 == 0) {
            for (i = 0; i < 5; i++) {
                if (rr_b[i])
                    dice_b[i] =
                        (unsigned char)(1 + rnd(6));
            }
            grid_dirty = 1;
        }
        if (round_timer > 0) round_timer--;
        if (round_timer == 0) {
            for (i = 0; i < 5; i++) {
                if (rr_b[i]) {
                    f = dice_b[i];
                    if (f == 2 || f == 5)
                        zero_b[i] = 1;
                    rr_b[i] = 0;
                }
            }
            bank_done();
        }
    } else if (phase_no == 3 || phase_no == 4) {
        spin_tick++;
        if (spin_tick >= spin_limit()) {
            spin_tick = 0;
            spin_face++;
            if (spin_face > 6) spin_face = 1;
            grid_dirty = 1;
            sync_pat();
        }
        if (fire && !fire_prev) {
            dice_p[cur_die] = (unsigned char)spin_face;
            grid_dirty = 1;
            sfx_flag();
            if (phase_no == 4) {
                if (spin_face == 2 || spin_face == 5)
                    zero_p[cur_die] = 1;
                rr_p[cur_die] = 0;
                any = -1;
                for (i = 0; i < 5; i++) {
                    if (rr_p[i] && any < 0)
                        any = i;
                }
                if (any >= 0) {
                    cur_die = any;
                    start_spin();
                } else {
                    result_round();
                }
            } else {
                cur_die++;
                if (cur_die >= 5) {
                    play_sum = sum_dice(dice_p, zero_p);
                    any = 0;
                    if (!is_natural(play_sum)) {
                        for (i = 0; i < 5; i++) {
                            f = dice_p[i];
                            if (f == 2 || f == 5) {
                                rr_p[i] = 1;
                                any = 1;
                            }
                        }
                    }
                    if (any) {
                        phase_no = 4;
                        pat[15] = 9;
                        opt_dirty = 1;
                        grid_dirty = 1;
                        set_msg("RELANCE 2 E 5");
                        cur_die = 0;
                        for (i = 0; i < 5; i++) {
                            if (rr_p[i]) {
                                cur_die = i;
                                break;
                            }
                        }
                        start_spin();
                        sync_pat();
                    } else {
                        result_round();
                    }
                } else {
                    start_spin();
                }
            }
            sync_pat();
            hud_dirty = 1;
        }
    } else if (phase_no == 5) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            fire_prev = fire;
            move_cool = input;
            apply_pending();
            return;
        }
    }
    fire_prev = fire;
    move_cool = input;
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
    scat(buf, opt_lives ? "6" : "10");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "CHEMIN DE FER", C_ACC);
    panel_line(1, "DADOS DA BANCA", C_TXT);
    panel_line(2, "APOSTE O/P", C_ACC);
    panel_line(3, "M PARA O DADO", C_TXT);
    panel_line(4, "DIGITO PERTO 9", C_ACC);
    panel_line(5, "2 E 5 RELANCA", C_TXT);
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
    panel_line(1, "BANCA ROLA 5", C_TXT);
    panel_line(2, "APOSTE O/P M", C_ACC);
    panel_line(3, "M PARA O DADO", C_TXT);
    panel_line(4, "SOMA 7 8 9 PARA", C_ACC);
    panel_line(5, "2 E 5 RELANCA", C_TXT);
    panel_line(6, "2/5 VALE ZERO", C_ACC);
    panel_line(7, "DIGITO MAIOR", C_TXT);
    panel_line(8, "EMPATE REPETE", C_ACC);
    panel_line(9, "METADE VIDA +1", C_TXT);
    panel_line(10, "COTA VENCE", C_ACC);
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
    round_no = 29701;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 0; opt_lives = 1;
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
    plat_w = 16; slot_no = 0;
    drift_dir = 0;
    bet_no = 1; bank_digit = 0; play_digit = 0;
    bank_sum = 0; play_sum = 0; cur_die = 0;
    spin_face = 1; spin_tick = 0;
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
