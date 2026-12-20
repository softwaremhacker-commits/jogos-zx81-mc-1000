/*
 * CHOPPER CHECKERS ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Doctor Foster nao tem edicao
 * ZX81/TS1000 confirmada nas
 * buscas (NVG/WOS, Sinclair
 * Library, Timex/Sinclair
 * Computers, zx81stuff, INDEX
 * TSLIB/NVG); e cantiga infantil.
 * Substituto: Chopper Checkers,
 * listagem em 70 Games for the
 * Timex/Sinclair 1000 and 1500
 * (Tim Hartnell, Addison-Wesley,
 * 1983, p. 99, secao de tabuleiro
 * e simulacoes; sumario confirma
 * o titulo). Slug chopper-checkers
 * livre no catalogo, no repo e na
 * sequencia 153 (conferido antes
 * de fixar e de novo antes de
 * escrever); pasta renomeada de
 * doctor-foster/.
 * Mecanica recriada do titulo:
 * damas 8x8 contra o computador,
 * pecas sao helicopteros (rotor
 * desenhado); captura por salto,
 * captura em cadeia, promocao a
 * dama na ultima fileira; vence
 * quem capturar todas as pecas
 * ou deixar o rival sem lance.
 * Adaptacoes declaradas: niveis
 * FACIL/NORMAL/DIFICIL e modo
 * captura LIVRE ou OBRIGATORIA
 * (opcoes A e B no titulo), H
 * ajuda; teclado O P A Z move o
 * cursor e M/ENTER escolhe/joga;
 * joystick 1 move e fogo joga;
 * Q e o baixo do joystick 1,
 * inerte no teclado. Quem comeca
 * escolhe; nao misture. Textos
 * pt-BR proprios, sem ROM/codigo/
 * arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 153, ZX 81. Modo de
 * jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho
 * incremental (so casas mudadas).
 * CG6 $98, RG6 -DMONO $9E (preto
 * sobre branco), SG6 -DSG6 $60
 * (A/S global, placar em blocos,
 * EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de
 * comparacoes booleanas.
 */
#define MOVE_FIRE  16

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#define C_PAREDE    2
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
/* CG6: ceu azul, texto amarelo,
 * detalhe vermelho, balao verde */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    2
#define C_FRIGHT  2
#endif

