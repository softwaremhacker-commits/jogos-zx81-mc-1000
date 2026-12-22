/* MONSTER MATHS ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Travellers and the
 * Plane-Tree nao tem edicao
 * ZX81/TS1000 confirmada nas
 * buscas: e fabula de Esopo,
 * sem jogo ZX81 localizado.
 * Substituto: Monster Maths,
 * de Russell Newby, type-in
 * ZX81 1K em Sinclair
 * Programs, janeiro/
 * fevereiro de 1983, p.42
 * (corpo da edicao conferido:
 * 20 problemas de soma; cada
 * erro estende uma ponte em
 * direcao ao monstro faminto
 * e 10 erros permitem que ele
 * atravesse e devore voce;
 * Rabbit Run da mesma edicao
 * e Spectrum, Tiddlywink e
 * Death Run ja convertidos).
 * Slug monster-maths livre
 * no catalogo, repo e todas
 * sequencias (variantes com/
 * sem hifen, titulo e fonte
 * conferidos; Music Machine
 * e Lineal Regression da
 * sequencia 321 sao de outros
 * conversores). Pasta
 * reservada cogitado-
 * travellers-plane/ renomeada
 * apos confirmar destino
 * livre. Sem ROM/codigo/
 * arte/listagem copiados;
 * mecanica recriada do
 * titulo/descricao publica,
 * adaptacoes declaradas:
 * responder escolhendo entre
 * 4 cartas (O/P e A/Z movem,
 * M/fogo escolhe); erro ou
 * tempo esgotado coloca uma
 * tabua na ponte e o monstro
 * avanca um passo; 10 tabuas
 * e ele cruza e custa vida;
 * acertar as 20 contas da
 * rodada com a ponte
 * incompleta vence a rodada.
 * A nivel: facil so soma
 * 10-59, 20 s/conta (como o
 * original); normal soma,
 * subtracao e multiplicacao,
 * 15 s; dificil contas
 * maiores, 12 s. Cota B 2 ou
 * 3 rodadas. 3 vidas, metade
 * da cota da vida extra,
 * bonus 300 da cota e
 * 100/vida. Q inerte no
 * teclado (baixo do joystick
 * 1). ESPACO pausa
 * (ENTER/R/T), H ajuda. Quem
 * comeca escolhe controle,
 * sem misturar. pt-BR sem
 * acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 321, ZX 81. Modo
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
/* CG6: fundo azul, ponte
 * amarela, monstro
 * vermelho, penhasco verde */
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
         * M marca nota.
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
/* Monster Maths: 4 cartas.
 * pat0=rodadas pat1=rodada
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=cursor pat7=certa idx
 * pat8=faltam pat9=tabuas
 * pat10=cena pat11=rodadas
 * pat12=vidas perdidas
 * pat13=tempo limite (s)
 * pat14=faltam
 * pat15=evento 1 acerto
 * 5 metade 7 cota 8 erro
 * 9 tempo 2 rodada vencida
 * inv0 cursor/certa idx
 * inv1 nivel/tabuas
 * inv2 vidas/tempo
 * inv3 faltam/cota ok
 * inv4 rodadas/tabuas
 * inv5 nivel/certa idx
 * matches=rodadas nsym=cota
 * ore=acertos ore_price=erros
 * q_entry=conta atual
 * q_pic=nivel
 * q_correct=tabuas
 * slot=cursor sel=nivel
 * spar_x=certa idx
 * spar_target=nivel
 * spar_state=riscadas
 * hung=riscadas peeks=tabuas
 * weight=rodadas
 * limit=tempo limite (s)
 * stock0=nivel 1=certa idx
 * 2=resposta certa
 * slot_item0=certa idx
 * 1=nivel 2=cursor
 * 3=tabuas */
unsigned char grid[200];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int ammo_no;
static int px, py;
static int gx, gy, ex;
static int hp_no, spells_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_state, spar_x, spar_timer, spar_target;
int stock_no[3];
int slot_item[9];
int layout_no;
int dir_no;
int ghost_x;
int ghost_y;
static int ghost_tick;
static int ghost_period;
static int calm_no;
static int giz_no;
static unsigned char mark_grid[108];
static int bee_x, bee_dir, bee_tick;
static int q_entry, q_pic, q_correct, q_off;
static int prob_a, prob_b, prob_op, prob_ans;
static int scene_key;
static char opt_word[4][10];
static int opt_dirty;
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
        text_at(43, msg_buf, C_TXT);
