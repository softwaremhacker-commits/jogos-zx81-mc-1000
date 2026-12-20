/* DEFENCE FORCE ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Monkey and the Dolphin
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado com esse
 * titulo.
 * Substituto: Defence Force,
 * de Greg Jarvis, type-in
 * ZX81 16K em Sinclair
 * Programs, novembro de
 * 1984, p. 12 (descricao
 * publica: cinco niveis,
 * tres tipos de inimigo,
 * quatro vidas, placar e
 * recorde; proteger a base
 * com campo de forca).
 * Slug defence-force livre
 * no catalogo, no repo e nas
 * sequencias (conferido
 * antes de fixar, com/sem
 * hifen, defense-force e a
 * fonte revista+edicao+
 * pagina; Honeyman/Honey
 * Man e Weather Forecast/
 * Weather Predictor, da
 * mesma edicao, ja estavam
 * convertidos).
 * A pasta reservada
 * the-monkey-and-the-
 * dolphin/ foi renomeada
 * para defence-force/ apos
 * confirmar que o destino
 * nao existia.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo e da
 * descricao publica, com
 * adaptacoes declaradas: o
 * canhao de defesa voa a
 * esquerda da base e atira
 * (M/fogo) com tiro que
 * viaja para a direita;
 * inimigos vem da direita
 * em tres tipos (drone reto,
 * serpente que muda de
 * faixa rumo ao canhao e
 * blindado lento de 2
 * tiros, vale 200); derrubar
 * vale 100 e repoe 4 de
 * tempo; inimigo que alcanca
 * o campo de forca gasta 1
 * dos 3 pontos do campo e,
 * sem campo, atinge a base
 * e custa vida; colisao,
 * tiro inimigo e tempo
 * esgotado tambem custam
 * vida (4 vidas); na metade
 * da cota os inimigos
 * aceleram, entra um segundo
 * inimigo e o principal
 * passa a atirar.
 * Q inerte no teclado (e o
 * baixo do joystick 1).
 * Cota 10/16 inimigos (B), A
 * nivel, ESPACO pausa
 * (R recomeca, T titulo),
 * H ajuda. Bonus de 100 por
 * vida e 2 por unidade de
 * tempo restante.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 239, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6
 * (ceu azul, canhao, estrelas
 * e campo amarelos, inimigos
 * e base vermelhos, solo
 * verde), RG6 -DMONO (preto
 * sobre branco), SG6 -DSG6
 * (placar em blocos, EMU1000
 * nao renderiza SG6).
 * BSS<$4000. Sem soma de
 * comparacoes booleanas.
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
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    3
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    4
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    1
#define C_FRIGHT  3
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
#else
/* CG6: fundo azul, textos e
 * mostrador amarelos, caixa e
 * ponteiro das horas
 * vermelhos */
#define C_BG      2
#define C_FIELD   0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    3
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    0
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    1
#define C_FRIGHT  3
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
    ld      (hl), 0x00  /* fundo azul CG6 */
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
        /* teclado: O esquerda, P direita, A sobe,
         * Z cai, M confirma. Q nao e
         * usado no teclado: e o baixo do joystick */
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
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_speed, opt_lives;
int level_no, seconds_no, total_pts;
int cursor_x, cursor_y, pcursor_x, pcursor_y;
int lives_no, done_no, matches_no;
int peeks_no, turns_no, nsym_no;
int time_left, view_left, hud_dirty;
int fire_prev, move_cool;
int sel_x, sel_y, sel_on;
static int act_cool;
static int man_dir;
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
{ scopy(msg_buf, s); msg_id++; msg_tick = 150; hud_dirty = 1; }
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

#ifdef SG6
#define GX(i) ((i) * 4)
#define GY(j) (6 + (j) * 3)
#define GW 4
#define GH 3
#define MSG_Y 39
#else
#define GX(i) ((i) * 8)
#define GY(j) (32 + (j) * 12)
#define GW 8
#define GH 12
#define MSG_Y 164
#endif