#if defined(SG6)
#define C_LIGHT 1
#define C_DARK  2
#define C_PL    3
#define C_CPU   0
#define C_MARKP 1
#define C_MARKC 1
#define C_CURS  1
#elif defined(MONO)
#define C_LIGHT 1
#define C_DARK  0
#define C_PL    1
#define C_CPU   0
#define C_MARKP 0
#define C_MARKC 1
#define C_CURS  0
#else
#define C_LIGHT 1
#define C_DARK  2
#define C_PL    3
#define C_CPU   0
#define C_MARKP 1
#define C_MARKC 1
#define C_CURS  3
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
    ld      (hl), 0x00  /* grama verde CG6 */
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
                        rect(x + col * scale, y + r * scale,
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
/* letras de bloco 3x3 (placar/painel SG6) */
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
 * row 0..11 nas telas de painel; no jogo, pos e o y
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
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de erajada:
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
         * Z desce, M corre (seguradas). Q nao e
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
 * principal desliga (rebote e tijolo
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
unsigned char pat[64];
static char msg_buf[24];
static unsigned int rng_state;
static int msg_tick;
static int view_left2;

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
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
/* pat[64] tabuleiro 8x8: 0 vazio,
 * 1 helicoptero jogador, 2 dama
 * jogador, 3 helicoptero CPU,
 * 4 dama CPU. cursor_x/y cursor,
 * sel_x/y peca escolhida.
 * phase 0 vez do jogador, 1 CPU
 * pensando. opt_speed nivel 0..2,
 * opt_lives 0 captura livre,
 * 1 captura obrigatoria.
 * lives_no pecas do jogador,
 * done_no pecas da CPU,
 * matches_no capturas do jogador,
 * peeks_no capturas da CPU. */
static int cell_at(int x, int y)
{
    if (x < 0 || x > 7 || y < 0 || y > 7) return -1;
    return pat[y * 8 + x];
}
static int is_pl(int v) { return v == 1 || v == 2; }
static int is_cpu(int v) { return v == 3 || v == 4; }
static int is_king(int v) { return v == 2 || v == 4; }
static int dir_ok(int v, int dy)
{
    if (is_king(v)) return 1;
    if (is_pl(v)) return dy < 0;
    return dy > 0;
}
static int can_capture_from(int x, int y)
{
    int v = cell_at(x, y), dx, dy, mid, dst;
    if (v <= 0) return 0;
    for (dy = -1; dy <= 1; dy += 2)
        for (dx = -1; dx <= 1; dx += 2) {
            if (!dir_ok(v, dy)) continue;
            mid = cell_at(x + dx, y + dy);
            dst = cell_at(x + dx * 2, y + dy * 2);
            if (dst != 0) continue;
            if (is_pl(v) && is_cpu(mid)) return 1;
            if (is_cpu(v) && is_pl(mid)) return 1;
        }
    return 0;
}
static int can_move_from(int x, int y)
{
    int v = cell_at(x, y), dx, dy;
    if (v <= 0) return 0;
    if (can_capture_from(x, y)) return 1;
    for (dy = -1; dy <= 1; dy += 2)
        for (dx = -1; dx <= 1; dx += 2) {
            if (!dir_ok(v, dy)) continue;
            if (cell_at(x + dx, y + dy) == 0) return 1;
        }
    return 0;
}
static int any_capture(int cpu_side)
{
    int x, y, v;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            v = cell_at(x, y);
            if (cpu_side && !is_cpu(v)) continue;
            if (!cpu_side && !is_pl(v)) continue;
            if (can_capture_from(x, y)) return 1;
        }
    return 0;
}
static int any_move(int cpu_side)
{
    int x, y, v;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            v = cell_at(x, y);
            if (cpu_side && !is_cpu(v)) continue;
            if (!cpu_side && !is_pl(v)) continue;
            if (can_move_from(x, y)) return 1;
        }
    return 0;
}
static void recount(void)
{
    int i, v;
    lives_no = 0; done_no = 0;
    for (i = 0; i < 64; i++) {
        v = pat[i];
        if (is_pl(v)) lives_no++;
        if (is_cpu(v)) done_no++;
    }
}
static void draw_cell(int x, int y)
{
    int v = cell_at(x, y);
    unsigned char bg = ((x + y) & 1) ? C_DARK : C_LIGHT;
#ifdef SG6
    int ex = 16 + x * 4, ey = 8 + y * 4;
    rect_el(ex, ey, 4, 4, bg);
    if (v > 0) {
        unsigned char pc = is_pl(v) ? C_PL : C_CPU;
        rect_el(ex + 1, ey, 2, 1, pc);   /* rotor */
        rect_el(ex + 1, ey + 1, 2, 2, pc);
        if (is_king(v))
            rect_el(ex + 1, ey + 1, 1, 1,
                    is_pl(v) ? C_MARKP : C_MARKC);
    }
    if (x == cursor_x && y == cursor_y) {
        rect_el(ex, ey, 1, 1, C_CURS);
        rect_el(ex + 3, ey, 1, 1, C_CURS);
        rect_el(ex, ey + 3, 1, 1, C_CURS);
        rect_el(ex + 3, ey + 3, 1, 1, C_CURS);
    }
    if (sel_on && x == sel_x && y == sel_y) {
        rect_el(ex, ey + 3, 4, 1, C_CURS);
    }
#else
    int px = 16 + x * 12, py = 36 + y * 12;
    rect(px, py, 12, 12, bg);
    if (v > 0) {
        unsigned char pc = is_pl(v) ? C_PL : C_CPU;
#ifdef MONO
        if (is_pl(v)) {
            rect(px + 2, py + 3, 8, 6, 0);
            rect(px + 3, py + 4, 6, 4, 1);
        } else {
            rect(px + 2, py + 3, 8, 6, 1);
            rect(px + 4, py + 4, 4, 4, 0);
        }
        rect(px + 1, py + 1, 10, 1, 1);  /* rotor */
#else
        rect(px + 2, py + 3, 8, 6, pc);
        rect(px + 3, py + 2, 6, 8, pc);
        rect(px + 1, py + 1, 10, 1, pc); /* rotor */
#endif
        if (is_king(v))
            rect(px + 5, py + 5, 2, 2,
                 is_pl(v) ? C_MARKP : C_MARKC);
    }
    if (x == cursor_x && y == cursor_y) {
        rect(px, py, 3, 1, C_CURS);
        rect(px, py, 1, 3, C_CURS);
        rect(px + 9, py, 3, 1, C_CURS);
        rect(px + 11, py, 1, 3, C_CURS);
        rect(px, py + 11, 3, 1, C_CURS);
        rect(px, py + 9, 1, 3, C_CURS);
        rect(px + 9, py + 11, 3, 1, C_CURS);
        rect(px + 11, py + 9, 1, 3, C_CURS);
    }
    if (sel_on && x == sel_x && y == sel_y)
        rect(px, py + 11, 12, 1, C_CURS);
#endif
}
static void draw_board(void)
{
    int x, y;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            draw_cell(x, y);
}
static const char *speed_name(void)
{
    if (opt_speed == 0) return "FACIL";
    if (opt_speed == 2) return "DIFICIL";
    return "NORMAL";
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " VOCE", lives_no);
    pair(buf, " CPU", done_no);
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, speed_name());
    scat(buf, opt_lives ? " OBRIG" : " LIVRE");
    text_at(
#ifdef SG6
        4,
#else
        16,
#endif
        buf, C_ACC);