#else
        panel_line(10, msg_buf, C_TXT);
#endif
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static int opt_val[4];
static int card_prev_state[4];
static int cards_force;
static int card_state(int i)
{
    /* 0 normal 1 cursor 2 riscada
     * 3 primo revelado 4 erro final */
    if (calm_no > 0) {
        if (i == ghost_x) return 3;
        if (mark_grid[i]) return 4;
        return 0;
    }
    if (mark_grid[i]) return 2;
    if (i == px) return 1;
    return 0;
}
static unsigned char card_color(int state)
{
#ifdef SG6
    if (state == 1) return 3;
    if (state == 2) return 2;
    if (state == 3) return 0;
    if (state == 4) return 2;
    return 1;
#elif defined(MONO)
    if (state == 1) return 0;
    if (state == 2) return 1;
    if (state == 3) return 0;
    if (state == 4) return 1;
    return 1;
#else
    if (state == 1) return 0;
    if (state == 2) return 3;
    if (state == 3) return 0;
    if (state == 4) return 3;
    return 1;
#endif
}
static unsigned char card_digit_color(int state)
{
#ifdef SG6
    if (state == 3) return 1;
    return 4;
#elif defined(MONO)
    if (state == 1) return 1;
    if (state == 3) return 1;
    return 0;
#else
    if (state == 1) return 1;
    if (state == 3) return 1;
    if (state == 2) return 1;
    if (state == 4) return 1;
    return 2;
#endif
}
static void draw_card(int i)
{
    int state, col, row, x, y, w, h;
    char buf[8];
    state = card_state(i);
    col = i;
    row = 0;
    if (col >= 2) { col -= 2; row = 1; }
    num_to_str(buf, opt_val[i]);
#ifdef SG6
    x = 4 + col * 30;
    y = 21 + row * 11;
    w = 26;
    h = 9;
    fillr(x, y, w, h, card_color(state));
    if (state == 1 || state == 3)
        fillr(x, y, w, 1, 1);
    mini_text(x + (w - slen(buf) * 4) / 2 + 1,
              y + 3, buf, card_digit_color(state));
    if (state == 2 || state == 4)
        mini_text(x + w - 5, y + 1, "X", 1);
#else
    x = 8 + col * 60;
    y = 88 + row * 32;
    w = 52;
    h = 28;
    fillr(x, y, w, h, card_color(state));
    if (state == 1 || state == 3) {
        fillr(x, y, w, 2, C_ACC);
        fillr(x, y + h - 2, w, 2, C_ACC);
    }
#ifdef MONO
    if (state == 0 || state == 2 || state == 4) {
        fillr(x, y, w, 2, C_TXT);
        fillr(x, y + h - 2, w, 2, C_TXT);
        fillr(x, y, 2, h, C_TXT);
        fillr(x + w - 2, y, 2, h, C_TXT);
    }
#endif
    draw_text_xy(x + (w - slen(buf) * 12) / 2 + 2,
                 y + 7, buf,
                 card_digit_color(state), 3);
    if (state == 2 || state == 4)
        draw_text_xy(x + w - 10, y + 3, "X",
                     card_digit_color(state), 2);
#endif
    card_prev_state[i] = state;
}
static int sel_count(void)
{
    int i, n;
    n = 0;
    for (i = 0; i < 4; i++) {
        if (mark_grid[i]) n++;
    }
    return n;
}
static int sb_shown;
static int info_key(void)
{
    int key;
    key = round_timer / 30;
    key += q_entry * 64;
    key += q_correct * 4096;
    key += prob_a * 65536;
    return key;
}
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "", prob_a);
    if (prob_op == 0) scat(buf, "+");
    else if (prob_op == 1) scat(buf, "-");
    else scat(buf, "X");
    pair(buf, "", prob_b);
    scat(buf, "=?");
    pair(buf, " T", round_timer / 30);
