/* DID HE WHO MADE THE LAMB
 * MAKE THE UFO? ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Hart and the Hunter nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: Did He Who Made
 * the Lamb Make the UFO?, de
 * Tim Hartnell, listagem ZX81
 * em Making the Most of Your
 * ZX81 (Reston, 1981), p. 71,
 * secao Let the Games Begin.
 * Slug livre no catalogo, repo
 * e todas as sequencias (com/
 * sem hifen, titulo e fonte
 * conferidos; UFO, da Protek,
 * e outro jogo; Number
 * Crunching, da mesma obra
 * p. 22, descartado por ser
 * proximo do Number Cruncher
 * ja convertido).
 * Pasta reservada
 * cogitado-hart-hunter/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/listagem
 * copiados; mecanica recriada
 * do titulo, com adaptacoes
 * declaradas: o pastor recolhe
 * 3 cordeiros perdidos no pasto
 * cercado 16x8 e leva ao curral
 * antes do tempo, fugindo dos
 * UFOs que perseguem; M/fogo
 * acende o lampiao (6 por
 * resgate), paralisa os UFOs e
 * espanta os proximos. Nivel
 * (A): numero e velocidade dos
 * UFOs e tempo 90/75/60 s.
 * Cota (B): 3/5 resgates.
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO pausa
 * (ENTER/R/T), H ajuda. Quem
 * comeca escolhe controle, sem
 * misturar. pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 327, ZX 81. Modo
 * de jogo, IRQ propria, matriz
 * AY reg7 reescrito, desenho
 * incremental. CG6, RG6 -DMONO
 * preto/branco, SG6 -DSG6
 * placar em blocos. BSS<$4000.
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
/* CG6: sala azul, heroi,
 * letra e cartoes amarelos,
 * sombra vermelha, lampiao verde */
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
         * M lanca luz.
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
/* Pasto a noite em grade
 * 16x8. Recolher os 3
 * cordeiros e levar ao curral
 * antes do tempo, fugindo dos
 * UFOs. M/fogo acende o
 * lampiao: paralisa os UFOs
 * e espanta os proximos.
 * Nivel (A): UFOs 2/3/4,
 * velocidade e tempo 90/75/60.
 * Cota (B): 3/5 resgates.
 * pat0=resgates pat1=atual
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=pastor x pat7=pastor y
 * pat8=faltam resgates
 * pat9=cordeiros no resgate
 * pat10=cena pat11=rodadas
 * pat12=vidas perdidas
 * pat13=tempo pat14=faltam
 * pat15=evento 1 resgate
 * 2 UFO 3 cordeiro 4 lampiao
 * 5 metade 6 curral fechado
 * 7 cota 8 derrota 9 tempo
 * inv0 pastor inv1 resg/tempo
 * inv2 cordeiros/vidas
 * inv3 faltam/cota ok
 * inv4 lampioes/cordeiros
 * inv5 UFOs/vidas
 * matches=resgates nsym=cota
 * ore=cordeiros total
 * ore_price=vidas perdidas
 * turns=lampioes acesos
 * sel=curral cursor=pastor
 * grid[celula]: 0 livre
 * 1 cerca 2 cordeiro 3 curral
 * 4 UFO 5 pastor */
unsigned char grid[200];
int ore_no, ore_price, year_no;
int hero_x, hero_y, keys_no, charges_no;
int ghost_x[4];
int ghost_y[4];
int ghost_n, stun_left;
static unsigned char cell_no[128];
static unsigned char shown_grid[128];
static int ghost_tick, sec_tick;
static char hud_old[3][24];
static int hud_force;
static int sb_shown;

#if defined(SG6)
#define COL_WALL 0
#define COL_KEY 1
#define COL_EXIT 0
#define COL_GHOST 1
#define COL_HERO 3
#define COL_EYE 3
#elif defined(MONO)
#define COL_WALL 0
#define COL_KEY 0
#define COL_EXIT 0
#define COL_GHOST 0
#define COL_HERO 0
#define COL_EYE 0
#else
#define COL_WALL 0
#define COL_KEY 1
#define COL_EXIT 0
#define COL_GHOST 3
#define COL_HERO 3
#define COL_EYE 1
#endif