/* pat[0]=inimigos derrubados
 * pat[1]=tiros perdidos
 * pat[2]=metade da cota
 *   (rapidos + 2o inimigo
 *   + tiro inimigo)
 * pat[3]=cota (10/16)
 * pat[4]=baixo do joystick
 * pat[5]=ultima rodada
 *   derrubou inimigo
 * pat[6]=direcao olhada
 *   0 dir 1 esq 2 cima 3 baixo
 * pat[7]=tempo inicial
 * pat[8]=tipo do inimigo
 *   principal 0 drone reto
 *   1 serpente 2 blindado
 * pat[9]=inimigos surgidos
 *   mod 9
 * pat[10]=arena visivel
 * pat[11]=telas montadas
 * pat[12]=vidas perdidas
 * pat[13]=tempo limite
 * pat[14]=faltam p a cota
 * pat[15]=ultimo evento
 *   1 derrubou 2 tempo
 *   3 campo 4 tiro
 *   5 metade 6 blindado
 *   7 surgiu inimigo
 *   8 erro 9 vida
 * cursor=canhao de defesa,
 * inv[0] espelho dele,
 * inv[1]=inimigo principal,
 * inv[2]=segundo inimigo,
 * inv[3]=tiro do jogador,
 * inv[4]=tiro inimigo,
 * inv[5]=explosao
 * sel_on=arena visivel,
 * sel_x=derrubados,
 * sel_y=perdas
 * stun_no[0]=contador segundo
 * stun_no[1]=contador inimigo A
 * stun_no[2]=contador explosao
 * stun_no[3]=recarga do tiro
 * stun_no[4]=contador tiro
 *   inimigo
 * stun_no[5]=contador inimigo B
 * grid 16x9: 0 ceu, 3 estrela,
 * 4 solo, 5 base, 6 campo
 * matches=derrubados,
 * nsym=cota, peeks=tiros,
 * turns=passos,
 * done_no=batidas no campo,
 * time_left=tempo
 * phase 0 prepare 1 jogo 2 fim */
unsigned char grid[144];
#ifdef MONO
#define C_SPACE  C_WIN
#define C_STAR   C_TXT
#define C_GOLD   C_TXT
#define C_SHIP   C_TXT
#define C_BOLT   C_TXT
#define C_MAN    C_TXT
#define C_HELM   C_TXT
#define C_SEA    C_TXT
#define C_SAND   C_WIN
#elif defined(SG6)
#define C_SPACE  4
#define C_STAR   C_TXT
#define C_GOLD   C_TXT
#define C_SHIP   C_ACC
#define C_BOLT   C_TXT
#define C_MAN    C_TXT
#define C_HELM   C_TXT
#define C_SEA    0
#define C_SAND   C_TXT
#else
#define C_SPACE  C_BG
#define C_STAR   C_TXT
#define C_GOLD   C_TXT
#define C_SHIP   C_ACC
#define C_BOLT   C_TXT
#define C_MAN    C_TXT
#define C_HELM   C_TXT
#define C_SEA    0
#define C_SAND   C_GOLD
#endif

static int bolt_cool, ebolt_cool, efire_cool;
static int shield_no, enemy_hp, heavy_skip;

static int cell_code(int cx, int cy)
{
    int v;
    v = grid[cy * 16 + cx];
    return v;
}
static void set_cell(int cx, int cy, int v)
{
    grid[cy * 16 + cx] = (unsigned char)v;
}

/* sub-retangulo da casa: dx,dy,w,h
 * numa grade 4x3 dentro da casa */
static void cell_rect(int cx, int cy, int dx, int dy,
                      int w, int h, unsigned char c)
{
#ifdef SG6
    fillr(GX(cx) + dx, GY(cy) + dy, w, h, c);
#else
    fillr(GX(cx) + dx * 2, GY(cy) + dy * 4,
          w * 2, h * 4, c);
#endif
}

