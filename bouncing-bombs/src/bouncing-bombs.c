/*
 * BOUNCING-BOMBS ZX81 -> MC-1000
 * (troca declarada)
 * Cogitado Itsy Bitsy Spider: sem
 * edicao ZX81/TS1000 confirmada nas
 * buscas (NVG/WOS, Sinclair Library,
 * Timex/Sinclair Computers, zx81stuff;
 * so cantiga e apps modernos).
 * Spider-Dan ja convertido e outro
 * jogo. Substituto: Bouncing-Bombs,
 * programa do lado 16K da fita da
 * Synchro-Sette v1 n1 (abril/1982),
 * revista/fita para ZX-81; descricao
 * publica no archive.org. Slug
 * bouncing-bombs livre no catalogo,
 * no repo e na sequencia 142
 * (conferido antes de fixar e de
 * novo antes de escrever).
 * Mecanica recriada da descricao
 * publica: cidade aleatoria de
 * blocos; bombardeiro vai e volta
 * sobre a cidade; Z solta a bomba,
 * que cai a 45 graus no sentido do
 * voo, uma por vez; bloco atingido
 * some e vale 1 ponto; bomba sem
 * remover bloco e erro; 3 erros
 * encerram; remover 70% ou mais
 * passa da faixa inicial, com
 * mensagens por faixa.
 * Adaptacoes declaradas: a bomba
 * rebota ao remover bloco (sentido
 * horizontal inverte) e nas paredes,
 * podendo encadear blocos; cidade
 * limpa sobe o nivel (predios mais
 * altos) em vez de seguir ate gastar
 * os erros; altitude ajustavel
 * (A/S ou joy cima/baixo) e
 * velocidade do aviao (O/P ou joy
 * esquerda/direita); opcoes no
 * titulo: velocidade inicial e
 * erros permitidos (3 ou 5, como a
 * descricao sugeria ao iniciante).
 * Z ou M solta; joystick 1 move e o
 * fogo solta; Q e o baixo do
 * joystick 1, inerte no teclado.
 * Quem comeca escolhe; nao misture.
 * Textos pt-BR proprios, sem
 * ROM/codigo/arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 142, ZX 81. Modo de jogo,
 * IRQ propria, matriz AY reg7
 * reescrito, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * placar em blocos, EMU1000 nao
 * renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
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
#define C_WALL    2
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
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: ceu azul, texto amarelo,
 * detalhe vermelho */
#define C_BG      2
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
#define C_WALL    2
#define C_FRIGHT  2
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
        /* teclado: O freia, P acelera, A sobe,
         * S desce, Z (original) ou M solta a
         * bomba. Q nao e usado no teclado:
         * e o baixo do joystick 1 */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
        if (y1 & 0x01) { held_a = 1; input |= MOVE_UP; }
        if (scan_line(0xF7) & 0x04) { held_s = 1; input |= MOVE_DOWN; }
        if (scan_line(0xFB) & 0x08) {
            held_z = 1;
            input_fire_key = 1;
            input |= MOVE_FIRE;
        }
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

/* ---------------- o jogo: CHICKEN? ----------------
 * Grade 16x12 celulas de 8x12 px, campo y=32..175.
 * Linha 0 galinheiro, 1-6 faixas, 7 canteiro,
 * 8-11 grama (largada na 11). Carros em pixel. */

/* ---------------- o jogo: BOUNCING-BOMBS ----------------
 * Cidade: 16 colunas de 8 px, blocos de 10 px de
 * altura sobre o solo y=168 (max 9 blocos, topo
 * y=78). Aviao voa y=36..56, vai e volta. Bomba
 * cai a 45 graus (dx=dy), rebota em bloco/parede. */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_speed, opt_misses;
