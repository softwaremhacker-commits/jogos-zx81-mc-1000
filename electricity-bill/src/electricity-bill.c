/* ELECTRICITY BILL ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Peasant and the Devil
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e o
 * conto dos Grimm, sem jogo
 * ZX81 localizado com esse
 * titulo. Substituto:
 * Electricity Bill, de Brian
 * Forsyth (Fife, Escocia),
 * type-in para o ZX81 de 1K em
 * Sinclair Programs, setembro
 * de 1984, p. 18 (secao de
 * iniciantes; a mesma pagina
 * traz Nine Stop, outro
 * programa, ja convertido).
 * Descricao da revista: para
 * nao pagar demais pela luz,
 * digita-se o preco por
 * unidade e os numeros do
 * medidor e o ZX81 diz quanto
 * a conta deve ser: leitura
 * anterior, leitura atual,
 * preco (pence) das primeiras
 * unidades, quantas sao, e o
 * preco das restantes.
 * Slug electricity-bill livre
 * no catalogo, no repo e nas
 * sequencias (conferido antes
 * de fixar, com/sem hifen e a
 * fonte revista+edicao+
 * pagina); pasta renomeada de
 * the-peasant-and-the-devil/.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada do titulo
 * e da descricao publica,
 * adaptacoes declaradas: o
 * utilitario vira jogo: o
 * medidor mostra a leitura
 * anterior e a atual e as
 * duas tarifas (primeiras N
 * unidades a P1 pence, o
 * resto a P2, P1 maior que
 * P2, consumo sempre acima de
 * N); o jogador escolhe entre
 * 4 cartoes, em pence, o total
 * certo contra o relogio.
 * Distratores sao os erros
 * classicos: tudo a P1, tudo
 * a P2 e tarifas trocadas.
 * Erro risca o cartao, custa
 * 5s e quebra a sequencia;
 * 2 erros ou o tempo esgotado
 * custam uma vida (3 no
 * total); acerto mostra a
 * conta montada e vale 50 +
 * tempo restante + bonus de
 * sequencia; cota de 8 ou 12
 * contas, bonus de 100 por
 * vida restante. A nivel
 * (consumo, precos e tempo),
 * B cota, ESPACO pausa (R
 * recomeca, T titulo), H
 * ajuda. Teclado O/P/A/Z move
 * entre os cartoes, M
 * confirma; Q inerte no
 * teclado (baixo do joystick
 * 1). Joystick 1 direcoes
 * movem, fogo confirma. Quem
 * comeca escolhe o controle;
 * nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 220, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6,
 * RG6 -DMONO (preto sobre
 * branco), SG6 -DSG6 (A/S
 * global, placar em blocos,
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
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    2
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    0
#define C_FRIGHT  0
#define C_CARD    1
#define C_SEL     3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     1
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
#define C_CARD    1
#define C_SEL     1
#else
/* CG6: noite azul, textos e
 * lampadas amarelos, cartoes
 * verdes, selo vermelho */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   1
#define C_FOG     1
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    3
#define C_SKIN    0
#define C_BEAM    3
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  1
#define C_PAREDE    0
#define C_FRIGHT  1
#define C_CARD    1
#define C_SEL     3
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
    ld      (hl), 0xAA  /* noite azul CG6 */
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

static const unsigned int font[47] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38, 0x72C2, 0x52A5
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
    if (ch == '%') return font[46];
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
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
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

