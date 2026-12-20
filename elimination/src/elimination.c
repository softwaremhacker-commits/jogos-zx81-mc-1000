/* ELIMINATION ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Dog and the Cook nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: Elimination, de
 * Klyver (sobrenome no sumario),
 * type-in ZX80/ZX81 na revista
 * SYNC, vol. 2 n. 5, setembro/
 * outubro de 1982, p. 54:
 * fichas 1 a 9 e dois dados;
 * escolher numero ou numeros
 * cuja soma iguala o total dos
 * dados, eliminando-os; sem
 * rolagem compativel com o que
 * resta, o jogo fecha e a soma
 * restante e o placar (menor
 * vence); eliminar tudo vence.
 * Slug elimination livre no
 * catalogo, repo e todas
 * sequencias (com/sem hifen,
 * titulo e fonte conferidos;
 * Simon Says e Cyborgwars
 * descartados: Simon e Cyborg
 * Wars ja convertidos).
 * Pasta reservada
 * the-dog-and-the-cook/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada da descricao
 * publica, com adaptacoes
 * declaradas: marcar fichas
 * com cursor e confirmacao
 * automatica ao fechar a soma,
 * meta de soma restante por
 * nivel para fechar o quadro,
 * novas rolagens limitadas,
 * pontos, vidas e cota 2/3
 * quadros (B).
 * A nivel: facil meta 18 e 3
 * novas, normal meta 12 e 1
 * nova, dificil meta 8 e sem
 * nova. 3 vidas, metade da
 * cota da vida extra, bonus
 * 300 da cota e 100 por vida.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 280, ZX 81. Modo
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
/* CG6: feltro verde, dados e
 * textos amarelos, fichas
 * vermelhas, bordas azuis */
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
    ld      (hl), 0x00  /* feltro verde CG6 */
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
/* Elimination: dados e fichas.
 * Fichas 1 a 9 na mesa, dois
 * dados rolados; O/P move o
 * cursor (A/Z pula 3), M/fogo
 * marca ou desmarca a ficha;
 * quando a soma marcada iguala
 * o total dos dados, as fichas
 * saem e rola de novo. Cursor
 * na posicao 10 (NOVA) gasta
 * uma nova rolagem. Sem combo
 * possivel e sem nova rolagem,
 * o quadro fecha: soma que
 * restou na meta do nivel ou
 * abaixo fecha o quadro, acima
 * custa vida; eliminar tudo e
 * quadro perfeito. Cota 2/3
 * quadros (B). Nivel (A):
 * facil meta 18 e 3 novas,
 * normal meta 12 e 1 nova,
 * dificil meta 8 e sem nova.
 * grid: 0 vazio, 1 face dado,
 * 2 cursor, 3 ficha, 4 ficha
 * marcada, 5 ficha fora,
 * 6 ficha NOVA, 7 pinta dado,
 * 8 borda mesa, 9 ponto feltro,
 * 10 base ficha, 11 base
 * marcada, 12 base fora.
 * pat0=quadros pat1=quadro
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=cursor pat7=total dados
 * pat8=faltam pat9=resta soma
 * pat10=cena pat11=quadros
 * pat12=vidas perdidas
 * pat13=novas pat14=faltam
 * pat15=evento 1 quadro
 * 3 sem combo 4 eliminou
 * 5 metade 6 nova rolagem
 * 7 cota 8 quadro perdido
 * 9 perfeito
 * inv0 cursor/total
 * inv1 dado1/dado2
 * inv2 resta/vidas
 * inv3 faltam/cota ok
 * inv4 soma marcada/novas
 * inv5 fichas restantes/meta
 * matches=quadros nsym=cota
 * ore=fichas eliminadas
 * ore_price=quadros perdidos
 * sel_x=cursor sel_y=total
 * weight=resta limit=meta
 * hung=rolagens */