int level_no, seconds_no, total_pts;
int plane_x, plane_y, plane_dir, plane_speed;
int bomb_active, bomb_x, bomb_y, bomb_vx;
int bombs_no, blocks_left, blocks_total;
int misses_no, removed_no, city_pct;
static char msg_buf[24];
static unsigned int rng_state;
#define COLS 16
#define GROUND_Y 168
static unsigned char height[COLS];
static int pplane_x, pplane_y, pbomb_x, pbomb_y;
static int move_tick, plane_tick, bomb_tick, msg_tick;
static int fire_prev;
#if defined(SG6)
#define C_SKY   4
#define C_PLANE 1
#define C_BOMB  3
#define C_BLD1  3
#define C_BLD2  1
#define C_WIND  4
#define C_GND   2
#elif defined(MONO)
#define C_SKY   1
#define C_PLANE 0
#define C_BOMB  0
#define C_BLD1  0
#define C_BLD2  0
#define C_WIND  1
#define C_GND   0
#else
#define C_SKY   2
#define C_PLANE 1
#define C_BOMB  3
#define C_BLD1  3
#define C_BLD2  1
#define C_WIND  2
#define C_GND   0
#endif
static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{ scopy(msg_buf, s); msg_id++; msg_tick = 90; }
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
static void fill_r(int x, int y, int w, int h,
                   unsigned char c)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0) return;
#ifdef SG6
    int ew, eh;
    ew = (w + 1) / 2; eh = (h + 3) / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}
