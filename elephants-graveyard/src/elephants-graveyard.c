/* ELEPHANTS GRAVEYARD ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Hare and the Hunter nao
 * tem edicao ZX81/TS1000
 * confirmada conhecida: e
 * conto/fabula classica, sem
 * jogo ZX81 localizado.
 * Substituto: Elephants
 * Graveyard, type-in ZX81 em
 * ZX Computing, agosto/
 * setembro de 1982, pp. 80-82
 * (autor nao localizado no
 * sumario consultado; na mesma
 * edicao a secao Spectrum
 * Programs e separada, pp.
 * 92-94). Slug elephants-
 * graveyard livre no catalogo,
 * repo e todas sequencias
 * (variantes com/sem hifen e
 * titulo conferidos; distinto
 * de Find the Elephant, ja
 * convertido). Pasta reservada
 * the-hare-and-the-hunter/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo, com
 * adaptacoes declaradas:
 * explorador recolhe marfim
 * na savana fugindo dos
 * elefantes, apito que
 * atordoa elefante perto e
 * recarrega com marfim,
 * tempo por expedicao, cota
 * 3/5 expedicoes (B), nivel
 * (A) marfins/elefantes/
 * tempo. 3 vidas, metade da
 * cota da vida extra, bonus
 * 300 da cota e 100 por vida.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 305, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6,
 * RG6 -DMONO preto/branco,
 * SG6 -DSG6 placar blocos.
 * BSS<$4000.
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
#define C_GHOST   2
#define C_FOG     0
#define C_DOT     1
#define C_EYE     1
#define C_SUIT    3
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    1
#define C_TRAP    2
#define C_WIN     1
#define C_BORDER  2
#define C_PAREDE    0
#define C_FRIGHT  3
#define C_DIRTY   0
#define C_PIGEON   1
#define C_MAN  3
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
/* CG6: savana amarela,
 * texto vermelho, verde das
 * arvores e do explorador,
 * azul dos elefantes e ossos */
