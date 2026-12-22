/* CORNER CHECKERS ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Calf and the Lion nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: Corner
 * Checkers, type-in ZX81 de
 * Tim Hartnell, revista
 * ZX Computing, outubro/
 * novembro de 1982, p. 48
 * (artigo Programming Your
 * Computer for Board Games;
 * indice de type-ins da
 * revista marca o programa
 * para ZX81 e Spectrum).
 * Slug corner-checkers livre
 * no catalogo, repo e todas
 * sequencias (variantes com/
 * sem hifen, titulo e fonte
 * revista+edicao+pagina
 * conferidos; Calculating
 * VAT e Instalment Payments,
 * da mesma edicao, nao foram
 * usados). Pasta reservada
 * cogitado-calf-lion/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo e do
 * genero (corrida de pecas
 * ao canto oposto), com
 * adaptacoes declaradas:
 * tabuleiro 8x8, 4 pecas por
 * lado nos cantos 2x2, passo
 * ou salto em 8 direcoes,
 * salto encadeia, CPU solo
 * (facil escolhe o avanco
 * mais lento, normal o melhor,
 * dificil o melhor com
 * cadeia), limite de jogadas
 * por partida, pontos,
 * vidas e cota 2/3 partidas
 * (B). A nivel muda a CPU e
 * o limite. 3 vidas, metade
 * da cota da vida extra,
 * bonus 300 da cota e 100
 * por vida. O/P/A/Z move o
 * cursor, M/fogo pega e
 * solta a peca. Q inerte no
 * teclado (baixo do
 * joystick 1). ESPACO pausa
 * (ENTER/R/T), H ajuda. Quem
 * comeca escolhe controle,
 * sem misturar. pt-BR sem
 * acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 350, ZX 81. Modo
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
/* CG6: campo verde, pecas e
 * letra amarelas, pecas da
 * CPU vermelhas, cursor e
 * casas pares azuis */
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
    ld      (hl), 0x00  /* campo verde CG6 */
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

/* Corner Checkers: tabuleiro
 * 8x8 nas colunas 6..13 e
 * linhas 1..8 da grade
 * 20x10. Pecas do jogador
 * (amarelas) no canto 2x2 de
 * baixo/esquerda, pecas da
 * CPU (vermelhas) no canto
 * oposto. Passo ou salto em
 * 8 direcoes; salto sobre
 * qualquer peca encadeia.
 * Vence a partida quem por
 * as 4 pecas no canto
 * oposto. base_grid: 0 vazio
 * 1 jogador 2 CPU. grid:
 * 3 alvo vazio do jogador
 * 4 alvo vazio da CPU
 * 5 cursor vazio 6 peca
 * selecionada 7 explosao
 * 8 cursor na CPU 9 cursor
 * na peca do jogador.
 * pat0=partidas pat1=rodada
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=cpu_x pat7=cpu_y
 * pat8=faltam pat9=em casa
 * pat10=cena pat11=rodadas
 * pat12=vidas perdidas
 * pat13=cpu em casa
 * pat14=faltam
 * pat15=evento 1 partida
 * 2 cpu no canto 3 limite
 * 4 salto 5 metade 6 casa
 * 7 cota 8 invalido 9 pegou
 * 10 cpu moveu 11 passo
 * 12 cadeia de saltos
 * inv0 cpu inv1 cursor
 * inv2 casa/vidas
 * inv3 faltam/cota ok
 * inv4 partidas/casa
 * inv5 cpu casa/saltos */
unsigned char grid[200];
static unsigned char prev_grid[200];
unsigned char base_grid[200];
int year_no, shots_no;
int home_no, cpu_home_no;
int cpu_x_no, cpu_y_no;
int jumps_no, chain_no, limit_no;
int sel_on, cpu_moves_no, invalid_no;
int player_period_no, round_time_no;
static int boom_x, boom_y, boom_left;
static char hud_old[1][24];
static int hud_force;
static int sb_shown;
/* direcoes 0..7 sem array:
 * elemento de array direto em
 * expressao miscompilou no
 * build SG6 (CPU facil) */
