/*
 * KILLER CORNFLAKE ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Rock-a-Bye Baby nao tem edicao
 * ZX81/TS1000 confirmada nas
 * buscas (NVG/WOS, Sinclair
 * Library, Timex/Sinclair
 * Computers, zx81stuff, INDEX
 * TSLIB/NVG); e so a cantiga de
 * ninar. Substituto: Killer
 * Cornflake, type-in para ZX81
 * 1K em Sinclair Programs,
 * setembro de 1984, p. 14
 * (registrado tambem na Sinclair
 * Library como ZX81): apanhar
 * torroes de acucar e po-los na
 * tigela, perseguido pelo floco
 * assassino que tenta mastigar.
 * Slug killer-cornflake livre no
 * catalogo, no repo e na
 * sequencia 161 (conferido antes
 * de fixar e de novo antes de
 * escrever); pasta renomeada de
 * rock-a-bye-baby/.
 * Sem ROM/codigo/arte copiados;
 * mecanica recriada da descricao
 * publica. Adaptacoes declaradas:
 * labirinto 16x12, carrega 1
 * torrao por vez, tigela no canto,
 * 3 vidas, niveis A (FACIL,
 * NORMAL, DIFICIL = ritmo do
 * floco), modos B 6 ACUCARES e
 * TEMPO (90 s, maximo possivel),
 * combo de entregas sem ser
 * pego, ESPACO pausa (R recomeca,
 * T titulo), H ajuda. Teclado
 * O/P/A/Z move; Q inerte no
 * teclado (baixo do joystick 1).
 * Joystick 1 move nas 4 direcoes.
 * Quem comeca escolhe o controle;
 * nao misture. Textos pt-BR
 * proprios, sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 161, ZX 81. Modo de
 * jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho
 * incremental. CG6 $98, RG6
 * -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S
 * global, placar em blocos,
 * EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de
 * comparacoes booleanas.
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
#define C_BORDER  0
#define C_PAREDE    1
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
 * detalhe vermelho, solo verde */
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
#define C_PAREDE    0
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
/* pat[0]=canhao coluna pat[1]=raio tempo
 * pat[2]=raio coluna pat[3]=raio y alvo
 * pat[4]=freio joy pat[5]=spawn espera
 * pat[6]=combo pat[7]=descida espera
 * pat[8]=canhao desenhado
 * pat[9]=raio desenhado
 * sel_x=coluna alvo sel_y=y alvo
 * cursor_x=ultima letra digitada
 * phase 0 prepara 1 jogo 2 intervalo
 * opt_speed nivel opt_lives 1=26 0=TEMPO */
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
unsigned char inv_on[8];
unsigned char inv_x[8];
unsigned char inv_y[8];
unsigned char inv_ch[8];
static char msg_buf[24];
static unsigned int rng_state;
static int msg_tick;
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

/* pat[0]=carregando torrao
 * pat[1]=espera do floco
 * pat[2]=intervalo do floco
 * pat[3]=torroes no campo
 * pat[4]=baixo do joystick
 * pat[5]=meta de entregas
 * pat[6]=combo de entregas
 * cursor_x/y=jogador
 * sel_x/y=floco assassino
 * inv_x/y/on[0..5]=torroes
 * matches=entregues done=pegadas
 * turns=apanhados nsym=meta
 * phase 0 prepara 1 jogo
 * 2 intervalo (pego/fim) */
#define GW 16
#define GH 12
#define DISH_X 15
#define DISH_Y 11
#ifdef SG6
#define CELLX(x) ((x) * 4)
#define CELLY(y) (8 + (y) * 3)
#define CELLW 4
#define CELLH 3
#define MSG_Y 44
#else
#define CELLX(x) ((x) * 8)
#define CELLY(y) (32 + (y) * 12)
#define CELLW 8
#define CELLH 12
#define MSG_Y 176
#endif

static const char *walls[GH] = {
    "................",
    ".##..##....##...",
    ".##..##.##.##.#.",
    ".....##.##....#.",
    ".####...####.##.",
    "......#......#..",
    ".##.#####.##....",
    ".##.....#.##.##.",
    "....###.#....##.",
    ".#..###.####....",
    ".#......#..##.#.",
    "................"
};

