/*
 * KNIGHT'S TOUR ZX81 -> CCE MC-1000
 * Troca declarada: Simon ja existe
 * convertido no conjunto (simon-zx81,
 * colecao 10 Games, 1981).
 * Substituto: Knight's Tour, type-in
 * para Sinclair ZX81/TS1000 de Robert
 * J. Midura publicado na revista SYNC
 * vol.4 n.2 (mar/abr 1984), catalogado
 * no Timex/Sinclair Computers: o
 * cavalo visita cada casa do tabuleiro
 * uma unica vez, em movimentos de L.
 * Slug knights-tour livre no catalogo,
 * no repo e na sequencia 129
 * (conferido antes de fixar e de novo
 * antes de escrever).
 * Recriacao original pelas regras
 * publicas, textos pt-BR proprios: sem
 * ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: o type-in
 * original mostrava o computador
 * resolvendo; aqui quem joga e voce
 * (cursor + confirma), com desfazer,
 * dica de Warnsdorff sob pedido,
 * tabuleiros 8x8, 6x6 e 5x5, pontos,
 * bonus de passeio fechado e relogio.
 * Teclado O/P/A/Z move o cursor, M ou
 * ENTER confirma, U desfaz, D dica,
 * T pausa, R recomeca. Joystick 1
 * direcoes movem, fogo confirma (fogo
 * na casa do cavalo desfaz); Q e o
 * baixo do joystick 1, inerte no
 * teclado. Quem comeca escolhe; nao
 * misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 129, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem
 * encadear a da ROM, matriz AY reg7
 * reescrito a cada varredura, desenho
 * incremental (so casas mudam).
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


/* ---------------- o jogo: KNIGHT'S TOUR ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int size_opt, dicas_opt, board_n;
int knight_x, knight_y, cursor_x, cursor_y;
int visited_no, moves_no, undos_no, hints_no;
int wins_no, losses_no, best_no, closed_flag;
int stuck_flag, started_flag, hint_x, hint_y;
int seconds_no, total_pts, points_no;
int diff_opt, vidas_opt, speed_opt;
unsigned char cell_ord[64];
unsigned char path_x[64];
unsigned char path_y[64];
static char msg_buf[24];
static int blink_no;

static const int kdx[8] = {1,2,2,1,-1,-2,-2,-1};
static const int kdy[8] = {-2,-1,1,2,2,1,-1,-2};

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

static void sync_score(void)
{
    score = total_pts > 0 ? (unsigned int)total_pts : 0;
    *(unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score) hi_score = score;
}

static int inside(int x, int y)
{
    if (x < 0) return 0;
    if (y < 0) return 0;
    if (x >= board_n) return 0;
    if (y >= board_n) return 0;
    return 1;
}

static int is_knight_move(int x, int y)
{
    int dx, dy;
    dx = x - knight_x;
    if (dx < 0) dx = -dx;
    dy = y - knight_y;
    if (dy < 0) dy = -dy;
    if (dx == 1 && dy == 2) return 1;
    if (dx == 2 && dy == 1) return 1;
    return 0;
}

static int free_moves_from(int x, int y)
{
    int i, n, nx, ny;
    n = 0;
    for (i = 0; i < 8; i++) {
        nx = x + kdx[i];
        ny = y + kdy[i];
        if (inside(nx, ny)) {
            if (cell_ord[ny * 8 + nx] == 0)
                n++;
        }
    }
    return n;
}

/* geometria: CG6/RG6 casa 14px, tabuleiro
 * centrado; SG6 casa 4 elementos */
#ifdef SG6
#define CELL 4
#define BOARD_X(n) ((64 - (n) * CELL) / 2)
#define BOARD_Y 9
#else
#define CELL 14
#define BOARD_X(n) ((128 - (n) * CELL) / 2)
#define BOARD_Y 34
#endif

static unsigned char cell_bg(int x, int y)
{
    int light;
    light = ((x + y) & 1) == 0;
#ifdef SG6
    return light ? 1 : 2;
#elif defined(MONO)
    return light ? 1 : 0;
#else
    return light ? 1 : 2;
#endif
}

static unsigned char cell_fg(int x, int y)
{
    int light;
    light = ((x + y) & 1) == 0;
#ifdef SG6
    return light ? 2 : 1;
#elif defined(MONO)
    return light ? 0 : 1;
#else
    return light ? 2 : 1;
#endif
}

/* cavalo 10x10 (desenho proprio) */
static const char *const knight_art[10] = {
    ".XX.......",
    "XXXX......",
    "XXXXX.....",
    ".XXXXXX...",
    "..XXXXXX..",
    "...XXXX...",
    "..XXXXXX..",
    ".XXXXXXXX.",
    "XXXXXXXXXX",
    "XXXXXXXXXX"
};