static const char *maps[3] = {
    "################"
    "#......#.......#"
    "#.##...#..##...#"
    "#..#.......#...#"
    "#..#.#####.#.#.#"
    "#....#...#...#.#"
    "#.##...#...##..#"
    "################",
    "################"
    "#....#.........#"
    "#.##.#.#####.#.#"
    "#.#....#...#.#.#"
    "#.#.##.#.#...#.#"
    "#...#....#.###.#"
    "#.#####..#.....#"
    "################",
    "################"
    "#..#.......#...#"
    "#..#.#####.#.#.#"
    "#....#...#...#.#"
    "#.##.#.#.#####.#"
    "#.#....#.....#.#"
    "#...##...###...#"
    "################"
};

static int cell_at(int cx, int cy)
{
    int idx, v;
    idx = cy * 16 + cx;
    v = cell_no[idx];
    return v;
}

static void set_cell(int cx, int cy, unsigned char v)
{
    int idx;
    idx = cy * 16 + cx;
    cell_no[idx] = v;
}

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
    buf[0] = 0;
    pair(buf, "", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " V", lives_no);
    if (hud_force) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    } else if (!hud_same(buf, hud_old[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    }
    if (hud_force) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    } else if (!hud_same(msg_buf, hud_old[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}

static void draw_cell(int cx, int cy, int code)
{
    int x, y;
#ifdef SG6
    x = cx * 4;
    y = 12 + cy * 3;
    fillr(x, y, 4, 3, C_BG);
    if (code == 1) {
        fillr(x, y, 4, 3, COL_WALL);
    } else if (code == 2) {
        fillr(x, y + 1, 3, 1, COL_KEY);
        fillr(x + 3, y, 1, 1, COL_KEY);
        fillr(x, y + 2, 1, 1, COL_KEY);
        fillr(x + 2, y + 2, 1, 1, COL_KEY);
    } else if (code == 3) {
        fillr(x, y, 4, 3, COL_EXIT);
        fillr(x + 1, y + 1, 2, 2, C_BG);
        fillr(x + 2, y + 1, 1, 1, COL_KEY);
    } else if (code == 4) {
        fillr(x + 1, y, 2, 1, COL_EYE);
        fillr(x, y + 1, 4, 1, COL_GHOST);
        fillr(x + 1, y + 2, 1, 1, COL_EYE);
        fillr(x + 3, y + 2, 1, 1, COL_EYE);
    } else if (code == 5) {
        fillr(x + 1, y, 2, 1, COL_KEY);
        fillr(x + 1, y + 1, 2, 2, COL_HERO);
    }
#else
    x = cx * 8;
    y = 48 + cy * 12;
    fillr(x, y, 8, 12, C_BG);
    if (code == 1) {
        fillr(x, y + 2, 8, 2, COL_WALL);
        fillr(x, y + 7, 8, 2, COL_WALL);
        fillr(x + 1, y, 2, 12, COL_WALL);
        fillr(x + 5, y, 2, 12, COL_WALL);
    } else if (code == 2) {
        fillr(x, y + 3, 5, 4, COL_KEY);
        fillr(x + 5, y + 2, 3, 3, COL_KEY);
        fillr(x + 6, y + 3, 1, 1, C_BG);
        fillr(x + 1, y + 7, 1, 3, COL_KEY);
        fillr(x + 4, y + 7, 1, 3, COL_KEY);
    } else if (code == 3) {
        fillr(x, y + 1, 8, 2, COL_EXIT);
        fillr(x, y + 9, 8, 2, COL_EXIT);
        fillr(x, y, 2, 12, COL_EXIT);
        fillr(x + 6, y, 2, 12, COL_EXIT);
        fillr(x + 3, y + 4, 2, 4, COL_KEY);
    } else if (code == 4) {
        fillr(x + 2, y + 1, 4, 3, COL_EYE);
        fillr(x, y + 4, 8, 3, COL_GHOST);
        fillr(x + 1, y + 8, 1, 2, COL_EYE);
        fillr(x + 4, y + 8, 1, 2, COL_EYE);
        fillr(x + 6, y + 8, 1, 2, COL_EYE);
    } else if (code == 5) {
        fillr(x + 2, y, 5, 1, COL_KEY);
        fillr(x + 3, y + 1, 3, 3, COL_KEY);
        fillr(x + 2, y + 4, 4, 5, COL_HERO);
        fillr(x + 2, y + 9, 2, 3, COL_HERO);
        fillr(x + 5, y + 9, 2, 3, COL_HERO);
        fillr(x + 7, y + 2, 1, 9, COL_KEY);
    }
#endif
}

static int prev_hero_x, prev_hero_y, prev_ghost_n;
static int prev_ghost_x[4];
static int prev_ghost_y[4];
static int grid_init;
void sync_grid(void)
{
    int i, gx, gy, idx;
    if (grid_init == 0) {
        for (i = 0; i < 128; i++) {
            grid[i] = cell_no[i];
        }
        for (i = 128; i < 200; i++) grid[i] = 0;
        prev_hero_x = hero_x;
        prev_hero_y = hero_y;
        prev_ghost_n = 0;
        grid_init = 1;
    }
    idx = prev_hero_y * 16 + prev_hero_x;
    grid[idx] = cell_no[idx];
    for (i = 0; i < prev_ghost_n; i++) {
        gx = prev_ghost_x[i];
        gy = prev_ghost_y[i];
        idx = gy * 16 + gx;
        grid[idx] = cell_no[idx];
    }
    for (i = 0; i < ghost_n; i++) {
        gx = ghost_x[i];
        gy = ghost_y[i];
        idx = gy * 16 + gx;
        grid[idx] = 4;
        prev_ghost_x[i] = gx;
        prev_ghost_y[i] = gy;
    }
    prev_ghost_n = ghost_n;
    idx = hero_y * 16 + hero_x;
    grid[idx] = 5;
    prev_hero_x = hero_x;
    prev_hero_y = hero_y;
}

static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "CORDEI ", keys_no);
    pair(buf, "/3 T ", time_left);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "LAMP ", charges_no);
    pair(buf, " UFO ", ghost_n);
    panel_line(2, buf, C_ACC);
    sb_shown = keys_no * 10000 + time_left * 10
        + charges_no;
}