#define C_BG      1
#define C_FIELD   1
#define C_TXT     3
#define C_ACC     0
#define C_GHOST   2
#define C_FOG     0
#define C_DOT     3
#define C_EYE     1
#define C_SUIT    3
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    2
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    0
#define C_FRIGHT  3
#define C_DIRTY   0
#define C_PIGEON   3
#define C_MAN  0
#define C_GOLD    3
#define C_FRAME  0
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
    ld      (hl), 0x55  /* savana amarela CG6 */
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
static int msg_dirty;
static void pair(char *buf, const char *rotulo, int v)
{
    char num[10];
    scat(buf, rotulo);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{ scopy(msg_buf, s); msg_tick = 150; hud_dirty = 1; msg_dirty = 1; }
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
/* Elephants Graveyard:
 * explorador recolhe marfim
 * na savana 20x10 fugindo
 * dos elefantes. O/P/A/Z
 * anda, M/fogo apita:
 * elefante a ate 3 casas
 * foge e fica atordoado;
 * apito so gasta com
 * elefante perto e marfim
 * recarrega 1 (max 5).
 * Elefante que pisa no
 * explorador, ou tempo
 * esgotado, custa vida e
 * reinicia a expedicao.
 * Nivel (A): marfins 4/5/6,
 * elefantes 2/3/4, tempo
 * 120/100/80, passo do
 * elefante 36/28/20 quadros.
 * Cota (B): 3/5 expedicoes.
 * grid: 0 savana, 1 arvore,
 * 2 osso, 3 marfim,
 * 4 elefante, 5 explorador,
 * 6 agua, 7 impacto,
 * 8 grama, 9 sol.
 * pat0=expedicoes pat1=ano
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=x pat7=y pat8=faltam
 * pat9=marfins pat10=cena
 * pat11=rodadas
 * pat12=vidas perdidas
 * pat13=marfins da rodada
 * pat14=faltam
 * pat15=evento 1 expedicao
 * 2 marfim 3 apito
 * 4 elefante 5 metade
 * 6 tempo 7 cota
 * inv0 explorador
 * inv1 elefante 0
 * inv2 marfins/vidas
 * inv3 faltam/cota ok
 * inv4 apitos/tempo
 * inv5 elefantes/marfins
 * matches=expedicoes
 * nsym=cota ore=marfins
 * ore_price=vidas perdidas
 * weight=marfins limit=total
 * hung=apitos sel=x slot=y */
unsigned char grid[200];
static unsigned char prev_grid[200];
unsigned char obs[50]; /* obstaculos 2 bits/celula */
int ore_no, ore_price, year_no;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
unsigned char ele_x[4];
unsigned char ele_y[4];
unsigned char ele_stun[4];
int n_ele;
unsigned char tusk_x[6];
unsigned char tusk_y[6];
unsigned char tusk_on[6];
static int ele_timer, sec_div;
static int boom_x, boom_y, boom_left;
static int hud_force;
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " V", lives_no);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MARF ", weight_no);
    pair(buf, "/", limit_no);
    pair(buf, " T", round_timer);
    pair(buf, " A", hung_no);
    panel_line(1, buf, C_ACC);
    if (hud_force || msg_dirty)
        panel_line(10, msg_buf, C_TXT);
    hud_force = 0;
    hud_dirty = 0;
    msg_dirty = 0;
}
#ifdef SG6
static const unsigned char cc_tab[10] = {
    4, 0, 1, 1, 2, 3, 2, 3, 0, 1
};
#elif defined(MONO)
static const unsigned char cc_tab[10] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
#else
static const unsigned char cc_tab[10] = {
    1, 0, 2, 3, 2, 0, 2, 3, 0, 3
};
#endif
static unsigned char cell_color(int code)
{
    unsigned char c;
    c = cc_tab[code];
    return c;
}
static void draw_cell(int col, int row)
{
    int code, x, y, idx;
    idx = row * 20;
    idx += col;
    code = grid[idx];
#ifdef SG6
    x = 2 + col * 3;
    y = 12 + row * 2;
    fillr(x, y, 3, 2, C_BG);
    if (code == 1) {
        fillr(x, y, 3, 1, cell_color(code));
        fillr(x + 1, y + 1, 1, 1, C_TXT);
    } else if (code == 2) {
        fillr(x, y + 1, 3, 1, cell_color(code));
        fillr(x, y, 1, 1, cell_color(code));
        fillr(x + 2, y, 1, 1, cell_color(code));
    } else if (code == 3) {
        fillr(x + 2, y, 1, 1, cell_color(code));
        fillr(x + 1, y + 1, 1, 1, cell_color(code));
        fillr(x, y + 1, 1, 1, cell_color(code));
    } else if (code == 4) {
        fillr(x, y, 3, 2, cell_color(code));
        fillr(x + 2, y + 1, 1, 1, C_BG);
    } else if (code == 5) {
        fillr(x, y, 3, 1, C_TXT);
        fillr(x + 1, y + 1, 1, 1, cell_color(code));
    } else if (code == 6) {
        fillr(x, y + 1, 3, 1, cell_color(code));
        fillr(x + 1, y, 1, 1, cell_color(code));
    } else if (code == 7) {
        fillr(x, y, 3, 2, cell_color(code));
    } else if (code == 8) {
        fillr(x, y + 1, 1, 1, cell_color(code));
        fillr(x + 2, y + 1, 1, 1, cell_color(code));
    } else if (code == 9) {
        fillr(x, y, 3, 2, cell_color(code));
    }
#else
    x = 4 + col * 6;
    y = 48 + row * 10;
    fillr(x, y, 6, 10, C_BG);
    if (code == 1) {
        fillr(x, y, 6, 4, cell_color(code));
        fillr(x + 1, y + 4, 4, 2, cell_color(code));
        fillr(x + 2, y + 6, 2, 4, C_TXT);
    } else if (code == 2) {
        fillr(x, y + 4, 6, 2, cell_color(code));
        fillr(x, y + 2, 2, 6, cell_color(code));
        fillr(x + 4, y + 2, 2, 6, cell_color(code));
    } else if (code == 3) {
        fillr(x + 4, y + 1, 2, 3, cell_color(code));
        fillr(x + 2, y + 4, 2, 3, cell_color(code));
        fillr(x, y + 7, 3, 2, cell_color(code));
    } else if (code == 4) {
        fillr(x, y + 2, 5, 5, cell_color(code));
        fillr(x + 4, y + 1, 2, 4, cell_color(code));
        fillr(x + 5, y + 5, 1, 4, cell_color(code));
        fillr(x + 1, y + 7, 1, 3, cell_color(code));
        fillr(x + 3, y + 7, 1, 3, cell_color(code));
        fillr(x + 1, y + 3, 2, 2, C_BG);
    } else if (code == 5) {
        fillr(x, y + 1, 6, 2, C_TXT);
        fillr(x + 2, y, 2, 1, C_TXT);
        fillr(x + 2, y + 3, 2, 2, C_TXT);
        fillr(x + 1, y + 5, 4, 3, cell_color(code));
        fillr(x + 1, y + 8, 1, 2, cell_color(code));
        fillr(x + 4, y + 8, 1, 2, cell_color(code));
    } else if (code == 6) {
        fillr(x, y + 6, 6, 4, cell_color(code));
        fillr(x + 1, y + 4, 2, 2, cell_color(code));
        fillr(x + 4, y + 5, 2, 1, C_BG);
    } else if (code == 7) {
        fillr(x, y + 1, 6, 3, cell_color(code));
        fillr(x + 2, y, 2, 10, cell_color(code));
        fillr(x, y + 7, 6, 3, cell_color(code));
    } else if (code == 8) {
        fillr(x, y + 6, 1, 4, cell_color(code));
        fillr(x + 2, y + 5, 1, 5, cell_color(code));
        fillr(x + 4, y + 6, 1, 4, cell_color(code));
    } else if (code == 9) {
        fillr(x + 1, y + 1, 4, 6, cell_color(code));
        fillr(x + 2, y + 3, 2, 2, C_BG);
    }
#endif
}
static int obs_get(int idx)
{
    int b, sh, v;
    b = obs[idx >> 2];
    sh = (idx & 3) * 2;
    v = (b >> sh) & 3;
    if (v == 3) return 6;
    return v;
}
static void obs_set(int idx, int code)
{
    int b, sh;
    if (code == 6) code = 3;
    sh = (idx & 3) * 2;
    b = obs[idx >> 2];
    b = b & ~(3 << sh);
    b = b | (code << sh);
    obs[idx >> 2] = (unsigned char)b;
}
static void overlay(unsigned char *xs,
                    unsigned char *ys,
                    unsigned char *ons,
                    int count, int code)
{
    int i, idx, ex, ey, on;
    for (i = 0; i < count; i++) {
        on = ons ? ons[i] : 1;
        if (!on) continue;
        ex = xs[i];
        ey = ys[i];
        idx = ey * 20;
        idx += ex;
        grid[idx] = (unsigned char)code;
    }
}
static void build_grid(void)
{
    int i, idx, k, code;
    k = 0;
    for (i = 0; i < 200; i++) {
        grid[i] = 0;
        if (k == 0) grid[i] = 8;
        k++;
        if (k >= 7) k = 0;
        code = obs_get(i);
        if (code) grid[i] = (unsigned char)code;
    }
    grid[18] = 9;
    grid[19] = 9;
    overlay(tusk_x, tusk_y, tusk_on, 6, 3);
    overlay(ele_x, ele_y, 0, n_ele, 4);
    idx = cursor_y * 20;
    idx += cursor_x;
    grid[idx] = 5;
    if (boom_left > 0) {
        idx = boom_y * 20;
        idx += boom_x;
        grid[idx] = 7;
    }
}
static void draw_entities(void)
{
    int i, col, row;
    build_grid();
    for (i = 0; i < 200; i++) {
        if (prev_grid[i] != grid[i]) {
            col = i;
            row = 0;
            while (col >= 20) { col -= 20; row++; }
            draw_cell(col, row);
            prev_grid[i] = grid[i];
        }
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
}
static void draw_arena(void)
{
    int i;
    panel_line(2, "CEMITERIO", C_ACC);
    panel_line(11, "O/P/A/Z M APITO", C_TXT);
#ifdef SG6
    fillr(0, 32, 64, 1, C_TXT);
#else
    fillr(2, 46, 124, 2, C_TXT);
    fillr(2, 148, 124, 2, C_TXT);
#endif
    for (i = 0; i < 200; i++) prev_grid[i] = 255;
    draw_entities();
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
static const char *credit_lines[4] = {
    "PREPARADO POR", "MARCELO COELHO", "SILVA", 0
};
static void panel_table(const char **lines,
                        const char *cols, int start)
{
    int i, ch;
    for (i = 0; lines[i]; i++) {
        ch = cols[i];
        panel_line(start + i, lines[i],
                   ch == 'A' ? C_ACC : C_TXT);
    }
}
static void line_num(int row, const char *label,
                     int v, unsigned char c)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, label, v);
    panel_line(row, buf, c);
}
static void finish_game(int won)
{
    last_result = won;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "COTA CUMPRIDA!", C_ACC);
    else
        panel_line(1, "FIM DA EXPEDICAO", C_ACC);
    panel_line(2, "ELEPHANTS", C_TXT);
    panel_line(3, "EXPEDICOES", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
    }
    line_num(5, "TEMPO ", seconds_no, C_TXT);
    line_num(6, "PLACAR ", total_pts, C_TXT);
    line_num(7, "RECORD ", (int)hi_score, C_ACC);
    panel_line(8, "ENTER VOLTA", C_ACC);
    panel_table(credit_lines, "TTT", 9);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void sync_pat(void)
{
    int faltam, ex, ey;
    sel_no = cursor_x;
    slot_no = cursor_y;
    sel_x = cursor_x;
    sel_y = cursor_y;
    peeks_no = hung_no;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    ex = ele_x[0];
    ey = ele_y[0];
    inv_x[1] = (unsigned char)ex;
    inv_y[1] = (unsigned char)ey;
    inv_x[2] = (unsigned char)weight_no;
    inv_y[2] = (unsigned char)lives_no;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_x[4] = (unsigned char)hung_no;
    inv_y[4] = (unsigned char)round_timer;
    inv_x[5] = (unsigned char)n_ele;
    inv_y[5] = (unsigned char)limit_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)cursor_y;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)weight_no;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
    time_left = round_timer;
}
static int iabs(int v)
{
    if (v < 0) return -v;
    return v;
}
static int manhattan(int x0, int y0, int x1, int y1)
{
    return iabs(x0 - x1) + iabs(y0 - y1);
}
static void compute_vis(void)
{
    /* inundacao por varredura:
     * prev_grid guarda os
     * alcancaveis (o redesenho
     * total da arena o repovoa) */
    int i, x, y, idx, changed;
    for (i = 0; i < 200; i++) prev_grid[i] = 0;
    idx = cursor_y * 20;
    idx += cursor_x;
    prev_grid[idx] = 1;
    changed = 1;
    while (changed) {
        changed = 0;
        for (y = 0; y < 10; y++) {
            for (x = 0; x < 20; x++) {
                idx = y * 20;
                idx += x;
                if (prev_grid[idx]) continue;
                if (obs_get(idx)) continue;
                if (x > 0 && prev_grid[idx - 1])
                    changed = 1;
                else if (x < 19 && prev_grid[idx + 1])
                    changed = 1;
                else if (y > 0 && prev_grid[idx - 20])
                    changed = 1;
                else if (y < 9 && prev_grid[idx + 20])
                    changed = 1;
                else
                    continue;
                prev_grid[idx] = 1;
            }
        }
    }
}
static int cell_free_place(int x, int y)
{
    int i, idx, ex, ey, on;
    idx = y * 20;
    idx += x;
    if (obs_get(idx)) return 0;
    if (!prev_grid[idx]) return 0;
    for (i = 0; i < 6; i++) {
        on = tusk_on[i];
        ex = tusk_x[i];
        ey = tusk_y[i];
        if (on && ex == x && ey == y) return 0;
    }
    for (i = 0; i < n_ele; i++) {
        ex = ele_x[i];
        ey = ele_y[i];
        if (ex == x && ey == y) return 0;
    }
    return 1;
}
static void place_far(unsigned char *xs,
                      unsigned char *ys,
                      unsigned char *ons,
                      int count, int mindist)
{
    int placed, tries, x, y;
    placed = 0;
    tries = 0;
    while (placed < count && tries < 400) {
        tries++;
        x = rnd(20);
        y = rnd(10);
        if (manhattan(x, y, cursor_x, cursor_y)
            < mindist)
            continue;
        if (!cell_free_place(x, y)) continue;
        xs[placed] = (unsigned char)x;
        ys[placed] = (unsigned char)y;
        ons[placed] = 1;
        placed++;
    }
}
static void setup_round(void)
{
    int i, placed, tries, x, y, idx, code, r;
    pat[11]++;
    year_no++;
    if (opt_speed == 0) {
        limit_no = 4; n_ele = 2; round_timer = 120;
    } else if (opt_speed == 2) {
        limit_no = 6; n_ele = 4; round_timer = 80;
    } else {
        limit_no = 5; n_ele = 3; round_timer = 100;
    }
    weight_no = 0;
    hung_no = 3;
    cursor_x = 1;
    cursor_y = 8;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    for (i = 0; i < 50; i++) obs[i] = 0;
    for (i = 0; i < 6; i++) tusk_on[i] = 0;
    for (i = 0; i < 4; i++) {
        ele_x[i] = 19;
        ele_y[i] = 0;
        ele_stun[i] = 0;
    }
    placed = 0;
    tries = 0;
    while (placed < 14 && tries < 300) {
        tries++;
        x = rnd(20);
        y = 1 + rnd(8);
        if (manhattan(x, y, cursor_x, cursor_y) <= 2)
            continue;
        idx = y * 20;
        idx += x;
        if (obs_get(idx)) continue;
        r = rnd(10);
        if (r < 6) code = 1;
        else if (r < 8) code = 2;
        else code = 6;
        obs_set(idx, code);
        placed++;
    }
    compute_vis();
    place_far(tusk_x, tusk_y, tusk_on, limit_no, 4);
    place_far(ele_x, ele_y, ele_stun, n_ele, 10);
    for (i = 0; i < 4; i++) ele_stun[i] = 0;
    ele_timer = 40;
    sec_div = 0;
    boom_left = 0;
    act_cool = 0;
    move_cool = 0;
    sync_pat();
    set_msg("PEGUE O MARFIM");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    for (i = 0; i < 6; i++) inv_on[i] = 1;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 3 : 5;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    cursor_x = 1;
    cursor_y = 8;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    setup_round();
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 30;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_round_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 50;
    act_cool = 20;
    sync_pat();
    hud_dirty = 1;
}
static void lose_life(const char *msg, int ev)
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
        end_round_pending(2);
    else
        end_round_pending(1);
}
static void win_round(const char *msg)
{
    matches_no++;
    done_no++;
    pat[15] = 1;
    last_result = 1;
    total_pts += 300 + round_timer * 2;
    set_msg(msg);
    sfx_ok();
    if (matches_no * 2 >= nsym_no && !pat[2]) {
        pat[2] = 1;
        if (lives_no < 9) lives_no++;
        pat[15] = 5;
        set_msg("METADE! VIDA +1");
        sfx_flag();
    }
    sync_score();
    sync_pat();
    if (matches_no >= nsym_no) {
        total_pts += 300;
        pat[15] = 7;
        sync_score();
        sfx_fanfare();
        set_msg("COTA CUMPRIDA!");
        end_round_pending(3);
    } else {
        end_round_pending(1);
    }
}
static void apply_pending(void)
{
    int p;
    p = stun_no[5];
    stun_no[5] = 0;
    if (p == 3) {
        total_pts += lives_no * 100;
        sync_score();
        finish_game(1);
    } else if (p == 2) {
        finish_game(0);
    } else {
        setup_round();
        phase_no = 0;
        view_left = 30;
        draw_field();
    }
}
static void boom_at(int x, int y, int left)
{
    boom_x = x;
    boom_y = y;
    boom_left = left;
}
static int elephant_at(int x, int y)
{
    int i, ex, ey;
    for (i = 0; i < n_ele; i++) {
        ex = ele_x[i];
        ey = ele_y[i];
        if (ex == x && ey == y) return i;
    }
    return -1;
}
static void try_move(int dx, int dy)
{
    int nx, ny, idx, i, ex, ey, on;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    move_cool = 5;
    if (nx < 0 || nx > 19 || ny < 0 || ny > 9) {
        sfx_bad();
        return;
    }
    idx = ny * 20;
    idx += nx;
    if (obs_get(idx)) {
        sfx_bad();
        return;
    }
    if (elephant_at(nx, ny) >= 0) {
        set_msg("ELEFANTE!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    cursor_x = nx;
    cursor_y = ny;
    turns_no++;
    for (i = 0; i < 6; i++) {
        on = tusk_on[i];
        ex = tusk_x[i];
        ey = tusk_y[i];
        if (on && ex == nx && ey == ny) {
            tusk_on[i] = 0;
            weight_no++;
            ore_no++;
            total_pts += 100;
            if (hung_no < 5) hung_no++;
            pat[15] = 2;
            set_msg("MARFIM!");
            sfx_ok();
            sync_score();
            sync_pat();
            hud_dirty = 1;
            if (weight_no >= limit_no)
                win_round("EXPEDICAO OK!");
            return;
        }
    }
    sync_pat();
    hud_dirty = 1;
}
static void do_whistle(void)
{
    int i, ex, ey, d, count, nx, ny, idx;
    count = 0;
    for (i = 0; i < n_ele; i++) {
        ex = ele_x[i];
        ey = ele_y[i];
        d = manhattan(ex, ey, cursor_x, cursor_y);
        if (d <= 3) count++;
    }
    if (count == 0) {
        set_msg("APITO SEM ECO");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    if (hung_no <= 0) {
        set_msg("SEM APITO");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    hung_no--;
    for (i = 0; i < n_ele; i++) {
        ex = ele_x[i];
        ey = ele_y[i];
        d = manhattan(ex, ey, cursor_x, cursor_y);
        if (d > 3) continue;
        ele_stun[i] = 120;
        nx = ex;
        ny = ey;
        if (ex < cursor_x) nx = ex - 1;
        else if (ex > cursor_x) nx = ex + 1;
        else if (ey < cursor_y) ny = ey - 1;
        else ny = ey + 1;
        if (nx < 0 || nx > 19 || ny < 0 || ny > 9)
            continue;
        idx = ny * 20;
        idx += nx;
        if (obs_get(idx)) continue;
        if (elephant_at(nx, ny) >= 0) continue;
        if (nx == cursor_x && ny == cursor_y) continue;
        ele_x[i] = nx;
        ele_y[i] = ny;
    }
    total_pts += 10 * count;
    pat[15] = 3;
    set_msg("APITO!");
    sfx_flag();
    sync_score();
    sync_pat();
    hud_dirty = 1;
}
/* 0 bloqueado, 1 andou, 2 pegou o explorador */
static int ele_try(int i, int nx, int ny)
{
    int idx;
    if (nx < 0 || nx > 19 || ny < 0 || ny > 9)
        return 0;
    idx = ny * 20;
    idx += nx;
    if (obs_get(idx)) return 0;
    if (elephant_at(nx, ny) >= 0) return 0;
    ele_x[i] = nx;
    ele_y[i] = ny;
    if (nx == cursor_x && ny == cursor_y)
        return 2;
    return 1;
}
static int ele_axis(int i, int ex, int ey,
                    int sx, int sy, int horiz)
{
    int res;
    res = 0;
    if (horiz) {
        if (sx != 0) res = ele_try(i, ex + sx, ey);
        if (res == 0 && sy != 0)
            res = ele_try(i, ex, ey + sy);
    } else {
        if (sy != 0) res = ele_try(i, ex, ey + sy);
        if (res == 0 && sx != 0)
            res = ele_try(i, ex + sx, ey);
    }
    return res;
}
static void elephant_step(void)
{
    int i, ex, ey, dx, dy, sx, sy, r, res;
    for (i = 0; i < n_ele; i++) {
        if (ele_stun[i] > 0) continue;
        ex = ele_x[i];
        ey = ele_y[i];
        dx = cursor_x - ex;
        dy = cursor_y - ey;
        sx = 0;
        sy = 0;
        if (dx > 0) sx = 1;
        else if (dx < 0) sx = -1;
        if (dy > 0) sy = 1;
        else if (dy < 0) sy = -1;
        r = rnd(4);
        if (r == 0 && sx != 0 && sy != 0)
            res = ele_axis(i, ex, ey, sx, sy, 0);
        else if (iabs(dx) >= iabs(dy))
            res = ele_axis(i, ex, ey, sx, sy, 1);
        else
            res = ele_axis(i, ex, ey, sx, sy, 0);
        if (res == 2) {
            boom_at(cursor_x, cursor_y, 40);
            lose_life("ELEFANTE PEGOU!", 4);
            return;
        }
    }
    sync_pat();
}
static int ele_period(void)
{
    if (opt_speed == 0) return 36;
    if (opt_speed == 2) return 20;
    return 28;
}
static void play_frame(int input)
{
    int fire, i, st;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (boom_left > 0) boom_left--;
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) try_move(-1, 0);
            else if (input & MOVE_RIGHT) try_move(1, 0);
            else if (input & MOVE_UP) try_move(0, -1);
            else if (input & MOVE_DOWN) try_move(0, 1);
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (phase_no == 1 && fire && !fire_prev)
            do_whistle();
        fire_prev = fire;
        if (phase_no == 1) {
            for (i = 0; i < n_ele; i++) {
                st = ele_stun[i];
                if (st > 0) ele_stun[i] = st - 1;
            }
            ele_timer--;
            if (ele_timer <= 0) {
                ele_timer = ele_period();
                elephant_step();
            }
        }
        if (phase_no == 1) {
            sec_div++;
            if (sec_div >= 30) {
                sec_div = 0;
                round_timer--;
                hud_dirty = 1;
                sync_pat();
                if (round_timer <= 0) {
                    boom_at(cursor_x, cursor_y, 40);
                    lose_life("TEMPO ESGOTADO!", 6);
                }
            }
        }
    }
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
    static const char *lines[7] = {
        "ELEPHANTS", "GRAVEYARD", "CEMITERIO DOS",
        "ELEFANTES", "O/P/A/Z ANDA", "M APITO", 0
    };
    hud_force = 1;
    clear_screen();
    panel_table(lines, "ATATAT", 0);
    draw_title_status();
    panel_line(8, "ENTER JOGA", C_ACC);
    panel_table(credit_lines, "TTT", 9);
}
static void draw_help(void)
{
    static const char *lines[13] = {
        "AJUDA", "PEGUE O MARFIM",
        "FUJA DO ELEFANTE", "APITO ATORDOA",
        "ELEFANTE PERTO", "MARFIM RECARREGA",
        "O APITO", "TEMPO POR", "EXPEDICAO",
        "METADE VIDA +1", "COTA 3 OU 5",
        "ENTER VOLTA", 0
    };
    hud_force = 1;
    clear_screen();
    panel_table(lines, "ATATATATATAA", 0);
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
    round_no = 30501;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 1; cursor_y = 8;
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