static void draw_cell(int x, int y)
{
    int px, py, r, c;
    unsigned char bg, fg, ac;
    char num[6];
    px = BOARD_X(board_n) + x * CELL;
    py = BOARD_Y + y * CELL;
    bg = cell_bg(x, y);
    fg = cell_fg(x, y);
#ifdef MONO
    ac = fg;
#else
    ac = 3;
#endif
#ifdef SG6
    rect_el(px, py, CELL, CELL, bg);
#else
    rect(px, py, CELL, CELL, bg);
#endif
    if (started_flag && x == knight_x && y == knight_y) {
#ifdef SG6
        /* cavalo em bloco: cabeca + base */
        rect_el(px + 1, py, 2, 2, ac);
        rect_el(px, py + 2, 4, 2, ac);
        sg_plot_el(px + 2, py + 1, bg);
#else
        for (r = 0; r < 10; r++)
            for (c = 0; c < 10; c++)
                if (knight_art[r][c] == 'X')
                    rect(px + 2 + c, py + 2 + r,
                         1, 1, fg);
#endif
    } else if (cell_ord[y * 8 + x] != 0) {
#ifdef SG6
        sg_plot_el(px + 1, py + 1, ac);
        sg_plot_el(px + 2, py + 2, ac);
#else
        num[0] = 0;
        num_to_str(num, cell_ord[y * 8 + x]);
        draw_text_xy(px + (CELL - slen(num) * 4) / 2,
                     py + 4, num, fg, 1);
#endif
    } else if (started_flag && dicas_opt
               && is_knight_move(x, y)) {
#ifdef SG6
        sg_plot_el(px + 1, py + 1, ac);
        sg_plot_el(px + 2, py + 1, ac);
        sg_plot_el(px + 1, py + 2, ac);
        sg_plot_el(px + 2, py + 2, ac);
#else
        rect(px + 5, py + 5, 4, 4, ac);
#endif
    }
    if (x == hint_x && y == hint_y && started_flag) {
#ifdef SG6
        sg_plot_el(px, py, ac);
        sg_plot_el(px + 3, py, ac);
        sg_plot_el(px, py + 3, ac);
        sg_plot_el(px + 3, py + 3, ac);
#else
        rect(px, py, CELL, 2, ac);
        rect(px, py + CELL - 2, CELL, 2, ac);
        rect(px, py, 2, CELL, ac);
        rect(px + CELL - 2, py, 2, CELL, ac);
#endif
    }
    if (x == cursor_x && y == cursor_y
        && (blink_no & 1) == 0) {
#ifdef SG6
        rect_el(px, py, CELL, 1, ac);
        rect_el(px, py + CELL - 1, CELL, 1, ac);
        rect_el(px, py, 1, CELL, ac);
        rect_el(px + CELL - 1, py, 1, CELL, ac);
#else
        rect(px, py, CELL, 1, ac);
        rect(px, py + CELL - 1, CELL, 1, ac);
        rect(px, py, 1, CELL, ac);
        rect(px + CELL - 1, py, 1, CELL, ac);
#endif
    }
}

static void draw_board(void)
{
    int x, y;
    for (y = 0; y < board_n; y++)
        for (x = 0; x < board_n; x++)
            draw_cell(x, y);
}

static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "", visited_no);
    pair(buf, "/", board_n * board_n);
    pair(buf, " PTS ", total_pts);
#ifdef SG6
    text_at(0, buf, C_TXT);
    text_at(4, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "TEMPO ", seconds_no);
    pair(buf, " REC ", best_no);
    text_at(42, buf, C_TXT);
#else
    text_at(0, buf, C_TXT);
    text_at(16, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "TEMPO ", seconds_no);
    pair(buf, " REC ", best_no);
    text_at(160, buf, C_TXT);
    text_at(176, "OPAZ M U D T R", C_TXT);
#endif
}

static void draw_timer(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "TEMPO ", seconds_no);
    pair(buf, " REC ", best_no);
#ifdef SG6
    text_at(42, buf, C_TXT);
#else
    text_at(160, buf, C_TXT);
#endif
}

static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "A TABULEIRO ", board_n);
    scat(buf, "X");
    pair(buf, "", board_n);
    panel_line(6, buf, C_TXT);
    panel_line(7, dicas_opt ? "B DICAS SIM"
                            : "B DICAS NAO", C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", best_no);
    pair(buf, " VENC ", wins_no);
    panel_line(8, buf, C_ACC);
}