void draw_entities(void)
{
    int cx, cy, idx, code, shown;
    for (cy = 0; cy < 8; cy++) {
        for (cx = 0; cx < 16; cx++) {
            idx = cy * 16 + cx;
            code = grid[idx];
            shown = shown_grid[idx];
            if (code != shown) {
                draw_cell(cx, cy, code);
                shown_grid[idx] = (unsigned char)code;
            }
        }
    }
    if (sb_shown != keys_no * 10000 + time_left * 10
        + charges_no)
        draw_info_lines();
}

static void draw_arena(void)
{
    int i;
    for (i = 0; i < 128; i++) shown_grid[i] = 255;
    sb_shown = -1;
    sync_grid();
    draw_entities();
    panel_line(11, "O/P A/Z M LAMP", C_TXT);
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
    if (won) {
        total_pts += 300 + 100 * lives_no;
        pat[15] = 7;
    }
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "REBANHO SALVO!", C_ACC);
    else
        panel_line(1, "SEM VIDAS!", C_ACC);
    panel_line(2, "LAMB MAKE UFO?", C_TXT);
    panel_line(3, "RESGATES", C_TXT);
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

void sync_pat(void)
{
    int faltam;
    cursor_x = hero_x;
    cursor_y = hero_y;
    sel_x = 14;
    sel_y = 6;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)hero_x;
    inv_y[0] = (unsigned char)hero_y;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)matches_no;
    inv_y[1] = (unsigned char)time_left;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)keys_no;
    inv_y[2] = (unsigned char)lives_no;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_on[3] = 1;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)charges_no;
    inv_y[4] = (unsigned char)keys_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)ghost_n;
    inv_y[5] = (unsigned char)lives_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[3] = (unsigned char)nsym_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[6] = (unsigned char)hero_x;
    pat[7] = (unsigned char)hero_y;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)keys_no;
    pat[13] = (unsigned char)time_left;
    pat[14] = (unsigned char)faltam;
    sync_grid();
}

