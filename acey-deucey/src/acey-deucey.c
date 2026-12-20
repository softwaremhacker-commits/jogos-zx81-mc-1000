/*
 * ACEY DEUCEY (entre as duas) ZX81
 * -> CCE MC-1000
 * Edicao ZX81 confirmada: "Acey
 * Ducey" da SyncMaster para TS 1000
 * (clone do ZX81), jogo grafico de
 * cartas (Timex/Sinclair Computers);
 * type-in de David Lubar na SYNC
 * jan/fev 1981 (ZX80) e Acey Ducey
 * de Charlie Day em The Plotter
 * jan/1985. Slug acey-deucey livre
 * no catalogo/repo da seq. 125.
 * Recriacao original pelas regras
 * publicas: sem ROM, codigo ou arte
 * copiados.
 * Adaptacoes declaradas: dois postes
 * abertos; aposta (ou passa com 0)
 * que a terceira cai estritamente
 * entre eles; acerto paga 1:1; fora
 * perde a aposta; poste (terceira
 * igual a um poste) perde o dobro
 * (extra limitado ao saldo); as no
 * primeiro poste pode ser baixo (1)
 * ou alto (14), terceira as sempre
 * alto; par ou postes colados sem
 * espaco redistribuem sem aposta;
 * fichas 10/25/50/100/250, aposta
 * ajustavel de 0 ao saldo; sapato
 * de 1/2/4 baralhos sem repeticao
 * dentro de cada baralho, reembaralho
 * com menos de 10 cartas; meta de
 * fichas ou falencia encerram; sem
 * pote comum nem varios jogadores.
 * Teclado O/P ajusta a aposta (e o
 * as baixo/alto), A/Z muda a ficha,
 * M confirma, T pausa; joystick 1
 * esq/dir ajusta, cima/baixo muda a
 * ficha, fogo confirma (Q e o baixo
 * do joystick 1, nao usado no
 * teclado). Nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 125, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem
 * encadear a da ROM, matriz AY reg7
 * reescrito a cada varredura, quem
 * comeca escolhe teclado/joystick,
 * desenho incremental (so linhas e
 * cartas mudam).
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * placar em letras de bloco, EMU1000
 * nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos.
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
/* CG6: feltro verde, texto amarelo,
 * detalhe vermelho, carta amarela */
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
    ld      (hl), 0x00  /* feltro verde CG6 */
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

static const unsigned int font[45] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38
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

static void poll_input(void)
{
    /* 16 teclas: 1<<i cabe no int de
     * 16 bits (17+ estouraria) */
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0x7F, 0xFE, 0xFB, 0xFD, 0xFD, 0xFD, 0xFD, 0xFB};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x01,
         0x02, 0x04, 0x10, 0x02, 0x04, 0x08, 0x10, 0x08};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'B',
         'O', 'P', '2', 'I', 'Q', 'Y', '1', 'Z'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 16; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 16; i++)
        if ((cur & (1 << i)) && !(ev_prev & (1 << i))) {
            ev_char = chars[i];
            break;
        }
    ev_prev = cur;
}

static void input_reset(void)
{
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


/* ---------------- o jogo: ACEY DEUCEY ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode, cur_player;
int timer_no, cross_no, exit_open;
int phase_no, kills_no, quota_no;
int cell_x, cell_y, treasure_got, clues_no;
int enemy_no, exit_x, exit_y, treasure_left, facing_no;
int guard_no, reveal_no, lamp_left;
int speed_no, dist_no, scroll_no;
int ball_dx, ball_dy;
int treasure_x[1], treasure_y[1];
unsigned char treasure_state[1];
int guard_x[12], guard_y[12];
unsigned char guard_state[12];
unsigned char guard_speed[12];
unsigned char maze_cells[8];
unsigned char defl_cells[8];
unsigned char cell_state[72];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
char cur_word[16];
int word_len, errors_no, max_errors;
int diff_opt, vidas_opt, speed_opt;
unsigned char grid_cells[225];

/* estado do Acey Deucey (lido pelo smoke) */
int bankroll, bet_amt, chip_no, bankroll_before;
int decks_no, meta_no, start_no;
int post1, post2, third_no;
int rank1, rank2, rank3, lo_no, hi_no, spread_no;
int ace_low, redeals_no;
int rounds_no, wins_no, losses_no, posts_no, passes_no;
int last_result, payout_no, delta_no;
int shoe_pos, shoe_n, reshuffles_no;
unsigned char shoe[208];
static int anim_left, deal_step, wait_left;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[8][20];
static int lines_valid;

static const int start_tab[3] = {100, 500, 1000};
static const int decks_tab[3] = {1, 2, 4};
static const int meta_tab[3] = {500, 2000, 5000};
static const int chip_tab[5] = {10, 25, 50, 100, 250};
/* naipes: E espadas C copas O ouros P paus */
static const char suit_ch[4] = {'E', 'C', 'O', 'P'};

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) {
        scat(buf, "-");
        num_to_str(num, -v);
    } else
        num_to_str(num, v);
    scat(buf, num);
}