static void draw_cell(int cx, int cy)
{
    int code, on, ix, iy;
    code = cell_code(cx, cy);
    fillr(GX(cx), GY(cy), GW, GH, C_SPACE);
    if (code == 3) {
        /* estrela */
        cell_rect(cx, cy, 1, 1, 2, 1, C_STAR);
        cell_rect(cx, cy, 2, 0, 1, 3, C_STAR);
    }
    if (code == 4) {
        /* solo */
        fillr(GX(cx), GY(cy), GW, GH, C_SEA);
        cell_rect(cx, cy, 0, 0, 2, 1, C_SPACE);
        cell_rect(cx, cy, 3, 1, 1, 1, C_SPACE);
    }
    if (code == 5) {
        /* torre da base */
        fillr(GX(cx), GY(cy), GW, GH, C_SHIP);
        cell_rect(cx, cy, 1, 1, 2, 1, C_BOLT);
        cell_rect(cx, cy, 3, 0, 1, 3, C_BOLT);
    }
    if (code == 6) {
        /* campo de forca */
        if (shield_no > 0) {
            cell_rect(cx, cy, 1, 0, 1, 3, C_GOLD);
            cell_rect(cx, cy, 3, 1, 1, 1, C_GOLD);
        }
    }
    /* segundo inimigo: nave
     * virado para a esquerda */
    on = inv_on[2];
    ix = inv_x[2];
    iy = inv_y[2];
    if (on && cx == ix && cy == iy) {
        cell_rect(cx, cy, 0, 1, 4, 1, C_SHIP);
        cell_rect(cx, cy, 3, 0, 1, 3, C_SHIP);
        cell_rect(cx, cy, 0, 1, 1, 1, C_BOLT);
    }
    /* inimigo principal: drone,
     * serpente ou blindado */
    on = inv_on[1];
    ix = inv_x[1];
    iy = inv_y[1];
    if (on && cx == ix && cy == iy) {
        if (pat[8] == 2) {
            /* blindado: casco cheio */
            cell_rect(cx, cy, 0, 0, 4, 3, C_GOLD);
            cell_rect(cx, cy, 1, 1, 2, 1, C_SHIP);
            cell_rect(cx, cy, 0, 1, 1, 1, C_BOLT);
        } else if (pat[8] == 1) {
            /* serpente */
            cell_rect(cx, cy, 0, 1, 4, 1, C_SHIP);
            cell_rect(cx, cy, 1, 0, 1, 1, C_SHIP);
            cell_rect(cx, cy, 2, 2, 1, 1, C_SHIP);
            cell_rect(cx, cy, 0, 1, 1, 1, C_BOLT);
        } else {
            /* drone */
            cell_rect(cx, cy, 0, 1, 4, 1, C_SHIP);
            cell_rect(cx, cy, 2, 0, 1, 3, C_SHIP);
            cell_rect(cx, cy, 0, 1, 1, 1, C_BOLT);
        }
    }
    /* tiro inimigo */
    on = inv_on[4];
    ix = inv_x[4];
    iy = inv_y[4];
    if (on && cx == ix && cy == iy) {
        cell_rect(cx, cy, 0, 1, 2, 1, C_SHIP);
    }
    /* tiro do jogador */
    on = inv_on[3];
    ix = inv_x[3];
    iy = inv_y[3];
    if (on && cx == ix && cy == iy) {
        cell_rect(cx, cy, 1, 1, 3, 1, C_BOLT);
    }
    /* explosao */
    on = inv_on[5];
    ix = inv_x[5];
    iy = inv_y[5];
    if (on && cx == ix && cy == iy) {
        cell_rect(cx, cy, 0, 1, 4, 1, C_GOLD);
        cell_rect(cx, cy, 1, 0, 2, 3, C_GOLD);
        cell_rect(cx, cy, 1, 1, 2, 1, C_SHIP);
    }
    /* canhao de defesa,
     * virado para a direita */
    if (cx == cursor_x && cy == cursor_y) {
        /* corpo a esquerda, cano
         * apontando p a direita */
        cell_rect(cx, cy, 0, 0, 2, 3, C_HELM);
        cell_rect(cx, cy, 2, 1, 2, 1, C_HELM);
        cell_rect(cx, cy, 0, 1, 1, 1, C_SHIP);
    }
}