#ifdef SG6
    text_at(44, msg_buf, C_TXT);
#else
    text_at(168, msg_buf, C_TXT);
#endif
    hud_dirty = 0;
}
static void draw_field(void)
{
    clear_screen();
    draw_board();
#ifdef SG6
    text_at(40, "OPAZ+M JOGA", C_ACC);
#else
    text_at(136, "OPAZ+M JOGA", C_ACC);
    text_at(152, "T PAUSA R REFAZ", C_TXT);
#endif
    draw_hud();
}
static void finish_game(int won)
{
    last_result = won;
    end_reason = won ? 1 : 2;
    game_state = 5;
    if (won) total_pts += 300 + lives_no * 25;
    sync_score();
    clear_screen();
    panel_line(1, won ? "VOCE VENCEU!" : "CPU VENCEU",
               C_ACC);
    panel_line(3, "CHOPPER CHECKER", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "CAPTURAS ", matches_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "PERDIDAS ", peeks_no);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "LANCES ", turns_no);
        panel_line(7, buf, C_TXT);
        buf[0] = 0; pair(buf, "PONTOS ", total_pts);
        panel_line(8, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(9, buf, C_ACC);
    }
    panel_line(11, "ENTER VOLTA", C_ACC);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void setup_game(void)
{
    int i, x, y;
    games++;
    for (i = 0; i < 64; i++) pat[i] = 0;
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++) {
            if (!((x + y) & 1)) continue;
            if (y < 3) pat[y * 8 + x] = 3;
            if (y > 4) pat[y * 8 + x] = 1;
        }
    matches_no = 0; peeks_no = 0;
    turns_no = 0; seconds_no = 0; time_left = 0;
    total_pts = 0;
    last_result = 0; end_reason = 0;
    cursor_x = 0; cursor_y = 5;
    pcursor_x = 0; pcursor_y = 5;
    sel_on = 0; sel_x = 0; sel_y = 0;
    nsym_no = 12; phase_no = 0; view_left = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    recount();
    sync_score();
    game_state = 2;
    set_msg("SUA VEZ");
    draw_field();
}
/* move peca de (x,y) p/ (nx,ny);
 * devolve 1 se capturou */