static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    msg_id++;
}

static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}

static void sync_score(void)
{
    score = bankroll > 0 ? (unsigned int)bankroll : 0;
    *(unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score) hi_score = score;
}

static void draw_line_cached(int slot, int row,
                             const char *s,
                             unsigned char c)
{
    int i, same;
    same = lines_valid;
    if (same) {
        for (i = 0; i < 20; i++) {
            if (last_lines[slot][i] != s[i]) {
                same = 0;
                break;
            }
            if (s[i] == 0) break;
        }
    }
    if (same) return;
    for (i = 0; i < 19 && s[i]; i++)
        last_lines[slot][i] = s[i];
    last_lines[slot][i] = 0;
    panel_line(row, s, c);
}

/* carta: id 0..207; valor rank%13 (0=A..12=K),
 * naipe (id/13)%4, copia id/52 */
static int card_rank(int id) { return id % 13; }
static int card_suit(int id) { return (id / 13) % 4; }

/* valor p/ comparar: 2..13, as alto 14 */
static int rank_val(int id)
{
    int r;
    r = card_rank(id);
    if (r == 0) return 14;
    return r + 1;
}

static void rank_str(char *buf, int id)
{
    int r;
    r = card_rank(id);
    if (r == 0) scopy(buf, "A");
    else if (r == 10) scopy(buf, "J");
    else if (r == 11) scopy(buf, "Q");
    else if (r == 12) scopy(buf, "K");
    else num_to_str(buf, r + 1);
}

/* idx 0 poste1, 1 terceira, 2 poste2 */
static void draw_card(int idx, int id)
{
    int x, y;
    char buf[4];
    unsigned char face, ink;
    x = 8 + idx * 40;
    y = 56;
    if (id < 0) {
        box_log(x, y, 32, 40, C_BG);
        box_log(x + 2, y + 2, 28, 36,
                id == -2 ? C_ACC : C_BG);
        if (id == -2)
            box_log(x + 6, y + 6, 20, 28, C_TXT);
        return;
    }
#ifdef MONO
    face = 1; ink = 0;
#elif defined(SG6)
    face = 1;
    ink = (card_suit(id) == 1
           || card_suit(id) == 2) ? 3 : 2;
#else
    face = 1;
    ink = (card_suit(id) == 1
           || card_suit(id) == 2) ? 3 : 2;
#endif
    box_log(x, y, 32, 40, ink);
    box_log(x + 2, y + 2, 28, 36, face);
    rank_str(buf, id);
#ifdef SG6
    mini_text((x >> 1) + 2, (y >> 2) + 1, buf, ink);
    buf[0] = suit_ch[card_suit(id)];
    buf[1] = 0;
    mini_text((x >> 1) + 2, (y >> 2) + 5, buf, ink);
#else
    draw_text_xy(x + 4, y + 4, buf, ink, 2);
    buf[0] = suit_ch[card_suit(id)];
    buf[1] = 0;
    draw_text_xy(x + 4, y + 22, buf, ink, 2);
#endif
    box_log(x + 20, y + 24, 8, 8, ink);
}

static void draw_cards(void)
{
    draw_card(0, post1);
    draw_card(1, third_no >= 0 ? third_no : -2);
    draw_card(2, post2);
}

