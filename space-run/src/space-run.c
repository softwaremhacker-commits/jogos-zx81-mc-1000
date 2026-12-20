/* SPACE RUN ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Shepherd and the Wolf
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado (os achados
 * sao a fabula e jogos de
 * lobo/ovelha ja convertidos).
 * Substituto: Space Run, de
 * Philip Moriarty, type-in
 * ZX81 1K em Home Computing
 * Weekly no. 40, 6 a 12 de
 * dezembro de 1983, pp. 17-18
 * (um dos tres jogos de 1K).
 * Corpo da edicao conferido:
 * guiar a nave pelo campo de
 * asteroides pegando os
 * alienigenas (+10 creditos),
 * combustivel drenando,
 * depositos de combustivel
 * (+20), bater em asteroide
 * ou ficar sem combustivel
 * encerra; com pouco
 * combustivel a nave muda.
 * Nao e Spectrum nem ZX80.
 * Descartados da mesma
 * edicao: Simon (letras) e
 * Pontoon, mecanica ja
 * convertida; e de Sinclair
 * Programs dez/1983: Duck
 * Shoot e Duck Pond ja
 * convertidos, Card Gambit e
 * Carol sao de Spectrum.
 * Slug space-run livre no
 * catalogo, repo e todas
 * sequencias (com/sem hifen,
 * titulo e fonte conferidos).
 * Pasta reservada
 * the-shepherd-and-the-wolf/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada da descricao, com
 * adaptacoes declaradas:
 * grade 12x7, nave move em
 * A/Z O/P, tres objetos
 * descendo (alienigena,
 * asteroide, deposito),
 * encostar resgata/abastece/
 * bate, M/fogo aciona o
 * coletor de raio 1 (facil/
 * normal) ou 0 (dificil)
 * gastando 2 de combustivel,
 * resgate +100 e duplo +50,
 * deposito +20 com teto,
 * asteroide ou tanque vazio
 * custa uma das 3 vidas e
 * reabastece, objetos
 * aceleram a cada 3 resgates;
 * cota 8/12 (B), metade da
 * cota da vida extra, bonus
 * 300 da cota e 100/vida.
 * Q inerte no teclado (baixo
 * do joystick 1). A nivel,
 * ESPACO pausa (ENTER/R/T),
 * H ajuda. Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 271, ZX 81. Modo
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
/* CG6: papel azul, textos
 * amarelos, cifra vermelha */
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
int lives_no, done_no, matches_no;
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

/* Space Run: nave pelo campo
 * de asteroides resgatando
 * alienigenas. cursor_x/y =
 * nave na grade 12x7. Tres
 * objetos descem: tipo 1
 * alienigena (resgate +100),
 * tipo 0 asteroide (bate,
 * vida -1), tipo 2 deposito
 * (+20 de combustivel).
 * Encostar age; M/fogo liga
 * o coletor de raio sb_hp
 * (1 facil/normal, 0
 * dificil) por 2 de
 * combustivel, resgate duplo
 * +50. Combustivel drena;
 * tanque vazio custa vida e
 * reabastece. Cota 8/12 (B),
 * metade da cota da vida
 * extra, bonus 300/100 vida.
 * pat0=resgates pat1=tentativa
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=coluna nave
 * pat7=coluna objeto 0
 * pat8=faltam pat9=fileira o0
 * pat10=cena pat11=tentativas
 * pat12=vidas perdidas
 * pat13=combustivel pat14=faltam
 * pat15=evento 1 resgate
 * 2 duplo 3 deposito 5 metade
 * 7 cota 8 bateu 9 sem comb.
 * inv0 nave col/fileira
 * inv1 objeto0 col/fileira
 * inv2 coletores/vidas
 * inv3 faltam/cota ok
 * inv5 objeto1 col/fileira
 * matches=resgates nsym=cota
 * peeks=coletores turns=mov.
 * grid0/1 objeto0 col/fileira
 * grid2 coletor grid3 comb.
 * grid4/5 nave col/fileira
 * grid6/7 objeto2 col/fileira
 * grid8/9/10 tipos obj 0/1/2 */