static int is_wall(int x, int y)
{
    if (x < 0) return 1;
    if (x >= GW) return 1;
    if (y < 0) return 1;
    if (y >= GH) return 1;
    return walls[y][x] == '#';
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

static int lump_at(int x, int y)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (!inv_on[i]) continue;
        if (inv_x[i] == x) {
            if (inv_y[i] == y) return i;
        }
    }
    return -1;
}

static void draw_cell(int x, int y)
{
    int px, py;
    px = CELLX(x); py = CELLY(y);
    fillr(px, py, CELLW, CELLH, C_BG);
    if (is_wall(x, y)) {
#ifdef SG6
        fillr(px, py, CELLW, CELLH, C_PAREDE);
        fillr(px + 1, py + 1, 2, 1, C_BG);
#else
        fillr(px, py, CELLW, CELLH, C_PAREDE);
        fillr(px + 1, py + 2, 6, 2, C_BG);
        fillr(px + 1, py + 7, 6, 2, C_BG);
#endif
        return;
    }
    if (x == DISH_X) {
        if (y == DISH_Y) {
#ifdef SG6
            fillr(px, py + 1, 4, 1, C_ACC);
            fillr(px + 1, py + 2, 2, 1, C_ACC);
#else
            fillr(px, py + 5, 8, 3, C_ACC);
            fillr(px + 1, py + 8, 6, 2, C_ACC);
            fillr(px + 3, py + 10, 2, 2, C_ACC);
#endif
        }
    }
    if (lump_at(x, y) >= 0) {
#ifdef SG6
        fillr(px + 1, py + 1, 2, 1, C_TXT);
#else
        fillr(px + 2, py + 4, 4, 4, C_TXT);
        fillr(px + 3, py + 3, 2, 1, C_TXT);
#endif
    }
    if (x == sel_x) {
        if (y == sel_y) {
#ifdef SG6
            fillr(px, py, 4, 3, C_GHOST);
            fillr(px + 1, py + 1, 1, 1, C_BG);
            fillr(px + 2, py + 1, 1, 1, C_BG);
#else
            fillr(px, py + 1, 8, 10, C_GHOST);
            fillr(px + 1, py + 3, 2, 2, C_EYE);
            fillr(px + 5, py + 3, 2, 2, C_EYE);
            fillr(px + 1, py + 8, 6, 2, C_EYE);
#endif
        }
    }
    if (x == cursor_x) {
        if (y == cursor_y) {
#ifdef SG6
            fillr(px + 1, py, 2, 3, C_SUIT);
            if (pat[0])
                fillr(px + 1, py, 2, 1, C_TXT);
#else
            fillr(px + 2, py, 4, 4, C_SKIN);
            fillr(px + 1, py + 4, 6, 5, C_SUIT);
            fillr(px + 1, py + 9, 2, 3, C_SUIT);
            fillr(px + 5, py + 9, 2, 3, C_SUIT);
            if (pat[0])
                fillr(px + 3, py - 0, 2, 2, C_TXT);
#endif
        }
    }
}

static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " V", lives_no);
    pair(buf, " T", matches_no);
    if (opt_lives) {
        scat(buf, "/");
        pair(buf, "", pat[5]);
    }
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    scat(buf, pat[0] ? "LEVA TIGELA" :
         "PEGA ACUCAR");
    pair(buf, " X", pat[6]);
    if (!opt_lives)
        pair(buf, " T", time_left / 30);
    text_at(
#ifdef SG6
        4,
#else
        16,
#endif
        buf, pat[0] ? C_ACC : C_TXT);
    text_at(MSG_Y, msg_buf, C_TXT);
    hud_dirty = 0;
}

static void draw_field(void)
{
    int x, y;
    clear_screen();
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            draw_cell(x, y);
    draw_hud();
}

static void finish_game(int won)
{
    last_result = won;
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    clear_screen();
    if (won)
        panel_line(1, "TIGELA CHEIA!", C_ACC);
    else
        panel_line(1, "MASTIGADO!", C_ACC);
    panel_line(2, "KILLER", C_TXT);
    panel_line(3, "CORNFLAKE", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "ACUCARES ", matches_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "PEGADAS ", done_no);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "PONTOS ", total_pts);
        panel_line(7, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(8, buf, C_ACC);
    }
    panel_line(9, "ENTER VOLTA", C_ACC);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}

