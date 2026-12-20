/* SPACE TRAWLER ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Vain Jackdaw nao tem
 * edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado com esse
 * titulo. Substituto: Space
 * Trawler, de D. Pickering,
 * type-in para o ZX81 sem
 * expansao (1K) em Sinclair
 * User, setembro de 1982,
 * p. 33 (corpo da edicao
 * conferido: a descricao diz
 * "unexpanded ZX81" -- nao e
 * Spectrum nem ZX80).
 * O slug space-trawler
 * estava livre no catalogo,
 * no repo e em todas as
 * sequencias (conferido
 * antes de fixar, com/sem
 * hifen e a fonte revista+
 * edicao+pagina).
 * A pasta reservada
 * the-vain-jackdaw/ foi
 * renomeada para
 * space-trawler/ apos
 * confirmar que o destino
 * nao existia.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada do
 * titulo e da descricao
 * publica da revista.
 * No original voce atravessa
 * o hiperespaco rolado para
 * cima pescando ("trawl")
 * cometas e asteroides e
 * desviando dos espacos
 * pretos inversos, os
 * buracos negros.
 * Adaptacoes declaradas:
 * grade 16x9 com a nave na
 * fileira 3 e os objetos
 * subindo da base, como na
 * rolagem do original;
 * rede de pesca com M/fogo
 * alcanca 3 casas abaixo da
 * nave; asteroide +10,
 * cometa +25, cometa
 * dourado (a cada 8o objeto
 * bom) +50, desviar do
 * buraco +5; buraco na nave
 * ou tempo esgotado custa
 * uma das 3 vidas e limpa o
 * campo (a pesca acumulada
 * fica); relogio por nivel
 * (105/75/45 s); na metade
 * da cota os objetos sobem
 * mais depressa.
 * O/P move a nave; A/Z nao
 * fazem nada (fileira fixa).
 * Q inerte no teclado (e o
 * baixo do joystick 1).
 * Cota 15/25 pescados (B),
 * A nivel, ESPACO pausa
 * (R recomeca, T titulo),
 * H ajuda. Bonus de 300
 * pela cota, 100 por vida
 * e 2 por segundo restante.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 252, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6
 * (espaco azul, nave
 * amarela, asteroide e
 * cometa verdes, dourado
 * amarelo, buraco de aro
 * vermelho), RG6 -DMONO
 * (preto sobre branco,
 * buraco preto como no
 * original), SG6 -DSG6
 * (placar em blocos,
 * EMU1000 nao renderiza
 * SG6). BSS<$4000.
 * Sem soma de comparacoes
 * booleanas.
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
#define C_SUIT    1
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    4
#define C_TRAP    3
#define C_WIN     2
#define C_BORDER  0
#define C_PAREDE    3
#define C_FRIGHT  3
#define C_DIRTY   3
#define C_PIGEON   0
#define C_MAN  1
#define C_GOLD    1
#define C_FRAME  0
#define C_SQUEEGEE  3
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
/* CG6: predio azul, textos
 * amarelos, moldura verde,
 * vidro sujo vermelho */