static void reset_positions(void)
{
    hero_x = 1;
    hero_y = 1;
    ghost_x[0] = 14; ghost_y[0] = 1;
    ghost_x[1] = 1;  ghost_y[1] = 6;
    ghost_x[2] = 14; ghost_y[2] = 4;
    ghost_x[3] = 8;  ghost_y[3] = 6;
    stun_left = 0;
    ghost_tick = 0;
}

static void setup_round(void)
{
    int cx, cy, i, tries, kx, ky, dist, code, bad;
    const char *map;
    pat[11]++;
    year_no++;
    map = maps[(year_no - 1) % 3];
    for (cy = 0; cy < 8; cy++) {
        for (cx = 0; cx < 16; cx++) {
            i = cy * 16 + cx;
            if (map[i] == '#')
                set_cell(cx, cy, 1);
            else
                set_cell(cx, cy, 0);
        }
    }
    set_cell(14, 6, 3);
    grid_init = 0;
    reset_positions();
    keys_no = 0;
    charges_no = 6;
    for (i = 0; i < 3; i++) {
        for (tries = 0; tries < 200; tries++) {
            kx = 1 + rnd(14);
            ky = 1 + rnd(6);
            code = cell_at(kx, ky);
            dist = kx - 1;
            if (dist < 0) dist = -dist;
            dist += ky - 1;
            bad = 0;
            if (kx >= 13) bad = 1;
            if (kx == 14) { if (ky == 1) bad = 1; }
            if (kx == 1) { if (ky == 6) bad = 1; }
            if (kx == 14) { if (ky == 4) bad = 1; }
            if (kx == 8) { if (ky == 6) bad = 1; }
            if (code == 0) {
                if (bad == 0) {
                    if (dist > 4) {
                        set_cell(kx, ky, 2);
                        break;
                    }
                }
            }
        }
    }
    if (opt_speed == 0) {
        ghost_n = 2;
        time_left = 90;
    } else if (opt_speed == 2) {
        ghost_n = 4;
        time_left = 60;
    } else {
        ghost_n = 3;
        time_left = 75;
    }
    sec_tick = 0;
    sync_pat();
    hud_dirty = 1;
}

static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 3 : 5;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    turns_no = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    cursor_x = 0;
    cursor_y = 0;
    pcursor_x = 0;
    pcursor_y = 0;
    setup_round();
    last_result = 0;
    fire_prev = 1;
    move_cool = 0;
    phase_no = 0;
    view_left = 30;
    set_msg("PREPARE!");
    sync_score();
    draw_field();
    game_state = 2;
}

/* pendente em stun_no[5]:
 * 1 retoma igual, 2 derrota,
 * 3 nova noite, 4 noite feita,
 * 5 vitoria */
static void end_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 50;
    sync_pat();
    hud_dirty = 1;
}

static void lose_life(const char *msg, int ev, int code)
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
        end_pending(2);
    else
        end_pending(code);
}

static void win_round(void)
{
    matches_no++;
    done_no++;
    pat[15] = 1;
    last_result = 1;
    total_pts += 100 + time_left;
    sfx_fanfare();
    set_msg("NO CURRAL!");
    if (pat[2] == 0) {
        if (matches_no * 2 >= nsym_no) {
            pat[2] = 1;
            lives_no++;
            pat[15] = 5;
            set_msg("VIDA EXTRA!");
        }
    }
    sync_score();
    sync_pat();
    if (matches_no >= nsym_no)
        end_pending(5);
    else
        end_pending(4);
}