static void draw_hud(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "SALDO ", bankroll);
    pair(buf, "/", meta_no);
    draw_line_cached(0, 0, buf, C_TXT);
    draw_line_cached(1, 1, msg_buf, C_ACC);
    buf[0] = 0;
    if (phase_no == 1)
        scat(buf, "AS BAIXO OU ALTO");
    else {
        scat(buf, "POSTES ");
        pair(buf, "", lo_no);
        pair(buf, "-", hi_no);
        pair(buf, " D", spread_no);
    }
    draw_line_cached(2, 2, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "APOSTA ", bet_amt);
    pair(buf, " F", chip_tab[chip_no]);
    draw_line_cached(3, 7, buf, C_ACC);
    if (phase_no == 1)
        draw_line_cached(4, 8, "O BAIXO P ALTO", C_TXT);
    else if (phase_no == 2)
        draw_line_cached(4, 8, "O/P A/Z M APOSTA", C_TXT);
    else
        draw_line_cached(4, 8, "ACEY DEUCEY", C_TXT);
    buf[0] = 0;
    pair(buf, "RODADA ", rounds_no);
    pair(buf, " V", wins_no);
    pair(buf, " D", losses_no);
    draw_line_cached(5, 9, buf, C_TXT);
    buf[0] = 0;
    if (last_result >= 0)
        pair(buf, "ULTIMO ", delta_no);
    else
        scat(buf, "ENTRE AS DUAS");
    draw_line_cached(6, 10, buf, C_ACC);
    draw_line_cached(7, 11, "T PAUSA", C_TXT);
}

static void draw_table(void)
{
    clear_screen();
    lines_valid = 0;
    draw_cards();
    draw_hud();
    lines_valid = 1;
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A FICHAS ", start_tab[diff_opt]);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "B BARALHOS ", decks_tab[vidas_opt]);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 META ", meta_tab[speed_opt]);
    panel_line(8, buf, C_TXT);
}

static void draw_title(void)
{
    clear_screen();
    panel_line(0, "ACEY DEUCEY", C_ACC);
    panel_line(1, "ENTRE AS", C_TXT);
    panel_line(2, "DUAS CARTAS", C_TXT);
    panel_line(3, "APOSTE NA", C_ACC);
    panel_line(4, "TERCEIRA", C_TXT);
    draw_title_status();
    panel_line(9, "H AJUDA", C_ACC);
    panel_line(10, "M TECLADO", C_TXT);
    panel_line(11, "FOGO JOYSTICK", C_TXT);
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "DOIS POSTES",
        "APOSTE QUE A 3A",
        "CAI ENTRE ELES",
        "ACERTO PAGA 1 A 1",
        "FORA PERDE",
        "POSTE PERDE DOBRO",
        "APOSTA 0 PASSA",
        "AS PODE SER BAIXO"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "O/P A/Z M APOSTA", C_TXT);
    panel_line(11, "T PAUSA", C_ACC);
}

static void shuffle_shoe(void)
{
    int i, j, tmp;
    shoe_n = decks_no * 52;
    for (i = 0; i < shoe_n; i++)
        shoe[i] = (unsigned char)i;
    for (i = shoe_n - 1; i > 0; i--) {
        j = rng_next(i + 1);
        tmp = shoe[i];
        shoe[i] = shoe[j];
        shoe[j] = (unsigned char)tmp;
    }
    shoe_pos = 0;
}

static void hud_refresh(void)
{
    /* linhas em cache: so redesenha a que mudou */
    draw_hud();
    lines_valid = 1;
}

/* avalia postes apos escolha do as */
static void eval_posts(void)
{
    int v1, v2;
    v1 = ace_low ? 1 : rank_val(post1);
    v2 = rank_val(post2);
    rank1 = v1;
    rank2 = v2;
    if (v1 < v2) { lo_no = v1; hi_no = v2; }
    else { lo_no = v2; hi_no = v1; }
    spread_no = hi_no - lo_no - 1;
    if (spread_no < 0) spread_no = 0;
    if (v1 == v2 || hi_no - lo_no <= 1) {
        redeals_no++;
        set_msg(v1 == v2 ? "PAR! REDISTRIBUI"
                         : "SEM ESPACO!");
        phase_no = 5;
        wait_left = 40;
        sfx_bad();
    } else {
        set_msg("FAZ A APOSTA");
        phase_no = 2;
    }
    hud_refresh();
    sync_score();
}

