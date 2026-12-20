/* MUNCHY-MAN ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Trees and the Axe nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: Munchy-Man, de
 * Conrad Jagger, type-in
 * para o ZX81 16K em Home
 * Computing Weekly n. 27,
 * 6 a 13 de setembro de
 * 1983, pp. 14-15. Corpo da
 * edicao conferido: versao
 * ZX81 do arcade Pac-Man,
 * fantasmas bem maus que
 * atravessam o labirinto,
 * quatro niveis de habilidade,
 * quatro pilulas de poder
 * com poder 15 para comer os
 * fantasmas e tres vidas.
 * Nao e Spectrum nem ZX80.
 * Slug munchy-man livre no
 * catalogo, repo e todas
 * sequencias (variantes com
 * e sem hifen, titulo e
 * fonte conferidos; Munch,
 * da HCW n. 2, e outro
 * type-in ja convertido).
 * Pasta reservada
 * the-trees-and-the-axe/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada da descricao, com
 * adaptacoes declaradas:
 * labirinto 20x10 proprio,
 * pontos em casas alternadas,
 * cota 2/4 labirintos (B),
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida,
 * ponto +10, pilula +50 e
 * poder 15, fantasma comido
 * +200, fruta +100, labirinto
 * +100, M/fogo impulso,
 * niveis mudam numero e
 * velocidade dos fantasmas
 * (o original tinha quatro
 * niveis; aqui tres).
 * Q inerte no teclado (baixo
 * do joystick 1). A nivel,
 * ESPACO pausa (ENTER/R/T),
 * H ajuda. Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 273, ZX 81. Modo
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
/* CG6: ceu azul, textos
 * amarelos, jogador amarelo */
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
        /* teclado: O/P recua/avanca,
         * A/Z sobe/desce, M atira.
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
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_speed, opt_lives;
int level_no, seconds_no, total_pts;
int cursor_x, cursor_y, pcursor_x, pcursor_y;
int lives_no, done_no;
volatile int matches_no;
int peeks_no, turns_no, nsym_no;
int time_left, view_left, hud_dirty;
int fire_prev, move_cool;
int sel_x, sel_y, sel_on;
static int act_cool;
static int stars_round, repels_no, trail_no;
static int star_on, ghost_tick, star_tick;
static int invincible_left, flash_left;
static int ghost_x[3];
static int ghost_y[3];
static int ghost_d[3];
static int ghost_on[3];
static int fox_dir[3];
static int trap_x[3];
static int trap_y[3];
static int trap_on[3];
static int trap_left[3];
static int lane_no, spawn_tick;
static int star_x, star_y;
static int fall_tick;
static int sec_tick;
static int spawn_no;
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
/* Munchy-Man: labirinto
 * 20x10 proprio, pontos nas
 * casas livres alternadas,
 * quatro pilulas de poder
 * nos cantos (poder 15, como
 * no original) e fantasmas
 * que atravessam as paredes
 * atras do jogador, como na
 * descricao da revista.
 * Adaptacoes declaradas:
 * cota 2/4 labirintos (B),
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida,
 * ponto +10, pilula +50,
 * fantasma comido +200,
 * fruta +100 na metade dos
 * pontos, labirinto +100,
 * M/fogo impulso com recarga,
 * niveis (tres, o original
 * tinha quatro) mudam numero
 * e velocidade dos fantasmas.
 * cursor_x/y = jogador,
 * grid[200] = 0 livre,
 * 1 parede, 2 ponto,
 * 3 pilula, 6 fruta
 * (indice fileira*20+coluna).
 * pat0=labirintos pat1=tent.
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=fileira jogador
 * pat7=coluna jogador
 * pat8=faltam pat9=pontos
 * que faltam pat10=cena
 * pat11=tentativas
 * pat12=vidas perdidas
 * pat13=poder restante
 * pat14=faltam pat15=evento
 * 1 labirinto 5 metade
 * 7 cota 8 morte 9 fantasma
 * comido 10 pilula
 * inv0 jogador col/fileira
 * inv1 fantasma0 col/fileira
 * inv2 impulsos/vidas
 * inv3 faltam/cota ok
 * inv4 poder/fantasmas com.
 * inv5 jogador col/fileira
 * matches=labirintos nsym=cota
 * peeks=impulsos turns=passos
 * ore_price=pontos no total
 * cpu_pts=mortes */