static void apply_pending(void)
{
    int code;
    code = stun_no[5];
    if (code == 2) {
        finish_game(0);
        return;
    }
    if (code == 5) {
        finish_game(1);
        return;
    }
    if (code == 1) {
        reset_positions();
        phase_no = 1;
        sync_pat();
        hud_dirty = 1;
        return;
    }
    setup_round();
    phase_no = 0;
    view_left = 30;
    set_msg("PREPARE!");
    draw_field();
}

static int ghost_here(void)
{
    int i, gx, gy;
    for (i = 0; i < ghost_n; i++) {
        gx = ghost_x[i];
        gy = ghost_y[i];
        if (gx == hero_x) {
            if (gy == hero_y)
                return 1;
        }
    }
    return 0;
}

static void try_move(int dx, int dy)
{
    int nx, ny, code;
    nx = hero_x + dx;
    ny = hero_y + dy;
    if (nx < 0) return;
    if (nx > 15) return;
    if (ny < 0) return;
    if (ny > 7) return;
    code = cell_at(nx, ny);
    if (code == 1) return;
    if (code == 3) {
        if (keys_no < 3) {
            pat[15] = 6;
            set_msg("FALTAM CORDEIROS");
            sfx_bad();
            sync_pat();
            return;
        }
        hero_x = nx;
        hero_y = ny;
        sync_pat();
        win_round();
        return;
    }
    hero_x = nx;
    hero_y = ny;
    if (code == 2) {
        set_cell(nx, ny, 0);
        keys_no++;
        ore_no++;
        total_pts += 50;
        pat[15] = 3;
        sfx_ok();
        if (keys_no >= 3)
            set_msg("VA AO CURRAL!");
        else
            set_msg("CORDEIRO!");
        sync_score();
    }
    sync_pat();
    if (ghost_here())
        lose_life("UFO PEGOU!", 2, 1);
}

static void ghost_step(void)
{
    int i, gx, gy, dx, dy, adx, ady, nx, ny, code;
    int moved;
    for (i = 0; i < ghost_n; i++) {
        gx = ghost_x[i];
        gy = ghost_y[i];
        dx = 0;
        dy = 0;
        if (rnd(2) == 0) {
            dx = rnd(3) - 1;
            if (dx == 0)
                dy = rnd(2) ? 1 : -1;
            nx = gx + dx;
            ny = gy + dy;
            if (nx >= 0) {
                if (nx < 16) {
                    if (ny >= 0) {
                        if (ny < 8) {
                            code = cell_at(nx, ny);
                            if (code != 1) {
                                ghost_x[i] = nx;
                                ghost_y[i] = ny;
                            }
                        }
                    }
                }
            }
            continue;
        }
        if (hero_x > gx) dx = 1;
        if (hero_x < gx) dx = -1;
        if (hero_y > gy) dy = 1;
        if (hero_y < gy) dy = -1;
        adx = hero_x - gx;
        if (adx < 0) adx = -adx;
        ady = hero_y - gy;
        if (ady < 0) ady = -ady;
        moved = 0;
        if (adx >= ady) {
            if (dx != 0) {
                nx = gx + dx;
                code = cell_at(nx, gy);
                if (code != 1) {
                    ghost_x[i] = nx;
                    moved = 1;
                }
            }
            if (moved == 0) {
                if (dy != 0) {
                    ny = gy + dy;
                    code = cell_at(gx, ny);
                    if (code != 1)
                        ghost_y[i] = ny;
                }
            }
        } else {
            if (dy != 0) {
                ny = gy + dy;
                code = cell_at(gx, ny);
                if (code != 1) {
                    ghost_y[i] = ny;
                    moved = 1;
                }
            }
            if (moved == 0) {
                if (dx != 0) {
                    nx = gx + dx;
                    code = cell_at(nx, gy);
                    if (code != 1)
                        ghost_x[i] = nx;
                }
            }
        }
    }
    sync_pat();
    if (ghost_here())
        lose_life("UFO PEGOU!", 2, 1);
}