static int apply_move(int x, int y, int nx, int ny)
{
    int v = cell_at(x, y), cap = 0, mx, my;
    pat[y * 8 + x] = 0;
    if (nx - x == 2 || x - nx == 2) {
        mx = (x + nx) / 2; my = (y + ny) / 2;
        pat[my * 8 + mx] = 0;
        cap = 1;
        draw_cell(mx, my);
    }
    if (v == 1 && ny == 0) v = 2;
    if (v == 3 && ny == 7) v = 4;
    pat[ny * 8 + nx] = (unsigned char)v;
    draw_cell(x, y);
    draw_cell(nx, ny);
    recount();
    return cap;
}
static void end_player_turn(void)
{
    sel_on = 0;
    if (done_no == 0 || !any_move(1)) {
        finish_game(1);
        return;
    }
    phase_no = 1;
    view_left = 35;
    set_msg("CPU PENSA");
    hud_dirty = 1;
}
static void player_action(void)
{
    int v, dx, dy, adx, ady, cap, promoted;
    if (phase_no != 0) return;
    v = cell_at(cursor_x, cursor_y);
    if (!sel_on) {
        if (!is_pl(v)) {
            set_msg("PECA SUA!");
            sfx_bad();
            return;
        }
        if (opt_lives && any_capture(0)
            && !can_capture_from(cursor_x, cursor_y)) {
            set_msg("CAPTURE!");
            sfx_bad();
            return;
        }
        sel_on = 1; sel_x = cursor_x; sel_y = cursor_y;
        draw_cell(sel_x, sel_y);
        set_msg("PARA ONDE");
        sfx_flag();
        return;
    }
    if (cursor_x == sel_x && cursor_y == sel_y) {
        sel_on = 0;
        draw_cell(sel_x, sel_y);
        set_msg("SUA VEZ");
        return;
    }
    if (is_pl(v)) {
        int ox = sel_x, oy = sel_y;
        if (opt_lives && any_capture(0)
            && !can_capture_from(cursor_x, cursor_y)) {
            set_msg("CAPTURE!");
            sfx_bad();
            return;
        }
        sel_x = cursor_x; sel_y = cursor_y;
        draw_cell(ox, oy);
        draw_cell(sel_x, sel_y);
        set_msg("PARA ONDE");
        sfx_flag();
        return;
    }
    dx = cursor_x - sel_x; dy = cursor_y - sel_y;
    adx = dx < 0 ? -dx : dx;
    ady = dy < 0 ? -dy : dy;
    v = cell_at(sel_x, sel_y);
    if (v <= 0 || cell_at(cursor_x, cursor_y) != 0
        || adx != ady || adx < 1 || adx > 2
        || !dir_ok(v, dy)) {
        set_msg("LANCE NAO VALE");
        sfx_bad();
        return;
    }
    if (adx == 1 && opt_lives && any_capture(0)) {
        set_msg("CAPTURE!");
        sfx_bad();
        return;
    }
    if (adx == 2
        && !is_cpu(cell_at(sel_x + dx / 2,
                           sel_y + dy / 2))) {
        set_msg("LANCE NAO VALE");
        sfx_bad();
        return;
    }
    promoted = 0;
    if (v == 1 && cursor_y == 0) promoted = 1;
    cap = apply_move(sel_x, sel_y, cursor_x, cursor_y);
    turns_no++;
    if (cap) {
        matches_no++;
        total_pts += promoted ? 150 : 100;
        sync_score();
        sfx_ok();
        if (!promoted
            && can_capture_from(cursor_x, cursor_y)
            && done_no > 0) {
            sel_x = cursor_x; sel_y = cursor_y;
            draw_cell(sel_x, sel_y);
            set_msg("CAPTURE DE NOVO");
            hud_dirty = 1;
            return;
        }
    } else {
        total_pts += promoted ? 50 : 5;
        sync_score();
        sfx_flag();
    }
    draw_cell(cursor_x, cursor_y);
    end_player_turn();
}
/* destino ameacado por captura do
 * jogador no lance seguinte */