static void spawn_lump(int i)
{
    int x, y, tries;
    for (tries = 0; tries < 200; tries++) {
        x = rnd(GW); y = rnd(GH);
        if (is_wall(x, y)) continue;
        if (x == DISH_X) {
            if (y == DISH_Y) continue;
        }
        if (x == cursor_x) {
            if (y == cursor_y) continue;
        }
        if (x == sel_x) {
            if (y == sel_y) continue;
        }
        if (lump_at(x, y) >= 0) continue;
        inv_x[i] = (unsigned char)x;
        inv_y[i] = (unsigned char)y;
        inv_on[i] = 1;
        return;
    }
    inv_on[i] = 0;
}

static void count_lumps(void)
{
    int i, n;
    n = 0;
    for (i = 0; i < 6; i++)
        if (inv_on[i]) n++;
    pat[3] = (unsigned char)n;
}

static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    for (i = 0; i < 8; i++) {
        inv_on[i] = 0; inv_x[i] = 0;
        inv_y[i] = 0; inv_ch[i] = 0;
    }
    matches_no = 0; done_no = 0; peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    time_left = opt_lives ? 0 : 2700;
    total_pts = 0; lives_no = 3; sel_on = 1;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    sel_x = 15; sel_y = 0;
    pat[5] = 6;
    nsym_no = 6;
    if (opt_speed == 0) pat[2] = 34;
    else if (opt_speed == 2) pat[2] = 16;
    else pat[2] = 24;
    pat[1] = pat[2];
    for (i = 0; i < 6; i++) spawn_lump(i);
    count_lumps();
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 45;
    sync_score();
    game_state = 2;
    set_msg("FUJA DO FLOCO!");
    draw_field();
}

static void caught(void)
{
    int i;
    done_no++;
    lives_no--;
    pat[6] = 0;
    sfx_boom();
    if (pat[0]) {
        pat[0] = 0;
        for (i = 0; i < 6; i++) {
            if (!inv_on[i]) {
                spawn_lump(i);
                break;
            }
        }
        count_lumps();
    }
    set_msg("MASTIGOU! -1");
    phase_no = 2;
    view_left = 60;
    hud_dirty = 1;
}

static void check_catch(void)
{
    if (phase_no != 1) return;
    if (cursor_x == sel_x) {
        if (cursor_y == sel_y) caught();
    }
}

static void step_player(int dx, int dy)
{
    int nx, ny, li, gain;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    if (is_wall(nx, ny)) {
        sfx_bad();
        return;
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    cursor_x = nx;
    cursor_y = ny;
    peeks_no++;
    draw_cell(pcursor_x, pcursor_y);
    li = lump_at(nx, ny);
    if (li >= 0) {
        if (!pat[0]) {
            inv_on[li] = 0;
            pat[0] = 1;
            turns_no++;
            count_lumps();
            total_pts += 10;
            set_msg("APANHOU! TIGELA");
            sfx_flag();
        }
    }
    if (nx == DISH_X) {
        if (ny == DISH_Y) {
            if (pat[0]) {
                pat[0] = 0;
                matches_no++;
                pat[6]++;
                gain = 50 + pat[6] * 10;
                total_pts += gain;
                set_msg("NA TIGELA!");
                sfx_ok();
                if (opt_lives) {
                    if (matches_no >= pat[5]) {
                        total_pts += lives_no * 100;
                        phase_no = 2;
                        view_left = 60;
                        set_msg("TIGELA CHEIA!");
                    }
                } else {
                    int i;
                    for (i = 0; i < 6; i++) {
                        if (!inv_on[i]) {
                            spawn_lump(i);
                            draw_cell(inv_x[i],
                                      inv_y[i]);
                            break;
                        }
                    }
                    count_lumps();
                }
            }
        }
    }
    draw_cell(cursor_x, cursor_y);
    sync_score();
    hud_dirty = 1;
    check_catch();
}

static void step_flake(void)
{
    int dx, dy, ox, oy, tries;
    static const signed char dirs[4][2] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };
    int best, bd, d, i, nx, ny;
    ox = sel_x; oy = sel_y;
    best = -1; bd = 999;
    for (i = 0; i < 4; i++) {
        nx = sel_x + dirs[i][0];
        ny = sel_y + dirs[i][1];
        if (is_wall(nx, ny)) continue;
        dx = nx - cursor_x;
        if (dx < 0) dx = -dx;
        dy = ny - cursor_y;
        if (dy < 0) dy = -dy;
        d = dx + dy;
        if (d < bd) {
            bd = d;
            best = i;
        }
    }
    if (best < 0) return;
    /* as vezes erra de proposito,
     * senao o labirinto vira armadilha */
    if (rnd(5) == 0) {
        for (tries = 0; tries < 8; tries++) {
            i = rnd(4);
            nx = sel_x + dirs[i][0];
            ny = sel_y + dirs[i][1];
            if (!is_wall(nx, ny)) {
                best = i;
                break;
            }
        }
    }
    sel_x += dirs[best][0];
    sel_y += dirs[best][1];
    draw_cell(ox, oy);
    draw_cell(sel_x, sel_y);
    check_catch();
}

