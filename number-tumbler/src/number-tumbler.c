/* NUMBER TUMBLER ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Shroud nao tem edicao
 * ZX81/TS1000 confirmada nas
 * buscas: e conto dos Grimm,
 * sem jogo ZX81 localizado
 * com esse titulo.
 * Substituto: Number Tumbler,
 * de Mark Burke, type-in ZX81
 * em ZX Computing, abril/maio
 * de 1983, p. 108. Descricao
 * publica da revista: "your
 * number's up" (seu numero
 * chegou). Slug number-tumbler
 * livre no catalogo, no repo
 * e nas sequencias (conferido
 * antes de fixar); pasta
 * renomeada de the-shroud/.
 * Sem ROM/codigo/arte/listagem
 * copiados; mecanica recriada
 * do titulo e da descricao
 * publica, adaptacoes
 * declaradas: digitos caem
 * girando em 12 calhas; o
 * balde apanha, na ordem, os
 * 3 digitos do numero-alvo
 * (o digito certo vem em
 * vermelho e so um cai por
 * vez); certo vale 50, numero
 * completo 150; digito errado
 * apanhado tira 30 e atordoa
 * o balde; digito certo no
 * chao custa uma vida (3);
 * fogo vira o balde e deixa
 * os digitos passarem; cota
 * 6 ou 10 numeros, bonus de
 * 100 por vida e o tempo
 * restante ao fechar a cota;
 * nivel muda queda, ritmo de
 * surgimento e tempo
 * (150/120/90s).
 * A nivel, B cota, ESPACO
 * pausa (R recomeca, T
 * titulo), H ajuda. Teclado
 * O/P move o balde, M vira o
 * balde; Q inerte no teclado
 * (baixo do joystick 1).
 * Joystick 1 esquerda/direita
 * move, fogo vira o balde.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 210, ZX 81. Modo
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
#else
/* CG6: fundo verde, texto
 * e balde amarelos, calha
 * azul, digito certo e
 * erros vermelhos */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     1
#define C_DOT     2
#define C_EYE     1
#define C_SUIT    2
#define C_PACK    3
#define C_SKIN    0
#define C_BEAM    3
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  1
#define C_PAREDE    2
#define C_FRIGHT  1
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
    ld      (hl), 0x00  /* fundo verde CG6 */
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
static int act_cool;
unsigned char pat[16];
unsigned char inv_on[345];
unsigned char inv_x[20];
unsigned char inv_y[20];
unsigned char inv_ch[345];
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

/* 12 calhas (lane 0..11 nas
 * colunas cx 2..13), digitos
 * caem das linhas cy 1..8, o
 * balde fica em cy 9 e o chao
 * em cy 10.
 * pat[0]=calha do balde
 * pat[1]=indice do digito
 *        pedido (0..2)
 * pat[2]=subsegundo do tempo
 * pat[3]=digitos caindo
 * pat[4]=baixo do joystick
 * pat[5]=flash pos-vida
 * pat[6]=digitos certos
 *        perdidos no chao
 * pat[7]=vezes que virou
 *        o balde (fogo)
 * pat[8]=balde desenhado
 * pat[9]=espera p/ surgir
 * pat[10..12]=numero-alvo
 * pat[13]=espera da queda
 * pat[14]=balde atordoado
 * pat[15]=balde virado
 * inv_x/inv_y/inv_ch: calha,
 * linha e digito de cada
 * digito caindo (ate 5);
 * fish_dir: 1=caindo;
 * stun_no: fase do giro.
 * matches=numeros nsym=cota
 * done=digitos certos
 * peeks=digitos errados
 * turns=movimentos do balde
 * time=segundos restantes
 * phase 1 jogo 2 fim */