unsigned char grid[144];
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
static int al_t[3];
static int al_pt[3];
static int fuel_tick;
static int al_py[3];
static int ammo_no, ammo_total;
static int blast_left, blast_x, blast_y, blast_drawn;
static int descend_tick, prev_cx, prev_cy;

static int hp_total(void)
{
    if (opt_speed == 2) return 0;
    return 1;
}
static int time_total(void)
{
    return 13;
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
    return 2 + cell * 5;
#else
    return 4 + cell * 10;
#endif
}
static int lane_y(int lane)
{
#ifdef SG6
    return 12 + lane * 3;
#else
    return 48 + lane * 14;
#endif
}
static void draw_obj_at(int col, int row, int erase, int tipo)
{
    int x, y;
    x = cell_x(col);
    y = lane_y(row);
    if (erase) {
#ifdef SG6
        fillr(x, y, 5, 3, C_BG);
#else
        fillr(x, y, 10, 13, C_BG);
#endif
        return;
    }
    if (tipo == 1) {
        /* alienigena a resgatar */
#ifdef SG6
        fillr(x + 1, y, 3, 1, C_GHOST);
        fillr(x, y + 1, 4, 1, C_GHOST);
        fillr(x + 1, y + 1, 1, 1, C_BG);
        fillr(x + 3, y + 1, 1, 1, C_BG);
#else
        fillr(x + 3, y, 4, 3, C_GHOST);
        fillr(x + 1, y + 3, 8, 5, C_GHOST);
        fillr(x + 2, y + 4, 2, 2, C_ACC);
        fillr(x + 6, y + 4, 2, 2, C_ACC);
        fillr(x + 1, y + 8, 2, 3, C_GHOST);
        fillr(x + 7, y + 8, 2, 3, C_GHOST);
#endif
    } else if (tipo == 2) {
        /* deposito de combustivel */
#ifdef SG6
        fillr(x + 1, y, 3, 3, C_TXT);
        fillr(x + 2, y + 1, 1, 1, C_BG);
#else
        fillr(x + 2, y + 1, 6, 11, C_TXT);
        fillr(x + 3, y + 3, 4, 2, C_BG);
        fillr(x + 4, y + 6, 2, 4, C_BG);
#endif
    } else {
        /* asteroide */
#ifdef SG6
        fillr(x + 1, y, 3, 1, C_ACC);
        fillr(x, y + 1, 5, 1, C_ACC);
        fillr(x + 1, y + 2, 3, 1, C_ACC);
#else
        fillr(x + 2, y + 1, 6, 3, C_ACC);
        fillr(x, y + 4, 10, 5, C_ACC);
        fillr(x + 2, y + 9, 6, 3, C_ACC);
        fillr(x + 3, y + 5, 2, 2, C_BG);
        fillr(x + 6, y + 6, 2, 2, C_BG);
#endif
    }
}
static void draw_cursor_at(int col, int row, int erase)
{
    int x, y;
    unsigned char c;
    x = cell_x(col);
    y = lane_y(row);
    if (erase) {
#ifdef SG6
        fillr(x, y, 5, 3, C_BG);
#else
        fillr(x, y, 10, 13, C_BG);
#endif
        return;
    }
    /* nave; com pouco combustivel
     * o casco muda de cor, como
     * no original a nave mudava */
    c = ammo_no < 20 ? C_ACC : C_TXT;
#ifdef SG6
    fillr(x + 2, y, 1, 1, c);
    fillr(x + 1, y + 1, 3, 1, c);
    fillr(x, y + 2, 2, 1, c);
    fillr(x + 3, y + 2, 2, 1, c);
#else
    fillr(x + 4, y, 2, 4, c);
    fillr(x + 2, y + 4, 6, 4, c);
    fillr(x, y + 8, 3, 4, c);
    fillr(x + 7, y + 8, 3, 4, c);
    fillr(x + 4, y + 5, 2, 2, C_BG);
    fillr(x + 4, y + 11, 2, 2, C_BEAM);
#endif
}
static void draw_blast_at(int col, int row, int erase)
{
    int x, y;
    x = cell_x(col);
    y = lane_y(row);
    if (erase) {
#ifdef SG6
        fillr(x, y, 5, 3, C_BG);
#else
        fillr(x, y, 10, 13, C_BG);
#endif
        return;
    }
#ifdef SG6
    fillr(x + 1, y, 3, 3, C_ACC);
    fillr(x, y + 1, 5, 1, C_TXT);
#else
    fillr(x + 2, y + 1, 6, 11, C_ACC);
    fillr(x, y + 4, 10, 5, C_TXT);
    fillr(x + 4, y + 5, 2, 3, C_BG);
#endif
}
static void draw_hp_line(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "COMB ");
    pair(buf, "", ammo_no);
    pair(buf, " RAIO", sb_hp);
    panel_line(2, buf, C_ACC);
    sb_hp_shown = ammo_no * 10 + sb_hp;
}
static void draw_entities(void)
{
    int i, changed;
    changed = 0;
    if (prev_cx != cursor_x || prev_cy != cursor_y)
        changed = 1;
    for (i = 0; i < 3; i++) {
        if (al_px[i] != al_x[i] || al_py[i] != al_y[i])
            changed = 1;
    }
    if (blast_left > 0 && !blast_drawn)
        changed = 1;
    if (blast_left == 0 && blast_drawn)
        changed = 1;
    if (!changed) {
        if (sb_hp_shown != ammo_no * 10 + sb_hp)
            draw_hp_line();
        return;
    }
    draw_cursor_at(prev_cx, prev_cy, 1);
    if (blast_drawn)
        draw_blast_at(blast_x, blast_y, 1);
    for (i = 0; i < 3; i++) {
        if (al_px[i] != al_x[i] || al_py[i] != al_y[i])
            draw_obj_at(al_px[i], al_py[i], 1, al_pt[i]);
    }
    for (i = 0; i < 3; i++)
        draw_obj_at(al_x[i], al_y[i], 0, al_t[i]);
    if (blast_left > 0) {
        draw_blast_at(blast_x, blast_y, 0);
        blast_drawn = 1;
    } else {
        blast_drawn = 0;
    }
    draw_cursor_at(cursor_x, cursor_y, 0);
    prev_cx = cursor_x;
    prev_cy = cursor_y;
    for (i = 0; i < 3; i++) {
        al_px[i] = al_x[i];
        al_py[i] = al_y[i];
        al_pt[i] = al_t[i];
    }
    sb_prev_lane = cursor_y;
    sb_prev_px = cursor_x;
    sb_prev_elane = al_y[0];
    sb_prev_elx = al_x[0];
    if (sb_hp_shown != ammo_no * 10 + sb_hp)
        draw_hp_line();
}
static void draw_arena(void)
{
    int i, x, y;
    for (i = 0; i < 40; i++) {
#ifdef SG6
        x = (i * 17 + 5) % 64;
        y = 6 + (i * 7) % 28;
        fillr(x, y, 1, 1, C_TXT);
#else
        x = (i * 29 + 7) % 128;
        y = 40 + (i * 13) % 104;
        fillr(x, y, 1, 1, C_TXT);
#endif
    }
    draw_hp_line();
    panel_line(11, "A/Z O/P M COLETA", C_TXT);
    pat[10] = 1;
    sel_on = 1;
    prev_cx = cursor_x;
    prev_cy = cursor_y;
    for (i = 0; i < 3; i++) {
        al_px[i] = al_x[i];
        al_py[i] = al_y[i];
        al_pt[i] = al_t[i];
    }
    blast_drawn = 0;
    for (i = 0; i < 3; i++)
        draw_obj_at(al_x[i], al_y[i], 0, al_t[i]);
    draw_cursor_at(cursor_x, cursor_y, 0);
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
        panel_line(1, "ROTA COMPLETA!", C_ACC);
    else
        panel_line(1, "NAVE PERDIDA", C_ACC);
    panel_line(2, "SPACE RUN", C_TXT);
    panel_line(3, "RESGATES", C_TXT);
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
    secret_no = al_x[0];
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)al_x[0];
    inv_y[1] = (unsigned char)al_y[0];
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)peeks_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(facing ? 1 : 0);
    inv_on[4] = 0;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = facing ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)al_x[0];
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)al_y[0];
    pat[13] = (unsigned char)ammo_no;
    pat[14] = (unsigned char)faltam;
    money_no = turns_no;
    people_no = year_no;
    mines_no = matches_no + 1;
    ore_no = al_x[0];
    prod_no = pat[11];
    sat_no = done_no;
    ore_price = sb_hp;
    mine_price = cursor_x;
    left_no = cursor_y;
    right_no = facing ? 1 : 0;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)al_x[1];
    inv_y[5] = (unsigned char)al_y[1];
    stun_no[0] = act_cool > 255
        ? 255 : (unsigned char)act_cool;
    sel_x = matches_no;
    grid[0] = (unsigned char)al_x[0];
    grid[1] = (unsigned char)al_y[0];
    grid[2] = (unsigned char)(blast_left > 0 ? 1 : 0);
    grid[3] = (unsigned char)ammo_no;
    grid[4] = (unsigned char)cursor_x;
    grid[5] = (unsigned char)cursor_y;
    grid[6] = (unsigned char)al_x[2];
    grid[7] = (unsigned char)al_y[2];
    grid[8] = (unsigned char)al_t[0];
    grid[9] = (unsigned char)al_t[1];
    grid[10] = (unsigned char)al_t[2];
}
static void respawn_alien(int i, int row)
{
    static const unsigned char ciclo[8] =
        {1, 0, 1, 2, 0, 1, 0, 1};
    al_y[i] = row;
    al_x[i] = rnd(12);
    al_d[i] = rnd(2) ? 1 : -1;
    al_t[i] = ciclo[spawn_no % 8];
    spawn_no++;
}
static void setup_round(void)
{
    int i;
    pat[11]++;
    year_no++;
    for (i = 0; i < 144; i++) grid[i] = 0;
    cursor_x = 5;
    cursor_y = 3;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    sb_hp = hp_total();
    sb_hp_shown = -1;
    sb_laser_on = 0;
    sb_elaser_on = 0;
    spawn_no = 0;
    respawn_alien(0, 0);
    respawn_alien(1, 2);
    respawn_alien(2, 4);
    al_t[0] = 1;
    al_t[1] = 0;
    al_t[2] = 2;
    descend_tick = 0;
    fuel_tick = 0;
    blast_left = 0;
    blast_drawn = 0;
    blast_x = cursor_x;
    blast_y = cursor_y;
    sb_fire_cool = 0;
    facing = 0;
    time_left = ammo_no * 30;
    water_no = ammo_no;
    steps_no = 0;
    beam_left = 0;
    spawn_tick = 0;
    wait_left = 0;
    act_cool = 0;
    sync_pat();
    set_msg("RESGATE ALIENS!");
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
    nsym_no = opt_lives ? 8 : 12;
    ammo_total = 80;
    if (opt_speed == 2) ammo_total = 60;
    if (opt_speed == 0) ammo_total = 100;
    ammo_no = ammo_total;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    done_no = 0;
    repels_no = 0;
    stars_round = 0;
    lives_no = 3;
    total_pts = 0;
    food_spent = 0;
    sat_no = 0;
    year_no = 0;
    spawn_no = 0;
    word_idx = -1;
    cursor_x = 5;
    cursor_y = 3;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    setup_round();
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 20;
    sync_score();
    game_state = 2;
    draw_field();
}
static void lose_life(const char *msg, int ev, int troca)
{
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    pat[15] = (unsigned char)ev;
    food_spent++;
    repels_no++;
    sync_pat();
    sfx_bad();
    last_result = 0;
    set_msg(msg);
    hud_dirty = 1;
    if (lives_no <= 0) {
        stun_no[5] = troca ? 1 : 2;
        phase_no = 2;
        view_left = 45;
    }
}
static void round_done(void)
{
    total_pts += 300;
    pat[15] = 7;
    facing = 1;
    sync_pat();
    sync_score();
    sfx_fanfare();
    last_result = 1;
    phase_no = 2;
    view_left = 45;
    stun_no[5] = 3;
    act_cool = 20;
    set_msg("ROTA COMPLETA!");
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
        phase_no = 2;
        view_left = 45;
    }
}
static void collect_alien(int i)
{
    matches_no++;
    done_no++;
    total_pts += 100;
    pat[15] = 1;
    set_msg("RESGATOU! +100");
    sfx_ok();
    respawn_alien(i, 0);
    if (matches_no * 2 >= nsym_no && !pat[2]) {
        pat[2] = 1;
        if (lives_no < 9) lives_no++;
        pat[15] = 5;
        set_msg("METADE! VIDA +1");
        sfx_flag();
    }
    sync_pat();
    sync_score();
    hud_dirty = 1;
    if (matches_no >= nsym_no)
        round_done();
}
static void collect_fuel(int i)
{
    ammo_no += 20;
    if (ammo_no > ammo_total) ammo_no = ammo_total;
    time_left = ammo_no * 30;
    total_pts += 25;
    pat[15] = 3;
    set_msg("COMBUSTIVEL +20");
    sfx_flag();
    respawn_alien(i, 0);
    sync_pat();
    sync_score();
    hud_dirty = 1;
}
static void check_collisions(void)
{
    int i;
    if (phase_no != 1) return;
    for (i = 0; i < 3; i++) {
        if (phase_no != 1) return;
        if (al_x[i] == cursor_x && al_y[i] == cursor_y) {
            if (al_t[i] == 1) {
                collect_alien(i);
            } else if (al_t[i] == 2) {
                collect_fuel(i);
            } else {
                respawn_alien(i, 0);
                lose_life("BATEU! VIDA -1", 8, 0);
                sync_pat();
                hud_dirty = 1;
            }
        }
    }
}
static void try_fire(void)
{
    int i, dx, dy, kills, got_fuel;
    if (phase_no != 1) return;
    if (sb_fire_cool > 0) return;
    if (ammo_no <= 2) return;
    ammo_no -= 2;
    peeks_no++;
    sb_fire_cool = 12;
    blast_x = cursor_x;
    blast_y = cursor_y;
    blast_left = 10;
    blast_drawn = 0;
    time_left = ammo_no * 30;
    kills = 0;
    got_fuel = 0;
    for (i = 0; i < 3; i++) {
        if (phase_no != 1) break;
        dx = al_x[i] - cursor_x;
        if (dx < 0) dx = -dx;
        dy = al_y[i] - cursor_y;
        if (dy < 0) dy = -dy;
        if (dx <= sb_hp && dy <= sb_hp) {
            if (al_t[i] == 1) {
                kills++;
                collect_alien(i);
            } else if (al_t[i] == 2) {
                got_fuel = 1;
                collect_fuel(i);
            }
        }
    }
    if (phase_no == 1) {
        if (kills >= 2) {
            total_pts += 50;
            pat[15] = 2;
            set_msg("RESGATE DUPLO!");
            sfx_flag();
            sync_score();
        } else if (kills == 0 && !got_fuel) {
            set_msg("COLETOR VAZIO");
            sfx_bad();
        }
    }
    sync_pat();
    hud_dirty = 1;
}
static void move_cursor(int dx, int dy)
{
    int nx, ny;
    if (phase_no != 1) return;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    if (nx < 0) nx = 0;
    if (nx > 11) nx = 11;
    if (ny < 0) ny = 0;
    if (ny > 6) ny = 6;
    if (nx == cursor_x && ny == cursor_y) return;
    cursor_x = nx;
    cursor_y = ny;
    turns_no++;
    move_cool = 5;
    stun_no[1]++;
    sync_pat();
    hud_dirty = 1;
    check_collisions();
}
static void update_enemy(void)
{
    int i, period;
    period = 42;
    if (opt_speed == 0) period = 55;
    if (opt_speed == 2) period = 30;
    period = period - matches_no / 3;
    if (period < 16) period = 16;
    descend_tick++;
    if (descend_tick < period) return;
    descend_tick = 0;
    for (i = 0; i < 3; i++) {
        al_y[i]++;
        al_x[i] = al_x[i] + al_d[i];
        if (al_x[i] < 0) {
            al_x[i] = 0;
            al_d[i] = 1;
        }
        if (al_x[i] > 11) {
            al_x[i] = 11;
            al_d[i] = -1;
        }
        if (al_y[i] > 6)
            respawn_alien(i, 0);
    }
    sync_pat();
    hud_dirty = 1;
    check_collisions();
}
static void play_frame(int input)
{
    int fire;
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
        if (stun_no[5] == 3 && act_cool == 0)
            apply_pending();
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            if (matches_no >= nsym_no
                && last_result == 1) {
                finish_game(1);
                return;
            }
            finish_game(0);
            return;
        }
    } else {
        if (move_cool > 0) move_cool--;
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev)
            try_fire();
        fire_prev = fire;
        if (phase_no == 1 && move_cool == 0) {
            if (input & MOVE_UP) move_cursor(0, -1);
            else if (input & MOVE_DOWN) move_cursor(0, 1);
            else if (input & MOVE_LEFT) move_cursor(-1, 0);
            else if (input & MOVE_RIGHT) move_cursor(1, 0);
        }
        if (phase_no == 1) {
            int fperiod;
            fperiod = 35;
            if (opt_speed == 0) fperiod = 45;
            if (opt_speed == 2) fperiod = 25;
            fuel_tick++;
            if (fuel_tick >= fperiod) {
                fuel_tick = 0;
                ammo_no--;
                time_left = ammo_no * 30;
                if (ammo_no <= 0) {
                    lose_life("SEM COMBUSTIVEL", 9, 0);
                    if (lives_no > 0) {
                        ammo_no = 40;
                        time_left = ammo_no * 30;
                    }
                }
                sync_pat();
                hud_dirty = 1;
            }
        }
        if (phase_no == 1)
            update_enemy();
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
    scat(buf, opt_lives ? "8" : "12");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "SPACE RUN", C_ACC);
    panel_line(1, "RESGATE ALIENS!", C_TXT);
    panel_line(2, "FUJA ASTEROIDES", C_ACC);
    panel_line(3, "A/Z O/P NAVE", C_TXT);
    panel_line(4, "M COLETOR -2", C_ACC);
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
    panel_line(1, "ENCOSTE RESGATE", C_TXT);
    panel_line(2, "A/Z O/P NAVE", C_ACC);
    panel_line(3, "M COLETOR RAIO", C_TXT);
    panel_line(4, "RESGATE +100", C_ACC);
    panel_line(5, "DEPOSITO COMB+20", C_TXT);
    panel_line(6, "BATER CUSTA VIDA", C_ACC);
    panel_line(7, "SEM COMB VIDA -1", C_TXT);
    panel_line(8, "OBJETOS ACELERAM", C_ACC);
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
    round_no = 27101;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 5; cursor_y = 3;
    pcursor_x = 5; pcursor_y = 3;
    lives_no = 3; nsym_no = 8;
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
