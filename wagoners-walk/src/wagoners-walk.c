/*
 * WAGONER'S WALK ZX81/TS1000 -> MC-1000
 * (troca declarada)
 * Cogitado Baa Baa Black Sheep: sem
 * edicao ZX81/TS1000 confirmada nas
 * buscas (NVG/WOS, Sinclair Library,
 * Timex/Sinclair Computers, zx81stuff)
 * - so cantiga, jogos de tabuleiro e
 * apps infantis modernos. Sheepwalk e
 * Sheep Dog Trials sao Spectrum/TS2068.
 * Substituto: Wagoner's Walk, listagem
 * em 70 Games for the Timex/Sinclair
 * 1000 and 1500 (Tim Hartnell,
 * Addison-Wesley, 1983, p. 44). Slug
 * wagoners-walk livre no catalogo, no
 * repo e na sequencia 141 (conferido
 * antes de fixar e de novo antes de
 * escrever).
 * Mecanica recriada do titulo/genero,
 * adaptacoes declaradas: carroca anda
 * pelo campo cercado, recolhe sacos de
 * la (maximo 3 por viagem) e entrega
 * no celeiro; 6 sacos fecham o nivel;
 * dois lobos perseguem pelo caminho
 * mais curto e aceleram por nivel;
 * M/fogo e chicotada que afasta lobo
 * proximo, com recarga; opcoes no
 * titulo: velocidade dos lobos e
 * vidas (3 ou 5).
 * O/P/A/Z move; joystick 1 move e o
 * fogo chicoteia; Q e o baixo do
 * joystick 1, inerte no teclado.
 * Quem comeca escolhe; nao misture.
 * Textos pt-BR proprios, sem
 * ROM/codigo/arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 141, ZX 81. Modo de jogo,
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
/* CG6: campo verde, texto amarelo,
 * detalhe vermelho */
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
    ld      (hl), 0x00  /* campo verde CG6 */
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

/* ---------------- o jogo: CAT AND MOUSE ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_speed, opt_lives;
int level_no, seconds_no, total_pts;
int mouse_x, mouse_y, pmouse_x, pmouse_y;
int cat_x, cat_y, cat2_x, cat2_y;
int lives_no, cheese_no, cheese_left, caught_no;
int dash_no, dash_left;

/* ---------------- o jogo: WAGONER'S WALK ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_speed, opt_lives;
int level_no, seconds_no, total_pts;
int wagon_x, wagon_y, pwagon_x, pwagon_y;
int wolf_x, wolf_y, wolf2_x, wolf2_y;
int lives_no, sacks_no, carry_no, caught_no;
int dash_no, dash_left;
static char msg_buf[24];
static unsigned int rng_state;
static int wx[2], wy[2], pwx[2], pwy[2];
static int move_tick, wolf_tick, msg_tick;
static int fire_prev, invuln_tick, stun_tick[2];
#define MW 16
#define MH 11
static unsigned char sack[MW * MH];
static const char *layouts[3][MH] = {
 { "################",
   "#......#......B#",
   "#..##..#..##...#",
   "#..##.....##.#.#",
   "#......#.......#",
   "#.####.#.####..#",
   "#......#.......#",
   "#..##..#..##.#.#",
   "#..##.....##...#",
   "#......#.......#",
   "################" },
 { "################",
   "#B....#........#",
   "#.##..#..####..#",
   "#.....#......#.#",
   "#.#######.##...#",
   "#.......#......#",
   "#..##...#.####.#",
   "#..##..........#",
   "#....#######.#.#",
   "#..............#",
   "################" },
 { "################",
   "#......#......B#",
   "#.####.#.####..#",
   "#......#.......#",
   "#..##########..#",
   "#..............#",
   "#..##########..#",
   "#......#.......#",
   "#.####.#.####..#",
   "#......#.......#",
   "################" }
};
#if defined(SG6)
#define C_FIELD 4
#define C_FENCE 0
#define C_SACK  1
#define C_WAGON 2
#define C_WOLF  3
#define C_BARN  3
#define C_DARK  4
#elif defined(MONO)
#define C_FIELD 1
#define C_FENCE 0
#define C_SACK  0
#define C_WAGON 0
#define C_WOLF  0
#define C_BARN  0
#define C_DARK  1
#else
#define C_FIELD 0
#define C_FENCE 3
#define C_SACK  1
#define C_WAGON 3
#define C_WOLF  2
#define C_BARN 3
#define C_DARK  0
#endif

static void add_num(char *buf, const char *label, int v)
{
    char num[8];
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
static char cell_at(int x, int y)
{
    if (x < 0 || y < 0 || x >= MW || y >= MH) return '#';
    return layouts[(level_no - 1) % 3][y][x];
}
static int passable(int x, int y, int wolf)
{
    char c = cell_at(x, y);
    if (c == '#') return 0;
    if (wolf && c == 'B') return 0;
    return 1;
}

/* desenho de celula: CG6/RG6 8x16 px sob o
 * HUD de 16 px; SG6 4x3 elementos sob 6 */
