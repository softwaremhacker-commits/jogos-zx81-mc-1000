/* CONSTELLATIONS ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Oak and the Reed nao tem
 * edicao ZX81/TS1000 confirmada
 * nas buscas: e a fabula de
 * Esopo, sem jogo ZX81
 * localizado com esse titulo.
 * Substituto: Constellations,
 * de Zoe O'Sullivan, type-in
 * ZX81 16K em Sinclair
 * Programs, novembro de 1983,
 * p. 24 (secao ZX-81; programa
 * educacional que mostra uma
 * de seis constelacoes).
 * Slug constellations livre no
 * catalogo, no repo e nas
 * sequencias (conferido antes
 * de fixar, variantes com/sem
 * hifen e a fonte revista+
 * edicao+pagina); pasta
 * renomeada de
 * the-oak-and-the-reed/.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo/descricao
 * publica, adaptacoes
 * declaradas: o mapa de
 * estrelas de uma das seis
 * constelacoes do original
 * (Arado, Cassiopeia, Ursa
 * Menor, Cefeu, Boieiro, Leao)
 * aparece e o jogador escolhe
 * o nome certo entre 4
 * cartoes com O/P/A/Z ou
 * joystick (Q inerte no
 * teclado, e o baixo do
 * joystick 1) e M/fogo
 * responde. Acerto vale 25 +
 * tempo restante + sequencia;
 * erro tira o cartao, zera a
 * sequencia e custa 5 de
 * tempo; tempo zerado custa
 * uma das 3 vidas. Na metade
 * da cota o tempo drena mais
 * rapido. Bonus de 100 por
 * vida e 10 por sequencia.
 * A nivel, B cota, ESPACO
 * pausa (R recomeca, T
 * titulo), H ajuda. Quem
 * comeca escolhe o controle;
 * nao misture. Textos pt-BR
 * sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 228, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6
 * (ceu azul, estrelas e texto
 * amarelos, cartoes verdes,
 * cursor vermelho), RG6
 * -DMONO (preto sobre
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
/* CG6: ceu azul, chao e
 * textos amarelos, ladrao e
 * ninho vermelhos, urubus e
 * cactos verdes */
#define C_BG      2
#define C_FIELD   2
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


static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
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
         * Z desce, M vira (seguradas). Q nao e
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
#define SKY_X 2
#define SKY_Y 4
#define SKY_W 60
#define SKY_H 12
#define CARD_Y(i) (17 + (i) * 5)
#define CARD_H 5
#define MSG_Y 38
#else
#define SKY_X 4
#define SKY_Y 32
#define SKY_W 120
#define SKY_H 48
#define CARD_Y(i) (84 + (i) * 20)
#define CARD_H 18
#define MSG_Y 164
#endif
/* pat[0]=cartao sob o cursor (0..3)
 * pat[2]=metade da cota (drena
 *   mais rapido)
 * pat[3]=cota (8/12)
 * pat[4]=baixo do joystick
 * pat[5]=sequencia de acertos
 * pat[6]=constelacao mostrada
 * pat[7]=cartao correto
 * pat[8]=cursor desenhado
 * pat[9]=constelacao anterior
 * pat[10]=ceu visivel
 * pat[11]=estrelas desenhadas
 * pat[12]=vidas perdidas
 * pat[13]=perguntas feitas
 * pat[14]=tempo restante
 * pat[15]=erros na pergunta
 * sel_on=ceu visivel, sel_x=
 *   acertos, sel_y=perdas
 * inv[0..3]=cartoes: on=ativo,
 *   x=constelacao do cartao
 * stun_no[0]=contador do dreno
 * matches=acertos, nsym=cota
 * peeks=erros, turns=respostas
 * time_left=tempo
 * phase 0 prepare 1 jogo 2 fim */
unsigned char grid[144];
#ifdef MONO
#define C_SKY    C_WIN
#define C_STAR   C_TXT
#define C_CARD   C_WIN
#define C_CURSOR C_TXT
#define C_OFF    C_TXT
#elif defined(SG6)
#define C_SKY    4
#define C_STAR   C_TXT
#define C_CARD   4
#define C_CURSOR C_ACC
#define C_OFF    C_FOG
#else
#define C_SKY    C_BG
#define C_STAR   C_TXT
#define C_CARD   C_BORDER
#define C_CURSOR C_ACC
#define C_OFF    C_BG
#endif
static const char *star_names[6] = {
    "ARADO", "CASSIOPEIA", "URSA MENOR",
    "CEFEU", "BOIEIRO", "LEAO"
};
/* estrelas em grade 24x12 (x,y),
 * desenho nosso das formas
 * classicas das seis do original */