#ifdef SG6
    rect_el(0, 3, 64, 8, C_BG);
    mini_text((64 - slen(buf) * 4) / 2, 4, buf, C_ACC);
#else
    panel_line(1, buf, C_ACC);
#endif
    buf[0] = 0;
    pair(buf, "C", q_entry);
    scat(buf, "/20 PONTE");
    pair(buf, "", q_correct);
    scat(buf, "/10");
#ifdef SG6
    mini_text((64 - slen(buf) * 4) / 2, 8, buf, C_ACC);
#else
    panel_line(2, buf, C_ACC);
#endif
    sb_shown = info_key();
}
/* cena: penhascos, ponte de tabuas e o
 * monstro avancando a cada erro */
static void draw_scene(void)
{
    int i, mx;
#ifdef SG6
    rect_el(0, 11, 64, 10, C_BG);
    fillr(0, 16, 11, 5, 2);
    fillr(54, 16, 10, 5, 2);
    fillr(11, 20, 43, 1, 3);
    for (i = 0; i < q_correct; i++)
        fillr(50 - i * 4, 17, 3, 1, 1);
    /* aluno a esquerda */
    fillr(4, 13, 2, 2, 1);
    fillr(4, 15, 2, 1, 3);
    /* monstro */
    mx = 54 - q_correct * 4;
    fillr(mx, 12, 8, 4, 3);
    fillr(mx + 1, 11, 1, 1, 3);
    fillr(mx + 6, 11, 1, 1, 3);
    sg_plot_el(mx + 2, 13, 4);
    sg_plot_el(mx + 5, 13, 4);
    fillr(mx + 2, 15, 4, 1, 4);
#else
    rect(0, 48, 128, 38, C_BG);
    fillr(0, 64, 22, 22, C_GHOST);
    fillr(104, 64, 24, 22, C_GHOST);
    fillr(22, 82, 82, 4, C_TRAP);
    for (i = 0; i < q_correct; i++)
        fillr(96 - i * 8, 70, 7, 4, C_GOLD);
    /* aluno a esquerda */
    fillr(7, 52, 6, 6, C_SKIN);
    fillr(6, 58, 8, 6, C_MAN);
    /* monstro */
    mx = 104 - q_correct * 8;
    fillr(mx + 2, 48, 3, 5, C_TRAP);
    fillr(mx + 13, 48, 3, 5, C_TRAP);
    fillr(mx, 52, 18, 12, C_TRAP);
    fillr(mx + 3, 55, 3, 3, C_TXT);
    fillr(mx + 12, 55, 3, 3, C_TXT);
    fillr(mx + 4, 61, 10, 2, C_TXT);
#endif
    scene_key = q_correct;
}
static void draw_entities(void)
{
    int i, key;
    for (i = 0; i < 4; i++) {
        if (cards_force
            || card_prev_state[i] != card_state(i))
            draw_card(i);
    }
    cards_force = 0;
    if (scene_key != q_correct)
        draw_scene();
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    key = info_key();
    if (sb_shown != key)
        draw_info_lines();
}
static void draw_arena(void)
{
    int i;
    draw_scene();
    for (i = 0; i < 4; i++)
        draw_card(i);
    cards_force = 0;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    draw_info_lines();
#ifndef SG6
    panel_line(11, "MONSTER MATHS", C_TXT);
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
        panel_line(1, "COTA! PARABENS", C_ACC);
    else
        panel_line(1, "SEM VIDAS!", C_ACC);
    panel_line(2, "MONSTER MATHS", C_TXT);
    panel_line(3, "RODADAS", C_TXT);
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
    hung_no = sel_count();
    cursor_x = px;
    cursor_y = 0;
    gx = ghost_x;
    gy = opt_speed;
    ex = opt_speed;
    hp_no = round_timer / 30;
    ammo_no = matches_no;
    spells_no = hung_no;
    peeks_no = giz_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)px;
    inv_y[0] = (unsigned char)ghost_x;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)opt_speed;
    inv_y[1] = (unsigned char)giz_no;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)lives_no;
    inv_y[2] = (unsigned char)(round_timer / 30);
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)matches_no;
    inv_y[4] = (unsigned char)giz_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)opt_speed;
    inv_y[5] = (unsigned char)ghost_x;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)px;
    pat[7] = (unsigned char)ghost_x;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)giz_no;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
    sel_x = px;
    sel_y = ghost_x;
    time_left = round_timer;
    weight_no = matches_no;
    sel_no = opt_speed;
    slot_no = px;
    spar_x = ghost_x;
    spar_target = opt_speed;
    spar_state = hung_no;
    stock_no[0] = opt_speed;
    stock_no[1] = ghost_x;
    stock_no[2] = opt_val[ghost_x];
    slot_item[0] = ghost_x;
    slot_item[1] = opt_speed;
    slot_item[2] = px;
    slot_item[3] = giz_no;
    q_pic = opt_speed;
    bee_x = ghost_x;
    layout_no = opt_speed;
    dir_no = opt_speed;
}
static void setup_problem(void)
{
    int i, j, idx, val, dup, off;
    static const int offs[8] = {1, -1, 10, -10, 2, -2, 5, -5};
    if (opt_speed == 0) {
        round_timer = 600;
        prob_op = 0;
        prob_a = 10 + rnd(50);
        prob_b = 10 + rnd(50);
    } else if (opt_speed == 2) {
        round_timer = 360;
        prob_op = rnd(3);
        if (prob_op == 0) {
            prob_a = 47 + rnd(153);
            prob_b = 47 + rnd(153);
        } else if (prob_op == 1) {
            prob_a = 80 + rnd(220);
            prob_b = 30 + rnd(prob_a - 40);
        } else {
            prob_a = 6 + rnd(14);
            prob_b = 4 + rnd(9);
        }
    } else {
        round_timer = 450;
        prob_op = rnd(3);
        if (prob_op == 0) {
            prob_a = 15 + rnd(85);
            prob_b = 15 + rnd(85);
        } else if (prob_op == 1) {
            prob_a = 30 + rnd(70);
            prob_b = 10 + rnd(prob_a - 9);
        } else {
            prob_a = 3 + rnd(10);
            prob_b = 3 + rnd(7);
        }
    }
    if (prob_op == 0) prob_ans = prob_a + prob_b;
    else if (prob_op == 1) prob_ans = prob_a - prob_b;
    else prob_ans = prob_a * prob_b;
    limit_no = round_timer / 30;
    for (i = 0; i < 108; i++) mark_grid[i] = 0;
    idx = rnd(4);
    ghost_x = idx;
    ghost_y = opt_speed;
    off = rnd(8);
    for (i = 0; i < 4; i++) {
        if (i == idx) {
            opt_val[i] = prob_ans;
        } else {
            val = prob_ans + 1;
            for (j = 0; j < 8; j++) {
                val = prob_ans + offs[(off + j) & 7];
                if (val < 1) val = prob_ans + 3 + j;
                dup = 0;
                {
                    int k, tmp;
                    for (k = 0; k < i; k++) {
                        tmp = opt_val[k];
                        if (tmp == val) dup = 1;
                    }
                }
                if (val == prob_ans) dup = 1;
                if (!dup) break;
            }
            opt_val[i] = val;
        }
    }
    px = 0;
    py = 0;
    hung_no = 0;
    calm_no = 0;
    sb_shown = -1;
    cards_force = 1;
    act_cool = 0;
    move_cool = 0;
    sync_pat();
    hud_dirty = 1;
}
static void setup_round(void)
{
    pat[11]++;
    year_no++;
    q_entry = 1;
    q_correct = 0;
    giz_no = 0;
    boom_left = 0;
    ghost_tick = 0;
    scene_key = -1;
    setup_problem();
    set_msg("ACERTE AS CONTAS!");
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
    hung_no = 0;
    weight_no = 0;
    q_off = -1;
    spar_x = 0;
    spar_target = 0;
    spar_state = 0;
    spar_timer = 0;
    cursor_x = 0;
    cursor_y = 0;
    pcursor_x = 0;
    pcursor_y = 0;
    setup_round();
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 20;
    sync_score();
    game_state = 2;
    draw_field();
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
static void win_round(const char *msg)
{
    matches_no++;
    done_no++;
    pat[15] = 2;
    last_result = 1;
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
        q_entry++;
        setup_problem();
        phase_no = 0;
        view_left = 10;
        draw_field();
    } else {
        setup_round();
        phase_no = 0;
        view_left = 20;
        draw_field();
    }
}
static void boom_at(int x, int y, int left)
{
    boom_x = x;
    boom_y = y;
    boom_left = left;
}
static void next_or_win(void)
{
    if (q_entry >= 20) {
        calm_no = 1;
        pat[15] = 2;
        win_round("PONTE INCOMPLETA!");
    } else {
        end_round_pending(4);
        view_left = 12;
    }
}
static void choose_card(void)
{
    if (phase_no != 1) return;
    if (mark_grid[px]) {
        set_msg("CARTA RISCADA!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    if (px == ghost_x) {
        total_pts += 50 + opt_speed * 25
            + round_timer / 30;
        ore_no++;
        pat[15] = 1;
        last_result = 1;
        set_msg("CERTO!");
        sfx_ok();
        sync_score();
        sync_pat();
        hud_dirty = 1;
        next_or_win();
        return;
    }
    mark_grid[px] = 1;
    q_correct++;
    giz_no = q_correct;
    ore_price++;
    pat[15] = 8;
    sfx_bad();
    if (q_correct >= 10) {
        calm_no = 1;
        boom_at(px, 0, 40);
        lose_life("MONSTRO CRUZOU!", 8);
    } else {
        set_msg("ERRO! PONTE +1");
    }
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
                px--;
                if (px < 0) px = 3;
                move_cool = 5;
                sync_pat();
                hud_dirty = 1;
            } else if (input & MOVE_RIGHT) {
                px++;
                if (px > 3) px = 0;
                move_cool = 5;
                sync_pat();
                hud_dirty = 1;
            } else if (input & MOVE_UP) {
                px -= 2;
                if (px < 0) px += 4;
                move_cool = 5;
                sync_pat();
                hud_dirty = 1;
            } else if (input & MOVE_DOWN) {
                px += 2;
                if (px > 3) px -= 4;
                move_cool = 5;
                sync_pat();
                hud_dirty = 1;
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire) {
            if (!fire_prev) choose_card();
        }
        fire_prev = fire;
        if (ev_char == '[') choose_card();
        if (phase_no == 1) {
            if (round_timer > 0) round_timer--;
            if (round_timer == 150) {
                set_msg("TEMPO ACABANDO!");
                sfx_bad();
            }
            if (round_timer == 0) {
                q_correct++;
                giz_no = q_correct;
                ore_price++;
                pat[15] = 9;
                sfx_bad();
                if (q_correct >= 10) {
                    calm_no = 1;
                    boom_at(px, 0, 40);
                    lose_life("MONSTRO CRUZOU!", 9);
                } else {
                    set_msg("TEMPO! PONTE +1");
                    next_or_win();
                }
            }
            sync_pat();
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
    panel_line(0, "MONSTER", C_ACC);
    panel_line(1, "MATHS", C_TXT);
    panel_line(2, "20 CONTAS", C_ACC);
    panel_line(3, "10 ERROS E O", C_TXT);
    panel_line(4, "MONSTRO CRUZA", C_ACC);
    panel_line(5, "O/P A/Z M", C_TXT);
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
    panel_line(1, "ESCOLHA A", C_TXT);
    panel_line(2, "RESPOSTA CERTA", C_ACC);
    panel_line(3, "ERRO COLOCA", C_TXT);
    panel_line(4, "TABUA NA PONTE", C_ACC);
    panel_line(5, "10 TABUAS E O", C_TXT);
    panel_line(6, "MONSTRO CRUZA", C_ACC);
    panel_line(7, "ACERTE AS 20", C_TXT);
    panel_line(8, "CONTAS DA RODADA", C_ACC);
    panel_line(9, "COTA 2 OU 3", C_TXT);
    panel_line(10, "RODADAS", C_ACC);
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
    round_no = 32101;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 0; opt_lives = 1;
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