static int dest_threatened(int nx, int ny)
{
    int dx, dy, mid, dst;
    for (dy = -1; dy <= 1; dy += 2)
        for (dx = -1; dx <= 1; dx += 2) {
            mid = cell_at(nx + dx, ny + dy);
            dst = cell_at(nx - dx, ny - dy);
            if (!is_pl(mid) || dst != 0) continue;
            if (dir_ok(mid, -dy)) return 1;
        }
    return 0;
}
static void ai_move(void)
{
    int x, y, dx, dy, v, nx, ny, mid;
    int best = -9999, bx = -1, by = 0, bnx = 0, bny = 0;
    int must_cap = 0, sc, cap, chain = 0;
    if (opt_lives && any_capture(1)) must_cap = 1;
    for (;;) {
        best = -9999; bx = -1;
        for (y = 0; y < 8; y++)
            for (x = 0; x < 8; x++) {
                v = cell_at(x, y);
                if (!is_cpu(v)) continue;
                if (chain && (x != sel_x || y != sel_y))
                    continue;
                for (dy = -1; dy <= 1; dy += 2)
                    for (dx = -1; dx <= 1; dx += 2) {
                        int step;
                        if (!dir_ok(v, dy)) continue;
                        for (step = 1; step <= 2; step++) {
                            nx = x + dx * step;
                            ny = y + dy * step;
                            if (cell_at(nx, ny) != 0)
                                continue;
                            cap = 0;
                            if (step == 2) {
                                mid = cell_at(x + dx,
                                              y + dy);
                                if (!is_pl(mid)) continue;
                                cap = 1;
                            }
                            if (must_cap && !cap) continue;
                            if (chain && !cap) continue;
                            if (opt_speed == 0) {
                                sc = rnd(60);
                                if (cap) sc += 25;
                            } else {
                                sc = rnd(8);
                                if (cap) sc += 100;
                                if (cap && is_king(
                                    cell_at(x + dx,
                                            y + dy)))
                                    sc += 50;
                                if (v == 3 && ny == 7)
                                    sc += 40;
                                sc += ny * 2;
                                if (nx >= 2 && nx <= 5)
                                    sc += 4;
                                if (opt_speed == 2
                                    && dest_threatened(
                                           nx, ny))
                                    sc -= 85;
                            }
                            if (sc > best) {
                                best = sc; bx = x; by = y;
                                bnx = nx; bny = ny;
                            }
                        }
                    }
            }
        if (bx < 0) break;
        v = cell_at(bx, by);
        cap = apply_move(bx, by, bnx, bny);
        if (cap) {
            peeks_no++;
            sfx_boom();
            if (v == 3 && bny == 7) cap = 0;
            if (cap && lives_no > 0
                && can_capture_from(bnx, bny)) {
                sel_x = bnx; sel_y = bny;
                chain = 1;
                continue;
            }
        } else {
            sfx_flag();
        }
        break;
    }
    sel_on = 0;
    draw_cell(cursor_x, cursor_y);
    if (lives_no == 0 || !any_move(0)) {
        finish_game(0);
        return;
    }
    phase_no = 0;
    set_msg("SUA VEZ");
    hud_dirty = 1;
}
static void move_cursor(int dx, int dy)
{
    int ox = cursor_x, oy = cursor_y;
    cursor_x += dx; cursor_y += dy;
    if (cursor_x < 0) cursor_x = 0;
    if (cursor_x > 7) cursor_x = 7;
    if (cursor_y < 0) cursor_y = 0;
    if (cursor_y > 7) cursor_y = 7;
    if (ox != cursor_x || oy != cursor_y) {
        draw_cell(ox, oy);
        draw_cell(cursor_x, cursor_y);
    }
}
static void play_frame(int input)
{
    int fire;
    if (phase_no == 1) {
        if (view_left > 0) view_left--;
        else ai_move();
        if (hud_dirty && game_state == 2) draw_hud();
        return;
    }
    if (control_joystick_mode) {
        if (move_cool > 0) move_cool--;
        else if (input & MOVE_LEFT) {
            move_cursor(-1, 0); move_cool = 7;
        } else if (input & MOVE_RIGHT) {
            move_cursor(1, 0); move_cool = 7;
        } else if (input & MOVE_UP) {
            move_cursor(0, -1); move_cool = 7;
        } else if (input & MOVE_DOWN) {
            move_cursor(0, 1); move_cool = 7;
        }
        fire = (input & MOVE_FIRE) != 0;
        if (fire && !fire_prev) player_action();
        fire_prev = fire;
    } else {
        if (ev_char == 'O') move_cursor(-1, 0);
        else if (ev_char == 'P') move_cursor(1, 0);
        else if (ev_char == 'A') move_cursor(0, -1);
        else if (ev_char == 'Z') move_cursor(0, 1);
        else if (ev_char == 'M' || ev_char == '[')
            player_action();
        /* Q inerte no teclado */
    }
    if (hud_dirty && game_state == 2) draw_hud();
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A NIVEL ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B CAPTURA ");
    scat(buf, opt_lives ? "OBRIG" : "LIVRE");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "CHOPPER", C_ACC);
    panel_line(1, "CHECKERS", C_ACC);
    panel_line(2, "DAMAS DE HELI", C_TXT);
    panel_line(3, "SALTE E CAPTURE", C_TXT);
    panel_line(4, "CADEIA CONTINUA", C_TXT);
    panel_line(5, "H AJUDA", C_TXT);
    draw_title_status();
    panel_line(8, "ENTER JOGA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
}
static void draw_help(void)
{
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_line(1, "OPAZ MOVE", C_TXT);
    panel_line(2, "M ESCOLHE/JOGA", C_TXT);
    panel_line(3, "DIAGONAL 1 CASA", C_ACC);
    panel_line(4, "SALTO CAPTURA", C_TXT);
    panel_line(5, "CADEIA CONTINUA", C_TXT);
    panel_line(6, "DAMA P TRAS", C_TXT);
    panel_line(7, "SEM PECA OU SEM", C_ACC);
    panel_line(8, "LANCE PERDE", C_TXT);
    panel_line(9, "JOY MOVE+FOGO", C_TXT);
    panel_line(10, "T PAUSA R REFAZ", C_TXT);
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
    round_no = 15302;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 0;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 12; nsym_no = 12;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("SUA VEZ");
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
            if (ev_char == '[' || ev_char == 'M'
                || ev_char == '9') {
                game_state = 2;
                redraw_play();
            } else if (ev_char == 'T') {
                draw_title(); game_state = 0;
            }
        } else if (game_state == 2) {
            if (!control_joystick_mode) {
                if (ev_char == 'R') {
                    setup_game();
                } else if (ev_char == 'T') {
                    game_state = 3;
                    panel_line(4, "PAUSA", C_ACC);
                    panel_line(5, "ENTER VOLTA",
                               C_TXT);
                }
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