#define C_BG      2
#define C_FIELD   2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    0
#define C_TRAP    3
#define C_WIN     2
#define C_BORDER  0
#define C_PAREDE    3
#define C_FRIGHT  3
#define C_DIRTY   3
#define C_PIGEON   0
#define C_MAN  1
#define C_GOLD    1
#define C_FRAME  0
#define C_SQUEEGEE  3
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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
        /* teclado: O/P anda no fio,
         * A/M pula o bug.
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
static int man_dir;
static int escapes_no, streak_no;
static int round_caught, spawn_no;
static int rise_tick, spawn_tick;
static int flash_left, flash_col, flash_row;
static int net_left, good_no;
static int obj_x[6];
static int obj_y[6];
static int obj_t[6];
static int obj_on[6];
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
#define GY(j) (5 + (j) * 3)
#define GW 4
#define GH 3
#else
#define GX(i) ((i) * 8)
#define GY(j) (28 + (j) * 11)
#define GW 8
#define GH 11
#endif

/* grade 16x9: nave na fileira 3,
 * objetos sobem da fileira 8.
 * 0 vazio, 1 asteroide,
 * 2 cometa, 3 buraco negro,
 * 4 cometa dourado, 5 nave,
 * 6 rede de pesca.
 * pat[0]=pescados
 * pat[1]=rodada
 * pat[2]=metade da cota
 *   (objetos sobem depressa)
 * pat[3]=cota (15/25)
 * pat[4]=baixo do joystick
 * pat[5]=coluna da nave
 * pat[6]=fileira da nave (3)
 * pat[7]=rede ativa
 * pat[8]=objetos ativos
 * pat[9]=buraco na coluna
 * pat[10]=cena visivel
 * pat[11]=rodadas montadas
 * pat[12]=vidas perdidas
 * pat[13]=tempo inicial (s)
 * pat[14]=faltam p a cota
 * pat[15]=ultimo evento
 *   1 asteroide 2 cometa
 *   3 buraco surgiu
 *   4 objetos subiram
 *   5 metade 6 rede pescou
 *   7 cota 8 desviou
 *   9 vida perdida
 * cursor_x/y = nave
 * inv 0..5 = objetos
 * sel_on=cena, sel_x=pescados,
 * sel_y=perdas
 * stun_no[1]=movimentos
 * stun_no[5]=pendente
 *   3 cota cumprida
 * matches=pescados, nsym=cota
 * peeks=redes lancadas,
 * turns=movimentos
 * done_no=maior sequencia
 * time_left=quadros do relogio
 * phase 0 prepare 1 jogando
 * 2 resultado
 * money=pescados,
 * people=objetos ativos,
 * mines=pescados+1,
 * ore=pescados da rodada,
 * prod=objetos surgidos,
 * sat=sequencia atual
 * ore_price=tempo inicial
 * mine_price=coluna da nave
 * food_spent=perdas
 * year=rodada */
unsigned char grid[144];
int money_no, people_no, mines_no, ore_no;
int prod_no, sat_no, ore_price, mine_price;
int food_spent, year_no;