#define LANES 12
#define MAXFALL 5
static int lvl_fall(void)
{
    if (opt_speed == 0) return 16;
    if (opt_speed == 2) return 9;
    return 12;
}
static int lvl_spawn(void)
{
    if (opt_speed == 0) return 34;
    if (opt_speed == 2) return 22;
    return 28;
}
static int lvl_time(void)
{
    if (opt_speed == 0) return 150;
    if (opt_speed == 2) return 90;
    return 120;
}
#ifdef SG6
/* digitos 3x3 em blocos: a fonte
 * 3x5 amostrada virava bloco
 * cheio nos digitos */
static const unsigned char sg_dig[30] = {
    7,5,7, 2,6,2, 6,2,7, 6,3,6, 5,7,1,
    7,6,3, 6,7,7, 7,1,1, 7,7,7, 7,7,3
};
static void sg_digit(int x, int y, int d,
                     unsigned char c)
{
    int r, col, bits;
    for (r = 0; r < 3; r++) {
        bits = sg_dig[d * 3 + r];
        for (col = 0; col < 3; col++)
            if (bits & (4 >> col))
                sg_plot_el(x + col, y + r, c);
    }
}
#endif
static int needed_digit(void)
{
    int idx, d;
    idx = pat[1];
    d = pat[10 + idx];
    return d;
}
static int fall_at(int lane, int row)
{
    int i, alive, lx, ly;
    for (i = 0; i < MAXFALL; i++) {
        alive = fish_dir[i];
        if (alive) {
            lx = inv_x[i];
            ly = inv_y[i];
            if (lx == lane && ly == row)
                return i;
        }
    }
    return -1;
}
static int needed_falling(void)
{
    int i, alive, d, need;
    need = needed_digit();
    for (i = 0; i < MAXFALL; i++) {
        alive = fish_dir[i];
        if (alive) {
            d = inv_ch[i];
            if (d == need)
                return 1;
        }
    }
    return 0;
}
static void draw_cell(int cx, int cy)
{
    int x, y, lane, fi, d, need, phase;
    char dig[2];
    x = GX(cx); y = GY(cy);
    fillr(x, y, GW, GH, C_BG);
    if (cy == 0) {
        /* trilho e funis das calhas */
#ifdef SG6
        fillr(x, y + 2, GW, 1, C_SUIT);
        if (cx >= 2 && cx <= 13)
            fillr(x + 1, y, 2, 2, C_ACC);
#else
        fillr(x, y + 9, GW, 3, C_SUIT);
        if (cx >= 2 && cx <= 13) {
            fillr(x + 1, y, 6, 3, C_ACC);
            fillr(x + 2, y + 3, 4, 3, C_ACC);
            fillr(x + 3, y + 6, 2, 3, C_ACC);
        }
#endif
        return;
    }
    if (cy == 10) {
        /* chao */
#ifdef SG6
        fillr(x, y, GW, 1, C_SUIT);
        if ((cx & 1) == 0)
            fillr(x + 1, y + 1, 2, 1, C_GHOST);
#else
        fillr(x, y, GW, 3, C_SUIT);
        if ((cx & 1) == 0)
            fillr(x + 1, y + 5, 6, 2, C_SUIT);
#endif
        return;
    }
    if (cx < 2 || cx > 13) {
        /* parede lateral */
#ifdef SG6
        fillr(x + 1, y, 2, 3, C_SUIT);
#else
        fillr(x, y, GW, GH, C_SUIT);
        fillr(x, y + 3, GW, 1, C_BG);
        fillr(x, y + 7, GW, 1, C_BG);
        if ((cx + cy) & 1)
            fillr(x + 3, y, 1, 3, C_BG);
        else
            fillr(x + 5, y + 4, 1, 3, C_BG);
#endif
        return;
    }
    lane = cx - 2;
    /* faixa da calha */
#ifdef SG6
    if ((lane & 1) == 0 && (cy & 1) == 0)
        fillr(x + 1, y + 1, 2, 1, C_GHOST);
#else
    if ((lane & 1) == 0)
        fillr(x + 3, y + 5, 2, 2, C_SUIT);
#endif
    if (cy == 9) {
        if (lane == pat[0]) {
            /* o balde (virado = boca
             * para baixo, em vermelho) */
#ifdef SG6
            if (pat[15] > 0) {
                fillr(x, y, 4, 1, C_ACC);
                fillr(x + 1, y + 1, 2, 2, C_ACC);
            } else {
                fillr(x, y, 1, 3, C_TXT);
                fillr(x + 3, y, 1, 3, C_TXT);
                fillr(x, y + 2, 4, 1, C_TXT);
            }
#else
            if (pat[15] > 0) {
                fillr(x, y + 1, 8, 3, C_ACC);
                fillr(x + 1, y + 4, 6, 4, C_ACC);
                fillr(x + 2, y + 8, 4, 3, C_ACC);
            } else {
                fillr(x, y + 1, 2, 8, C_TXT);
                fillr(x + 6, y + 1, 2, 8, C_TXT);
                fillr(x, y + 8, 8, 3, C_TXT);
                fillr(x + 2, y + 4, 4, 2, C_ACC);
            }
            if (pat[14] > 0 && (frame_no & 4))
                fillr(x + 3, y, 2, 2, C_ACC);
#endif
        } else {
#ifdef SG6
            fillr(x, y + 2, GW, 1, C_SUIT);
#else
            fillr(x, y + 10, GW, 2, C_SUIT);
#endif
        }
        return;
    }
    fi = fall_at(lane, cy);
    if (fi >= 0) {
        d = inv_ch[fi];
        need = needed_digit();
        phase = stun_no[fi];
        dig[0] = (char)('0' + d);
        dig[1] = 0;
#ifdef SG6
        /* cor por byte: so o digito
         * aceso sobre fundo preto */
        fillr(x, y, GW, GH, C_BG);
        sg_digit(x, y, d,
                 d == need ? C_ACC : C_TXT);
#else
        /* placa do digito: vermelha
         * se e o pedido, azul senao */
        fillr(x, y, GW, GH,
              d == need ? C_ACC : C_SUIT);
#ifdef MONO
        draw_text_xy(x + 1, y + 1, dig, C_BG, 2);
#else
        draw_text_xy(x + 1, y + 1, dig, C_TXT, 2);
#endif
        /* ponto do giro no canto */
        phase = phase & 3;
        if (phase == 0)
            fillr(x, y, 2, 2, C_TXT);
        else if (phase == 1)
            fillr(x + 6, y, 2, 2, C_TXT);
        else if (phase == 2)
            fillr(x + 6, y + 10, 2, 2, C_TXT);
        else
            fillr(x, y + 10, 2, 2, C_TXT);
#endif
    }
}
static void redraw_lane_row(int lane, int row)
{
    draw_cell(lane + 2, row);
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
    int i, d;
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
    scat(buf, " A");
    for (i = 0; i < 3; i++) {
        int n;
        d = pat[10 + i];
        n = slen(buf);
        buf[n] = (char)('0' + d);
        buf[n + 1] = 0;
    }
    scat(buf, ">");
    {
        int n;
        d = needed_digit();
        n = slen(buf);
        buf[n] = (char)('0' + d);
        buf[n + 1] = 0;
    }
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
static void draw_board(void)
{
    int i, j;
    for (j = 1; j < 10; j++)
        for (i = 2; i < 14; i++)
            draw_cell(i, j);
    hud_dirty = 1;
}
static void draw_field(void)
{
    int i, j;
    clear_screen();
    for (j = 0; j < 11; j++)
        for (i = 0; i < 16; i++)
            draw_cell(i, j);
    pat[8] = pat[0];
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
        panel_line(1, "JOGO VENCIDO!", C_ACC);
    else
        panel_line(1, "FIM DE JOGO", C_ACC);
    panel_line(2, "NUMBER TUMBLER", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "NUMEROS ", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
        buf[0] = 0; pair(buf, "DIGITOS ", done_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "ERROS ", peeks_no);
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
static void clear_falling(void)
{
    int i;
    for (i = 0; i < MAXFALL; i++)
        fish_dir[i] = 0;
    pat[3] = 0;
}
static void new_target(void)
{
    pat[10] = (unsigned char)(1 + rnd(9));
    pat[11] = (unsigned char)rnd(10);
    pat[12] = (unsigned char)rnd(10);
    pat[1] = 0;
}
static void lose_life(const char *msg)
{
    if (phase_no != 1) return;
    lives_no--;
    pat[6]++;
    sfx_bad();
    clear_falling();
    if (lives_no <= 0) {
        last_result = 0;
        phase_no = 2;
        view_left = 60;
        set_msg(msg);
        draw_board();
    } else {
        pat[5] = 60;
        pat[9] = 40;
        pat[13] = 0;
        move_cool = 6;
        fire_prev = 1;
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
    nsym_no = opt_lives ? 6 : 10;
    done_no = 0; peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    lives_no = 3;
    total_pts = 0;
    pat[0] = 5;
    cursor_x = 5; cursor_y = 9;
    pcursor_x = 5; pcursor_y = 9;
    last_result = 0; end_reason = 0;
    act_cool = 0; move_cool = 6;
    level_no = opt_speed;
    clear_falling();
    new_target();
    pat[9] = 10;
    time_left = lvl_time();
    phase_no = 1;
    fire_prev = 1;
    sync_score();
    game_state = 2;
    set_msg("APANHE O DIGITO");
    draw_field();
}
static void complete_number(void)
{
    matches_no++;
    total_pts += 150;
    sync_score();
    sfx_flag();
    clear_falling();
    if (matches_no >= nsym_no) {
        total_pts += lives_no * 100 + time_left;
        sync_score();
        last_result = 1;
        phase_no = 2;
        view_left = 60;
        set_msg("NUMERO! COTA FEITA");
        draw_board();
    } else {
        new_target();
        pat[9] = 20;
        draw_board();
        set_msg("NUMERO COMPLETO!");
    }
    hud_dirty = 1;
}
static void catch_digit(int d)
{
    int need;
    need = needed_digit();
    if (d == need) {
        done_no++;
        total_pts += 50;
        sync_score();
        sfx_flag();
        pat[1]++;
        if (pat[1] >= 3) {
            complete_number();
            return;
        }
        set_msg("DIGITO CERTO +50");
    } else {
        peeks_no++;
        total_pts -= 30;
        if (total_pts < 0) total_pts = 0;
        sync_score();
        pat[14] = 18;
        sfx_bad();
        set_msg("ERRADO! -30");
    }
    hud_dirty = 1;
}
static void spawn_digit(void)
{
    int i, slot, lane, d, tries;
    slot = -1;
    for (i = 0; i < MAXFALL; i++) {
        if (!fish_dir[i]) {
            slot = i;
            break;
        }
    }
    if (slot < 0) return;
    lane = -1;
    for (tries = 0; tries < 20; tries++) {
        lane = rnd(LANES);
        if (fall_at(lane, 1) < 0)
            break;
        lane = -1;
    }
    if (lane < 0) return;
    /* so um digito certo cai por
     * vez: metade dos surgimentos
     * tenta ser o certo */
    if (!needed_falling() && rnd(2) == 0)
        d = needed_digit();
    else {
        d = rnd(10);
        if (d == needed_digit() && needed_falling())
            d = (d + 1) % 10;
    }
    inv_x[slot] = (unsigned char)lane;
    inv_y[slot] = 1;
    inv_ch[slot] = (unsigned char)d;
    fish_dir[slot] = 1;
    stun_no[slot] = 0;
    pat[3]++;
    redraw_lane_row(lane, 1);
}
static void fall_step(void)
{
    int i, alive, lane, row, d;
    for (i = 0; i < MAXFALL; i++) {
        alive = fish_dir[i];
        if (!alive) continue;
        lane = inv_x[i];
        row = inv_y[i];
        d = inv_ch[i];
        stun_no[i]++;
        if (row >= 8) {
            fish_dir[i] = 0;
            pat[3]--;
            redraw_lane_row(lane, row);
            if (lane == pat[0] && pat[15] == 0) {
                catch_digit(d);
                if (phase_no != 1)
                    return;
                if (pat[3] == 0 && pat[9] > 20)
                    return;
            } else if (d == needed_digit()) {
                lose_life("CERTO NO CHAO!");
                return;
            }
        } else {
            inv_y[i] = (unsigned char)(row + 1);
            redraw_lane_row(lane, row + 1);
            redraw_lane_row(lane, row);
        }
    }
}
static void play_frame(int input)
{
    int fire, ox, nx;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            finish_game(last_result);
            return;
        }
    } else if (phase_no == 1) {
        if (pat[5] > 0) pat[5]--;
        if (pat[14] > 0) pat[14]--;
        if (pat[15] > 0) {
            pat[15]--;
            if (pat[15] == 0)
                redraw_lane_row(pat[0], 9);
        }
        pat[2]++;
        if (pat[2] >= 30) {
            pat[2] = 0;
            time_left--;
            hud_dirty = 1;
            if (time_left <= 0) {
                time_left = 0;
                last_result = 0;
                phase_no = 2;
                view_left = 60;
                set_msg("SEM TEMPO!");
                if (msg_tick > 0) msg_tick--;
                if (hud_dirty) draw_hud();
                return;
            }
        }
        if (move_cool > 0) move_cool--;
        if (move_cool == 0 && pat[14] == 0) {
            ox = pat[0];
            nx = ox;
            if (input & MOVE_LEFT)
                nx--;
            else if (input & MOVE_RIGHT)
                nx++;
            if (nx < 0) nx = 0;
            if (nx > LANES - 1) nx = LANES - 1;
            if (nx != ox) {
                move_cool = 2;
                pat[0] = (unsigned char)nx;
                cursor_x = nx;
                turns_no++;
                redraw_lane_row(nx, 9);
                redraw_lane_row(ox, 9);
                pat[8] = pat[0];
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev && pat[15] == 0
            && pat[14] == 0) {
            pat[15] = 25;
            pat[7]++;
            sfx_ok();
            redraw_lane_row(pat[0], 9);
            set_msg("BALDE VIRADO");
            hud_dirty = 1;
        }
        fire_prev = fire;
        if (phase_no == 1) {
            if (pat[9] > 0)
                pat[9]--;
            else {
                pat[9] = (unsigned char)lvl_spawn();
                spawn_digit();
            }
            act_cool++;
            if (act_cool >= lvl_fall()) {
                act_cool = 0;
                fall_step();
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
    panel_line(5, buf, C_TXT);
    buf[0] = 0; scat(buf, "B COTA ");
    scat(buf, opt_lives ? "6" : "10");
    panel_line(6, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "NUMBER TUMBLER", C_ACC);
    panel_line(1, "DIGITOS CAINDO", C_TXT);
    panel_line(2, "MONTE O NUMERO", C_TXT);
    panel_line(3, "VERMELHO CERTO", C_TXT);
    panel_line(4, "H AJUDA", C_TXT);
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
    panel_line(1, "O P MOVE BALDE", C_TXT);
    panel_line(2, "M VIRA O BALDE", C_ACC);
    panel_line(3, "DIGITO PASSA", C_TXT);
    panel_line(4, "CERTO VALE 50", C_TXT);
    panel_line(5, "NUMERO VALE 150", C_ACC);
    panel_line(6, "ERRADO TIRA 30", C_TXT);
    panel_line(7, "E ATORDOA", C_TXT);
    panel_line(8, "CERTO NO CHAO", C_ACC);
    panel_line(9, "CUSTA UMA VIDA", C_TXT);
    panel_line(10, "JOY MOVE FOGO", C_TXT);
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
    round_no = 21003;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 5; cursor_y = 9;
    pcursor_x = 5; pcursor_y = 9;
    lives_no = 3; nsym_no = 6;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 120; view_left = 0;
    
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("APANHE O DIGITO");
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