static void light_candle(void)
{
    int i, gx, gy, dist;
    if (charges_no <= 0) {
        set_msg("SEM LAMPIAO!");
        sfx_bad();
        return;
    }
    charges_no--;
    turns_no++;
    stun_left = 180;
    pat[15] = 4;
    sfx_flag();
    set_msg("LAMPIAO ACESO!");
    for (i = 0; i < ghost_n; i++) {
        gx = ghost_x[i];
        gy = ghost_y[i];
        dist = gx - hero_x;
        if (dist < 0) dist = -dist;
        gy = gy - hero_y;
        if (gy < 0) gy = -gy;
        dist += gy;
        if (dist <= 3) {
            total_pts += 30;
            if (i == 0) { ghost_x[i] = 14; ghost_y[i] = 1; }
            if (i == 1) { ghost_x[i] = 1; ghost_y[i] = 6; }
            if (i == 2) { ghost_x[i] = 14; ghost_y[i] = 4; }
            if (i == 3) { ghost_x[i] = 8; ghost_y[i] = 6; }
        }
    }
    sync_score();
    sync_pat();
}

void play_frame(int input)
{
    int fire, period;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            set_msg("PEGUE OS 3!");
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else {
        sec_tick++;
        if (sec_tick >= 30) {
            sec_tick = 0;
            time_left--;
            if (time_left <= 0) {
                time_left = 0;
                lose_life("TEMPO ESGOTADO!", 9, 3);
            }
        }
        if (phase_no == 1) {
            if (move_cool > 0) move_cool--;
            if (move_cool == 0) {
                if (input & MOVE_LEFT) {
                    try_move(-1, 0);
                    move_cool = 3;
                } else if (input & MOVE_RIGHT) {
                    try_move(1, 0);
                    move_cool = 3;
                } else if (input & MOVE_UP) {
                    try_move(0, -1);
                    move_cool = 3;
                } else if (input & MOVE_DOWN) {
                    try_move(0, 1);
                    move_cool = 3;
                }
            }
            fire = (input & MOVE_FIRE) ? 1 : 0;
            if (fire) {
                if (!fire_prev)
                    light_candle();
            }
            fire_prev = fire;
            if (phase_no == 1) {
                if (stun_left > 0) {
                    stun_left--;
                } else {
                    ghost_tick++;
                    if (opt_speed == 0)
                        period = 42;
                    else if (opt_speed == 2)
                        period = 22;
                    else
                        period = 38;
                    if (ghost_tick >= period) {
                        ghost_tick = 0;
                        ghost_step();
                    }
                }
            }
        }
    }
    sync_pat();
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
    scat(buf, opt_lives ? "3" : "5");
    panel_line(7, buf, C_TXT);
}

static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "LAMB MAKE UFO?", C_ACC);
    panel_line(1, "PASTO A NOITE", C_TXT);
    panel_line(2, "3 E O CURRAL", C_ACC);
    panel_line(3, "O/P A/Z MOVE", C_TXT);
    panel_line(4, "M ACENDE LAMP", C_ACC);
    panel_line(5, "FUJA DOS UFOS", C_TXT);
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
    panel_line(1, "PEGUE OS 3", C_TXT);
    panel_line(2, "DEPOIS O CURRAL", C_ACC);
    panel_line(3, "UFO -VIDA", C_TXT);
    panel_line(4, "LAMP PARALISA", C_ACC);
    panel_line(5, "E BANE OS PERTO", C_TXT);
    panel_line(6, "NIVEL MUDA", C_ACC);
    panel_line(7, "UFOS E TEMPO", C_TXT);
    panel_line(8, "METADE VIDA +1", C_ACC);
    panel_line(9, "BONUS DA COTA", C_TXT);
    panel_line(10, "H AJUDA", C_ACC);
    panel_line(11, "ENTER VOLTA", C_ACC);
}

static void redraw_play(void)
{
    int i;
    for (i = 0; i < 128; i++) shown_grid[i] = 255;
    sb_shown = -1;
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
    round_no = 32701;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 3;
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