static int dir_dx(int d)
{
    if (d == 2) return 0;
    if (d == 6) return 0;
    if (d > 2) {
        if (d < 6) return -1;
    }
    return 1;
}
static int dir_dy(int d)
{
    if (d == 0) return 0;
    if (d == 4) return 0;
    if (d < 4) return 1;
    return -1;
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
    if (hud_force) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    } else if (!hud_same(buf, hud_old[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    }
    if (hud_force) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[1], msg_buf);
    } else if (!hud_same(msg_buf, hud_old[1])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[1], msg_buf);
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
    if (code == 1) return 1;
    if (code == 2) return 3;
    if (code == 3) return 1;
    if (code == 4) return 3;
    if (code == 5) return 2;
    if (code == 6) return 1;
    if (code == 7) return 3;
    if (code == 8) return 2;
    if (code == 9) return 1;
    return 0;
#endif
}
static void set_cell(int col, int row, unsigned char code)
{
    int idx;
    if (col < 0) return;
    if (col > 19) return;
    if (row < 0) return;
    if (row > 9) return;
    idx = row * 20;
    idx += col;
    grid[idx] = code;
}
static int base_at(int col, int row)
{
    int idx;
    idx = row * 20;
    idx += col;
    return base_grid[idx];
}
static void set_base(int col, int row, unsigned char code)
{
    int idx;
    idx = row * 20;
    idx += col;
    base_grid[idx] = code;
}
static int in_board(int x, int y)
{
    if (x < 6) return 0;
    if (x > 13) return 0;
    if (y < 1) return 0;
    if (y > 8) return 0;
    return 1;
}
static int is_target_p(int x, int y)
{
    if (x < 12) return 0;
    if (x > 13) return 0;
    if (y < 1) return 0;
    if (y > 2) return 0;
    return 1;
}
static int is_target_c(int x, int y)
{
    if (x < 6) return 0;
    if (x > 7) return 0;
    if (y < 7) return 0;
    if (y > 8) return 0;
    return 1;
}
static int count_home(int code, int x0, int y0)
{
    int x, y, n;
    n = 0;
    for (y = y0; y <= y0 + 1; y++)
        for (x = x0; x <= x0 + 1; x++)
            if (base_at(x, y) == code) n++;
    return n;
}
static int count_home_p(void)
{ return count_home(1, 12, 1); }
static int count_home_c(void)
{ return count_home(2, 6, 7); }
static void draw_cell(int col, int row)
{
    int code, x, y, idx, par;
    unsigned char cc;
    idx = row * 20;
    idx += col;
    code = grid[idx];
    cc = cell_color(code);
    par = col + row;
    par = par - (par / 2) * 2;
#ifdef SG6
    x = 2 + col * 3;
    y = 12 + row * 2;
    fillr(x, y, 3, 2, C_BG);
    if (in_board(col, row)) {
        if (par) fillr(x, y, 3, 2, 2);
    }
    if (code == 1 || code == 2 || code == 6
        || code == 9) {
        fillr(x, y, 3, 2, cc);
        fillr(x + 1, y, 1, 1, 4);
        if (code == 6)
            fillr(x + 1, y + 1, 1, 1, 4);
        if (code == 9) {
            fillr(x, y, 1, 1, 2);
            fillr(x + 2, y + 1, 1, 1, 2);
        }
    } else if (code == 3) {
        fillr(x + 1, y, 1, 2, cc);
    } else if (code == 4) {
        fillr(x, y, 3, 1, cc);
    } else if (code == 5 || code == 8) {
        if (code == 8) fillr(x, y, 3, 2, 3);
        fillr(x, y, 1, 1, cc);
        fillr(x + 2, y, 1, 1, cc);
        fillr(x, y + 1, 1, 1, cc);
        fillr(x + 2, y + 1, 1, 1, cc);
    } else if (code == 7) {
        fillr(x, y, 3, 2, cc);
        fillr(x + 1, y, 1, 2, 1);
    }
#else
    x = 4 + col * 6;
    y = 48 + row * 10;
    fillr(x, y, 6, 10, C_BG);
    if (in_board(col, row)) {
        if (par) {
#ifdef MONO
            fillr(x + 2, y + 4, 2, 2, 0);
#else
            fillr(x, y, 6, 10, 2);
#endif
        }
    }
    if (code == 1 || code == 2 || code == 6
        || code == 9 || code == 8) {
        if (code == 8) cc = 3;
        fillr(x, y + 2, 6, 6, cc);
        fillr(x + 1, y + 1, 4, 8, cc);
#ifdef MONO
        fillr(x + 2, y + 4, 2, 2, 1);
#else
        if (code == 2 || code == 8)
            fillr(x + 2, y + 4, 2, 2, 1);
        else if (code == 6)
            fillr(x + 2, y + 3, 2, 4, 0);
        else
            fillr(x + 2, y + 4, 2, 2, 3);
#endif
        if (code == 6) {
#ifdef MONO
            fillr(x, y, 6, 1, 0);
            fillr(x, y + 9, 6, 1, 0);
#else
            fillr(x, y, 6, 1, 3);
            fillr(x, y + 9, 6, 1, 3);
#endif
        }
        if (code == 9 || code == 8) {
            fillr(x, y, 2, 1, 2);
            fillr(x + 4, y + 9, 2, 1, 2);
#ifdef MONO
            fillr(x, y, 2, 1, 0);
            fillr(x + 4, y + 9, 2, 1, 0);
#endif
        }
    } else if (code == 3 || code == 4) {
        fillr(x + 2, y + 4, 2, 2, cc);
        if (code == 3) {
            fillr(x, y, 2, 1, cc);
            fillr(x + 4, y + 9, 2, 1, cc);
        } else {
            fillr(x, y + 9, 2, 1, cc);
            fillr(x + 4, y, 2, 1, cc);
        }
    } else if (code == 5) {
        fillr(x, y, 2, 1, cc);
        fillr(x + 4, y, 2, 1, cc);
        fillr(x, y + 9, 2, 1, cc);
        fillr(x + 4, y + 9, 2, 1, cc);
        fillr(x, y, 1, 3, cc);
        fillr(x + 5, y + 7, 1, 3, cc);
    } else if (code == 7) {
        fillr(x, y + 1, 6, 3, cc);
        fillr(x + 2, y, 2, 10, cc);
        fillr(x, y + 7, 6, 3, cc);
    }
#endif
}
static void build_grid(void)
{
    int i, x, y, code;
    for (i = 0; i < 200; i++) grid[i] = base_grid[i];
    for (y = 1; y <= 8; y++)
        for (x = 6; x <= 13; x++) {
            code = base_at(x, y);
            if (code == 0) {
                if (is_target_p(x, y))
                    set_cell(x, y, 3);
                else if (is_target_c(x, y))
                    set_cell(x, y, 4);
            }
        }
    code = base_at(cursor_x, cursor_y);
    if (code == 1)
        set_cell(cursor_x, cursor_y, 9);
    else if (code == 2)
        set_cell(cursor_x, cursor_y, 8);
    else
        set_cell(cursor_x, cursor_y, 5);
    if (sel_on)
        set_cell(sel_x, sel_y, 6);
    if (boom_left > 0)
        set_cell(boom_x, boom_y, 7);
}
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "CASA ", home_no);
    pair(buf, "/4 CPU ", cpu_home_no);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "VEZ ", turns_no);
    pair(buf, " LIM ", limit_no);
    panel_line(2, buf, C_ACC);
    sb_shown = home_no * 10000;
    sb_shown += cpu_home_no * 1000;
    sb_shown += turns_no;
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
    key = home_no * 10000;
    key += cpu_home_no * 1000;
    key += turns_no;
    if (sb_shown != key)
        draw_info_lines();
}
static void draw_arena(void)
{
    int i, col, row;
#ifdef SG6
    fillr(0, 32, 64, 1, C_TXT);
#else
    fillr(2, 46, 124, 2, C_TXT);
    fillr(2, 148, 124, 2, C_TXT);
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
    panel_line(11, "OPAZ MOVE M", C_TXT);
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
        panel_line(1, "CANTO TOMADO!", C_ACC);
    else
        panel_line(1, "CPU VENCEU!", C_ACC);
    panel_line(2, "CORNER CHECKERS", C_TXT);
    panel_line(3, "PARTIDAS", C_TXT);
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
    int faltam;
    home_no = count_home_p();
    cpu_home_no = count_home_c();
    peeks_no = chain_no;
    time_left = limit_no - turns_no;
    round_time_no = time_left;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cpu_x_no;
    inv_y[0] = (unsigned char)cpu_y_no;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)cursor_x;
    inv_y[1] = (unsigned char)cursor_y;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)home_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = 0;
    if (matches_no >= nsym_no) inv_y[3] = 1;
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)matches_no;
    inv_y[4] = (unsigned char)home_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)cpu_home_no;
    inv_y[5] = (unsigned char)jumps_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = 0;
    if (matches_no >= nsym_no) pat[5] = 1;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cpu_x_no;
    pat[7] = (unsigned char)cpu_y_no;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)home_no;
    pat[13] = (unsigned char)cpu_home_no;
    pat[14] = (unsigned char)faltam;
}
static void setup_round(void)
{
    int i;
    pat[11]++;
    year_no++;
    for (i = 0; i < 200; i++) base_grid[i] = 0;
    set_base(6, 7, 1);
    set_base(7, 7, 1);
    set_base(6, 8, 1);
    set_base(7, 8, 1);
    set_base(12, 1, 2);
    set_base(13, 1, 2);
    set_base(12, 2, 2);
    set_base(13, 2, 2);
    cursor_x = 6;
    cursor_y = 7;
    sel_x = 6;
    sel_y = 7;
    sel_on = 0;
    chain_no = 0;
    turns_no = 0;
    jumps_no = 0;
    cpu_x_no = 13;
    cpu_y_no = 1;
    if (opt_speed == 0) {
        limit_no = 60;
        player_period_no = 3;
    } else if (opt_speed == 2) {
        limit_no = 35;
        player_period_no = 3;
    } else {
        limit_no = 45;
        player_period_no = 3;
    }
    boom_left = 0;
    move_cool = 0;
    sb_shown = -1;
    sync_pat();
    set_msg("PEGUE UMA PECA!");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    nsym_no = 3;
    if (opt_lives) nsym_no = 2;
    matches_no = 0;
    done_no = 0;
    shots_no = 0;
    cpu_moves_no = 0;
    invalid_no = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    pcursor_x = 6;
    pcursor_y = 7;
    setup_round();
    last_result = 0;
    fire_prev = 1;
    phase_no = 0;
    view_left = 30;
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
static void lose_life(const char *msg, int ev, int bx, int by)
{
    lives_no--;
    pat[12]++;
    pat[15] = (unsigned char)ev;
    boom_x = bx;
    boom_y = by;
    boom_left = 40;
    sfx_boom();
    last_result = 0;
    set_msg(msg);
    sync_pat();
    if (lives_no <= 0)
        end_round_pending(2);
    else
        end_round_pending(1);
}
static void win_round(void)
{
    int bonus;
    matches_no++;
    done_no++;
    pat[15] = 1;
    last_result = 1;
    bonus = 150;
    bonus += (limit_no - turns_no) * 2;
    total_pts += bonus;
    boom_x = 12;
    boom_y = 1;
    boom_left = 40;
    set_msg("PARTIDA SUA!");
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
        phase_no = 0;
        view_left = 30;
        draw_field();
    }
}
static int further_jump(int x, int y)
{
    int d, mx, my, tx, ty, dx, dy;
    for (d = 0; d < 8; d++) {
        dx = dir_dx(d);
        dy = dir_dy(d);
        mx = x + dx;
        my = y + dy;
        tx = x + dx * 2;
        ty = y + dy * 2;
        if (!in_board(tx, ty)) continue;
        if (base_at(mx, my) == 0) continue;
        if (base_at(tx, ty) != 0) continue;
        return 1;
    }
    return 0;
}
static int cpu_move(int only_x, int only_y)
{
    int x, y, d, k, mx, my, tx, ty, dx, dy;
    int gain, key, best_key, found;
    int bsx, bsy, btx, bty, code;
    found = 0;
    bsx = 0; bsy = 0; btx = 0; bty = 0;
    if (opt_speed == 0) best_key = 999;
    else best_key = -999;
    for (y = 1; y <= 8; y++)
        for (x = 6; x <= 13; x++) {
            code = base_at(x, y);
            if (code != 2) continue;
            if (only_x >= 0) {
                if (x != only_x) continue;
                if (y != only_y) continue;
            }
            for (d = 0; d < 8; d++) {
                dx = dir_dx(d);
                dy = dir_dy(d);
                for (k = 1; k <= 2; k++) {
                    tx = x + dx * k;
                    ty = y + dy * k;
                    if (!in_board(tx, ty)) continue;
                    if (base_at(tx, ty) != 0) continue;
                    if (only_x >= 0) {
                        if (k == 1) continue;
                    }
                    if (k == 2) {
                        mx = x + dx;
                        my = y + dy;
                        if (base_at(mx, my) == 0)
                            continue;
                    }
                    gain = (ty - tx) - (y - x);
                    if (k == 2) gain += 2;
                    if (is_target_c(tx, ty))
                        gain += 6;
                    if (is_target_c(x, y))
                        gain -= 6;
                    if (opt_speed == 0) {
                        if (gain == 1) key = 0;
                        else if (gain == 2) key = 1;
                        else if (gain > 2) key = gain;
                        else key = 100 - gain;
                        if (key < best_key) {
                            best_key = key;
                            bsx = x; bsy = y;
                            btx = tx; bty = ty;
                            found = 1;
                        }
                    } else {
                        if (gain > best_key) {
                            best_key = gain;
                            bsx = x; bsy = y;
                            btx = tx; bty = ty;
                            found = 1;
                        } else if (gain == best_key) {
                            if (rnd(3) == 0) {
                                bsx = x; bsy = y;
                                btx = tx; bty = ty;
                                found = 1;
                            }
                        }
                    }
                }
            }
        }
    if (!found) return 0;
    set_base(bsx, bsy, 0);
    set_base(btx, bty, 2);
    cpu_x_no = btx;
    cpu_y_no = bty;
    cpu_moves_no++;
    pat[15] = 10;
    sync_pat();
    dx = btx - bsx;
    if (dx < 0) dx = -dx;
    dy = bty - bsy;
    if (dy < 0) dy = -dy;
    if (dx == 2) return 1;
    if (dy == 2) return 1;
    return 0;
}
static void end_turn(void)
{
    sel_on = 0;
    chain_no = 0;
    turns_no++;
    sync_pat();
    if (turns_no > limit_no) {
        lose_life("LIMITE DE VEZES", 3,
                  cursor_x, cursor_y);
        return;
    }
    if (cpu_move(-1, -1)) {
        if (opt_speed == 2) {
            int guard;
            guard = 0;
            while (further_jump(cpu_x_no, cpu_y_no)) {
                if (guard >= 3) break;
                guard++;
                if (!cpu_move(cpu_x_no, cpu_y_no))
                    break;
            }
        }
    }
    if (cpu_home_no >= 4) {
        lose_life("CPU NO CANTO!", 2, 6, 7);
        return;
    }
    set_msg("SUA VEZ!");
    sync_pat();
    hud_dirty = 1;
}
static void do_move(int tx, int ty, int is_jump)
{
    int gain, home_before, home_after;
    gain = (tx - ty) - (sel_x - sel_y);
    home_before = count_home_p();
    set_base(sel_x, sel_y, 0);
    set_base(tx, ty, 1);
    sel_x = tx;
    sel_y = ty;
    cursor_x = tx;
    cursor_y = ty;
    shots_no++;
    if (is_jump) {
        jumps_no++;
        total_pts += 20;
        pat[15] = 4;
        set_msg("SALTO!");
        sfx_flag();
    } else {
        total_pts += 10;
        pat[15] = 11;
        set_msg("PASSO!");
        sfx_ok();
    }
    if (gain > 0) total_pts += gain * 5;
    home_after = count_home_p();
    if (home_after > home_before) {
        total_pts += 50 * (home_after - home_before);
        pat[15] = 6;
        set_msg("PECA EM CASA!");
        sfx_flag();
    }
    sync_score();
    sync_pat();
    hud_dirty = 1;
    if (home_after >= 4) {
        sel_on = 0;
        chain_no = 0;
        win_round();
        return;
    }
    if (is_jump) {
        if (further_jump(tx, ty)) {
            chain_no = 1;
            pat[15] = 12;
            set_msg("SALTE DE NOVO!");
            sync_pat();
            return;
        }
    }
    end_turn();
}
static void invalid_move(void)
{
    invalid_no++;
    pat[15] = 8;
    set_msg("NAO PODE!");
    sfx_bad();
    sync_pat();
    hud_dirty = 1;
}
static void fire_action(void)
{
    int code, dx, dy, adx, ady, mx, my;
    code = base_at(cursor_x, cursor_y);
    if (!sel_on) {
        if (code == 1) {
            sel_on = 1;
            sel_x = cursor_x;
            sel_y = cursor_y;
            pat[15] = 9;
            set_msg("SOLTE NO DESTINO");
            sfx_ok();
            sync_pat();
            hud_dirty = 1;
        } else
            invalid_move();
        return;
    }
    if (cursor_x == sel_x) {
        if (cursor_y == sel_y) {
            if (chain_no) {
                end_turn();
            } else {
                sel_on = 0;
                set_msg("PEGUE UMA PECA!");
                sync_pat();
                hud_dirty = 1;
            }
            return;
        }
    }
    if (code == 1) {
        if (!chain_no) {
            sel_x = cursor_x;
            sel_y = cursor_y;
            pat[15] = 9;
            set_msg("SOLTE NO DESTINO");
            sfx_ok();
            sync_pat();
            hud_dirty = 1;
            return;
        }
    }
    dx = cursor_x - sel_x;
    dy = cursor_y - sel_y;
    adx = dx;
    if (adx < 0) adx = -adx;
    ady = dy;
    if (ady < 0) ady = -ady;
    if (code != 0) {
        invalid_move();
        return;
    }
    if (adx <= 1) {
        if (ady <= 1) {
            if (chain_no) {
                invalid_move();
                return;
            }
            do_move(cursor_x, cursor_y, 0);
            return;
        }
    }
    if (adx <= 2) {
        if (ady <= 2) {
            if (adx != 1) {
                if (ady != 1) {
                    if (adx == 2 || ady == 2) {
                        mx = sel_x + dx / 2;
                        my = sel_y + dy / 2;
                        if (base_at(mx, my) != 0) {
                            do_move(cursor_x,
                                    cursor_y, 1);
                            return;
                        }
                    }
                }
            }
        }
    }
    invalid_move();
}
static void move_cursor(int dx, int dy)
{
    int x, y;
    x = cursor_x + dx;
    y = cursor_y + dy;
    if (!in_board(x, y)) return;
    cursor_x = x;
    cursor_y = y;
    sync_pat();
    hud_dirty = 1;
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
        fire_prev = 0;
        if (input & MOVE_FIRE) fire_prev = 1;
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
        fire = 0;
        if (input & MOVE_FIRE) fire = 1;
        if (fire) {
            if (!fire_prev) fire_action();
        }
        fire_prev = fire;
        if (phase_no == 1) {
            if (move_cool > 0) move_cool--;
            if (move_cool <= 0) {
                if (input & MOVE_LEFT) {
                    move_cursor(-1, 0);
                    move_cool = player_period_no;
                } else if (input & MOVE_RIGHT) {
                    move_cursor(1, 0);
                    move_cool = player_period_no;
                } else if (input & MOVE_UP) {
                    move_cursor(0, -1);
                    move_cool = player_period_no;
                } else if (input & MOVE_DOWN) {
                    move_cursor(0, 1);
                    move_cool = player_period_no;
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
    panel_line(0, "CORNER", C_ACC);
    panel_line(1, "CHECKERS", C_ACC);
    panel_line(2, "CORRA AO CANTO", C_TXT);
    panel_line(3, "OPOSTO 2X2", C_ACC);
    panel_line(4, "OPAZ MOVE", C_TXT);
    panel_line(5, "M PEGA E SOLTA", C_ACC);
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
    panel_line(1, "4 PECAS AMARELAS", C_TXT);
    panel_line(2, "NO CANTO DE BAIXO", C_ACC);
    panel_line(3, "LEVE TODAS AO", C_TXT);
    panel_line(4, "CANTO VERMELHO", C_ACC);
    panel_line(5, "M PEGA E SOLTA", C_TXT);
    panel_line(6, "PASSO OU SALTO", C_ACC);
    panel_line(7, "SALTO ENCADEIA", C_TXT);
    panel_line(8, "CPU CORRE TAMBEM", C_ACC);
    panel_line(9, "NAO ESTOURE O LIM", C_TXT);
    panel_line(10, "METADE VIDA +1", C_ACC);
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
    round_no = 3501;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 6; cursor_y = 7;
    pcursor_x = 6; pcursor_y = 7;
    lives_no = 3; nsym_no = 2;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_x = 6; sel_y = 7;
    time_left = 0; view_left = 0;
    phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("PEGUE UMA PECA!");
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