unsigned char grid[240];
int money_no, people_no, mines_no, ore_no;
int prod_no, sat_no, ore_price, mine_price;
int food_spent, year_no;
static int vil_state[5];
static int active_k, wait_left, draw_left;
static int feint_next, window_no;
static int left_no, right_no, facing;
static int advance_left, beam_left;
static int guard_n, peek_left, steps_no;
static int water_no;
static int secret_no, word_idx;
static int sb_hp, sb_laser_on, sb_laser_x, sb_laser_lane;
static int sb_elaser_on, sb_elaser_x, sb_elaser_lane;
static int sb_move_tick, sb_shot_tick, sb_laser_tick;
static int sb_elaser_tick, sb_fire_cool;
static int sb_prev_lane, sb_prev_px, sb_prev_elane;
static int sb_prev_lx, sb_prev_llane, sb_prev_elx;
static int sb_prev_ellane, sb_hp_shown;
static int al_x[3];
static int al_y[3];
static int al_d[3];
static int al_px[3];
static int al_py[3];
static int ammo_no, ammo_total;
static int blast_left, blast_x, blast_y, blast_drawn;
static int descend_tick, prev_cx, prev_cy;
static int pdir, cdir, cpu_pts;
static int pcells, ccells, boost_on;
static int gx[4];
static int gy[4];
static int gpx[4];
static int gpy[4];
static int p_dir, want_dir;

#if defined(SG6)
#define COL_WALL  2
#define COL_DOT   0
#define COL_POWER 3
#define COL_MAN   1
#define COL_GHO   3
#define COL_FRUIT 3
#elif defined(MONO)
#define COL_WALL  0
#define COL_DOT   0
#define COL_POWER 0
#define COL_MAN   0
#define COL_GHO   0
#define COL_FRUIT 0
#else
#define COL_WALL  0
#define COL_DOT   1
#define COL_POWER 3
#define COL_MAN   1
#define COL_GHO   3
#define COL_FRUIT 3
#endif

static int hp_total(void)
{
    return cpu_pts;
}
static int time_total(void)
{
    return water_no;
}
static int time_secs(void)
{
    return ammo_no;
}
static char hud_cache[4][20];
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
static void draw_bar(void)
{
    int w, tot;
    tot = ammo_total * 30;
#ifdef SG6
    fillr(0, 4, 64, 1, C_BG);
    if (phase_no == 1 && tot > 0) {
        w = time_left * 64 / tot;
        if (w > 0) fillr(0, 4, w, 1, C_ACC);
    }
#else
    fillr(0, 24, 128, 3, C_BG);
    if (phase_no == 1 && tot > 0) {
        w = time_left * 128 / tot;
        if (w > 0) fillr(0, 24, w, 3, C_ACC);
    }
#endif
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " V", lives_no);
    pair(buf, " W", time_secs());
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    draw_bar();
    hud_force = 0;
    hud_dirty = 0;
}
static int cell_x(int cell)
{
#ifdef SG6
    return 12 + cell * 2;
#else
    return 14 + cell * 5;
#endif
}
static int lane_y(int lane)
{
#ifdef SG6
    return 14 + lane * 2;
#else
    return 50 + lane * 9;
#endif
}
/* kind: 0 livre, 1 parede,
 * 2 ponto, 3 pilula,
 * 4 jogador, 5 fantasma,
 * 6 fruta, 7 fantasma fugindo */