static void new_round(void)
{
    if (shoe_n - shoe_pos < 10) {
        shuffle_shoe();
        reshuffles_no++;
    }
    post1 = -1; post2 = -1; third_no = -1;
    rank1 = 0; rank2 = 0; rank3 = 0;
    lo_no = 0; hi_no = 0; spread_no = 0;
    ace_low = 0;
    payout_no = 0; delta_no = 0;
    bankroll_before = bankroll;
    if (bet_amt > bankroll) bet_amt = bankroll;
    if (bet_amt < 0) bet_amt = 0;
    deal_step = 0;
    anim_left = 8;
    phase_no = 0;
    set_msg("POSTES...");
    draw_cards();
    hud_refresh();
    sync_score();
}

static void setup_game(void)
{
    games++;
    start_no = start_tab[diff_opt];
    decks_no = decks_tab[vidas_opt];
    meta_no = meta_tab[speed_opt];
    if (meta_no <= start_no) meta_no = start_no + 400;
    bankroll = start_no;
    chip_no = 2;
    bet_amt = chip_tab[chip_no];
    rounds_no = 0;
    wins_no = 0; losses_no = 0;
    posts_no = 0; passes_no = 0;
    redeals_no = 0;
    last_result = -1;
    payout_no = 0; delta_no = 0;
    reshuffles_no = 0;
    end_reason = 0;
    rng_state = (unsigned int)(23456 + frame_no * 97
                               + games * 131);
    shuffle_shoe();
    game_state = 2;
    clear_screen();
    lines_valid = 0;
    new_round();
    lines_valid = 1;
}

static void settle(void)
{
    rank3 = rank_val(third_no);
    rounds_no++;
    if (rank3 > lo_no && rank3 < hi_no) {
        last_result = 1;
        payout_no = bet_amt * 2;
        wins_no++;
        set_msg("ENTRE! GANHOU");
        sfx_fanfare();
    } else if (rank3 == lo_no || rank3 == hi_no) {
        int extra;
        last_result = 3;
        extra = bet_amt;
        if (extra > bankroll) extra = bankroll;
        payout_no = -extra;
        posts_no++;
        losses_no++;
        set_msg("POSTE! DOBRO");
        sfx_boom();
    } else {
        last_result = 2;
        payout_no = 0;
        losses_no++;
        set_msg("FORA! PERDEU");
        sfx_boom();
    }
    delta_no = payout_no - bet_amt;
    bankroll += payout_no;
    if (bankroll > 9999) bankroll = 9999;
    if (bankroll < 0) bankroll = 0;
    phase_no = 4;
    wait_left = 45;
    hud_refresh();
    sync_score();
}

static void confirm_bet(void)
{
    if (bet_amt > bankroll) bet_amt = bankroll;
    bankroll_before = bankroll;
    if (bet_amt <= 0) {
        bet_amt = 0;
        last_result = 0;
        payout_no = 0;
        delta_no = 0;
        passes_no++;
        rounds_no++;
        set_msg("PASSOU");
        sfx_ok();
        phase_no = 4;
        wait_left = 35;
        hud_refresh();
        sync_score();
        return;
    }
    bankroll -= bet_amt;
    third_no = shoe[shoe_pos++];
    draw_card(1, third_no);
    set_msg("TERCEIRA...");
    phase_no = 3;
    anim_left = 14;
    sfx_flag();
    hud_refresh();
    sync_score();
}

static void deal_step_fn(void)
{
    if (deal_step == 0) {
        post1 = shoe[shoe_pos++];
        draw_card(0, post1);
        deal_step = 1;
        anim_left = 10;
        sfx_ok();
        return;
    }
    post2 = shoe[shoe_pos++];
    draw_card(2, post2);
    sfx_ok();
    if (card_rank(post1) == 0) {
        rank1 = 14;
        rank2 = rank_val(post2);
        lo_no = 0; hi_no = 0; spread_no = 0;
        set_msg("AS: BAIXO OU ALTO");
        phase_no = 1;
        hud_refresh();
        sync_score();
        return;
    }
    eval_posts();
}

static void change_chip(int dir)
{
    chip_no += dir;
    if (chip_no < 0) chip_no = 0;
    if (chip_no > 4) chip_no = 4;
    sfx_ok();
    hud_refresh();
}

static void change_bet(int dir)
{
    bet_amt += dir * chip_tab[chip_no];
    if (bet_amt < 0) bet_amt = 0;
    if (bet_amt > bankroll) bet_amt = bankroll;
    sfx_ok();
    hud_refresh();
}