static void draw_title(void)
{
    int x, y;
    static const char *const ls[] = {
        "KNIGHT S TOUR", "PASSEIO CAVALO",
        "VISITE TODAS",
        "UMA VEZ SO EM L", ""
    };
    clear_screen();
    panel_lines(ls, 5, 0);
    panel_line(5, "", C_TXT);
    panel_line(9, "H AJUDA", C_TXT);
    panel_line(10, "M TECLADO", C_TXT);
    panel_line(11, "FOGO JOYSTICK",
               C_TXT);
    draw_title_status();
}

static void draw_help(void)
{
    static const char *const ls[] = {
        "COMO JOGAR", "CAVALO EM L",
        "2 E 1 DE LADO",
        "PASSE POR TODAS",
        "UMA VEZ SO", "",
        "O/P/A/Z CURSOR",
        "M CONFIRMA CASA",
        "U DESFAZ D DICA",
        "T PAUSA R REFAZ",
        "FECHAR PASSEIO",
        "BONUS 500"
    };
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void setup_game(void)
{
    int i;
    for (i = 0; i < 64; i++)
        cell_ord[i] = 0;
    visited_no = 0;
    moves_no = 0;
    undos_no = 0;
    hints_no = 0;
    seconds_no = 0;
    total_pts = 0;
    points_no = 0;
    closed_flag = 0;
    stuck_flag = 0;
    started_flag = 0;
    knight_x = -1;
    knight_y = -1;
    cursor_x = board_n / 2;
    cursor_y = board_n / 2;
    hint_x = -1;
    hint_y = -1;
    games++;
    game_state = 2;
    phase_no = 2;
    set_msg("ESCOLHA INICIO");
    clear_screen();
    draw_board();
    draw_hud();
    sync_score();
}

static void finish_game(int won)
{
    game_state = 5;
    phase_no = 5;
    last_result = won ? 1 : 2;
    if (visited_no > best_no)
        best_no = visited_no;
    if (won) {
        wins_no++;
        points_no = 200;
        if (closed_flag)
            points_no += 500;
        total_pts += points_no;
        set_msg(closed_flag ? "PASSEIO FECHADO"
                            : "PASSEIO FEITO");
        sfx_fanfare();
    } else {
        losses_no++;
        stuck_flag = 1;
        points_no = 0;
        set_msg("SEM SAIDA");
        sfx_boom();
    }
    sync_score();
    draw_board();
    draw_hud();
#ifdef SG6
    text_at(45, "M VOLTA", C_ACC);
#else
    text_at(176, "M VOLTA", C_ACC);
#endif
}

static void after_move(void)
{
    int total;
    total = board_n * board_n;
    total_pts = visited_no * 10;
    if (visited_no >= total) {
        /* fechado se volta ao inicio em L */
        knight_x = path_x[visited_no - 1];
        knight_y = path_y[visited_no - 1];
        if (is_knight_move(path_x[0], path_y[0]))
            closed_flag = 1;
        finish_game(1);
        return;
    }
    if (free_moves_from(knight_x, knight_y) == 0) {
        finish_game(0);
        return;
    }
    set_msg("SUA VEZ");
    sync_score();
    draw_board();
    draw_hud();
}

static void confirm_cell(void)
{
    if (!started_flag) {
        started_flag = 1;
        knight_x = cursor_x;
        knight_y = cursor_y;
        cell_ord[knight_y * 8 + knight_x] = 1;
        path_x[0] = (unsigned char)knight_x;
        path_y[0] = (unsigned char)knight_y;
        visited_no = 1;
        sfx_flag();
        after_move();
        return;
    }
    if (cursor_x == knight_x && cursor_y == knight_y) {
        /* fogo/M na casa do cavalo desfaz */
        if (visited_no > 1) {
            cell_ord[knight_y * 8 + knight_x] = 0;
            visited_no--;
            undos_no++;
            knight_x = path_x[visited_no - 1];
            knight_y = path_y[visited_no - 1];
            cursor_x = knight_x;
            cursor_y = knight_y;
            hint_x = -1;
            hint_y = -1;
            total_pts = visited_no * 10;
            set_msg("DESFEITO");
            sfx_bad();
            sync_score();
            draw_board();
            draw_hud();
        }
        return;
    }
    if (!is_knight_move(cursor_x, cursor_y)) {
        set_msg("NAO E EM L");
        sfx_bad();
        draw_hud();
        return;
    }
    if (cell_ord[cursor_y * 8 + cursor_x] != 0) {
        set_msg("CASA VISITADA");
        sfx_bad();
        draw_hud();
        return;
    }
    knight_x = cursor_x;
    knight_y = cursor_y;
    visited_no++;
    moves_no++;
    cell_ord[knight_y * 8 + knight_x] =
        (unsigned char)visited_no;
    path_x[visited_no - 1] =
        (unsigned char)knight_x;
    path_y[visited_no - 1] =
        (unsigned char)knight_y;
    hint_x = -1;
    hint_y = -1;
    sfx_ok();
    after_move();
}

static void give_hint(void)
{
    int i, nx, ny, deg, best_deg;
    if (!started_flag)
        return;
    best_deg = 99;
    hint_x = -1;
    hint_y = -1;
    for (i = 0; i < 8; i++) {
        nx = knight_x + kdx[i];
        ny = knight_y + kdy[i];
        if (inside(nx, ny)) {
            if (cell_ord[ny * 8 + nx] == 0) {
                deg = free_moves_from(nx, ny);
                if (deg < best_deg) {
                    best_deg = deg;
                    hint_x = nx;
                    hint_y = ny;
                }
            }
        }
    }
    if (hint_x >= 0) {
        hints_no++;
        cursor_x = hint_x;
        cursor_y = hint_y;
        set_msg("DICA MARCADA");
        sfx_flag();
        draw_board();
        draw_hud();
    }
}

static void move_cursor(int dx, int dy)
{
    int ox, oy;
    ox = cursor_x;
    oy = cursor_y;
    cursor_x += dx;
    cursor_y += dy;
    if (cursor_x < 0) cursor_x = 0;
    if (cursor_y < 0) cursor_y = 0;
    if (cursor_x >= board_n)
        cursor_x = board_n - 1;
    if (cursor_y >= board_n)
        cursor_y = board_n - 1;
    if (cursor_x != ox || cursor_y != oy) {
        draw_cell(ox, oy);
        draw_cell(cursor_x, cursor_y);
        sfx_ok();
    }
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
    round_no = 12904;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    size_opt = 0;
    board_n = 8;
    dicas_opt = 1;
    diff_opt = 0;
    vidas_opt = 1;
    speed_opt = 0;
    score = 0;
    total_pts = 0;
    points_no = 0;
    visited_no = 0;
    moves_no = 0;
    undos_no = 0;
    hints_no = 0;
    wins_no = 0;
    losses_no = 0;
    best_no = 0;
    closed_flag = 0;
    stuck_flag = 0;
    started_flag = 0;
    knight_x = -1;
    knight_y = -1;
    cursor_x = 4;
    cursor_y = 4;
    hint_x = -1;
    hint_y = -1;
    seconds_no = 0;
    last_result = 0;
    end_reason = 0;
    phase_no = 0;
    blink_no = 0;
    frame_div = 0;
    set_msg("KNIGHT S TOUR");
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
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        frame_div++;
        if (frame_div >= 15) {
            frame_div = 0;
            blink_no++;
            if (game_state == 2)
                draw_cell(cursor_x, cursor_y);
            if ((blink_no & 1) == 0
                && game_state == 2) {
                seconds_no++;
                draw_timer();
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                size_opt++;
                if (size_opt > 2) size_opt = 0;
                if (size_opt == 0) board_n = 8;
                if (size_opt == 1) board_n = 6;
                if (size_opt == 2) board_n = 5;
                diff_opt = size_opt;
                draw_title_status();
            } else if (ev_char == 'B') {
                dicas_opt = dicas_opt ? 0 : 1;
                vidas_opt = dicas_opt;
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
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[' || ev_char == 'M'
                || ev_char == '9') {
                game_state = 2;
                clear_screen();
                draw_board();
                draw_hud();
            } else if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if (ev_char == 'Y')
                    move_cursor(-1, 0);
                else if (ev_char == '1')
                    move_cursor(1, 0);
                else if (ev_char == 'I')
                    move_cursor(0, -1);
                else if (ev_char == 'Q')
                    move_cursor(0, 1);
                else if (ev_char == '9')
                    confirm_cell();
            } else {
                if (ev_char == 'O')
                    move_cursor(-1, 0);
                else if (ev_char == 'P')
                    move_cursor(1, 0);
                else if (ev_char == 'A')
                    move_cursor(0, -1);
                else if (ev_char == 'Z')
                    move_cursor(0, 1);
                else if (ev_char == 'M'
                         || ev_char == '[')
                    confirm_cell();
                else if (ev_char == 'U') {
                    cursor_x = knight_x;
                    cursor_y = knight_y;
                    if (started_flag)
                        confirm_cell();
                } else if (ev_char == 'D')
                    give_hint();
                else if (ev_char == 'R')
                    setup_game();
                else if (ev_char == 'T') {
                    game_state = 3;
                    panel_line(4, "PAUSA", C_ACC);
                    panel_line(5, "ENTER VOLTA",
                               C_TXT);
                }
                /* Q inerte no teclado: e o
                 * baixo do joystick 1 */
            }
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