int held_p, held_o, held_a, held_s, held_k, held_l;
int held_z, held_m;

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (control_joystick_mode) {
        /* joystick 1 na linha Y1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O esquerda, P direita, A sobe,
         * Z desce, M pinta (segurada). Q nao e
         * usado no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
        if (y1 & 0x01) { held_a = 1; input |= MOVE_UP; }
        if (scan_line(0xFB) & 0x08) { held_z = 1; input |= MOVE_DOWN; }
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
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
 * principal desliga (pintar e erro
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

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}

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
int opts[4];
int ans_val;
int bill_prev, bill_now;
static int act_cool;
unsigned char pat[16];
unsigned char inv_on[96];
unsigned char inv_x[20];
unsigned char inv_y[20];
unsigned char inv_ch[96];
unsigned char fish_dir[5];
unsigned char stun_no[5];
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

/* Escritorio da luz em grade
 * 16x11 celulas.
 * pat[0]=cartao escolhido 0..3
 * pat[1]=cartao certo 0..3
 * pat[2]=subsegundo do tempo
 * pat[3]=consumo (unidades)
 * pat[4]=baixo do joystick
 * pat[5]=flash pos-vida
 * pat[6]=N (1a faixa)
 * pat[7]=erros nesta conta
 * pat[8]=P1 (pence)
 * pat[9]=P2 (pence)
 * pat[10]=sequencia de acertos
 * pat[14]=vitoria pendente
 * pat[15]=ultimo cartao
 * opts[0..3]=totais em pence
 * ans_val=total certo (pence)
 * bill_prev/bill_now=leituras
 * inv_on[0..3]=cartao riscado
 * matches=acertos
 * nsym=cota (8 ou 12)
 * time_left=segundos
 * done=tentativas
 * peeks=acertos
 * turns=passos do cursor
 * phase 0 pergunta
 *       1 conta/feedback
 *       2 fim (espera) */
static void center_text(int cy, const char *txt,
                        unsigned char c)
{
    int x, y, n;
    n = slen(txt);
#ifdef SG6
    x = (64 - n * 4) / 2;
    if (x < 0) x = 0;
    y = GY(cy);
    mini_text(x, y, txt, c);
#else
    y = GY(cy) + 1;
    if (n <= 15) {
        x = (128 - n * 8) / 2;
        draw_text_xy(x, y, txt, c, 2);
    } else {
        x = (128 - n * 4) / 2;
        if (x < 0) x = 0;
        draw_text_xy(x, y + 3, txt, c, 1);
    }
#endif
}
static void draw_face(int cx, int cy, int prof)
{
    int x, y;
    x = GX(cx); y = GY(cy);
#ifdef SG6
    fillr(x + 1, y, 2, 2, C_TXT);
    fillr(x + 1, y, 1, 1, C_BG);
    if (prof)
        fillr(x, y + 2, 4, 1, C_ACC);
    else
        fillr(x, y + 2, 4, 1, C_SUIT);
#else
    fillr(x + 1, y + 1, 6, 7, C_TXT);
    fillr(x + 2, y + 3, 1, 2, C_BG);
    fillr(x + 5, y + 3, 1, 2, C_BG);
    fillr(x + 3, y + 6, 2, 1, C_ACC);
    if (prof)
        fillr(x, y, 8, 2, C_ACC);
    else
        fillr(x + 1, y, 6, 2, C_SUIT);
#endif
}
static void draw_cell(int cx, int cy)
{
    int x, y, card, wrong;
    x = GX(cx); y = GY(cy);
    fillr(x, y, GW, GH, C_BG);
#ifdef SG6
    /* SG6: cor por byte, desenho
     * esparso sobre fundo preto
     * para a cor nao vazar */
    if (cy == 0) {
        fillr(x, y + 2, GW, 1, C_SUIT);
        if (cx == 1) fillr(x + 1, y, 2, 2, C_TXT);
        if (cx == 14) fillr(x + 1, y, 2, 2, C_ACC);
        return;
    }
    if (cy == 10) {
        fillr(x, y, GW, 1, C_SUIT);
        return;
    }
    if (cy == 1 && (cx == 1 || cx == 14)) {
        fillr(x + 1, y, 2, 2, C_TXT);
        fillr(x + 1, y + 2, 2, 1,
              cx == 1 ? C_SUIT : C_ACC);
        return;
    }
    if (cy == 2 && (cx == 1 || cx == 14)) {
        fillr(x + 1, y, 2, 2,
              cx == 1 ? C_SUIT : C_ACC);
        return;
    }
    if (cy == 4 && cx >= 1 && cx <= 14) {
        fillr(x, y - 1, GW, 1, C_TXT);
        fillr(x, y + 1, GW, 1, C_TXT);
        return;
    }
    if (cy == 6 || cy == 7) {
        card = cx / 4;
        wrong = inv_on[card];
        if ((cx % 4) == 0)
            fillr(x, y, 1, GH, C_SUIT);
        if (wrong) {
            if (cy == 6)
                fillr(x, y + 1, GW, 1, C_SUIT);
            return;
        }
        if (card == pat[0] && phase_no == 0) {
            if (cy == 6)
                fillr(x, y, GW, 1, C_SEL);
            else
                fillr(x, y + GH - 1, GW, 1, C_SEL);
        }
        return;
    }
    if (cy == 8 && cx >= 11 && cx <= 14) {
        fillr(x, y + 1, GW, 1, C_SUIT);
        if (cx == 12) fillr(x + 1, y, 2, 1, C_ACC);
        return;
    }
    if (cy == 8 && cx >= 1 && cx <= 4) {
        fillr(x, y + 1, GW, 1, C_SUIT);
        return;
    }
    if (cy == 9 && (cx % 3) == 0)
        fillr(x + 1, y + 1, 1, 2, C_GHOST);
    return;
#endif
    if (cy == 0) {
        /* prateleira: lampada e fusivel */
        fillr(x, y + 9, GW, 3, C_PAREDE);
        if (cx == 1) {
            fillr(x + 1, y + 1, 6, 7, C_TXT);
            fillr(x + 3, y + 2, 2, 4, C_BG);
        }
        if (cx == 14) {
            fillr(x + 2, y + 1, 2, 7, C_ACC);
            fillr(x + 2, y + 6, 5, 2, C_ACC);
        }
        return;
    }
    if (cy == 10) {
        fillr(x, y, GW, 1, C_PAREDE);
        return;
    }
    if (cy == 1 && cx == 1) { draw_face(cx, cy, 0); return; }
    if (cy == 1 && cx == 14) { draw_face(cx, cy, 1); return; }
    if (cy == 2 && (cx == 1 || cx == 14)) {
        /* corpo: leiturista e cliente */
        fillr(x + 1, y, 6, 9, cx == 1 ? C_SUIT : C_ACC);
        fillr(x, y + 9, GW, 3, C_PAREDE);
        return;
    }
    if (cy == 4 && cx >= 1 && cx <= 14) {
        /* barra de progresso */
        fillr(x, y + 2, GW, 2, C_TXT);
        fillr(x, y + 8, GW, 2, C_TXT);
        if (cx == 1)
            fillr(x, y + 2, 2, 8, C_TXT);
        if (cx == 14)
            fillr(x + 6, y + 2, 2, 8, C_TXT);
        return;
    }
    if ((cy == 6 || cy == 7)) {
        /* 4 cartoes de total */
        card = cx / 4;
        wrong = inv_on[card];
        if (wrong) {
            fillr(x, y + 4, GW, 3, C_PAREDE);
            return;
        }
        fillr(x, y, GW, GH, C_SUIT);
        if (card == pat[0] && phase_no == 0) {
            if (cy == 6)
                fillr(x, y, GW, 2, C_SEL);
            else
                fillr(x, y + GH - 2, GW, 2, C_SEL);
            if ((cx % 4) == 0)
                fillr(x, y, 2, GH, C_SEL);
            if ((cx % 4) == 3)
                fillr(x + GW - 2, y, 2, GH, C_SEL);
        }
        return;
    }
    if (cy == 8 && cx >= 11 && cx <= 14) {
        /* balcao da companhia */
        fillr(x, y + 6, GW, 3, C_PAREDE);
        fillr(x + 1, y + 9, 2, 3, C_PAREDE);
        if (cx == 12) {
            fillr(x + 2, y + 1, 4, 5, C_ACC);
            fillr(x + 3, y, 2, 1, C_SUIT);
        }
        return;
    }
    if (cy == 8 && cx >= 1 && cx <= 4) {
        /* mesa do leiturista */
        fillr(x, y + 6, GW, 3, C_SUIT);
        fillr(x + 5, y + 9, 2, 3, C_SUIT);
        return;
    }
    if (cy == 9) {
        /* fusiveis na prateleira */
        if ((cx % 3) == 0) {
            fillr(x + 1, y + 3, 2, 7, C_GHOST);
            fillr(x + 4, y + 4, 2, 6, C_TXT);
        }
        return;
    }
    if (((cx * 7 + cy * 3) % 11) == 0)
        fillr(x + 3, y + 5, 2, 2, C_PAREDE);
}
/* o medidor no centro, entre
 * as leituras: caixa, dois
 * mostradores e o raio */
static void draw_shape(void)
{
    int x0, y0, sw, sh;
#ifdef SG6
    /* SG6: 3 linhas de texto
     * apertam; fica so o raio
     * entre AGORA e a barra */
    fillr(30, 16, 4, 1, C_TXT);
    fillr(29, 17, 3, 1, C_TXT);
#else
    x0 = 44; y0 = GY(2); sw = 40; sh = 12;
    fillr(x0, y0, sw, sh, C_SUIT);
    fillr(x0, y0, sw, 2, C_TXT);
    fillr(x0, y0 + sh - 2, sw, 2, C_TXT);
    fillr(x0, y0, 2, sh, C_TXT);
    fillr(x0 + sw - 2, y0, 2, sh, C_TXT);
    /* mostradores */
    fillr(x0 + 6, y0 + 4, 8, 4, C_TXT);
    fillr(x0 + 26, y0 + 4, 8, 4, C_TXT);
    fillr(x0 + 9, y0 + 5, 2, 2, C_BG);
    fillr(x0 + 29, y0 + 5, 2, 2, C_BG);
    /* raio vermelho */
    fillr(x0 + 20, y0 + 2, 4, 3, C_ACC);
    fillr(x0 + 18, y0 + 5, 4, 3, C_ACC);
    fillr(x0 + 19, y0 + 8, 3, 2, C_ACC);
#endif
}
static void draw_bar(void)
{
    int i, w, inner;
    for (i = 1; i <= 14; i++)
        draw_cell(i, 4);
    /* barra enche com os acertos */
#ifdef SG6
    inner = 52;
    w = (inner * matches_no) / nsym_no;
    if (w > 0)
        fillr(GX(1) + 2, GY(4), w, 1, C_ACC);
#else
    inner = 108;
    w = (inner * matches_no) / nsym_no;
    if (w > 0)
        fillr(GX(1) + 2, GY(4) + 4, w, 4, C_ACC);
#endif
}
static void draw_card(int i)
{
    int j, k, wrong, val;
    char buf[10];
    for (j = 6; j <= 7; j++)
        for (k = 0; k < 4; k++)
            draw_cell(i * 4 + k, j);
    wrong = inv_on[i];
    val = opts[i];
    buf[0] = 0;
    /* total em pence (declarado
     * no titulo e na ajuda) */
    pair(buf, "", val);
#ifdef SG6
    mini_text(GX(i * 4) + (16 - slen(buf) * 4) / 2,
              GY(6) + 2,
              buf, wrong ? C_ACC : C_CARD);
#else
    if (slen(buf) > 4)
        draw_text_xy(GX(i * 4)
                     + (32 - slen(buf) * 4) / 2,
                     GY(6) + 10,
                     buf, wrong ? C_ACC : C_CARD, 1);
    else
        draw_text_xy(GX(i * 4)
                     + (32 - slen(buf) * 8) / 2,
                     GY(6) + 8,
                     buf, wrong ? C_ACC : C_CARD, 2);
#endif
}
static void draw_cards(void)
{
    int i;
    for (i = 0; i < 4; i++)
        draw_card(i);
}
static void draw_question(void)
{
    char buf[24];
    char buf2[24];
    int i;
    for (i = 4; i <= 11; i++) {
        draw_cell(i, 1);
        draw_cell(i, 2);
        draw_cell(i, 3);
        draw_cell(i, 5);
    }
    buf[0] = 0;
    buf2[0] = 0;
    if (phase_no == 1) {
        /* conta montada no acerto */
        pair(buf, "", pat[6]);
        pair(buf, "X", pat[8]);
        scat(buf, "P+");
        pair(buf, "", pat[3] - pat[6]);
        pair(buf, "X", pat[9]);
        scat(buf, "P=");
        pair(buf, "", ans_val);
        scat(buf, "P");
        pair(buf2, "", pat[3]);
        scat(buf2, " UNIDADES");
    } else {
        pair(buf, "ANTES ", bill_prev);
        pair(buf2, "AGORA ", bill_now);
    }
#ifdef SG6
    {
        int x1, x2, x3;
        char buf3[24];
        buf3[0] = 0;
        if (phase_no == 1) {
            scat(buf3, "CONTA CERTA");
        } else {
            pair(buf3, "", pat[6]);
            pair(buf3, "X", pat[8]);
            scat(buf3, "P RESTO ");
            pair(buf3, "", pat[9]);
            scat(buf3, "P");
        }
        x1 = (64 - slen(buf) * 4) / 2;
        if (x1 < 0) x1 = 0;
        mini_text(x1, 8, buf, C_TXT);
        x2 = (64 - slen(buf2) * 4) / 2;
        if (x2 < 0) x2 = 0;
        mini_text(x2, 12, buf2, C_TXT);
        x3 = (64 - slen(buf3) * 4) / 2;
        if (x3 < 0) x3 = 0;
        mini_text(x3, 21, buf3, C_TXT);
    }
#else
    center_text(1, buf, C_ACC);
    center_text(3, buf2, C_TXT);
    if (phase_no == 1) {
        center_text(5, "CONTA CERTA", C_TXT);
    } else {
        char buf3[24];
        buf3[0] = 0;
        pair(buf3, "", pat[6]);
        pair(buf3, "X", pat[8]);
        scat(buf3, "P RESTO ");
        pair(buf3, "", pat[9]);
        scat(buf3, "P");
        center_text(5, buf3, C_TXT);
    }
#endif
    draw_shape();
    draw_bar();
    draw_cards();
}
static char hud_cache[3][24];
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
    pair(buf, "P", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        text_at(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "V", lives_no);
    pair(buf, " T", time_left);
    pair(buf, " ERR", inv_on[90]);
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
static void draw_field(void)
{
    int i, j;
    clear_screen();
    for (j = 0; j < 11; j++)
        for (i = 0; i < 16; i++)
            draw_cell(i, j);
    draw_question();
    hud_force = 1;
    draw_hud();
}
static void draw_board(void)
{
    /* cena estatica fica; so a
     * pergunta (forma, medidas,
     * barra, cartoes) muda */
    draw_question();
    hud_dirty = 1;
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
        panel_line(1, "CONTAS PAGAS!", C_ACC);
    else
        panel_line(1, "CORTE DE LUZ!", C_ACC);
    panel_line(3, "ELECTRICITY BILL", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "ACERTOS ", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "TENTATIVAS ", done_no);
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
static void new_question(void)
{
    static const int desvios[8] =
        {10, -10, 20, -20,
         30, -30, 50, -50};
    int i, j, units, nband, p1, p2, cand, tmp;
    int placed, tries;
    int classicos[3];
    if (opt_speed == 0) {
        nband = 20;
        units = 30 + rnd(9) * 5;
        p1 = 4 + rnd(3);
        p2 = 2 + rnd(2);
        time_left = 40;
    } else if (opt_speed == 2) {
        nband = 40;
        units = 55 + rnd(26) * 5;
        p1 = 6 + rnd(5);
        p2 = 3 + rnd(3);
        time_left = 20;
    } else {
        nband = 30;
        units = 45 + rnd(16) * 5;
        p1 = 5 + rnd(4);
        p2 = 2 + rnd(3);
        time_left = 30;
    }
    if (p2 >= p1) p2 = p1 - 1;
    ans_val = nband * p1 + (units - nband) * p2;
    /* erros classicos: tudo a P1,
     * tudo a P2, tarifas trocadas */
    classicos[0] = units * p1;
    classicos[1] = units * p2;
    classicos[2] = nband * p2
        + (units - nband) * p1;
    pat[3] = (unsigned char)units;
    pat[6] = (unsigned char)nband;
    pat[8] = (unsigned char)p1;
    pat[9] = (unsigned char)p2;
    bill_prev = 1000 + rnd(80) * 10;
    bill_now = bill_prev + units;
    pat[0] = 0; pat[7] = 0; pat[2] = 0;
    pat[14] = 0; pat[15] = 0;
    for (i = 0; i < 4; i++)
        inv_on[i] = 0;
    opts[0] = ans_val;
    placed = 1;
    for (i = 0; i < 3 && placed < 4; i++) {
        cand = classicos[i];
        tmp = 0;
        for (j = 0; j < placed; j++) {
            int op;
            op = opts[j];
            if (op == cand) tmp = 1;
        }
        if (cand > 0 && !tmp) {
            opts[placed] = cand;
            placed++;
        }
    }
    i = rnd(8);
    tries = 0;
    while (placed < 4 && tries < 40) {
        tries++;
        cand = ans_val + desvios[i];
        i++;
        if (i >= 8) i = 0;
        if (cand <= 0)
            continue;
        tmp = 0;
        for (j = 0; j < placed; j++) {
            int op;
            op = opts[j];
            if (op == cand) tmp = 1;
        }
        if (tmp) continue;
        opts[placed] = cand;
        placed++;
    }
    while (placed < 4) {
        opts[placed] = ans_val + 10 * placed;
        placed++;
    }
    /* embaralha os 4 cartoes */
    for (i = 3; i > 0; i--) {
        j = rnd(i + 1);
        tmp = opts[i];
        cand = opts[j];
        opts[i] = cand;
        opts[j] = tmp;
    }
    for (i = 0; i < 4; i++) {
        int op;
        op = opts[i];
        if (op == ans_val) pat[1] = (unsigned char)i;
    }
    cursor_x = 0; cursor_y = 0;
    phase_no = 0;
    fire_prev = 1;
    set_msg("QUANTO DA A CONTA?");
    hud_dirty = 1;
}
static void lose_life(const char *msg)
{
    if (phase_no != 0) return;
    lives_no--;
    sfx_bad();
    if (lives_no <= 0) {
        last_result = 0;
        phase_no = 2;
        view_left = 60;
        set_msg(msg);
    } else {
        pat[5] = 60;
        pat[10] = 0;
        new_question();
        draw_board();
        set_msg(msg);
    }
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    inv_on[90] = 0;
    nsym_no = opt_lives ? 8 : 12;
    done_no = 0; peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    lives_no = 3;
    total_pts = 0;
    pcursor_x = 0; pcursor_y = 0;
    last_result = 0; end_reason = 0;
    act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    sync_score();
    game_state = 2;
    new_question();
    draw_field();
}
static void choose_card(void)
{
    int sel, wrong;
    if (phase_no != 0) return;
    sel = pat[0];
    pat[15] = (unsigned char)sel;
    wrong = inv_on[sel];
    if (wrong) {
        sfx_bad();
        set_msg("JA TENTOU ESSE");
        hud_dirty = 1;
        return;
    }
    done_no++;
    if (sel == pat[1]) {
        matches_no++;
        peeks_no++;
        pat[10]++;
        total_pts += 50 + time_left;
        if (pat[10] > 1) {
            int bonus;
            bonus = (pat[10] - 1) * 10;
            if (bonus > 50) bonus = 50;
            total_pts += bonus;
        }
        sync_score();
        sfx_flag();
        phase_no = 1;
        view_left = 45;
        if (matches_no >= nsym_no) {
            total_pts += lives_no * 100;
            sync_score();
            pat[14] = 1;
            set_msg("COTA DE CONTAS!");
        } else {
            set_msg("CONTA CERTA!");
        }
        draw_question();
        hud_dirty = 1;
        return;
    }
    inv_on[sel] = 1;
    pat[7]++;
    pat[10] = 0;
    inv_on[90]++;
    time_left -= 5;
    sfx_bad();
    draw_card(sel);
    if (pat[7] >= 2) {
        lose_life("DOIS ERROS!");
    } else if (time_left <= 0) {
        lose_life("SEM TEMPO!");
    } else {
        set_msg("TENTE OUTRO");
    }
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, sel, novo;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 1) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            if (pat[14]) {
                last_result = 1;
                phase_no = 2;
                view_left = 60;
            } else {
                new_question();
                draw_board();
            }
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            finish_game(last_result);
            return;
        }
    } else {
        if (pat[5] > 0) pat[5]--;
        /* relogio da conta */
        pat[2]++;
        if (pat[2] >= 30) {
            pat[2] = 0;
            time_left--;
            hud_dirty = 1;
            if (time_left <= 0) {
                lose_life("SEM TEMPO!");
                if (msg_tick > 0) msg_tick--;
                if (hud_dirty) draw_hud();
                return;
            }
        }
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            sel = pat[0];
            novo = sel;
            if (input & MOVE_LEFT) novo = sel - 1;
            else if (input & MOVE_RIGHT) novo = sel + 1;
            else if (input & MOVE_UP) novo = sel - 2;
            else if (input & MOVE_DOWN) novo = sel + 2;
            if (novo < 0) novo += 4;
            if (novo > 3) novo -= 4;
            if (novo != sel) {
                move_cool = 4;
                pat[0] = (unsigned char)novo;
                cursor_x = novo;
                turns_no++;
                draw_card(sel);
                draw_card(novo);
                sfx_ok();
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev)
            choose_card();
        fire_prev = fire;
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
    scat(buf, opt_lives ? "8" : "12");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "ELECTRICITY", C_ACC);
    panel_line(1, "BILL", C_ACC);
    panel_line(2, "LEIA O MEDIDOR", C_TXT);
    panel_line(3, "SOME AS DUAS", C_TXT);
    panel_line(4, "TARIFAS EM PENCE", C_TXT);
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
    panel_line(1, "O P ESQ DIR", C_TXT);
    panel_line(2, "A Z PULA 2", C_ACC);
    panel_line(3, "M CONFIRMA PENCE", C_TXT);
    panel_line(4, "CONSUMO E AGORA", C_ACC);
    panel_line(5, "MENOS O ANTES", C_TXT);
    panel_line(6, "1AS N A P1 PENCE", C_ACC);
    panel_line(7, "RESTO A P2 PENCE", C_TXT);
    panel_line(8, "ERRO CUSTA 5S", C_ACC);
    panel_line(9, "2 ERROS OU TEMPO", C_TXT);
    panel_line(10, "PERDE VIDA", C_ACC);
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
    round_no = 22001;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 8;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("QUANTO DA A CONTA?");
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