unsigned char grid[200];
static unsigned char prev_grid[200];
unsigned char tile_on[9];
unsigned char tile_sel[9];
int ore_no, ore_price, year_no;
int cursor_no, die1_no, die2_no, total_no;
int remain_no, target_no, reroll_no;
int sel_sum_no, tiles_left_no, rolls_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_state, spar_x, spar_timer, spar_target;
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
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void set_cell(int col, int row, unsigned char code)
{
    int idx;
    idx = row;
    idx = idx * 20;
    idx = idx + col;
    grid[idx] = code;
}
static unsigned char cell_color(int code)
{
#ifdef SG6
    if (code == 1) return 1;
    if (code == 2) return 1;
    if (code == 3) return 4;
    if (code == 4) return 1;
    if (code == 5) return 0;
    if (code == 6) return 2;
    if (code == 7) return 3;
    if (code == 8) return 2;
    if (code == 9) return 2;
    if (code == 10) return 4;
    if (code == 11) return 1;
    if (code == 12) return 0;
    return 4;
#elif defined(MONO)
    if (code == 0) return 1;
    return 0;
#else
    if (code == 1) return 1;
    if (code == 2) return 1;
    if (code == 3) return 3;
    if (code == 4) return 1;
    if (code == 5) return 2;
    if (code == 6) return 0;
    if (code == 7) return 3;
    if (code == 8) return 2;
    if (code == 9) return 0;
    if (code == 10) return 3;
    if (code == 11) return 1;
    if (code == 12) return 2;
    return 0;
#endif
}
static void draw_digit_cell(int col, int x, int y, int code)
{
    char buf[2];
    int v;
    v = col;
    v = v - 1;
    v = v / 2;
    v = v + 1;
    buf[0] = (char)('0' + v);
    buf[1] = 0;
#ifdef SG6
    mini_text(x, y, buf, code == 4 ? 3 : 1);
#else
#ifdef MONO
    draw_text_xy(x + 1, y + 2, buf, code == 4 ? 0 : 1, 1);
#else
    draw_text_xy(x + 1, y + 2, buf, code == 4 ? 3 : 1, 1);
#endif
#endif
}
static void draw_cell(int col, int row)
{
    int code, x, y, idx;
    idx = row;
    idx = idx * 20;
    idx = idx + col;
    code = grid[idx];
#ifdef SG6
    x = 2 + col * 3;
    y = 12 + row * 2;
    if (code == 10 || code == 11 || code == 12) {
        /* base da ficha: so a faixa de baixo,
         * para nao apagar o pe do digito */
        fillr(x, y + 1, 3, 1, cell_color(code));
        return;
    }
    fillr(x, y, 3, 2, C_BG);
    if (code == 1) {
        fillr(x, y, 3, 2, cell_color(code));
    } else if (code == 2) {
        fillr(x, y, 3, 1, cell_color(code));
    } else if (code == 3 || code == 4) {
        fillr(x, y, 3, 2, cell_color(code));
        draw_digit_cell(col, x, y, code);
    } else if (code == 5) {
        fillr(x, y + 1, 3, 1, cell_color(code));
    } else if (code == 6) {
        fillr(x, y, 3, 2, cell_color(code));
        fillr(x + 1, y, 1, 2, 1);
    } else if (code == 7) {
        fillr(x, y, 3, 2, 1);
        fillr(x + 1, y, 1, 2, cell_color(code));
    } else if (code == 8) {
        fillr(x, y + 1, 3, 1, cell_color(code));
    } else if (code == 9) {
        fillr(x + 1, y + 1, 1, 1, cell_color(code));
    }
#else
    x = 4 + col * 6;
    y = 48 + row * 10;
    fillr(x, y, 6, 10, C_BG);
    if (code == 1) {
        fillr(x, y, 6, 10, cell_color(code));
#ifdef MONO
        /* dado branco, contorno so
         * na borda externa do dado */
        fillr(x, y, 6, 10, 1);
        if (col == 2 || col == 15)
            fillr(x, y, 1, 10, 0);
        if (col == 4 || col == 17)
            fillr(x + 5, y, 1, 10, 0);
        if (row == 1)
            fillr(x, y, 6, 1, 0);
        if (row == 3)
            fillr(x, y + 9, 6, 1, 0);
#endif
    } else if (code == 2) {
        fillr(x, y + 2, 6, 2, cell_color(code));
        fillr(x + 2, y, 2, 6, cell_color(code));
    } else if (code == 3 || code == 4) {
        fillr(x, y + 1, 6, 8, cell_color(code));
#ifdef MONO
        if (code == 4) {
            fillr(x + 1, y + 2, 4, 6, 1);
            fillr(x, y + 1, 6, 1, 0);
            fillr(x, y + 8, 6, 1, 0);
        }
#endif
        draw_digit_cell(col, x, y, code);
    } else if (code == 5) {
        fillr(x, y + 4, 6, 2, cell_color(code));
    } else if (code == 6) {
        fillr(x, y + 1, 6, 8, cell_color(code));
#ifdef MONO
        fillr(x + 2, y + 3, 2, 4, 1);
#else
        fillr(x + 2, y + 3, 2, 4, 1);
#endif
    } else if (code == 7) {
        fillr(x, y, 6, 10, 1);
        fillr(x + 2, y + 3, 2, 4, cell_color(code));
#ifdef MONO
        if (col == 2 || col == 15)
            fillr(x, y, 1, 10, 0);
        if (col == 4 || col == 17)
            fillr(x + 5, y, 1, 10, 0);
        if (row == 1)
            fillr(x, y, 6, 1, 0);
        if (row == 3)
            fillr(x, y + 9, 6, 1, 0);
#endif
    } else if (code == 8) {
        fillr(x, y + 4, 6, 3, cell_color(code));
    } else if (code == 9) {
        fillr(x + 2, y + 4, 2, 2, cell_color(code));
    } else if (code == 10 || code == 11 || code == 12) {
        fillr(x, y, 6, 3, cell_color(code));
    }
#endif
}
static void build_die(int base_col, int value)
{
    int r, c;
    for (r = 0; r < 3; r++)
        for (c = 0; c < 3; c++)
            set_cell(base_col + c, 1 + r, 1);
    if (value == 1 || value == 3 || value == 5)
        set_cell(base_col + 1, 2, 7);
    if (value >= 2) {
        set_cell(base_col, 1, 7);
        set_cell(base_col + 2, 3, 7);
    }
    if (value >= 4) {
        set_cell(base_col + 2, 1, 7);
        set_cell(base_col, 3, 7);
    }
    if (value == 6) {
        set_cell(base_col, 2, 7);
        set_cell(base_col + 2, 2, 7);
    }
}
static void build_grid(void)
{
    int i, col;
    unsigned char on, sel;
    for (i = 0; i < 200; i++) grid[i] = 0;
    for (col = 0; col < 20; col++) {
        if ((col + spar_x) % 5 == 0)
            set_cell(col, 0, 9);
        set_cell(col, 4, 8);
        set_cell(col, 9, 8);
        if ((col + spar_x + 2) % 4 == 0)
            set_cell(col, 8, 9);
    }
    build_die(2, die1_no);
    build_die(15, die2_no);
    for (i = 0; i < 9; i++) {
        col = 1 + i * 2;
        on = tile_on[i];
        sel = tile_sel[i];
        if (!on) {
            set_cell(col, 5, 5);
            set_cell(col, 6, 12);
        } else if (sel) {
            set_cell(col, 5, 4);
            set_cell(col, 6, 11);
        } else {
            set_cell(col, 5, 3);
            set_cell(col, 6, 10);
        }
    }
    set_cell(19, 5, reroll_no > 0 ? 6 : 5);
    set_cell(19, 6, reroll_no > 0 ? 10 : 12);
    col = 1 + cursor_no * 2;
    set_cell(col, 7, 2);
    if (boom_left > 0)
        set_cell(boom_x, boom_y, 7);
}
static int sb_shown;
static int sb_remain, sb_sel;
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "DADOS ", die1_no);
    pair(buf, "+", die2_no);
    pair(buf, "=", total_no);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "RESTA", remain_no);
    pair(buf, " META", target_no);
    panel_line(2, buf, C_ACC);
    sb_shown = total_no * 100 + cursor_no;
    sb_remain = remain_no;
    sb_sel = sel_sum_no * 10 + reroll_no;
}
static void draw_entities(void)
{
    int i, col, row;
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
    if (sb_shown != total_no * 100 + cursor_no
        || sb_remain != remain_no
        || sb_sel != sel_sum_no * 10 + reroll_no)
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
    panel_line(11, "O/P M MARCA", C_TXT);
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
        panel_line(1, "MESA FECHADA!", C_ACC);
    else
        panel_line(1, "SEM SORTE!", C_ACC);
    panel_line(2, "ELIMINATION", C_TXT);
    panel_line(3, "QUADROS", C_TXT);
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
    weight_no = remain_no;
    limit_no = target_no;
    hung_no = rolls_no;
    sel_no = cursor_no;
    slot_no = total_no;
    round_timer = reroll_no;
    cursor_x = cursor_no;
    cursor_y = total_no;
    peeks_no = rolls_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_no;
    inv_y[0] = (unsigned char)total_no;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)die1_no;
    inv_y[1] = (unsigned char)die2_no;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)remain_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)sel_sum_no;
    inv_y[4] = (unsigned char)reroll_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)tiles_left_no;
    inv_y[5] = (unsigned char)target_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_no;
    pat[7] = (unsigned char)total_no;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)remain_no;
    pat[13] = (unsigned char)reroll_no;
    pat[14] = (unsigned char)faltam;
    sel_x = cursor_no;
    sel_y = total_no;
    time_left = reroll_no;
}
static int has_combo(void)
{
    /* somas alcancaveis com as fichas
     * restantes, em passos simples:
     * a versao com mascara de bits
     * (mask & (1 << i)) miscompilou
     * no sccz80 e nao fechava o
     * quadro sem combo */
    int ach[13];
    int i, s, v;
    unsigned char on;
    for (s = 0; s < 13; s++) ach[s] = 0;
    ach[0] = 1;
    for (i = 0; i < 9; i++) {
        on = tile_on[i];
        if (on) {
            v = i + 1;
            s = 12 - v;
            while (s >= 0) {
                if (ach[s]) ach[s + v] = 1;
                s = s - 1;
            }
        }
    }
    return ach[total_no];
}
static void show_selection(void)
{
    char buf[24];
    buf[0] = 0;
    if (cursor_no == 9) {
        pair(buf, "NOVA ROLAGEM", reroll_no);
    } else {
        pair(buf, "FICHA", cursor_no + 1);
        pair(buf, " SOMA", sel_sum_no);
        pair(buf, "/", total_no);
    }
    set_msg(buf);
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
static void win_round(const char *msg, int perfect)
{
    matches_no++;
    done_no++;
    pat[15] = perfect ? 9 : 1;
    last_result = 1;
    total_pts += 200 + (target_no - remain_no) * 10;
    if (perfect) total_pts += 300;
    set_msg(msg);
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
}
static void close_board(void)
{
    char buf[24];
    boom_x = 9;
    boom_y = 2;
    boom_left = 40;
    if (remain_no == 0) {
        win_round("PERFEITO!", 1);
        return;
    }
    buf[0] = 0;
    pair(buf, "RESTOU ", remain_no);
    if (remain_no <= target_no)
        win_round(buf, 0);
    else
        lose_life(buf, 8);
}
static void roll_dice(void)
{
    die1_no = rnd(6) + 1;
    die2_no = rnd(6) + 1;
    total_no = die1_no + die2_no;
    rolls_no++;
    turns_no++;
    sync_pat();
    hud_dirty = 1;
    if (remain_no == 0) {
        close_board();
        return;
    }
    if (!has_combo()) {
        if (reroll_no > 0) {
            pat[15] = 3;
            set_msg("SEM COMBO NOVA");
            sfx_bad();
            sync_pat();
            hud_dirty = 1;
        } else {
            pat[15] = 3;
            close_board();
        }
    }
}
static void setup_round(void)
{
    int i;
    pat[11]++;
    year_no++;
    for (i = 0; i < 9; i++) {
        tile_on[i] = 1;
        tile_sel[i] = 0;
    }
    cursor_no = 0;
    remain_no = 45;
    tiles_left_no = 9;
    sel_sum_no = 0;
    rolls_no = 0;
    if (opt_speed == 0) {
        target_no = 18;
        reroll_no = 3;
    } else if (opt_speed == 2) {
        target_no = 8;
        reroll_no = 0;
    } else {
        target_no = 12;
        reroll_no = 1;
    }
    spar_state = 0;
    spar_x = 0;
    spar_target = 0;
    spar_timer = 6;
    boom_left = 0;
    sb_shown = -1;
    sb_remain = -1;
    sb_sel = -1;
    act_cool = 0;
    roll_dice();
    show_selection();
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
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    cursor_x = 0;
    cursor_y = 0;
    pcursor_x = cursor_x;
    pcursor_y = 0;
    setup_round();
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 30;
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
        view_left = 30;
        draw_field();
    }
}
static void do_reroll(void)
{
    int i;
    if (reroll_no <= 0) {
        set_msg("SEM NOVA!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    reroll_no--;
    for (i = 0; i < 9; i++) tile_sel[i] = 0;
    sel_sum_no = 0;
    pat[15] = 6;
    set_msg("NOVA ROLAGEM!");
    sfx_flag();
    roll_dice();
    if (phase_no == 1 && pat[15] != 3) show_selection();
    sync_pat();
    hud_dirty = 1;
}
static void do_mark(void)
{
    int i, v;
    unsigned char on, sel;
    if (cursor_no == 9) {
        do_reroll();
        return;
    }
    i = cursor_no;
    v = i + 1;
    on = tile_on[i];
    sel = tile_sel[i];
    if (!on) {
        set_msg("FICHA FORA!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    if (sel) {
        tile_sel[i] = 0;
        sel_sum_no = sel_sum_no - v;
        show_selection();
        sfx_flag();
        sync_pat();
        hud_dirty = 1;
        return;
    }
    if (sel_sum_no + v > total_no) {
        set_msg("PASSA DA SOMA!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    tile_sel[i] = 1;
    sel_sum_no = sel_sum_no + v;
    if (sel_sum_no == total_no) {
        for (i = 0; i < 9; i++) {
            sel = tile_sel[i];
            if (sel) {
                tile_on[i] = 0;
                tile_sel[i] = 0;
                tiles_left_no--;
                ore_no++;
            }
        }
        remain_no = remain_no - total_no;
        sel_sum_no = 0;
        total_pts += total_no * 10;
        pat[15] = 4;
        set_msg("ELIMINOU!");
        sfx_ok();
        sync_score();
        roll_dice();
        if (phase_no == 1 && pat[15] == 4)
            show_selection();
    } else {
        show_selection();
        sfx_flag();
    }
    sync_pat();
    hud_dirty = 1;
}
static void wave_step(void)
{
    if (spar_timer > 0) spar_timer--;
    if (spar_timer > 0) return;
    spar_timer = 6;
    spar_x++;
    if (spar_x >= 20) spar_x = 0;
    sync_pat();
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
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
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                cursor_no--;
                if (cursor_no < 0) cursor_no = 9;
                move_cool = 6;
                show_selection();
                sync_pat();
                hud_dirty = 1;
            } else if (input & MOVE_RIGHT) {
                cursor_no++;
                if (cursor_no > 9) cursor_no = 0;
                move_cool = 6;
                show_selection();
                sync_pat();
                hud_dirty = 1;
            } else if (input & MOVE_UP) {
                cursor_no = cursor_no - 3;
                if (cursor_no < 0) cursor_no = cursor_no + 10;
                move_cool = 8;
                show_selection();
                sync_pat();
                hud_dirty = 1;
            } else if (input & MOVE_DOWN) {
                cursor_no = cursor_no + 3;
                if (cursor_no > 9) cursor_no = cursor_no - 10;
                move_cool = 8;
                show_selection();
                sync_pat();
                hud_dirty = 1;
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (phase_no == 1 && fire && !fire_prev)
            do_mark();
        fire_prev = fire;
        if (phase_no == 1)
            wave_step();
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
    panel_line(0, "ELIMINATION", C_ACC);
    panel_line(1, "DADOS E FICHAS", C_TXT);
    panel_line(2, "SOME O TOTAL", C_ACC);
    panel_line(3, "O/P CURSOR", C_TXT);
    panel_line(4, "M MARCA FICHA", C_ACC);
    panel_line(5, "FECHE NA META", C_TXT);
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
    panel_line(1, "FICHAS 1 A 9", C_TXT);
    panel_line(2, "MARQUE A SOMA", C_ACC);
    panel_line(3, "DOS DOIS DADOS", C_TXT);
    panel_line(4, "SEM COMBO FECHA", C_ACC);
    panel_line(5, "RESTOU NA META", C_TXT);
    panel_line(6, "FECHA O QUADRO", C_ACC);
    panel_line(7, "NOVA ROLAGEM NA", C_TXT);
    panel_line(8, "ULTIMA FICHA", C_ACC);
    panel_line(9, "TUDO FORA BONUS", C_TXT);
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
    round_no = 28001;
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