static void cell_bg(int cx, int cy, unsigned char c)
{
#ifdef SG6
    rect_el(cx * 4, 6 + cy * 3, 4, 3, c);
#else
    rect(cx * 8, 16 + cy * 16, 8, 16, c);
#endif
}
static void sub_rect(int cx, int cy, int dx, int dy,
                     int w, int h, unsigned char c)
{
#ifdef SG6
    rect_el(cx * 4 + dx, 6 + cy * 3 + dy, w, h, c);
#else
    rect(cx * 8 + dx, 16 + cy * 16 + dy, w, h, c);
#endif
}
static void draw_terrain(int cx, int cy)
{
    char c = cell_at(cx, cy);
    cell_bg(cx, cy, C_FIELD);
    if (c == '#') {
#ifdef SG6
        sub_rect(cx, cy, 0, 1, 4, 1, C_FENCE);
        sub_rect(cx, cy, 0, 0, 1, 3, C_FENCE);
        sub_rect(cx, cy, 3, 0, 1, 3, C_FENCE);
#else
        sub_rect(cx, cy, 0, 6, 8, 2, C_FENCE);
        sub_rect(cx, cy, 0, 11, 8, 2, C_FENCE);
        sub_rect(cx, cy, 1, 3, 2, 11, C_FENCE);
        sub_rect(cx, cy, 5, 3, 2, 11, C_FENCE);
#endif
    } else if (c == 'B') {
#ifdef SG6
        sub_rect(cx, cy, 0, 0, 4, 3, C_BARN);
        sub_rect(cx, cy, 1, 1, 2, 2, C_DARK);
#else
        sub_rect(cx, cy, 0, 2, 8, 14, C_BARN);
        sub_rect(cx, cy, 2, 0, 4, 3, C_BARN);
        sub_rect(cx, cy, 2, 8, 4, 8, C_DARK);
        sub_rect(cx, cy, 3, 4, 2, 2, C_SACK);
#endif
    } else if (sack[cy * MW + cx]) {
#ifdef SG6
        sub_rect(cx, cy, 1, 1, 2, 2, C_SACK);
#else
        sub_rect(cx, cy, 1, 6, 6, 8, C_SACK);
        sub_rect(cx, cy, 3, 4, 2, 3, C_SACK);
        sub_rect(cx, cy, 2, 9, 4, 1, C_DARK);
#endif
    }
}
static void draw_wagon(int cx, int cy)
{
    cell_bg(cx, cy, C_FIELD);
#ifdef SG6
    sub_rect(cx, cy, 0, 1, 4, 1, C_WAGON);
    sub_rect(cx, cy, 1, 0, 2, 1, C_SACK);
    sub_rect(cx, cy, 0, 2, 1, 1, C_WAGON);
    sub_rect(cx, cy, 3, 2, 1, 1, C_WAGON);
#else
    sub_rect(cx, cy, 0, 7, 8, 5, C_WAGON);
    sub_rect(cx, cy, 1, 3, 6, 4, C_SACK);
    sub_rect(cx, cy, 0, 12, 2, 3, C_DARK);
    sub_rect(cx, cy, 6, 12, 2, 3, C_DARK);
    if (carry_no > 0)
        sub_rect(cx, cy, 3, 1, 2, 2, C_SACK);
#endif
}
static void draw_wolf(int cx, int cy)
{
    cell_bg(cx, cy, C_FIELD);
#ifdef SG6
    sub_rect(cx, cy, 0, 1, 3, 1, C_WOLF);
    sub_rect(cx, cy, 3, 0, 1, 1, C_WOLF);
    sub_rect(cx, cy, 0, 2, 1, 1, C_WOLF);
    sub_rect(cx, cy, 2, 2, 1, 1, C_WOLF);
#else
    sub_rect(cx, cy, 0, 7, 6, 4, C_WOLF);
    sub_rect(cx, cy, 5, 4, 3, 4, C_WOLF);
    sub_rect(cx, cy, 7, 3, 1, 2, C_WOLF);
    sub_rect(cx, cy, 0, 5, 2, 2, C_WOLF);
    sub_rect(cx, cy, 1, 11, 1, 4, C_WOLF);
    sub_rect(cx, cy, 4, 11, 1, 4, C_WOLF);
    sub_rect(cx, cy, 6, 5, 1, 1, C_SACK);
#endif
}
static void draw_hud(void)
{
    char buf[48];
    buf[0] = 0;
#ifdef SG6
    add_num(buf, "P", total_pts);
    add_num(buf, " LA", sacks_no);
    scat(buf, "/6");
    add_num(buf, " V", lives_no);
    add_num(buf, " N", level_no);
    rect_el(0, 0, 64, 3, C_BG);
    mini_text(1, 0, buf, C_TXT);
    rect_el(0, 3, 64, 3, C_BG);
    mini_text(1, 3, msg_buf, C_ACC);
#else
    add_num(buf, "P", total_pts);
    add_num(buf, " LA", sacks_no);
    scat(buf, "/6");
    add_num(buf, " CG", carry_no);
    add_num(buf, " V", lives_no);
    add_num(buf, " N", level_no);
    rect(0, 0, 128, 16, C_BG);
    draw_text_xy(2, 1, buf, C_TXT, 1);
    draw_text_xy(2, 8, msg_buf, C_ACC, 1);
#endif
}
static void draw_field(void)
{
    int x, y;
    clear_screen();
    for (y = 0; y < MH; y++)
        for (x = 0; x < MW; x++)
            draw_terrain(x, y);
    draw_wagon(wagon_x, wagon_y);
    draw_wolf(wx[0], wy[0]);
    draw_wolf(wx[1], wy[1]);
}
static void place_sacks(void)
{
    int i, x, y, placed;
    for (i = 0; i < MW * MH; i++) sack[i] = 0;
    placed = 0;
    while (placed < 6) {
        x = 1 + rnd(MW - 2);
        y = 1 + rnd(MH - 2);
        if (cell_at(x, y) != '.') continue;
        if (sack[y * MW + x]) continue;
        if (x == wagon_x && y == wagon_y) continue;
        sack[y * MW + x] = 1;
        placed++;
    }
}
static void reset_positions(void)
{
    wagon_x = 1; wagon_y = 9;
    pwagon_x = wagon_x; pwagon_y = wagon_y;
    wx[0] = 1; wy[0] = 1;
    wx[1] = 14; wy[1] = 9;
    if (!passable(wx[1], wy[1], 1)) { wx[1] = 14; wy[1] = 5; }
    pwx[0] = wx[0]; pwy[0] = wy[0];
    pwx[1] = wx[1]; pwy[1] = wy[1];
    wolf_x = wx[0]; wolf_y = wy[0];
    wolf2_x = wx[1]; wolf2_y = wy[1];
    stun_tick[0] = 0; stun_tick[1] = 0;
}
static void setup_level(void)
{
    reset_positions();
    place_sacks();
    sacks_no = 0;
    carry_no = 0;
    move_tick = 0; wolf_tick = 0;
    fire_prev = 0; dash_left = 0;
    invuln_tick = 60;
    draw_field();
    draw_hud();
}
static void setup_game(void)
{
    games++;
    total_pts = 0;
    level_no = 1;
    lives_no = opt_lives;
    caught_no = 0;
    dash_no = 0;
    seconds_no = 0;
    phase_no = 0;
    end_reason = 0;
    last_result = 0;
    set_msg("RECOLHA A LA");
    sync_score();
    setup_level();
    game_state = 2;
}
static void game_over(void)
{
    last_result = total_pts;
    end_reason = 1;
    phase_no = 1;
    game_state = 5;
    clear_screen();
    panel_line(1, "FIM DA VIAGEM", C_ACC);
    panel_line(3, "LOBOS VENCERAM", C_TXT);
    {
        char buf[24];
        buf[0] = 0;
        add_num(buf, "PONTOS ", total_pts);
        panel_line(5, buf, C_TXT);
        buf[0] = 0;
        add_num(buf, "RECORDE ", (int)hi_score);
        panel_line(6, buf, C_TXT);
    }
    panel_line(8, "ENTER VOLTA", C_ACC);
    sfx_boom();
}
/* distancia BFS da carroca p/ os lobos */
static int dist_map[MW * MH];
static int queue_xy[MW * MH];
static void compute_dist(void)
{
    int i, head, tail, x, y, nx, ny, d;
    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    for (i = 0; i < MW * MH; i++) dist_map[i] = -1;
    head = 0; tail = 0;
    dist_map[wagon_y * MW + wagon_x] = 0;
    queue_xy[tail++] = wagon_y * MW + wagon_x;
    while (head < tail) {
        i = queue_xy[head++];
        x = i % MW; y = i / MW;
        d = dist_map[i];
        for (i = 0; i < 4; i++) {
            nx = x + dx[i]; ny = y + dy[i];
            if (!passable(nx, ny, 1)) continue;
            if (dist_map[ny * MW + nx] >= 0) continue;
            dist_map[ny * MW + nx] = d + 1;
            queue_xy[tail++] = ny * MW + nx;
        }
    }
}
static void wolf_step(int k)
{
    int i, nx, ny, best, bx, by, d;
    static const int dx[4] = {1, -1, 0, 0};
    static const int dy[4] = {0, 0, 1, -1};
    if (stun_tick[k] > 0) { stun_tick[k]--; return; }
    bx = wx[k]; by = wy[k];
    best = 999;
    for (i = 0; i < 4; i++) {
        nx = wx[k] + dx[i]; ny = wy[k] + dy[i];
        if (!passable(nx, ny, 1)) continue;
        d = dist_map[ny * MW + nx];
        if (d < 0) continue;
        if (rnd(8) == 0) d += 2;   /* um pouco de acaso */
        if (d < best) { best = d; bx = nx; by = ny; }
    }
    pwx[k] = wx[k]; pwy[k] = wy[k];
    wx[k] = bx; wy[k] = by;
    if (bx != pwx[k] || by != pwy[k]) {
        draw_terrain(pwx[k], pwy[k]);
        draw_wolf(bx, by);
    }
    wolf_x = wx[0]; wolf_y = wy[0];
    wolf2_x = wx[1]; wolf2_y = wy[1];
}
static int wolf_period(void)
{
    int base = opt_speed == 0 ? 11 :
               opt_speed == 2 ? 6 : 8;
    base -= level_no - 1;
    if (base < 4) base = 4;
    return base;
}
static void caught(void)
{
    lives_no--;
    caught_no++;
    sfx_boom();
    if (lives_no <= 0) { game_over(); return; }
    set_msg("LOBO PEGOU VOCE");
    reset_positions();
    invuln_tick = 90;
    draw_field();
    draw_hud();
}
static void check_catch(void)
{
    int k;
    if (invuln_tick > 0) return;
    for (k = 0; k < 2; k++)
        if (wx[k] == wagon_x && wy[k] == wagon_y) {
            caught();
            return;
        }
}
static void wagon_arrive(void)
{
    char c = cell_at(wagon_x, wagon_y);
    if (sack[wagon_y * MW + wagon_x]) {
        if (carry_no < 3) {
            sack[wagon_y * MW + wagon_x] = 0;
            carry_no++;
            total_pts += 10;
            set_msg("SACO DE LA +10");
            sfx_ok();
            if (carry_no >= 3) set_msg("CARROCA CHEIA");
        } else {
            set_msg("CARROCA CHEIA");
        }
    }
    if (c == 'B' && carry_no > 0) {
        total_pts += 25 * carry_no;
        sacks_no += carry_no;
        carry_no = 0;
        set_msg("ENTREGA FEITA");
        sfx_flag();
        if (sacks_no >= 6) {
            total_pts += 100;
            level_no++;
            set_msg("NIVEL NOVO +100");
            sfx_fanfare();
            sync_score();
            setup_level();
            return;
        }
    }
    sync_score();
    draw_hud();
}
static void play_frame(int input)
{
    int dx = 0, dy = 0, fire;
    if (msg_tick > 0) {
        msg_tick--;
        if (msg_tick == 0) {
            scopy(msg_buf, "LEVE AO CELEIRO");
            draw_hud();
        }
    }
    if (invuln_tick > 0) invuln_tick--;
    if (dash_left > 0) dash_left--;
    fire = (input & MOVE_FIRE) != 0;
    if (fire && !fire_prev && dash_left == 0) {
        int k, ddx, ddy;
        dash_no++;
        dash_left = 90;
        sfx_flag();
        for (k = 0; k < 2; k++) {
            ddx = wx[k] - wagon_x;
            if (ddx < 0) ddx = -ddx;
            ddy = wy[k] - wagon_y;
            if (ddy < 0) ddy = -ddy;
            if (ddx + ddy <= 2) {
                stun_tick[k] = 150;
                set_msg("LOBO AFASTADO");
            }
        }
        draw_hud();
    }
    fire_prev = fire;
    if (input & MOVE_LEFT) dx = -1;
    else if (input & MOVE_RIGHT) dx = 1;
    else if (input & MOVE_UP) dy = -1;
    else if (input & MOVE_DOWN) dy = 1;
    move_tick++;
    if ((dx || dy) && move_tick >= 4) {
        move_tick = 0;
        if (passable(wagon_x + dx, wagon_y + dy, 0)) {
            pwagon_x = wagon_x; pwagon_y = wagon_y;
            wagon_x += dx; wagon_y += dy;
            draw_terrain(pwagon_x, pwagon_y);
            draw_wagon(wagon_x, wagon_y);
            wagon_arrive();
            if (game_state != 2) return;
            check_catch();
            if (game_state != 2) return;
        }
    }
    wolf_tick++;
    if (wolf_tick >= wolf_period()) {
        wolf_tick = 0;
        compute_dist();
        wolf_step(0);
        wolf_step(1);
        /* redesenha a carroca se um lobo
         * passou por cima da celula dela */
        draw_wagon(wagon_x, wagon_y);
        check_catch();
    }
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "A LOBOS ");
    scat(buf, opt_speed == 0 ? "LENTOS" :
              opt_speed == 2 ? "RAPIDOS" : "NORMAIS");
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    add_num(buf, "B VIDAS ", opt_lives);
    panel_line(6, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "WAGONER", C_ACC);
    panel_line(1, "WALK", C_ACC);
    panel_line(3, "LEVE A LA", C_TXT);
    draw_title_status();
    panel_line(7, "M TECLADO", C_TXT);
    panel_line(8, "H AJUDA", C_TXT);
    /* cena: carroca, saco e lobo */
    level_no = 1;
    carry_no = 1;
    draw_wagon(3, 9);
    sack[9 * MW + 7] = 1;
    draw_terrain(7, 9);
    sack[9 * MW + 7] = 0;
    draw_wolf(11, 9);
    panel_line(11, "MARCELO SILVA", C_ACC);
}
static void draw_help(void)
{
    clear_screen();
    panel_line(0, "COMO JOGAR", C_ACC);
    panel_line(2, "O P A Z MOVE", C_TXT);
    panel_line(3, "RECOLHA A LA", C_TXT);
    panel_line(4, "MAX 3 POR VIAGEM", C_TXT);
    panel_line(5, "ENTREGUE NO", C_TXT);
    panel_line(6, "6 SACOS = NIVEL", C_TXT);
    panel_line(7, "LOBO TIRA VIDA", C_TXT);
    panel_line(8, "M/FOGO CHICOTEIA", C_TXT);
    panel_line(9, "T PAUSA R VOLTA", C_TXT);
    panel_line(11, "ENTER VOLTA", C_ACC);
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
    round_no = 14101;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 3;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    lives_no = 3; sacks_no = 0; carry_no = 0;
    caught_no = 0; dash_no = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    reset_positions();
    set_msg("WAGONER WALK");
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
