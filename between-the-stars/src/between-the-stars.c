/*
 * BETWEEN THE STARS ZX81 -> MC-1000
 * Troca declarada: o cogitado Rain
 * Rain Go Away nao tem edicao
 * ZX81/TS1000 confirmada nas buscas
 * (NVG/WOS, Sinclair Library,
 * Timex/Sinclair Computers,
 * zx81stuff); e cantiga infantil.
 * Substituto: Between the Stars,
 * listagem em 70 Games for the
 * Timex/Sinclair 1000 and 1500
 * (Tim Hartnell, Addison-Wesley,
 * 1983, p. 73), secao de tabuleiro
 * e simulacoes. Slug livre no
 * catalogo, no repo e na sequencia
 * 147 (conferido antes de fixar e
 * de novo antes de escrever);
 * pasta renomeada.
 * Descricao publica usada: cubo de
 * espaco 10x10x10 sob guarda da
 * nave, coordenadas norte/sul,
 * leste/oeste e frente/tras.
 * Mecanica recriada dessa descricao,
 * adaptacoes declaradas: grade
 * 10x10 da camada atual, K/L mudam
 * a camada (joystick: fogo+seta),
 * torpedo reto na direcao da nave
 * so acerta na mesma camada,
 * invasores rumam a base no canto
 * 0,0,0 e atiram alinhados na
 * mesma camada; scanner mostra a
 * distancia do mais proximo.
 * Derrubar vale 100, dourado 250;
 * 10 derrubados vencem; base
 * atingida, tiro ou colisao tira
 * energia (3 ou 5). Opcoes no
 * titulo: velocidade e energia.
 * Joystick 1 move e dispara; Q e o
 * baixo do joystick 1, inerte no
 * teclado. Quem comeca escolhe;
 * nao misture. Textos pt-BR
 * proprios, sem ROM/codigo/arte
 * copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 147, ZX 81. Modo de
 * jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho
 * incremental. CG6 $98, RG6 -DMONO
 * $9E (preto sobre branco), SG6
 * -DSG6 $60 (A/S global, placar em
 * blocos, EMU1000 nao renderiza
 * SG6). BSS<$4000. Sem soma de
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

/* ---------------- o jogo ----------------
 * Cubo 10x10x10: ship_x leste,
 * ship_y norte, ship_z camada.
 * Grade da camada atual na tela,
 * HUD linhas 0,1 e 11. */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_speed, opt_lives;