static const unsigned char star_xy[6][14] = {
    {2,8, 6,7, 10,7, 14,6, 17,3, 21,3, 21,7},
    {2,3, 6,7, 11,4, 16,8, 21,4, 21,4, 21,4},
    {2,9, 6,8, 10,7, 14,6, 17,4, 21,4, 21,8},
    {4,9, 8,5, 12,8, 16,4, 20,7, 12,2, 12,2},
    {12,2, 9,5, 15,5, 10,8, 14,8, 12,10, 6,9},
    {4,4, 7,2, 10,4, 9,7, 13,8, 17,9, 21,9}
};
static const unsigned char star_n[6] = {7,5,7,6,7,7};
static int star_px(int gx)
{
#ifdef SG6
    return SKY_X + gx * 2 + 1;
#else
    return SKY_X + gx * 5 + 2;
#endif
}
static int star_py(int gy)
{
#ifdef SG6
    return SKY_Y + gy;
#else
    return SKY_Y + gy * 4 + 2;
#endif
}
static void draw_star(int gx, int gy, int big)
{
    int x, y;
    x = star_px(gx); y = star_py(gy);
#ifdef SG6
    fillr(x, y, 1, 1, C_STAR);
    (void)big;
#else
    fillr(x, y, 1, 1, C_STAR);
    if (big) {
        fillr(x - 2, y, 5, 1, C_STAR);
        fillr(x, y - 2, 1, 5, C_STAR);
    }
#endif
}
static void draw_link(int a, int b)
{
    int i, steps, x0, y0, x1, y1, x, y, c;
    c = pat[6];
    x0 = star_xy[c][a * 2];
    y0 = star_xy[c][a * 2 + 1];
    x1 = star_xy[c][b * 2];
    y1 = star_xy[c][b * 2 + 1];
    steps = x1 - x0;
    if (steps < 0) steps = -steps;
    i = y1 - y0;
    if (i < 0) i = -i;
    if (i > steps) steps = i;
    if (steps < 2) return;
    for (i = 1; i < steps; i++) {
#ifdef SG6
        if (i & 1) continue;
#endif
        x = x0 + (x1 - x0) * i / steps;
        y = y0 + (y1 - y0) * i / steps;
        draw_star(x, y, 0);
    }
}
static void draw_sky(void)
{
    int i, n, gx, gy;
    fillr(SKY_X - 2, SKY_Y - 1, SKY_W + 4,
          SKY_H + 2, C_SKY);
    for (i = 0; i < 28; i++) {
        gx = (i * 7 + 3) % 24;
        gy = (i * 5 + 1) % 12;
        draw_star(gx, gy, 0);
    }
    n = star_n[pat[6]];
    pat[11] = (unsigned char)n;
    for (i = 0; i + 1 < n; i++)
        draw_link(i, i + 1);
    if (pat[6] == 0 || pat[6] == 2)
        draw_link(3, 6);
    if (pat[6] == 3)
        draw_link(4, 5);
    for (i = 0; i < n; i++) {
        gx = star_xy[pat[6]][i * 2];
        gy = star_xy[pat[6]][i * 2 + 1];
        draw_star(gx, gy, 1);
    }
    pat[10] = 1;
    sel_on = 1;
}
static void draw_card(int i)
{
    int y, w, x;
    const char *name;
    unsigned char bg, fg;
    y = CARD_Y(i);
    name = star_names[inv_x[i]];
    if (!inv_on[i]) {
        bg = C_OFF; fg = C_SKY;
#ifdef MONO
        fg = C_WIN;
#endif
    } else if (i == pat[0]) {
        bg = C_CURSOR; fg = C_STAR;
#ifdef MONO
        bg = C_TXT; fg = C_WIN;
#endif
    } else {
        bg = C_CARD; fg = C_STAR;
#ifdef MONO
        fg = C_TXT;
#endif
    }
#ifdef SG6
    /* cor SG6 e por byte: cursor
     * e o nome em vermelho */
    fillr(2, y, 60, CARD_H, 4);
    if (inv_on[i] && i == pat[0])
        fg = C_CURSOR;
    else if (inv_on[i])
        fg = C_STAR;
    else
        fg = C_FOG;
    w = slen(name) * 4;
    x = (64 - w) / 2;
    mini_text(x, y + 1, name, fg);
    if (!inv_on[i])
        mini_text(56, y + 1, "X", fg);
#else
    fillr(4, y, 120, CARD_H, bg);
#ifdef MONO
    if (inv_on[i] && i != pat[0]) {
        fillr(4, y, 120, 1, C_TXT);
        fillr(4, y + CARD_H - 1, 120, 1, C_TXT);
    }
#endif
    w = slen(name) * 8;
    x = (128 - w) / 2;
    draw_text_xy(x, y + 4, name, fg, 2);
    if (!inv_on[i])
        draw_text_xy(112, y + 4, "X", fg, 2);
#endif
}
static void draw_cards(void)
{
    int i;
    for (i = 0; i < 4; i++)
        draw_card(i);
    pat[8] = pat[0];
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
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " T", pat[14]);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        text_at(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "V", lives_no);
    pair(buf, " S", pat[5]);
    pair(buf, " E", peeks_no);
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
    clear_screen();
    draw_sky();
    draw_cards();
    hud_force = 1;
    draw_hud();
}
static void draw_arena(void)
{
    draw_sky();
    draw_cards();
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
        panel_line(1, "CEU DOMINADO!", C_ACC);
    else
        panel_line(1, "NUVENS FECHARAM", C_ACC);
    panel_line(3, "CONSTELLATIONS", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "ACERTOS ", matches_no);
        pair(buf, "/", nsym_no);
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
static int tempo_inicial(void)
{
    if (opt_speed == 0) return 40;
    if (opt_speed == 2) return 20;
    return 30;
}
static int drain_frames(void)
{
    int f;
    if (opt_speed == 0) f = 16;
    else if (opt_speed == 2) f = 9;
    else f = 12;
    if (pat[2]) f -= 3;
    if (f < 5) f = 5;
    return f;
}
static void setup_question(void)
{
    int i, j, c, pos, cand, used;
    c = rnd(6);
    if (c == pat[9]) c = (c + 1 + rnd(5)) % 6;
    pat[9] = (unsigned char)c;
    pat[6] = (unsigned char)c;
    pos = rnd(4);
    pat[7] = (unsigned char)pos;
    for (i = 0; i < 4; i++) {
        inv_on[i] = 1;
        inv_y[i] = 0;
        if (i == pos) {
            inv_x[i] = (unsigned char)c;
        } else {
            cand = rnd(6);
            for (j = 0; j < 12; j++) {
                used = 0;
                if (cand == c) used = 1;
                if (i > 0 && pos != 0
                    && inv_x[0] == cand) used = 1;
                if (i > 1 && pos != 1
                    && inv_x[1] == cand) used = 1;
                if (i > 2 && pos != 2
                    && inv_x[2] == cand) used = 1;
                if (!used) break;
                cand = (cand + 1) % 6;
            }
            inv_x[i] = (unsigned char)cand;
        }
    }
    pat[0] = 0;
    cursor_x = 0; cursor_y = 0;
    pat[13]++;
    pat[14] = (unsigned char)tempo_inicial();
    pat[15] = 0;
    stun_no[0] = 0;
    time_left = pat[14];
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    for (i = 0; i < 6; i++) {
        inv_on[i] = 0; inv_x[i] = 0;
        inv_y[i] = 0; stun_no[i] = 0;
    }
    sel_on = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 8 : 12;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    lives_no = 3;
    total_pts = 0;
    pat[3] = (unsigned char)nsym_no;
    pat[9] = 9;
    setup_question();
    done_no = 0;
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 30;
    sync_score();
    game_state = 2;
    draw_field();
    set_msg("QUE CONSTELACAO?");
}
static void win_check(void)
{
    if (matches_no < nsym_no) return;
    if (phase_no != 1) return;
    total_pts += lives_no * 100;
    total_pts += pat[5] * 10;
    sync_score();
    last_result = 1;
    phase_no = 2;
    view_left = 60;
    set_msg("CEU DOMINADO!");
    hud_dirty = 1;
}
static void lose_life(const char *msg)
{
    if (phase_no != 1) return;
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    pat[5] = 0;
    sfx_bad();
    if (lives_no <= 0) {
        last_result = 0;
        phase_no = 2;
        view_left = 60;
        pat[10] = 0;
        sel_on = 0;
        draw_arena();
    } else {
        setup_question();
        phase_no = 0;
        view_left = 30;
        draw_arena();
    }
    set_msg(msg);
    hud_dirty = 1;
}
static void answer(void)
{
    int t;
    if (phase_no != 1) return;
    if (!inv_on[pat[0]]) return;
    turns_no++;
    if (pat[0] == pat[7]) {
        matches_no++;
        sel_x = matches_no;
        done_no = matches_no;
        pat[5]++;
        total_pts += 25 + pat[14] + pat[5] * 5;
        sync_score();
        sfx_flag();
        if (matches_no >= nsym_no) {
            set_msg("ULTIMA ESTRELA!");
            draw_arena();
            hud_dirty = 1;
            win_check();
            return;
        }
        if (!pat[2] && matches_no * 2 >= nsym_no) {
            pat[2] = 1;
            setup_question();
            draw_arena();
            set_msg("CEU ACELERA!");
        } else {
            setup_question();
            draw_arena();
            set_msg("ACERTOU!");
        }
        hud_dirty = 1;
        return;
    }
    inv_on[pat[0]] = 0;
    peeks_no++;
    pat[15]++;
    pat[5] = 0;
    t = pat[14] - 5;
    if (t < 1) t = 1;
    pat[14] = (unsigned char)t;
    time_left = t;
    sfx_bad();
    draw_card(pat[0]);
    set_msg("ERRADA! -5");
    hud_dirty = 1;
}
static void cursor_move(int d)
{
    int old, n;
    if (phase_no != 1) return;
    old = pat[0];
    n = old + d;
    if (n < 0) n = 3;
    if (n > 3) n = 0;
    if (n == old) return;
    pat[0] = (unsigned char)n;
    cursor_x = n;
    draw_card(old);
    draw_card(n);
    pat[8] = pat[0];
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            set_msg("RESPONDA!");
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            finish_game(last_result);
            return;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                cursor_move(-1);
                move_cool = 9;
            } else if (input & MOVE_RIGHT) {
                cursor_move(1);
                move_cool = 9;
            } else if (input & MOVE_UP) {
                cursor_move(-1);
                move_cool = 9;
            } else if (input & MOVE_DOWN) {
                cursor_move(1);
                move_cool = 9;
            }
        }
        stun_no[0]++;
        if (stun_no[0] >= drain_frames()) {
            stun_no[0] = 0;
            if (pat[14] > 0) pat[14]--;
            time_left = pat[14];
            hud_dirty = 1;
            if (pat[14] == 0) {
                lose_life("TEMPO ESGOTADO!");
            } else if (pat[14] == 8) {
                set_msg("TEMPO CURTO!");
            }
        }
        if (phase_no != 1) {
            if (msg_tick > 0) msg_tick--;
            if (hud_dirty) draw_hud();
            return;
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev)
            answer();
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
    panel_line(0, "CONSTELLATIONS", C_ACC);
    panel_line(1, "MAPA ESTRELAR", C_TXT);
    panel_line(2, "ACHE O NOME", C_TXT);
    panel_line(3, "SEIS MAPAS", C_TXT);
    panel_line(4, "TEMPO E VIDA", C_ACC);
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
    panel_line(1, "OP AZ ESCOLHE", C_TXT);
    panel_line(2, "M RESPONDE", C_ACC);
    panel_line(3, "ACERTO +TEMPO", C_TXT);
    panel_line(4, "SEQUENCIA BONUS", C_TXT);
    panel_line(5, "ERRO -5 TEMPO", C_ACC);
    panel_line(6, "ERRADO SAI", C_TXT);
    panel_line(7, "ELE ACELERA", C_TXT);
    panel_line(8, "SEM TEMPO -VIDA", C_ACC);
    panel_line(9, "COTA ACERTOS", C_TXT);
    panel_line(10, "Q INERTE", C_TXT);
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
    round_no = 22801;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 6;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("QUE CONSTELACAO?");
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