static void draw_cell(int col, int row, int kind)
{
    int x, y;
    x = cell_x(col);
    y = lane_y(row);
    if (kind == 0) {
#ifdef SG6
        fillr(x, y, 2, 2, C_BG);
#else
        fillr(x, y, 5, 9, C_BG);
#endif
        return;
    }
#ifdef SG6
    if (kind == 1) fillr(x, y, 2, 2, COL_WALL);
    else if (kind == 2) fillr(x, y, 1, 1, COL_DOT);
    else if (kind == 3) fillr(x, y, 2, 2, COL_POWER);
    else if (kind == 4) fillr(x, y, 2, 2, COL_MAN);
    else if (kind == 6) fillr(x, y, 1, 2, COL_FRUIT);
    else if (kind == 7) fillr(x, y, 2, 1, COL_DOT);
    else fillr(x, y, 2, 2, COL_GHO);
#else
    fillr(x, y, 5, 9, C_BG);
    if (kind == 1) {
        fillr(x, y + 1, 4, 7, COL_WALL);
    } else if (kind == 2) {
        fillr(x + 1, y + 3, 2, 2, COL_DOT);
    } else if (kind == 3) {
        fillr(x, y + 2, 4, 4, COL_POWER);
    } else if (kind == 4) {
        fillr(x, y + 1, 4, 6, COL_MAN);
        fillr(x + 3, y + 3, 2, 2, C_BG);
    } else if (kind == 6) {
        fillr(x + 1, y + 3, 3, 4, COL_FRUIT);
        fillr(x + 2, y + 1, 1, 2, COL_WALL);
    } else if (kind == 7) {
        fillr(x, y + 1, 4, 6, COL_WALL);
        fillr(x + 1, y + 3, 1, 1, C_BG);
        fillr(x + 3, y + 3, 1, 1, C_BG);
    } else {
        fillr(x, y + 1, 4, 6, COL_GHO);
        fillr(x + 1, y + 3, 1, 1, C_BG);
        fillr(x + 3, y + 3, 1, 1, C_BG);
    }
#endif
}
static void draw_hp_line(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "PONTOS ");
    pair(buf, "", pcells);
    pair(buf, "/", water_no);
    panel_line(2, buf, C_ACC);
    sb_hp_shown = pcells * 1000 + ccells;
}
static void draw_entities(void)
{
    int i, kind;
    /* desenho incremental: so as
     * casas antigas e os novos */
    if (prev_cx != cursor_x || prev_cy != cursor_y) {
        draw_cell(prev_cx, prev_cy,
                  grid[prev_cy * 20 + prev_cx]);
        prev_cx = cursor_x;
        prev_cy = cursor_y;
    }
    for (i = 0; i < cdir; i++) {
        if (gpx[i] != gx[i] || gpy[i] != gy[i]) {
            draw_cell(gpx[i], gpy[i],
                      grid[gpy[i] * 20 + gpx[i]]);
            gpx[i] = gx[i];
            gpy[i] = gy[i];
        }
    }
    draw_cell(cursor_x, cursor_y, 4);
    for (i = 0; i < cdir; i++) {
        kind = peek_left > 0 ? 7 : 5;
        draw_cell(gx[i], gy[i], kind);
    }
    sb_prev_lane = cursor_y;
    sb_prev_px = cursor_x;
    if (sb_hp_shown != pcells * 1000 + ccells)
        draw_hp_line();
}
static void draw_arena(void)
{
    int i, x, y;
#ifdef SG6
    fillr(10, 12, 44, 2, C_TXT);
    fillr(10, 34, 44, 2, C_TXT);
    fillr(10, 12, 2, 24, C_TXT);
    fillr(52, 12, 2, 24, C_TXT);
#else
    fillr(12, 48, 104, 2, C_TXT);
    fillr(12, 140, 104, 2, C_TXT);
    fillr(12, 48, 2, 94, C_TXT);
    fillr(114, 48, 2, 94, C_TXT);
#endif
    for (i = 0; i < 200; i++) {
        if (grid[i] != 0) {
            x = i;
            y = 0;
            while (x >= 20) { x -= 20; y++; }
            draw_cell(x, y, grid[i]);
        }
    }
    draw_hp_line();
    panel_line(11, "O/P A/Z M CORRE", C_TXT);
    pat[10] = 1;
    sel_on = 1;
    prev_cx = cursor_x;
    prev_cy = cursor_y;
    blast_drawn = 0;
    draw_entities();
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
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "LABIRINTO LIMPO!", C_ACC);
    else
        panel_line(1, "FANTASMAS VENCEM", C_ACC);
    panel_line(2, "MUNCHY-MAN", C_TXT);
    panel_line(3, "LABIRINTOS", C_TXT);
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
    trail_no = peeks_no;
    secret_no = cursor_x;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)gx[0];
    inv_y[1] = (unsigned char)gy[0];
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)peeks_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(facing ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)ammo_no;
    inv_y[4] = (unsigned char)steps_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = facing ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_y;
    pat[7] = (unsigned char)cursor_x;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)ccells;
    pat[13] = (unsigned char)ammo_no;
    pat[14] = (unsigned char)faltam;
    money_no = turns_no;
    people_no = year_no;
    mines_no = matches_no + 1;
    ore_no = cursor_x;
    prod_no = pat[11];
    sat_no = done_no;
    mine_price = pdir;
    left_no = pcells;
    right_no = facing ? 1 : 0;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)cursor_x;
    inv_y[5] = (unsigned char)cursor_y;
    stun_no[0] = act_cool > 255
        ? 255 : (unsigned char)act_cool;
    sel_x = matches_no;
}
static const char *maze_rows[10] = {
    "....................",
    ".###.##..##..##.###.",
    ".#................#.",
    ".#.##.###..###.##.#.",
    "....#....##....#....",
    ".#.##.###..###.##.#.",
    ".#................#.",
    ".###.##..##..##.###.",
    "....................",
    "....#....##....#...."
};
static void reset_positions(void)
{
    int i;
    cursor_x = 9;
    cursor_y = 8;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    p_dir = 0;
    want_dir = 0;
    gx[0] = 9;  gy[0] = 4;
    gx[1] = 10; gy[1] = 4;
    gx[2] = 9;  gy[2] = 0;
    gx[3] = 10; gy[3] = 9;
    for (i = 0; i < 4; i++) {
        gpx[i] = gx[i];
        gpy[i] = gy[i];
    }
    prev_cx = cursor_x;
    prev_cy = cursor_y;
    peek_left = 0;
    ammo_no = 0;
    time_left = 0;
    descend_tick = 0;
    spawn_tick = 0;
    beam_left = 0;
    boost_on = 0;
}
static void setup_section(void)
{
    int i, x, y, cell;
    pat[11]++;
    year_no++;
    for (i = 0; i < 240; i++) grid[i] = 0;
    ccells = 0;
    for (y = 0; y < 10; y++) {
        for (x = 0; x < 20; x++) {
            if (maze_rows[y][x] == '#') {
                grid[y * 20 + x] = 1;
            } else {
                cell = x + y;
                if (cell - cell / 2 * 2 == 0) {
                    grid[y * 20 + x] = 2;
                    ccells++;
                }
            }
        }
    }
    /* quatro pilulas nos cantos */
    if (grid[0] == 2) ccells--;
    grid[0] = 3;
    if (grid[19] == 2) ccells--;
    grid[19] = 3;
    if (grid[9 * 20] == 2) ccells--;
    grid[9 * 20] = 3;
    if (grid[9 * 20 + 19] == 2) ccells--;
    grid[9 * 20 + 19] = 3;
    water_no = ccells;
    pcells = 0;
    guard_n = 0;
    sb_hp = 0;
    sb_hp_shown = -1;
    sb_laser_on = 0;
    sb_elaser_on = 0;
    blast_left = 0;
    blast_drawn = 0;
    sb_fire_cool = 0;
    facing = matches_no >= nsym_no ? 1 : 0;
    ammo_total = 15;
    ammo_no = 0;
    time_left = 0;
    sec_tick = 0;
    wait_left = 0;
    act_cool = 0;
    move_cool = 0;
    cdir = 2 + opt_speed;
    pdir = 18 - opt_speed * 4 - matches_no;
    if (pdir < 7) pdir = 7;
    reset_positions();
    sync_pat();
    set_msg("COMA OS PONTOS!");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 2 : 4;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    done_no = 0;
    repels_no = 0;
    stars_round = 0;
    lives_no = 3;
    cpu_pts = 0;
    ore_price = 0;
    total_pts = 0;
    food_spent = 0;
    sat_no = 0;
    year_no = 0;
    spawn_no = 0;
    steps_no = 0;
    word_idx = -1;
    cursor_x = 9;
    cursor_y = 8;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    setup_section();
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 30;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_section_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 30;
    act_cool = 20;
    sync_pat();
    hud_dirty = 1;
}
static void lose_life(const char *msg, int ev)
{
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    pat[15] = (unsigned char)ev;
    food_spent++;
    repels_no++;
    sfx_bad();
    last_result = 0;
    set_msg(msg);
    if (lives_no <= 0)
        end_section_pending(2);
    else
        end_section_pending(4);
}
static void win_section(void)
{
    matches_no++;
    done_no++;
    total_pts += 100;
    pat[15] = 1;
    last_result = 1;
    set_msg("LABIRINTO LIMPO!");
    sfx_ok();
    sb_hp = nsym_no / 2;
    if (matches_no > sb_hp - 1 && pat[2] == 0) {
        pat[2] = 1;
        if (lives_no < 9) lives_no++;
        pat[15] = 5;
        set_msg("METADE! VIDA +1");
        sfx_flag();
    }
    sync_score();
    if (matches_no > nsym_no - 1) {
        total_pts += 300;
        pat[15] = 7;
        facing = 1;
        sync_score();
        sfx_fanfare();
        set_msg("COTA CUMPRIDA!");
        end_section_pending(3);
    } else {
        end_section_pending(1);
    }
    /* pat explicito: o sync_pat
     * dentro do pending deixou
     * pat0/5/8 velhos aqui */
    pat[0] = (unsigned char)matches_no;
    pat[5] = facing ? 1 : 0;
    sb_hp = nsym_no - matches_no;
    if (sb_hp < 0) sb_hp = 0;
    pat[8] = (unsigned char)sb_hp;
    pat[14] = (unsigned char)sb_hp;
    sync_pat();
    pat[0] = (unsigned char)matches_no;
    pat[5] = facing ? 1 : 0;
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
        reset_positions();
        phase_no = 0;
        view_left = 30;
        draw_field();
    } else {
        setup_section();
        phase_no = 0;
        view_left = 30;
        draw_field();
    }
}
static void die(void)
{
    cpu_pts++;
    sb_hp = cpu_pts;
    lose_life("PEGO! VIDA -1", 8);
}
static int dir_dx(int d)
{
    if (d == 0) return 1;
    if (d == 1) return -1;
    return 0;
}
static int dir_dy(int d)
{
    if (d == 2) return -1;
    if (d == 3) return 1;
    return 0;
}
static void check_ghosts(void)
{
    int i;
    if (phase_no != 1) return;
    for (i = 0; i < cdir; i++) {
        if (gx[i] == cursor_x && gy[i] == cursor_y) {
            if (peek_left > 0) {
                steps_no++;
                total_pts += 200;
                pat[15] = 9;
                set_msg("FANTASMA +200");
                sfx_flag();
                gx[i] = 9 + i;
                gy[i] = 4;
                sync_score();
                sync_pat();
                hud_dirty = 1;
            } else {
                sync_pat();
                die();
                return;
            }
        }
    }
}
static void collect_here(void)
{
    int cell;
    cell = grid[cursor_y * 20 + cursor_x];
    if (cell == 2) {
        grid[cursor_y * 20 + cursor_x] = 0;
        pcells++;
        ccells--;
        ore_price++;
        total_pts += 10;
        sfx_ok();
        sb_hp = pcells + pcells;
        if (guard_n == 0 && sb_hp >= water_no) {
            guard_n = 1;
            if (grid[2 * 20 + 10] == 0)
                grid[2 * 20 + 10] = 6;
            draw_cell(10, 2, grid[2 * 20 + 10]);
            set_msg("FRUTA APARECEU!");
        }
        sync_score();
        if (ccells <= 0) {
            sync_pat();
            win_section();
            return;
        }
    } else if (cell == 3) {
        grid[cursor_y * 20 + cursor_x] = 0;
        total_pts += 50;
        peek_left = 15 * 30;
        ammo_no = 15;
        time_left = peek_left;
        pat[15] = 10;
        set_msg("PODER 15!");
        sfx_flag();
        sync_score();
    } else if (cell == 6) {
        grid[cursor_y * 20 + cursor_x] = 0;
        total_pts += 100;
        set_msg("FRUTA +100");
        sfx_flag();
        sync_score();
    }
    sync_pat();
    hud_dirty = 1;
}
static void move_player(void)
{
    int nx, ny, tries, d;
    d = want_dir;
    for (tries = 0; tries < 2; tries++) {
        nx = cursor_x + dir_dx(d);
        ny = cursor_y + dir_dy(d);
        if (nx >= 0 && nx < 20 && ny >= 0 && ny < 10
            && grid[ny * 20 + nx] != 1) {
            p_dir = d;
            cursor_x = nx;
            cursor_y = ny;
            turns_no++;
            stun_no[1]++;
            collect_here();
            if (phase_no == 1)
                check_ghosts();
            sync_pat();
            hud_dirty = 1;
            return;
        }
        d = p_dir;
    }
}
static void move_ghosts(void)
{
    int i, tx, ty, dx, dy, adx, ady;
    for (i = 0; i < cdir; i++) {
        tx = cursor_x;
        ty = cursor_y;
        if (i == 1) tx = tx + 2;
        if (i == 2) tx = tx - 2;
        if (i == 3) ty = ty + 2;
        dx = tx - gx[i];
        dy = ty - gy[i];
        if (peek_left > 0) {
            dx = -dx;
            dy = -dy;
        }
        adx = dx < 0 ? -dx : dx;
        ady = dy < 0 ? -dy : dy;
        /* atravessam as paredes,
         * como no original */
        if (adx >= ady && dx != 0)
            gx[i] = gx[i] + (dx > 0 ? 1 : -1);
        else if (dy != 0)
            gy[i] = gy[i] + (dy > 0 ? 1 : -1);
        else if (dx != 0)
            gx[i] = gx[i] + (dx > 0 ? 1 : -1);
        if (gx[i] < 0) gx[i] = 0;
        if (gx[i] > 19) gx[i] = 19;
        if (gy[i] < 0) gy[i] = 0;
        if (gy[i] > 9) gy[i] = 9;
    }
    check_ghosts();
    sync_pat();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, period;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (sb_fire_cool > 0) sb_fire_cool--;
    if (blast_left > 0) blast_left--;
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
        if (input & MOVE_RIGHT) want_dir = 0;
        else if (input & MOVE_LEFT) want_dir = 1;
        else if (input & MOVE_UP) want_dir = 2;
        else if (input & MOVE_DOWN) want_dir = 3;
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev && wait_left <= 0) {
            peeks_no++;
            beam_left = 60;
            wait_left = 240;
            set_msg("IMPULSO!");
            sfx_flag();
            sync_pat();
            hud_dirty = 1;
        }
        fire_prev = fire;
        if (wait_left > 0) wait_left--;
        if (beam_left > 0) beam_left--;
        boost_on = beam_left > 0 ? 1 : 0;
        if (peek_left > 0) {
            peek_left--;
            time_left = peek_left;
            sb_hp = (peek_left + 29) / 30;
            if (sb_hp != ammo_no) {
                ammo_no = sb_hp;
                hud_dirty = 1;
            }
            if (peek_left == 0) {
                set_msg("PODER ACABOU");
                sync_pat();
            }
        }
        period = boost_on ? 2 : 4;
        descend_tick++;
        if (descend_tick >= period) {
            descend_tick = 0;
            if (phase_no == 1)
                move_player();
        }
        if (phase_no == 1) {
            spawn_tick++;
            if (spawn_tick >= pdir) {
                spawn_tick = 0;
                move_ghosts();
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
    scat(buf, opt_lives ? "2" : "4");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "MUNCHY-MAN", C_ACC);
    panel_line(1, "FANTASMAS MAUS", C_TXT);
    panel_line(2, "COMA OS PONTOS", C_ACC);
    panel_line(3, "O/P A/Z MOVE", C_TXT);
    panel_line(4, "PILULA PODER 15", C_ACC);
    panel_line(5, "M CORRE H AJUDA", C_TXT);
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
    panel_line(1, "COMA OS PONTOS", C_TXT);
    panel_line(2, "O/P A/Z MOVE", C_ACC);
    panel_line(3, "PASSAM PAREDE", C_TXT);
    panel_line(4, "ATRAS DE VOCE", C_ACC);
    panel_line(5, "PONTO +10", C_TXT);
    panel_line(6, "PILULA PODER 15", C_ACC);
    panel_line(7, "FANTASMA +200", C_TXT);
    panel_line(8, "M IMPULSO", C_ACC);
    panel_line(9, "METADE VIDA +1", C_TXT);
    panel_line(10, "Q INERTE", C_ACC);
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
    round_no = 27301;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 9; cursor_y = 8;
    pcursor_x = 9; pcursor_y = 8;
    lives_no = 3; nsym_no = 2;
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