static void after_round(void)
{
    if (bankroll >= meta_no) {
        end_reason = 1;
        game_state = 5;
        set_msg("META BATIDA!");
        sfx_fanfare();
        hud_refresh();
    } else if (bankroll < 10) {
        end_reason = 2;
        game_state = 5;
        set_msg("SEM FICHAS");
        sfx_boom();
        hud_refresh();
    } else
        new_round();
}

static void play_frame(int input)
{
    int fire;
    (void)input;
    if (phase_no == 0) {
        anim_left--;
        if (anim_left <= 0)
            deal_step_fn();
        return;
    }
    if (phase_no == 3) {
        anim_left--;
        if (anim_left <= 0)
            settle();
        return;
    }
    if (phase_no == 4 || phase_no == 5) {
        if (wait_left > 0) {
            wait_left--;
            return;
        }
        if (phase_no == 5)
            new_round();
        else
            after_round();
        return;
    }
    fire = 0;
    if (phase_no == 1) {
        /* escolha do as */
        if (control_joystick_mode) {
            if (ev_char == 'Y') {
                ace_low = 1; eval_posts();
            } else if (ev_char == '1') {
                ace_low = 0; eval_posts();
            }
        } else {
            if (ev_char == 'O') {
                ace_low = 1; eval_posts();
            } else if (ev_char == 'P') {
                ace_low = 0; eval_posts();
            }
        }
        sync_score();
        return;
    }
    /* fase 2: apostar */
    if (control_joystick_mode) {
        if (ev_char == '9') fire = 1;
        else if (ev_char == 'Y') change_bet(-1);
        else if (ev_char == '1') change_bet(1);
        else if (ev_char == 'I') change_chip(1);
        else if (ev_char == 'Q') change_chip(-1);
    } else {
        if (ev_char == 'M' || ev_char == '\\'
            || ev_char == '[') fire = 1;
        else if (ev_char == 'O') change_bet(-1);
        else if (ev_char == 'P') change_bet(1);
        else if (ev_char == 'A') change_chip(1);
        else if (ev_char == 'Z') change_chip(-1);
    }
    if (fire) confirm_bet();
    sync_score();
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
    int i;
    round_no = 12501;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 0;
    players_mode = 0;
    cur_player = 0;
    level_no = 6;
    diff_opt = 1;    /* 500 fichas */
    vidas_opt = 1;   /* 2 baralhos */
    speed_opt = 1;   /* meta 2000 */
    score = 0;
    hits_no = 0;
    shots_no = 0;
    bankroll = 500;
    bankroll_before = 500;
    chip_no = 2;
    bet_amt = 50;
    decks_no = 2;
    meta_no = 2000;
    start_no = 500;
    post1 = -1; post2 = -1; third_no = -1;
    rank1 = 0; rank2 = 0; rank3 = 0;
    lo_no = 0; hi_no = 0; spread_no = 0;
    ace_low = 0; redeals_no = 0;
    rounds_no = 0;
    wins_no = 0; losses_no = 0;
    posts_no = 0; passes_no = 0;
    last_result = -1;
    payout_no = 0; delta_no = 0;
    shoe_pos = 0; shoe_n = 104;
    reshuffles_no = 0;
    end_reason = 0;
    phase_no = 0;
    anim_left = 0; deal_step = 0; wait_left = 0;
    rng_state = 34567;
    player_x = 2;
    player_y = 0;
    for (i = 0; i < 208; i++)
        shoe[i] = (unsigned char)(i % 104);
    for (i = 0; i < 225; i++)
        grid_cells[i] = 0;
    scopy(cur_word, "ACEY DEUCEY");
    word_len = 11;
    set_msg("ACEY DEUCEY");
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
    ticks = 0;
    next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    sync_score();
    lines_valid = 0;
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                draw_title_status();
            } else if (ev_char == 'B') {
                vidas_opt++;
                if (vidas_opt > 2) vidas_opt = 0;
                players_mode = vidas_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                speed_opt++;
                if (speed_opt > 2) speed_opt = 0;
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
                || ev_char == '\\'
                || ev_char == '[') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_table();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T'
                && !control_joystick_mode) {
                game_state = 3;
                panel_line(4, "PAUSA", C_ACC);
                panel_line(5, "ENTER VOLTA", C_TXT);
            } else
                play_frame(input);
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0)
                ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