static void draw_col(int col)
{
    int px = col * 8, top, b;
    unsigned char c = (col & 1) ? C_BLD2 : C_BLD1;
    top = GROUND_Y - height[col] * 10;
    fill_r(px, 68, 8, GROUND_Y - 68, C_SKY);
    if (height[col] > 0) {
        fill_r(px, top, 8, GROUND_Y - top, c);
        for (b = 0; b < height[col]; b++) {
            fill_r(px + 2, top + b * 10 + 3, 2, 3, C_WIND);
            fill_r(px + 5, top + b * 10 + 3, 2, 3, C_WIND);
        }
    }
}
static void draw_plane_at(int px, int py, int dir)
{
#ifdef SG6
    fill_r(px, py + 2, 14, 4, C_PLANE);
    fill_r(px + 5, py, 4, 8, C_PLANE);
    return;
#endif
    fill_r(px, py + 3, 14, 3, C_PLANE);      /* fuselagem */
    fill_r(px + 5, py + 6, 4, 2, C_PLANE);   /* asa */
    fill_r(px + 6, py + 1, 3, 2, C_PLANE);   /* cabine */
    if (dir > 0) {
        fill_r(px, py, 3, 3, C_BOMB);        /* cauda */
        fill_r(px + 12, py + 4, 2, 1, C_BOMB);
    } else {
        fill_r(px + 11, py, 3, 3, C_BOMB);
        fill_r(px, py + 4, 2, 1, C_BOMB);
    }
}
static void draw_plane(void)
{
    fill_r(pplane_x, pplane_y, 14, 8, C_SKY);
    draw_plane_at(plane_x, plane_y, plane_dir);
    pplane_x = plane_x; pplane_y = plane_y;
}
static void draw_bomb(void)
{
    if (pbomb_x >= 0) {
        int c0 = pbomb_x / 8, c1 = (pbomb_x + 3) / 8;
        fill_r(pbomb_x, pbomb_y, 4, 4, C_SKY);
        if (pbomb_y + 4 > 68) {
            draw_col(c0);
            if (c1 != c0 && c1 < COLS) draw_col(c1);
        }
    }
    if (bomb_active)
        fill_r(bomb_x, bomb_y, 4, 4, C_BOMB);
    pbomb_x = bomb_active ? bomb_x : -1;
    pbomb_y = bomb_y;
}
static void draw_field(void)
{
    int col;
    clear_screen();
    fill_r(0, GROUND_Y, 128, 4, C_GND);
    for (col = 0; col < COLS; col++) draw_col(col);
    pplane_x = plane_x; pplane_y = plane_y;
    draw_plane_at(plane_x, plane_y, plane_dir);
    pbomb_x = -1;
    if (bomb_active) draw_bomb();
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0; pair(buf, "PTS ", total_pts);
    pair(buf, " ERROS ", misses_no);
    pair(buf, "/", opt_misses);
    text_at(0, buf, C_TXT);
#ifdef SG6
    buf[0] = 0; pair(buf, "BLOCOS ", blocks_left);
    pair(buf, " NIV ", level_no);
    text_at(4, buf, C_ACC);
    text_at(44, msg_buf, C_TXT);
#else
    buf[0] = 0; pair(buf, "BLOCOS ", blocks_left);
    pair(buf, " NIV ", level_no);
    text_at(16, buf, C_ACC);
    text_at(176, msg_buf, C_TXT);
#endif
}
static void setup_city(void)
{
    int col, base, span;
    base = 2 + level_no;
    if (base > 5) base = 5;
    span = 4;
    blocks_total = 0;
    for (col = 0; col < COLS; col++) {
        height[col] = (unsigned char)(base + rnd(span));
        if (height[col] > 9) height[col] = 9;
        blocks_total += height[col];
    }
    blocks_left = blocks_total;
    removed_no = 0;
    city_pct = 0;
}
static void setup_level(void)
{
    setup_city();
    plane_x = 0; plane_y = 40; plane_dir = 1;
    plane_speed = 1 + opt_speed;
    bomb_active = 0; bomb_x = 0; bomb_y = 0; bomb_vx = 2;
    move_tick = 0; plane_tick = 0; bomb_tick = 0;
    draw_field();
    draw_hud();
}
static void setup_game(void)
{
    games++;
    total_pts = 0; level_no = 1;
    misses_no = 0; bombs_no = 0;
    last_result = 0; end_reason = 0; phase_no = 0;
    set_msg("SOLTE COM Z");
    fire_prev = 1;
    sync_score();
    game_state = 2;
    setup_level();
}
static const char *rank_name(void)
{
    if (city_pct >= 95) return "QUASE PERFEITO";
    if (city_pct >= 85) return "BOMBARDEIRO NATO";
    if (city_pct >= 70) return "ACIMA DA MEDIA";
    if (city_pct >= 50) return "QUASE LA";
    return "TREINE MAIS";
}
static void finish_game(int won)
{
    char buf[24];
    end_reason = won ? 1 : 2;
    last_result = total_pts;
    if (blocks_total > 0)
        city_pct = removed_no * 100 / blocks_total;
    game_state = 5;
    clear_screen();
    panel_line(1, won ? "CIDADE LIMPA" : "FIM DE JOGO", C_ACC);
    buf[0] = 0; pair(buf, "PONTOS ", total_pts);
    panel_line(3, buf, C_TXT);
    buf[0] = 0; pair(buf, "CIDADE ", city_pct);
    scat(buf, " POR CENTO");
    panel_line(4, buf, C_TXT);
    panel_line(5, rank_name(), C_ACC);
    buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    panel_line(8, "ENTER VOLTA", C_ACC);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void bomb_end(int removed)
{
    bomb_active = 0;
    draw_bomb();
    if (blocks_left <= 0) {
        city_pct = 100;
        level_no++;
        total_pts += 10;
        sync_score();
        sfx_fanfare();
        set_msg("CIDADE LIMPA +10");
        misses_no = 0;
        setup_level();
        draw_hud();
        return;
    }
    if (removed == 0) {
        misses_no++;
        sfx_bad();
        if (misses_no >= opt_misses) {
            finish_game(0);
            return;
        }
        set_msg("ERROU A CIDADE");
    } else {
        set_msg("BLOCO REMOVIDO");
    }
    draw_hud();
}
static int bomb_hits_block(void)
{
    /* centro da bomba dentro de um predio? */
    int cx = bomb_x + 2, cy = bomb_y + 2, col, top;
    if (cx < 0 || cx >= 128) return 0;
    col = cx / 8;
    if (height[col] == 0) return 0;
    top = GROUND_Y - height[col] * 10;
    if (cy < top) return 0;
    /* remove do bloco atingido para cima */
    {
        int level = (GROUND_Y - cy) / 10;
        int gone;
        if (level < 0) level = 0;
        if (level >= height[col]) level = height[col] - 1;
        gone = height[col] - level;
        height[col] = (unsigned char)level;
        blocks_left -= gone;
        removed_no += gone;
        total_pts += gone;
        sync_score();
        draw_col(col);
        return gone;
    }
}
int bomb_removed;
static void play_frame(int input)
{
    int fire;
    fire = (input & MOVE_FIRE) != 0;
    if (fire && !fire_prev && !bomb_active
        && game_state == 2) {
        bomb_active = 1;
        bombs_no++;
        bomb_removed = 0;
        bomb_x = plane_x + 5;
        bomb_y = plane_y + 8;
        bomb_vx = plane_dir * 2;
        pbomb_x = -1;
        draw_bomb();
        sfx_flag();
    }
    fire_prev = fire;
    if (msg_tick > 0) {
        msg_tick--;
        if (msg_tick == 0) {
            scopy(msg_buf, "SOLTE COM Z");
            draw_hud();
        }
    }
    /* altitude e velocidade: passo a cada 4 quadros */
    move_tick++;
    if (move_tick >= 4) {
        move_tick = 0;
        if (input & MOVE_UP) {
            if (plane_y > 36) plane_y -= 2;
        } else if (input & MOVE_DOWN) {
            if (plane_y < 56) plane_y += 2;
        }
        if (input & MOVE_LEFT) {
            if (plane_speed > 1) plane_speed--;
        } else if (input & MOVE_RIGHT) {
            if (plane_speed < 3) plane_speed++;
        }
    }
    plane_tick++;
    if (plane_tick >= 2) {
        plane_tick = 0;
        plane_x += plane_dir * plane_speed;
        if (plane_x >= 114) {
            plane_x = 114; plane_dir = -1;
        }
        if (plane_x <= 0) {
            plane_x = 0; plane_dir = 1;
        }
        draw_plane();
    }
    if (bomb_active) {
        bomb_tick++;
        if (bomb_tick >= 2) {
            int gone;
            bomb_tick = 0;
            bomb_x += bomb_vx;
            bomb_y += 2;
            if (bomb_x <= 0) { bomb_x = 0; bomb_vx = 2; }
            if (bomb_x >= 124) { bomb_x = 124; bomb_vx = -2; }
            gone = bomb_hits_block();
            if (gone > 0) {
                bomb_removed += gone;
                bomb_vx = -bomb_vx;
                sfx_ok();
                draw_hud();
            }
            if (bomb_y + 4 >= GROUND_Y) {
                bomb_y = GROUND_Y - 4;
                draw_bomb();
                bomb_end(bomb_removed);
                return;
            }
            draw_bomb();
        }
    }
}
static const char *speed_name(void)
{
    if (opt_speed == 0) return "LENTO";
    if (opt_speed == 2) return "RAPIDO";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A AVIAO ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; pair(buf, "B ERROS ", opt_misses);
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "BOUNCING BOMBS", C_ACC);
    panel_line(1, "BOMBARDEIE A", C_TXT);
    panel_line(2, "CIDADE DE BLOCOS", C_TXT);
    panel_line(3, "BOMBA CAI A 45", C_ACC);
    panel_line(4, "GRAUS E REBOTA", C_TXT);
    panel_line(5, "H AJUDA", C_TXT);
    draw_title_status();
    panel_line(8, "ENTER/FOGO JOGA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
}
static void draw_help(void)
{
    clear_screen();
    panel_line(1, "AJUDA", C_ACC);
    panel_line(2, "Z OU M SOLTA", C_TXT);
    panel_line(3, "A S ALTITUDE", C_TXT);
    panel_line(4, "O P VELOCIDADE", C_ACC);
    panel_line(5, "JOY MOVE E SOLTA", C_TXT);
    panel_line(6, "BLOCO VALE 1", C_TXT);
    panel_line(7, "ERROS ENCERRAM", C_TXT);
    panel_line(8, "T PAUSA R VOLTA", C_TXT);
    panel_line(10, "ENTER VOLTA", C_ACC);
}
static void redraw_play(void)
{
    draw_field();
    draw_hud();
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
    round_no = 14201;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_misses = 3;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    plane_x = 0; plane_y = 40; plane_dir = 1;
    plane_speed = 2;
    bomb_active = 0; bomb_x = 0; bomb_y = 0;
    bombs_no = 0; blocks_left = 0; blocks_total = 0;
    misses_no = 0; removed_no = 0; city_pct = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("BOUNCING BOMBS");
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
                opt_misses = opt_misses == 3 ? 5 : 3;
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