static char hud_cache[3][20];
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
    int v;
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    v = pat[14];
    pair(buf, " F", v);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        text_at(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "V", lives_no);
    pair(buf, " T", time_left);
    pair(buf, " E", shield_no);
    v = pat[8] + 1;
    pair(buf, " I", v);
    if (hud_force || !hud_same(buf, hud_cache[1])) {
#ifdef SG6
        text_at(43, buf, C_TXT);
#else
        text_at(16, buf, C_TXT);
#endif
        scopy(hud_cache[1], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        text_at(MSG_Y, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void draw_arena(void)
{
    int cx, cy;
    for (cy = 0; cy < 9; cy++)
        for (cx = 0; cx < 16; cx++)
            draw_cell(cx, cy);
#ifdef SG6
    fillr(0, 33, 64, 6, C_SPACE);
#else
    fillr(0, 140, 128, 52, C_SPACE);
    hud_force = 1;
    hud_dirty = 1;
#endif
    pat[10] = 1;
    sel_on = 1;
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
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "VOCE VENCEU!", C_ACC);
    else
        panel_line(1, "FIM DO JOGO", C_ACC);
    panel_line(3, "DEFENCE FORCE", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "INIMIGOS ", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "PLACAR ", total_pts);
        panel_line(7, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(8, buf, C_ACC);
    }
    panel_line(9, "ENTER VOLTA", C_ACC);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static int round_seconds(void)
{
    if (opt_speed == 0) return 90;
    if (opt_speed == 2) return 60;
    return 75;
}
static int ship_period(void)
{
    int d;
    if (opt_speed == 0) d = 30;
    else if (opt_speed == 2) d = 17;
    else d = 24;
    if (pat[2]) d -= 5;
    if (d < 11) d = 11;
    return d;
}
static void spawn_ship(void)
{
    int lane;
    lane = rnd(8);
    if (inv_on[2] && lane == inv_y[2])
        lane = lane == 7 ? 0 : lane + 1;
    inv_on[1] = 1;
    inv_x[1] = 15;
    inv_y[1] = (unsigned char)lane;
    pat[9] = (unsigned char)((pat[9] + 1) % 9);
    pat[15] = 7;
    pat[8] = (unsigned char)(pat[9] % 3);
    enemy_hp = pat[8] == 2 ? 2 : 1;
    heavy_skip = 0;
    draw_cell(15, lane);
}
static void spawn_second(void)
{
    int lane;
    lane = rnd(8);
    if (inv_on[1] && lane == inv_y[1])
        lane = lane == 7 ? 0 : lane + 1;
    inv_on[2] = 1;
    inv_x[2] = 15;
    inv_y[2] = (unsigned char)lane;
    draw_cell(15, lane);
}
static void setup_screen(void)
{
    int cx, cy, i;
    for (cy = 0; cy < 9; cy++)
        for (cx = 0; cx < 16; cx++)
            set_cell(cx, cy, 0);
    set_cell(4, 0, 3);
    set_cell(8, 1, 3);
    set_cell(12, 0, 3);
    set_cell(14, 2, 3);
    set_cell(6, 7, 3);
    for (cx = 0; cx < 16; cx++)
        set_cell(cx, 8, 4);
    set_cell(0, 2, 5);
    set_cell(0, 3, 5);
    set_cell(0, 4, 5);
    set_cell(0, 5, 5);
    set_cell(0, 6, 5);
    for (cy = 0; cy < 8; cy++)
        set_cell(1, cy, 6);
    pat[11]++;
    pat[13] = (unsigned char)round_seconds();
    pat[7] = pat[13];
    time_left = pat[13];
    pat[3] = (unsigned char)nsym_no;
    pat[14] = (unsigned char)(nsym_no - matches_no);
    if (pat[14] > 20) pat[14] = 0;
    pat[8] = 0;
    shield_no = 3;
    enemy_hp = 1;
    heavy_skip = 0;
    cursor_x = 3;
    cursor_y = 4;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    for (i = 0; i < 6; i++) {
        inv_on[i] = 0;
        inv_x[i] = 0;
        inv_y[i] = 0;
        stun_no[i] = 0;
    }
    bolt_cool = 0;
    ebolt_cool = 0;
    efire_cool = 0;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    inv_on[1] = 1;
    inv_x[1] = 14;
    inv_y[1] = 2;
    man_dir = -1;
    if (pat[2]) {
        inv_on[2] = 1;
        inv_x[2] = 15;
        inv_y[2] = 6;
    }
    pat[9] = 0;
    pat[10] = 1;
    sel_on = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 10 : 16;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    done_no = 0;
    lives_no = 4;
    total_pts = 0;
    setup_screen();
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 30;
    sync_score();
    game_state = 2;
    draw_field();
    set_msg("DEFENDA A BASE!");
}
static void win_round(void)
{
    matches_no++;
    sel_x = matches_no;
    pat[0] = (unsigned char)matches_no;
    pat[14] = (unsigned char)(nsym_no - matches_no);
    if (pat[14] > 20) pat[14] = 0;
    pat[15] = 1;
    pat[5] = 1;
    total_pts += 100;
    time_left += 4;
    if (time_left > 99) time_left = 99;
    if (!pat[2] && matches_no * 2 >= nsym_no) {
        pat[2] = 1;
        pat[15] = 5;
    }
    if (matches_no >= nsym_no) {
        total_pts += lives_no * 100;
        total_pts += time_left * 2;
    }
    sync_score();
    sfx_fanfare();
    last_result = 1;
    if (matches_no >= nsym_no) {
        phase_no = 2;
        view_left = 45;
    }
    if (matches_no >= nsym_no)
        set_msg("COTA CUMPRIDA!");
    else if (pat[15] == 5)
        set_msg("DOIS INIMIGOS!");
    else
        set_msg("INIMIGO CAIU!");
    hud_dirty = 1;
}
static void lose_round(const char *msg)
{
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    pat[5] = 0;
    pat[15] = 9;
    sfx_bad();
    last_result = 0;
    phase_no = 2;
    view_left = 45;
    set_msg(msg);
    hud_dirty = 1;
}
static void hit_ship(int slot)
{
    int golden, hx, hy, on2;
    hx = inv_x[slot];
    hy = inv_y[slot];
    golden = 0;
    if (slot == 1 && pat[8] == 2) golden = 1;
    if (golden && enemy_hp > 1) {
        /* blindado aguenta o
         * primeiro tiro */
        enemy_hp--;
        inv_on[3] = 0;
        total_pts += 25;
        pat[15] = 6;
        sync_score();
        sfx_flag();
        set_msg("BLINDADO! +25");
        draw_cell(hx, hy);
        hud_dirty = 1;
        return;
    }
    inv_on[slot] = 0;
    inv_on[3] = 0;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)hx;
    inv_y[5] = (unsigned char)hy;
    stun_no[2] = 0;
    if (golden)
        total_pts += 100;
    sfx_ok();
    win_round();
    if (golden && matches_no < nsym_no) {
        pat[15] = 6;
        set_msg("BLINDADO CAIU!");
    }
    draw_cell(hx, hy);
    if (matches_no < nsym_no) {
        if (slot == 1)
            spawn_ship();
        on2 = inv_on[2];
        if (pat[2] && !on2)
            spawn_second();
    }
    hud_dirty = 1;
}
static void check_crash(void)
{
    int on, ix, iy;
    if (phase_no != 1) return;
    on = inv_on[1];
    ix = inv_x[1];
    iy = inv_y[1];
    if (on && ix == cursor_x && iy == cursor_y) {
        lose_round("COLISAO!");
        return;
    }
    on = inv_on[2];
    ix = inv_x[2];
    iy = inv_y[2];
    if (on && ix == cursor_x && iy == cursor_y) {
        lose_round("COLISAO!");
        return;
    }
    on = inv_on[4];
    ix = inv_x[4];
    iy = inv_y[4];
    if (on && ix == cursor_x && iy == cursor_y)
        lose_round("TIRO INIMIGO!");
}
static void try_move(int dx, int dy, int dir)
{
    int nx, ny;
    pat[6] = (unsigned char)dir;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    move_cool = 4;
    if (nx < 2 || nx > 9 || ny < 0 || ny > 7)
        return;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    cursor_x = nx;
    cursor_y = ny;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    turns_no++;
    draw_cell(pcursor_x, pcursor_y);
    draw_cell(cursor_x, cursor_y);
    check_crash();
}
static void fire_bolt(void)
{
    int on, ix, iy;
    if (stun_no[3] > 0) return;
    on = inv_on[3];
    if (on) return;
    stun_no[3] = 8;
    peeks_no++;
    pat[15] = 4;
    inv_on[3] = 1;
    inv_x[3] = (unsigned char)(cursor_x + 1);
    inv_y[3] = (unsigned char)cursor_y;
    bolt_cool = 0;
    sfx_flag();
    ix = inv_x[3];
    iy = inv_y[3];
    on = inv_on[1];
    if (on && ix == inv_x[1] && iy == inv_y[1]) {
        hit_ship(1);
        return;
    }
    on = inv_on[2];
    if (on && ix == inv_x[2] && iy == inv_y[2]) {
        hit_ship(2);
        return;
    }
    draw_cell(ix, iy);
    hud_dirty = 1;
}
static void bolt_step(void)
{
    int on, bx, by, nx;
    on = inv_on[3];
    if (!on) return;
    bx = inv_x[3];
    by = inv_y[3];
    nx = bx + 1;
    if (nx > 15) {
        inv_on[3] = 0;
        pat[1]++;
        pat[15] = 8;
        draw_cell(bx, by);
        hud_dirty = 1;
        return;
    }
    inv_x[3] = (unsigned char)nx;
    on = inv_on[1];
    if (on && nx == inv_x[1] && by == inv_y[1]) {
        draw_cell(bx, by);
        hit_ship(1);
        return;
    }
    on = inv_on[2];
    if (on && nx == inv_x[2] && by == inv_y[2]) {
        draw_cell(bx, by);
        hit_ship(2);
        return;
    }
    draw_cell(bx, by);
    draw_cell(nx, by);
}
static void shield_hit(int slot)
{
    int oy, cy;
    oy = inv_y[slot];
    inv_on[slot] = 0;
    done_no++;
    pat[15] = 3;
    draw_cell(1, oy);
    draw_cell(2, oy);
    if (shield_no <= 0) {
        lose_round("BASE ATINGIDA!");
        return;
    }
    shield_no--;
    inv_on[5] = 1;
    inv_x[5] = 1;
    inv_y[5] = (unsigned char)oy;
    stun_no[2] = 0;
    sfx_bad();
    if (shield_no <= 0) {
        for (cy = 0; cy < 8; cy++)
            draw_cell(1, cy);
        set_msg("CAMPO CAIU!");
    } else
        set_msg("CAMPO ATINGIDO!");
    if (slot == 1)
        spawn_ship();
    else if (pat[2])
        spawn_second();
    hud_dirty = 1;
}
static void ships_step(void)
{
    int mx, my, nx, ny, on, bx, by;
    on = inv_on[1];
    if (!on) return;
    mx = inv_x[1];
    my = inv_y[1];
    if (pat[8] == 2) {
        /* blindado anda metade
         * das vezes */
        heavy_skip = heavy_skip ? 0 : 1;
        if (heavy_skip) return;
    }
    nx = mx - 1;
    ny = my;
    /* serpente: muda de faixa
     * rumo ao canhao */
    if (pat[8] == 1 && rnd(2) == 0) {
        if (ny < cursor_y) ny++;
        else if (ny > cursor_y) ny--;
    }
    if (nx < 2) {
        shield_hit(1);
        return;
    }
    inv_x[1] = (unsigned char)nx;
    inv_y[1] = (unsigned char)ny;
    draw_cell(mx, my);
    draw_cell(nx, ny);
    on = inv_on[3];
    bx = inv_x[3];
    by = inv_y[3];
    if (on && bx == nx && by == ny) {
        hit_ship(1);
        return;
    }
    check_crash();
}
static void shark_step(void)
{
    int mx, my, nx, ny, on, bx, by;
    on = inv_on[2];
    if (!on) return;
    mx = inv_x[2];
    my = inv_y[2];
    nx = mx - 1;
    ny = my;
    if (rnd(4) == 0) {
        if (rnd(2)) ny++;
        else ny--;
        if (ny < 0) ny = 0;
        if (ny > 7) ny = 7;
    }
    if (nx < 2) {
        shield_hit(2);
        return;
    }
    inv_x[2] = (unsigned char)nx;
    inv_y[2] = (unsigned char)ny;
    draw_cell(mx, my);
    draw_cell(nx, ny);
    on = inv_on[3];
    bx = inv_x[3];
    by = inv_y[3];
    if (on && bx == nx && by == ny) {
        hit_ship(2);
        return;
    }
    check_crash();
}
static void ebolt_step(void)
{
    int on, bx, by, nx;
    on = inv_on[4];
    if (!on) return;
    bx = inv_x[4];
    by = inv_y[4];
    nx = bx - 1;
    if (nx < 0) {
        inv_on[4] = 0;
        draw_cell(bx, by);
        return;
    }
    inv_x[4] = (unsigned char)nx;
    draw_cell(bx, by);
    draw_cell(nx, by);
    check_crash();
}
static void enemy_fire(void)
{
    int on, ix, iy;
    if (!pat[2]) return;
    on = inv_on[4];
    if (on) return;
    on = inv_on[1];
    if (!on) return;
    ix = inv_x[1];
    iy = inv_y[1];
    if (ix <= cursor_x + 2) return;
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)(ix - 1);
    inv_y[4] = (unsigned char)iy;
    ebolt_cool = 0;
    sfx_boom();
    draw_cell(ix - 1, iy);
}
static void clock_tick(void)
{
    if (time_left > 0) time_left--;
    hud_dirty = 1;
    if (time_left <= 0) {
        pat[15] = 2;
        lose_round("TEMPO ESGOTADO!");
    }
}
static void play_frame(int input)
{
    int fire, on, fx, fy;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            draw_arena();
            set_msg("DEFENDA A BASE!");
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            if (matches_no >= nsym_no) {
                finish_game(1);
                return;
            }
            if (lives_no <= 0) {
                finish_game(0);
                return;
            }
            if (last_result == 0) {
                setup_screen();
            }
            phase_no = 0;
            view_left = 30;
            draw_arena();
            set_msg("DEFENDA A BASE!");
            hud_dirty = 1;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT)
                try_move(-1, 0, 1);
            else if (input & MOVE_RIGHT)
                try_move(1, 0, 0);
            else if (input & MOVE_UP)
                try_move(0, -1, 2);
            else if (input & MOVE_DOWN)
                try_move(0, 1, 3);
        }
        if (phase_no == 1) {
            if (stun_no[3] > 0) stun_no[3]--;
            stun_no[0]++;
            if (stun_no[0] >= 30) {
                stun_no[0] = 0;
                clock_tick();
            }
        }
        if (phase_no == 1) {
            on = inv_on[5];
            if (on) {
                stun_no[2]++;
                if (stun_no[2] >= 8) {
                    stun_no[2] = 0;
                    fx = inv_x[5];
                    fy = inv_y[5];
                    inv_on[5] = 0;
                    draw_cell(fx, fy);
                }
            }
            bolt_cool++;
            if (bolt_cool >= 3) {
                bolt_cool = 0;
                bolt_step();
            }
        }
        if (phase_no == 1) {
            stun_no[1]++;
            if (stun_no[1] >= ship_period()) {
                stun_no[1] = 0;
                ships_step();
            }
        }
        if (phase_no == 1) {
            stun_no[5]++;
            if (stun_no[5] >= ship_period() + 14) {
                stun_no[5] = 0;
                shark_step();
            }
            ebolt_cool++;
            if (ebolt_cool >= 5) {
                ebolt_cool = 0;
                ebolt_step();
            }
            if (phase_no == 1) {
                efire_cool++;
                if (efire_cool >= 110) {
                    efire_cool = 0;
                    enemy_fire();
                }
                fire = (input & MOVE_FIRE) ? 1 : 0;
                if (fire && !fire_prev)
                    fire_bolt();
                fire_prev = fire;
            }
        }
    }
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
    scat(buf, opt_lives ? "10" : "16");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "DEFENCE FORCE", C_ACC);
    panel_line(1, "DEFENDA A BASE", C_TXT);
    panel_line(2, "3 INIMIGOS", C_TXT);
    panel_line(3, "BLINDADO +200", C_TXT);
    panel_line(4, "CAMPO PROTEGE", C_ACC);
    panel_line(5, "H AJUDA", C_TXT);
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
    panel_line(2, "M ATIRA", C_ACC);
    panel_line(3, "VALE 100 PONTOS", C_TXT);
    panel_line(4, "SEM CAMPO: VIDA", C_TXT);
    panel_line(5, "BLINDADO: 2 TIRO", C_ACC);
    panel_line(6, "COLISAO: VIDA", C_TXT);
    panel_line(7, "TIRO INIM: VIDA", C_ACC);
    panel_line(8, "SEM TEMPO PERDE", C_TXT);
    panel_line(9, "Q INERTE", C_TXT);
    panel_line(10, "NAO MISTURE CTRL", C_TXT);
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
    round_no = 23904;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 3; cursor_y = 4;
    pcursor_x = 3; pcursor_y = 4;
    lives_no = 4; nsym_no = 10;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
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
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