static void play_frame(int input)
{
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 0) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            set_msg("PEGA ACUCAR");
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            if (opt_lives) {
                if (matches_no >= pat[5]) {
                    finish_game(lives_no > 0);
                    return;
                }
            }
            if (lives_no <= 0) {
                finish_game(0);
                return;
            }
            if (!opt_lives) {
                if (time_left <= 0) {
                    finish_game(matches_no >= 6);
                    return;
                }
            }
            /* renasce longe do floco */
            {
                int ox, oy;
                ox = cursor_x; oy = cursor_y;
                cursor_x = 0; cursor_y = 0;
                sel_x = 15; sel_y = 0;
                draw_cell(ox, oy);
                draw_cell(0, 0);
                draw_cell(15, 0);
            }
            pat[1] = pat[2];
            phase_no = 1;
            set_msg("CONTINUA");
        }
    } else {
        if (!opt_lives) {
            if (time_left > 0) time_left--;
            if (time_left % 30 == 0) hud_dirty = 1;
            if (time_left <= 0) {
                phase_no = 2;
                view_left = 45;
                set_msg("TEMPO ESGOTADO");
            }
        }
        if (phase_no == 1) {
            if (move_cool > 0) move_cool--;
            if (move_cool == 0) {
                if (input & MOVE_LEFT) {
                    step_player(-1, 0);
                    move_cool = 6;
                } else if (input & MOVE_RIGHT) {
                    step_player(1, 0);
                    move_cool = 6;
                } else if (input & MOVE_UP) {
                    step_player(0, -1);
                    move_cool = 6;
                } else if (input & MOVE_DOWN) {
                    step_player(0, 1);
                    move_cool = 6;
                }
            }
            if (phase_no == 1) {
                if (pat[1] > 0) pat[1]--;
                if (pat[1] == 0) {
                    pat[1] = pat[2];
                    step_flake();
                }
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
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B ");
    scat(buf, opt_lives ? "6 ACUCARES" : "TEMPO");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "KILLER", C_ACC);
    panel_line(1, "CORNFLAKE", C_ACC);
    panel_line(2, "PEGA ACUCAR", C_TXT);
    panel_line(3, "POE NA TIGELA", C_TXT);
    panel_line(4, "FUJA DO FLOCO", C_TXT);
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
    panel_line(1, "O P A Z MOVE", C_TXT);
    panel_line(2, "SO 1 TORRAO", C_TXT);
    panel_line(3, "LEVA TIGELA", C_ACC);
    panel_line(4, "NO CANTO BAIXO", C_TXT);
    panel_line(5, "O FLOCO PERSEGUE", C_TXT);
    panel_line(6, "PEGADO -1 VIDA", C_TXT);
    panel_line(7, "JOY MOVE TAMBEM", C_ACC);
    panel_line(8, "Q SO NO JOYSTICK", C_TXT);
    panel_line(9, "ESPACO PAUSA", C_TXT);
    panel_line(10, "NA PAUSA R T", C_TXT);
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
    round_no = 16101;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 0;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("FUJA DO FLOCO!");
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