static int round_seconds(void)
{
    if (opt_speed == 0) return 105;
    if (opt_speed == 2) return 45;
    return 75;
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
static void draw_hud(void)
{
    char buf[24];
    int secs;
    secs = time_left / 30;
    buf[0] = 0;
    pair(buf, "", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, "V", lives_no);
    pair(buf, " ", secs);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void draw_cell(int cx, int cy)
{
    int x, y, idx, v;
    x = GX(cx);
    y = GY(cy);
    idx = cy * 16 + cx;
    v = grid[idx];
    fillr(x, y, GW, GH, C_BG);
    /* estrelas fixas do hiperespaco */
    if ((cx * 7 + cy * 13) % 11 == 0) {
#ifdef SG6
        fillr(x + 1, y + 1, 1, 1, C_FRAME);
#else
        fillr(x + 3, y + 5, 1, 1, C_TXT);
#endif
    }
    if (v == 6) {
        /* rede de pesca abaixo da nave */
#ifdef SG6
        fillr(x, y, 1, 3, C_FRAME);
        fillr(x + 3, y, 1, 3, C_FRAME);
        fillr(x, y + 1, GW, 1, C_FRAME);
#else
        fillr(x + 1, y, 1, 11, C_FRAME);
        fillr(x + 6, y, 1, 11, C_FRAME);
        fillr(x + 1, y + 3, 6, 1, C_FRAME);
        fillr(x + 1, y + 7, 6, 1, C_FRAME);
        fillr(x + 3, y, 1, 11, C_FRAME);
#endif
    } else if (v == 1) {
        /* asteroide */
#ifdef SG6
        fillr(x + 1, y, 2, 3, C_FRAME);
        fillr(x, y + 1, GW, 1, C_FRAME);
#else
        fillr(x + 2, y + 1, 4, 9, C_FRAME);
        fillr(x + 1, y + 3, 6, 5, C_FRAME);
        fillr(x + 3, y + 4, 1, 1, C_BG);
        fillr(x + 5, y + 7, 1, 1, C_BG);
#endif
    } else if (v == 2 || v == 4) {
        /* cometa (4 = dourado), cauda p baixo */
#ifdef SG6
        fillr(x + 1, y, 2, 1, v == 4 ? C_GOLD : C_FRAME);
        fillr(x + 2, y + 1, 1, 1, v == 4 ? C_GOLD : C_FRAME);
        fillr(x + 3, y + 2, 1, 1, v == 4 ? C_GOLD : C_FRAME);
#else
        fillr(x + 2, y + 1, 4, 4, v == 4 ? C_GOLD : C_FRAME);
        fillr(x + 3, y + 2, 2, 2, C_BG);
        fillr(x + 4, y + 5, 2, 2, v == 4 ? C_GOLD : C_FRAME);
        fillr(x + 5, y + 7, 2, 2, v == 4 ? C_GOLD : C_FRAME);
        fillr(x + 6, y + 9, 1, 2, v == 4 ? C_GOLD : C_FRAME);
#endif
    } else if (v == 3) {
        /* buraco negro: aro vermelho,
         * miolo escuro (preto no RG6) */
#ifdef SG6
        fillr(x, y, GW, 3, C_DIRTY);
        fillr(x + 1, y + 1, 2, 1, C_PIGEON);
#else
        fillr(x + 1, y + 1, 6, 9, C_DIRTY);
        fillr(x + 2, y + 3, 4, 5, C_PIGEON);
#endif
    } else if (v == 5) {
        /* a nave pescadora */
#ifdef SG6
        fillr(x + 1, y, 2, 1, C_MAN);
        fillr(x, y + 1, GW, 1, C_ACC);
        fillr(x + 1, y + 2, 2, 1, C_MAN);
#else
        fillr(x + 3, y, 2, 3, C_MAN);
        fillr(x + 1, y + 3, 6, 4, C_ACC);
        fillr(x, y + 7, 8, 2, C_MAN);
        fillr(x + 3, y + 4, 2, 2, C_BG);
        fillr(x + 2, y + 8, 1, 3, C_FRAME);
        fillr(x + 5, y + 8, 1, 3, C_FRAME);
#endif
    }
}
static void rebuild_grid(void)
{
    int i, ox, oy, ot;
    for (i = 0; i < 144; i++) grid[i] = 0;
    if (net_left > 0) {
        grid[4 * 16 + cursor_x] = 6;
        grid[5 * 16 + cursor_x] = 6;
        grid[6 * 16 + cursor_x] = 6;
    }
    for (i = 0; i < 6; i++) {
        if (obj_on[i]) {
            ox = obj_x[i];
            oy = obj_y[i];
            ot = obj_t[i];
            grid[oy * 16 + ox] = (unsigned char)ot;
        }
    }
    grid[cursor_y * 16 + cursor_x] = 5;
}
static void draw_arena(void)
{
    int i, j;
    rebuild_grid();
    for (j = 0; j < 9; j++)
        for (i = 0; i < 16; i++)
            draw_cell(i, j);
#ifdef SG6
    fillr(0, GY(9), 64, 1, C_TXT);
#else
    fillr(0, GY(9), 128, 2, C_TXT);
#endif
    panel_line(11, "O P MOVE M REDE", C_TXT);
    pat[10] = 1;
    sel_on = 1;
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
        panel_line(1, "VOCE VENCEU!", C_ACC);
    else
        panel_line(1, "FIM DO JOGO", C_ACC);
    panel_line(3, "SPACE TRAWLER", C_TXT);
    panel_line(4, "PESCADOS", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "PESCA ", matches_no);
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
static int objs_active(void)
{
    int i, n, on;
    n = 0;
    for (i = 0; i < 6; i++) {
        on = obj_on[i];
        if (on) n++;
    }
    return n;
}
static void sync_pat(void)
{
    int faltam, i, ox, oy, on, ot, perigo;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[3] = (unsigned char)nsym_no;
    pat[5] = (unsigned char)cursor_x;
    pat[6] = (unsigned char)cursor_y;
    pat[7] = net_left > 0 ? 1 : 0;
    pat[8] = (unsigned char)objs_active();
    perigo = 0;
    for (i = 0; i < 6; i++) {
        on = obj_on[i];
        ox = obj_x[i];
        oy = obj_y[i];
        ot = obj_t[i];
        if (on && ot == 3 && ox == cursor_x && oy > 3)
            perigo = 1;
        inv_on[i] = (unsigned char)on;
        inv_x[i] = (unsigned char)ox;
        inv_y[i] = (unsigned char)oy;
    }
    pat[9] = (unsigned char)perigo;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    if (faltam > 40) faltam = 40;
    pat[14] = (unsigned char)faltam;
    money_no = matches_no;
    people_no = objs_active();
    mines_no = matches_no + 1;
    ore_no = round_caught;
    prod_no = spawn_no;
    sat_no = streak_no;
    mine_price = cursor_x;
    sel_x = matches_no;
}
static void spawn_obj_at(int y)
{
    int i, slot, x, r, busy, ox, oy, on;
    slot = -1;
    for (i = 0; i < 6; i++) {
        on = obj_on[i];
        if (!on) slot = i;
    }
    if (slot < 0) return;
    x = rnd(16);
    for (i = 0; i < 20; i++) {
        busy = 0;
        {
            int j;
            for (j = 0; j < 6; j++) {
                on = obj_on[j];
                ox = obj_x[j];
                oy = obj_y[j];
                if (on && ox == x && oy == y) busy = 1;
            }
        }
        if (!busy) break;
        x = rnd(16);
    }
    spawn_no++;
    r = rnd(10);
    obj_on[slot] = 1;
    obj_x[slot] = x;
    obj_y[slot] = y;
    if (r < 4) obj_t[slot] = 1;
    else if (r < 7) obj_t[slot] = 2;
    else obj_t[slot] = 3;
    if (obj_t[slot] != 3) {
        good_no++;
        if (good_no % 8 == 0) obj_t[slot] = 4;
    } else {
        pat[15] = 3;
    }
    rebuild_grid();
    draw_cell(x, y);
    sync_pat();
    hud_dirty = 1;
}
static void setup_round(void)
{
    int i;
    pat[11]++;
    year_no++;
    net_left = 0;
    for (i = 0; i < 6; i++) {
        obj_on[i] = 0;
        obj_x[i] = 0;
        obj_y[i] = 8;
        obj_t[i] = 1;
    }
    cursor_x = 7;
    cursor_y = 3;
    pcursor_x = 7;
    pcursor_y = 3;
    round_caught = 0;
    rise_tick = 0;
    spawn_tick = 0;
    flash_left = 0;
    ore_price = round_seconds();
    pat[13] = (unsigned char)ore_price;
    time_left = ore_price * 30;
    spawn_obj_at(8);
    spawn_obj_at(7);
    spawn_obj_at(6);
    rebuild_grid();
    sync_pat();
    set_msg("PESQUE COMETAS!");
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
    nsym_no = opt_lives ? 15 : 25;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    done_no = 0;
    lives_no = 3;
    total_pts = 0;
    food_spent = 0;
    sat_no = 0;
    year_no = 0;
    streak_no = 0;
    spawn_no = 0;
    good_no = 0;
    escapes_no = 0;
    man_dir = 1;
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
static void lose_life(const char *msg, int ev)
{
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    pat[15] = (unsigned char)ev;
    food_spent++;
    streak_no = 0;
    sync_pat();
    sfx_bad();
    last_result = 0;
    phase_no = 2;
    view_left = 45;
    set_msg(msg);
    hud_dirty = 1;
}
static void round_done(void)
{
    total_pts += 300;
    pat[15] = 7;
    sync_pat();
    sync_score();
    sfx_fanfare();
    last_result = 1;
    phase_no = 2;
    view_left = 45;
    stun_no[5] = 3;
    act_cool = 20;
    set_msg("COTA CUMPRIDA!");
    hud_dirty = 1;
}
static void apply_pending(void)
{
    int p;
    p = stun_no[5];
    stun_no[5] = 0;
    if (p == 3) {
        total_pts += lives_no * 100;
        total_pts += (time_left / 30) * 2;
        sync_score();
        phase_no = 2;
        view_left = 45;
    }
}
static void draw_flash(void)
{
    int x, y;
    x = GX(flash_col);
    y = GY(flash_row);
#ifdef SG6
    fillr(x, y, 1, 1, C_SQUEEGEE);
    fillr(x + 3, y, 1, 1, C_SQUEEGEE);
    fillr(x, y + 2, 1, 1, C_SQUEEGEE);
    fillr(x + 3, y + 2, 1, 1, C_SQUEEGEE);
#else
    fillr(x, y, 2, 2, C_SQUEEGEE);
    fillr(x + 6, y, 2, 2, C_SQUEEGEE);
    fillr(x, y + 9, 2, 2, C_SQUEEGEE);
    fillr(x + 6, y + 9, 2, 2, C_SQUEEGEE);
#endif
}
static void collect_obj(int slot, int via_net)
{
    int t, ox, oy, metade;
    t = obj_t[slot];
    ox = obj_x[slot];
    oy = obj_y[slot];
    obj_on[slot] = 0;
    matches_no++;
    round_caught++;
    streak_no++;
    if (streak_no > done_no) done_no = streak_no;
    flash_col = ox;
    flash_row = oy;
    flash_left = 6;
    if (t == 4) {
        total_pts += 50;
        pat[15] = 2;
        set_msg("DOURADO +50");
    } else if (t == 2) {
        total_pts += 25;
        pat[15] = 2;
        set_msg("COMETA +25");
    } else {
        total_pts += 10;
        pat[15] = 1;
        set_msg("ASTEROIDE +10");
    }
    if (via_net) pat[15] = 6;
    sfx_ok();
    metade = pat[2];
    if (!metade) {
        if (matches_no * 2 >= nsym_no) {
            pat[2] = 1;
            pat[15] = 5;
            set_msg("METADE SOBE X2");
        }
    }
    rebuild_grid();
    draw_cell(ox, oy);
    draw_cell(cursor_x, cursor_y);
    draw_flash();
    sync_pat();
    sync_score();
    hud_dirty = 1;
    if (matches_no >= nsym_no)
        round_done();
}
static void fire_net(void)
{
    int i;
    if (act_cool > 0) return;
    if (phase_no != 1) return;
    if (net_left > 0) return;
    peeks_no++;
    act_cool = 8;
    net_left = 12;
    sfx_flag();
    rebuild_grid();
    for (i = 4; i <= 6; i++)
        draw_cell(cursor_x, i);
    sync_pat();
    hud_dirty = 1;
}
static void move_player(int dx, int dy)
{
    int nx;
    if (phase_no != 1) return;
    if (dy != 0) return;
    nx = cursor_x + dx;
    if (nx < 0) return;
    if (nx > 15) return;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    cursor_x = nx;
    if (dx) man_dir = dx;
    rebuild_grid();
    draw_cell(pcursor_x, pcursor_y);
    draw_cell(cursor_x, cursor_y);
    turns_no++;
    stun_no[1]++;
    move_cool = 3;
    if (opt_speed == 0) move_cool = 4;
    if (opt_speed == 2) move_cool = 2;
    sync_pat();
    hud_dirty = 1;
}
static void check_net(void)
{
    int i, on, ox, oy, ot;
    if (net_left <= 0) return;
    for (i = 0; i < 6; i++) {
        if (phase_no != 1) return;
        on = obj_on[i];
        ox = obj_x[i];
        oy = obj_y[i];
        ot = obj_t[i];
        if (on && ot != 3 && ox == cursor_x
            && oy >= 4 && oy <= 6) {
            collect_obj(i, 1);
        }
    }
}
static void step_objs(void)
{
    int i, on, ox, oy, ot;
    pat[15] = 4;
    for (i = 0; i < 6; i++) {
        if (phase_no != 1) return;
        on = obj_on[i];
        if (!on) continue;
        ox = obj_x[i];
        oy = obj_y[i];
        ot = obj_t[i];
        obj_y[i] = oy - 1;
        oy = obj_y[i];
        if (oy < 0) {
            obj_on[i] = 0;
            rebuild_grid();
            draw_cell(ox, 0);
            continue;
        }
        rebuild_grid();
        draw_cell(ox, oy + 1);
        draw_cell(ox, oy);
        if (oy == 3 && ox == cursor_x) {
            if (ot == 3) {
                lose_life("BURACO NEGRO!", 9);
                return;
            }
            collect_obj(i, 0);
        } else if (oy == 2 && ot == 3) {
            escapes_no++;
            total_pts += 5;
            pat[15] = 8;
            set_msg("DESVIOU +5");
            sync_score();
        }
    }
    sync_pat();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, limite, metade, i;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (flash_left > 0) {
        flash_left--;
        if (flash_left == 0 && phase_no == 1) {
            rebuild_grid();
            draw_cell(flash_col, flash_row);
        }
    }
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (stun_no[5] && act_cool == 0)
            apply_pending();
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
            setup_round();
            last_result = 0;
            phase_no = 0;
            view_left = 10;
            draw_field();
            hud_dirty = 1;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT)
                move_player(-1, 0);
            else if (input & MOVE_RIGHT)
                move_player(1, 0);
            else if (input & MOVE_UP)
                move_player(0, -1);
            else if (input & MOVE_DOWN)
                move_player(0, 1);
        }
        if (phase_no == 1) {
            fire = (input & MOVE_FIRE) ? 1 : 0;
            if (fire && !fire_prev)
                fire_net();
            fire_prev = fire;
        }
        if (phase_no == 1 && net_left > 0) {
            check_net();
            if (phase_no == 1) {
                net_left--;
                if (net_left == 0) {
                    rebuild_grid();
                    for (i = 4; i <= 6; i++)
                        draw_cell(cursor_x, i);
                    sync_pat();
                }
            }
        }
        if (phase_no == 1) {
            spawn_tick++;
            limite = 45;
            if (opt_speed == 0) limite = 55;
            if (opt_speed == 2) limite = 35;
            if (spawn_tick >= limite) {
                spawn_tick = 0;
                spawn_obj_at(8);
            }
        }
        if (phase_no == 1) {
            rise_tick++;
            limite = 14;
            if (opt_speed == 0) limite = 18;
            if (opt_speed == 2) limite = 10;
            metade = pat[2];
            if (metade) limite = limite * 2 / 3;
            if (rise_tick >= limite) {
                rise_tick = 0;
                step_objs();
            }
        }
        if (phase_no == 1) {
            time_left--;
            if (time_left <= 0) {
                time_left = 0;
                lose_life("TEMPO ESGOTADO!", 9);
            }
            hud_dirty = 1;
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
    scat(buf, opt_lives ? "15" : "25");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "SPACE", C_ACC);
    panel_line(1, "TRAWLER", C_ACC);
    panel_line(2, "PESQUE COMETAS", C_TXT);
    panel_line(3, "E ASTEROIDES", C_TXT);
    panel_line(4, "FUJA DO BURACO", C_ACC);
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
    panel_line(1, "O P MOVE A NAVE", C_TXT);
    panel_line(2, "M LANCA A REDE", C_ACC);
    panel_line(3, "ASTEROIDE +10", C_TXT);
    panel_line(4, "COMETA +25", C_ACC);
    panel_line(5, "DOURADO +50", C_TXT);
    panel_line(6, "DESVIOU +5", C_ACC);
    panel_line(7, "BURACO -1 VIDA", C_TXT);
    panel_line(8, "OBJETOS SOBEM!", C_ACC);
    panel_line(9, "REDE 3 CASAS", C_TXT);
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
    round_no = 25201;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 7; cursor_y = 3;
    pcursor_x = 7; pcursor_y = 3;
    lives_no = 3; nsym_no = 15;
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