int level_no, seconds_no, total_pts;
int ship_x, ship_y, ship_z;
int pship_x, pship_y, pship_z;
int gate_y, gates_no, lives_no;
int plane_x;
int passed_no, crashed_no, dash_no, dash_left;
int ms_on, bomb_on, fire_prev;
int launches_no, face_x, face_y;
int scan_dz, hud_dirty;
static char msg_buf[24];
static unsigned int rng_state;
#define MAXEN 5
#define TARGET 10
static int en_x[MAXEN], en_y[MAXEN], en_z[MAXEN];
static int en_on[MAXEN], en_gold[MAXEN];
static int spawn_tick, msg_tick;
static int invuln_tick, move_cool, fire_cool;
static int enemy_tick, joy_depth_prev;
static int beam_x, beam_y, beam_dx, beam_dy, beam_len;
static int ebeam_x, ebeam_y, ebeam_dx, ebeam_dy;
static int ebeam_len, ebeam_left;
#if defined(SG6)
#define C_SPACE 4
#define C_GRID  2
#define C_SHIP  1
#define C_ENEMY 3
#define C_GOLD  1
#define C_TBEAM  3
#define C_BASE  2
#define C_PALE 2
#define C_STAR  1
#elif defined(MONO)
#define C_SPACE 1
#define C_GRID  0
#define C_SHIP  0
#define C_ENEMY 0
#define C_GOLD  0
#define C_TBEAM  0
#define C_BASE  0
#define C_PALE 0
#define C_STAR  0
#else
#define C_SPACE 2
#define C_GRID  0
#define C_SHIP  1
#define C_ENEMY 3
#define C_GOLD  0
#define C_TBEAM  1
#define C_BASE  0
#define C_PALE 0
#define C_STAR  1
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
{ scopy(msg_buf, s); msg_id++; msg_tick = 70; hud_dirty = 1; }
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
static int iabs(int v) { return v < 0 ? -v : v; }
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
#ifdef SG6
/* elementos SG6: celula 6x3 */
static int cell_gx(int cx) { return 2 + cx * 6; }
static int cell_gy(int cy) { return 10 + (9 - cy) * 3; }
#else
static int cell_gx(int cx) { return 9 + cx * 11; }
static int cell_gy(int cy) { return 34 + (9 - cy) * 14; }
#endif
static void draw_ship_cell(int gx, int gy)
{
    unsigned char c = C_SHIP;
    if (invuln_tick > 0) c = C_TBEAM;
#ifdef SG6
    rect_el(gx + 2, gy, 2, 3, c);
    rect_el(gx + 1, gy + 1, 4, 1, c);
    sg_plot_el(gx + 3 + face_x * 2, gy + 1 - face_y,
               C_ENEMY);
    return;
#endif
    fill_r(gx + 4, gy + 3, 3, 8, c);
    fill_r(gx + 2, gy + 6, 7, 3, c);
    fill_r(gx + 5 + face_x * 4, gy + 6 - face_y * 5,
           2, 2, C_ENEMY);
}
static void draw_enemy_cell(int gx, int gy, int gold)
{
    unsigned char c = gold ? C_GOLD : C_ENEMY;
#ifdef SG6
    rect_el(gx + 2, gy, 3, 2, c);
    rect_el(gx + 1, gy + 1, 5, 1, c);
    sg_plot_el(gx + 3, gy + 1, gold ? C_SHIP : C_SPACE);
    return;
#endif
    fill_r(gx + 4, gy + 2, 3, 2, c);
    fill_r(gx + 2, gy + 4, 7, 5, c);
    fill_r(gx + 4, gy + 9, 3, 2, c);
    if (gold) fill_r(gx + 4, gy + 5, 3, 3, C_SHIP);
    else fill_r(gx + 5, gy + 6, 1, 1, C_SPACE);
}
static void draw_cell(int cx, int cy)
{
    int gx, gy, i, dz, ex, ey, ez;
    gx = cell_gx(cx); gy = cell_gy(cy);
#ifdef SG6
    rect_el(gx, gy, 6, 3, C_SPACE);
    rect_el(gx, gy, 6, 1, C_GRID);
    rect_el(gx, gy, 1, 3, C_GRID);
    if ((cx * 7 + cy * 13) % 5 == 0)
        sg_plot_el(gx + 4, gy + 2, C_STAR);
    if (cx == 0 && cy == 0) {
        if (ship_z == 0)
            rect_el(gx + 2, gy + 1, 3, 2, C_BASE);
        else
            sg_plot_el(gx + 3, gy + 1, C_PALE);
    }
#else
    fill_r(gx, gy, 11, 14, C_SPACE);
    fill_r(gx, gy, 11, 1, C_GRID);
    fill_r(gx, gy, 1, 14, C_GRID);
    if ((cx * 7 + cy * 13) % 5 == 0)
        fill_r(gx + 8, gy + 11, 1, 1, C_STAR);
    if (cx == 0 && cy == 0) {
        if (ship_z == 0) {
            fill_r(gx + 2, gy + 8, 7, 4, C_BASE);
            fill_r(gx + 4, gy + 4, 3, 4, C_BASE);
        } else
            fill_r(gx + 4, gy + 6, 3, 3, C_PALE);
    }
#endif
    for (i = 0; i < MAXEN; i++) {
        if (!en_on[i]) continue;
        ex = en_x[i]; ey = en_y[i]; ez = en_z[i];
        if (ex != cx) continue;
        if (ey != cy) continue;
        dz = iabs(ez - ship_z);
        if (dz == 0) draw_enemy_cell(gx, gy, en_gold[i]);
        else if (dz == 1) {
#ifdef SG6
            sg_plot_el(gx + 3, gy + 1, C_PALE);
#else
            fill_r(gx + 4, gy + 6, 3, 3, C_PALE);
#endif
        }
    }
    if (cx == ship_x && cy == ship_y)
        draw_ship_cell(gx, gy);
}
static void redraw_all_cells(void)
{
    int cx, cy;
    for (cy = 0; cy < 10; cy++)
        for (cx = 0; cx < 10; cx++)
            draw_cell(cx, cy);
}
static void update_scanner(void)
{
    int i, d, best, ex, ey, ez;
    best = 99; scan_dz = 0; gates_no = 0;
    plane_x = -1;
    for (i = 0; i < MAXEN; i++) {
        if (!en_on[i]) continue;
        gates_no++;
        ex = en_x[i]; ey = en_y[i]; ez = en_z[i];
        if (plane_x < 0) plane_x = ex;
        d = iabs(ex - ship_x);
        d += iabs(ey - ship_y);
        d += iabs(ez - ship_z);
        if (d < best) { best = d; scan_dz = ez - ship_z; }
    }
    gate_y = best == 99 ? -1 : best;
}
static void draw_hud(void)
{
    char buf[24];
    update_scanner();
    buf[0] = 0; pair(buf, "PTS ", total_pts);
    pair(buf, " ENE ", lives_no);
    panel_line(0, buf, C_TXT);
    if (msg_tick > 0) {
        panel_line(1, msg_buf, C_ACC);
    } else {
        buf[0] = 0; pair(buf, "ABATES ", passed_no);
        pair(buf, "/", TARGET);
        pair(buf, " NV ", level_no);
        panel_line(1, buf, C_ACC);
    }
    buf[0] = 0; pair(buf, "N", ship_y);
    pair(buf, " L", ship_x);
    pair(buf, " C", ship_z);
    if (gate_y >= 0) {
        pair(buf, " D", gate_y);
        if (scan_dz > 0) scat(buf, "+");
        else if (scan_dz < 0) scat(buf, "-");
    }
    panel_line(11, buf, C_TXT);
    hud_dirty = 0;
}
static void draw_field(void)
{
    clear_screen();
    fill_r(0, 32, 128, 144, C_SPACE);
    redraw_all_cells();
    draw_hud();
}
static void finish_game(int won)
{
    game_state = 5;
    last_result = won;
    end_reason = won ? 1 : 2;
    sync_score();
    if (won) sfx_fanfare(); else sfx_boom();
    panel_line(3, won ? "CUBO SEGURO" : "FIM DA GUARDA",
               C_ACC);
    panel_line(4, won ? "VOCE VENCEU" : "NAVE PERDIDA",
               C_TXT);
    panel_line(5, "ENTER VOLTA", C_ACC);
    hud_dirty = 1;
}
static void damage(int why)
{
    if (invuln_tick > 0) return;
    lives_no--;
    invuln_tick = 60;
    hud_dirty = 1;
    sfx_bad();
    if (why == 1) set_msg("BASE ATINGIDA");
    else if (why == 2) set_msg("COLISAO");
    else set_msg("ATINGIDO");
    draw_cell(ship_x, ship_y);
    if (lives_no <= 0) finish_game(0);
}
static void spawn_enemy(void)
{
    int i, tries, x, y, z;
    for (i = 0; i < MAXEN; i++)
        if (!en_on[i]) break;
    if (i >= MAXEN) return;
    x = 9; y = 9; z = 9;
    for (tries = 0; tries < 20; tries++) {
        x = rnd(10); y = rnd(10); z = rnd(10);
        if (x + y + z < 14) continue;
        if (x == ship_x && y == ship_y) continue;
        break;
    }
    en_x[i] = x; en_y[i] = y; en_z[i] = z;
    en_gold[i] = rnd(5) == 0 ? 1 : 0;
    en_on[i] = 1;
    draw_cell(x, y);
    hud_dirty = 1;
}
static int max_active(void)
{
    int n = 2 + level_no;
    if (n > MAXEN) n = MAXEN;
    return n;
}
static void setup_level(void)
{
    int i;
    for (i = 0; i < MAXEN; i++) en_on[i] = 0;
    ship_x = 5; ship_y = 5; ship_z = 5;
    pship_x = ship_x; pship_y = ship_y; pship_z = ship_z;
    face_x = 0; face_y = 1;
    ms_on = 0; bomb_on = 0; dash_left = 0;
    ebeam_left = 0; fire_prev = 0;
    spawn_tick = 5; enemy_tick = 40;
    invuln_tick = 0; move_cool = 0; fire_cool = 0;
    joy_depth_prev = 0;
    draw_field();
    spawn_enemy();
    spawn_enemy();
    draw_hud();
}
static void setup_game(void)
{
    games++;
    total_pts = 0; level_no = 1;
    lives_no = opt_lives;
    passed_no = 0; crashed_no = 0;
    launches_no = 0; dash_no = 0;
    seconds_no = 0; end_reason = 0;
    game_state = 2;
    set_msg("PROTEJA A BASE");
    setup_level();
    sync_score();
}
static void erase_beam(void)
{
    int i, cx, cy;
    cx = beam_x; cy = beam_y;
    for (i = 0; i < beam_len; i++) {
        cx += beam_dx; cy += beam_dy;
        if (cx < 0 || cx > 9) break;
        if (cy < 0 || cy > 9) break;
        draw_cell(cx, cy);
    }
    ms_on = 0; dash_left = 0;
}
static void erase_ebeam(void)
{
    int i, cx, cy;
    cx = ebeam_x; cy = ebeam_y;
    for (i = 0; i < ebeam_len; i++) {
        cx += ebeam_dx; cy += ebeam_dy;
        if (cx < 0 || cx > 9) break;
        if (cy < 0 || cy > 9) break;
        draw_cell(cx, cy);
    }
    bomb_on = 0; ebeam_left = 0;
}
static void draw_beam_cell(int cx, int cy, int dx)
{
    int gx, gy;
    gx = cell_gx(cx); gy = cell_gy(cy);
#ifdef SG6
    if (dx != 0) rect_el(gx, gy + 1, 6, 1, C_TBEAM);
    else rect_el(gx + 3, gy, 1, 3, C_TBEAM);
#else
    if (dx != 0) fill_r(gx, gy + 6, 11, 2, C_TBEAM);
    else fill_r(gx + 5, gy, 2, 14, C_TBEAM);
#endif
}
static void fire_torpedo(void)
{
    int cx, cy, i, step, hit, ex, ey, ez, other;
    if (fire_cool > 0) return;
    fire_cool = 12;
    launches_no++;
    sfx_flag();
    if (ms_on) erase_beam();
    beam_x = ship_x; beam_y = ship_y;
    beam_dx = face_x; beam_dy = face_y;
    beam_len = 0; hit = -1; other = 0;
    cx = ship_x; cy = ship_y;
    for (step = 0; step < 9; step++) {
        cx += face_x; cy += face_y;
        if (cx < 0 || cx > 9) break;
        if (cy < 0 || cy > 9) break;
        beam_len++;
        draw_beam_cell(cx, cy, face_x);
        for (i = 0; i < MAXEN; i++) {
            if (!en_on[i]) continue;
            ex = en_x[i]; ey = en_y[i]; ez = en_z[i];
            if (ex != cx) continue;
            if (ey != cy) continue;
            if (ez == ship_z) hit = i;
            else other = 1;
        }
        if (hit >= 0) break;
    }
    ms_on = 1; dash_left = 6;
    if (hit >= 0) {
        total_pts += en_gold[hit] ? 250 : 100;
        en_on[hit] = 0;
        passed_no++;
        sfx_boom();
        set_msg(en_gold[hit] ? "DOURADO 250" : "ABATE 100");
        if (passed_no % 4 == 0) {
            level_no++;
            set_msg("NIVEL SOBE");
        }
        sync_score();
        hud_dirty = 1;
        if (passed_no >= TARGET) finish_game(1);
    } else if (other) {
        set_msg("OUTRA CAMADA");
    }
}
static void change_depth(int dz)
{
    int nz = ship_z + dz;
    if (nz < 0 || nz > 9) return;
    ship_z = nz;
    dash_no++;
    sfx_ok();
    redraw_all_cells();
    hud_dirty = 1;
}
static void enemy_shoot(int i)
{
    int ex, ey, dx, dy, steps, cx, cy, s;
    ex = en_x[i]; ey = en_y[i];
    dx = 0; dy = 0;
    if (ex == ship_x) dy = ship_y > ey ? 1 : -1;
    else dx = ship_x > ex ? 1 : -1;
    steps = iabs(ship_x - ex) + iabs(ship_y - ey);
    if (bomb_on) erase_ebeam();
    ebeam_x = ex; ebeam_y = ey;
    ebeam_dx = dx; ebeam_dy = dy;
    ebeam_len = steps;
    cx = ex; cy = ey;
    for (s = 0; s < steps; s++) {
        cx += dx; cy += dy;
        draw_beam_cell(cx, cy, dx);
    }
    bomb_on = 1; ebeam_left = 6;
    damage(3);
}
static void enemy_step(void)
{
    int i, ex, ey, ez, axis, ox, oy;
    for (i = 0; i < MAXEN; i++) {
        if (game_state != 2) return;
        if (!en_on[i]) continue;
        ex = en_x[i]; ey = en_y[i]; ez = en_z[i];
        ox = ex; oy = ey;
        if (rnd(4) == 0) axis = rnd(3);
        else if (ex >= ey && ex >= ez) axis = 0;
        else if (ey >= ez) axis = 1;
        else axis = 2;
        if (axis == 0 && ex > 0) ex--;
        else if (axis == 1 && ey > 0) ey--;
        else if (axis == 2 && ez > 0) ez--;
        else if (ex > 0) ex--;
        else if (ey > 0) ey--;
        else if (ez > 0) ez--;
        en_x[i] = ex; en_y[i] = ey; en_z[i] = ez;
        draw_cell(ox, oy);
        draw_cell(ex, ey);
        hud_dirty = 1;
        if (ex == 0 && ey == 0 && ez == 0) {
            en_on[i] = 0;
            crashed_no++;
            draw_cell(0, 0);
            damage(1);
            continue;
        }
        if (ex == ship_x && ey == ship_y
            && ez == ship_z) {
            en_on[i] = 0;
            crashed_no++;
            draw_cell(ex, ey);
            damage(2);
            continue;
        }
        if (ez == ship_z && invuln_tick == 0
            && rnd(3) == 0) {
            if (ex == ship_x || ey == ship_y)
                enemy_shoot(i);
        }
    }
}
static void play_frame(int input)
{
    int dx, dy, nx, ny, period, i, ex, ey, ez;
    if (msg_tick > 0) {
        msg_tick--;
        if (msg_tick == 0) hud_dirty = 1;
    }
    if (invuln_tick > 0) {
        invuln_tick--;
        if (invuln_tick == 0) draw_cell(ship_x, ship_y);
    }
    if (move_cool > 0) move_cool--;
    if (fire_cool > 0) fire_cool--;
    if (ms_on) {
        dash_left--;
        if (dash_left <= 0) erase_beam();
    }
    if (bomb_on) {
        ebeam_left--;
        if (ebeam_left <= 0) erase_ebeam();
    }
    /* camada: K/L no teclado; no joystick,
     * fogo segurado + cima/baixo */
    if (!control_joystick_mode) {
        if (ev_char == 'K') change_depth(-1);
        else if (ev_char == 'L') change_depth(1);
    } else if ((input & MOVE_FIRE)
               && (input & (MOVE_UP | MOVE_DOWN))) {
        if (!joy_depth_prev) {
            joy_depth_prev = 1;
            if (input & MOVE_UP) change_depth(1);
            else change_depth(-1);
        }
    } else {
        joy_depth_prev = 0;
    }
    dx = 0; dy = 0;
    if (input & MOVE_LEFT) dx = -1;
    if (input & MOVE_RIGHT) dx = 1;
    if (input & MOVE_UP) dy = 1;
    if (input & MOVE_DOWN) dy = -1;
    if (control_joystick_mode && (input & MOVE_FIRE)
        && dy != 0)
        dy = 0;
    if (dx != 0 || dy != 0) {
        if (dx != 0) { face_x = dx; face_y = 0; }
        else { face_x = 0; face_y = dy; }
        if (move_cool == 0) {
            nx = ship_x + dx; ny = ship_y + dy;
            if (nx >= 0 && nx <= 9
                && ny >= 0 && ny <= 9) {
                pship_x = ship_x; pship_y = ship_y;
                ship_x = nx; ship_y = ny;
                draw_cell(pship_x, pship_y);
                draw_cell(ship_x, ship_y);
                hud_dirty = 1;
                for (i = 0; i < MAXEN; i++) {
                    if (!en_on[i]) continue;
                    ex = en_x[i]; ey = en_y[i];
                    ez = en_z[i];
                    if (ex == ship_x && ey == ship_y
                        && ez == ship_z) {
                        en_on[i] = 0;
                        crashed_no++;
                        draw_cell(ship_x, ship_y);
                        damage(2);
                        break;
                    }
                }
            }
            move_cool = opt_speed == 0 ? 8
                : opt_speed == 2 ? 4 : 6;
        }
    }
    if (game_state != 2) return;
    if ((input & MOVE_FIRE) && !fire_prev) {
        if (!control_joystick_mode)
            fire_torpedo();
        else if (dy == 0 && dx == 0)
            fire_torpedo();
        else if (!(input & (MOVE_UP | MOVE_DOWN)))
            fire_torpedo();
    }
    fire_prev = (input & MOVE_FIRE) ? 1 : 0;
    update_scanner();
    if (gates_no < max_active()
        && passed_no + gates_no < TARGET) {
        spawn_tick--;
        if (spawn_tick <= 0) {
            spawn_enemy();
            spawn_tick = 90;
        }
    }
    enemy_tick--;
    if (enemy_tick <= 0) {
        enemy_step();
        period = opt_speed == 0 ? 55
            : opt_speed == 2 ? 30 : 42;
        period -= (level_no - 1) * 4;
        if (period < 18) period = 18;
        enemy_tick = period;
    }
    if (hud_dirty && game_state == 2) draw_hud();
}
static const char *speed_name(void)
{
    if (opt_speed == 0) return "LENTA";
    if (opt_speed == 2) return "RAPIDA";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A VELOC ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; pair(buf, "B ENERGIA ", opt_lives);
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "BETWEEN THE", C_ACC);
    panel_line(1, "STARS", C_ACC);
    panel_line(2, "CUBO 10X10X10", C_TXT);
    panel_line(3, "PROTEJA A BASE", C_TXT);
    panel_line(4, "10 ABATES GANHA", C_ACC);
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
    panel_line(0, "AJUDA", C_ACC);
    panel_line(1, "O P LESTE OESTE", C_TXT);
    panel_line(2, "A Z NORTE SUL", C_TXT);
    panel_line(3, "K L CAMADA", C_ACC);
    panel_line(4, "M TORPEDO RETO", C_TXT);
    panel_line(5, "MESMA CAMADA", C_TXT);
    panel_line(6, "ACERTA O ALVO", C_TXT);
    panel_line(7, "JOY MOVE E ATIRA", C_ACC);
    panel_line(8, "FOGO+SETA CAMADA", C_TXT);
    panel_line(9, "T PAUSA R VOLTA", C_TXT);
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
    round_no = 14701;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 3;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    ship_x = 5; ship_y = 5; ship_z = 5;
    pship_x = ship_x; pship_y = ship_y; pship_z = ship_z;
    
    gate_y = 0; gates_no = 0; plane_x = 0;
    lives_no = 3;
    passed_no = 0; crashed_no = 0;
    dash_no = 0; dash_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("PROTEJA A BASE");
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
                opt_lives = opt_lives == 3 ? 5 : 3;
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
