/* ALPHABETICAL SORTING ZX81
 * -> MC-1000
 * Troca declarada: o cogitado
 * The Man, the Boy and the
 * Donkey nao tem edicao
 * ZX81/TS1000 confirmada nas
 * buscas: e fabula classica,
 * sem jogo ZX81 localizado.
 * Substituto: Alphabetical
 * Sorting, de Michael Horton
 * (St Edmond's Junior School,
 * Canterbury), type-in ZX81 em
 * Sinclair Programs,
 * setembro/outubro de 1982,
 * p. 46 (sumario: Alphabet
 * Sort); o corpo da edicao
 * confere: rotina de ordenacao
 * alfabetica de A$, a mais
 * rapida que o autor conhecia
 * para o ZX-81. Slug
 * alphabetical-sorting livre
 * no catalogo, repo e todas as
 * sequencias (variantes
 * alphabet-sort e fonte
 * revista+edicao+pagina
 * conferidos; Alphabetical
 * Disorder, Alphabet Game,
 * Alphabet Chart, Alphabet
 * Timer e Alphabet Invaders
 * sao outros programas, ja
 * convertidos; descartados na
 * varredura da mesma edicao:
 * Clearance, Generate/Graphic
 * Generator, Amaze/Maze e
 * Rocket Attack, Spectrum no
 * corpo). Pasta reservada
 * the-man-the-boy-and-the-
 * donkey/ renomeada para
 * alphabetical-sorting/ apos
 * confirmar destino livre.
 * Sem ROM/codigo/arte/listagem
 * copiados; a rotina de
 * ordenacao vira jogo,
 * adaptacoes declaradas: lista
 * de 6/7/8 palavras pt-BR com
 * iniciais distintas,
 * embaralhada; A/Z (ou
 * joystick 1) escolhe o par
 * vizinho, M/fogo troca o par,
 * O/P (esq/dir) e a dica que
 * aponta um par invertido e
 * custa 1 movimento; orcamento
 * de movimentos = inversoes +
 * folga do nivel (8/5/3);
 * troca boa +10, lista
 * ordenada 100 + 10 por
 * movimento restante; sem
 * movimentos perde vida.
 * Nivel (A) muda o tamanho da
 * lista e a folga. Cota 4/6
 * listas (B). 3 vidas, metade
 * da cota da vida extra, bonus
 * 300 da cota e 100 por vida.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO pausa
 * (ENTER/R/T), H ajuda. Quem
 * comeca escolhe controle, sem
 * misturar. pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 313, ZX 81. Modo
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
#define C_TXT     1
#define C_ACC     3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#else
/* CG6: papel azul, textos
 * amarelos, par escolhido
 * vermelho */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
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
    ld      (hl), 0xAA  /* espaco azul CG6 */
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
         * M fogo.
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
/* Alphabetical Sorting: a
 * rotina de ordenar A$ vira
 * jogo de trocar pares.
 * grid: linha i, coluna da
 * palavra = 2 (posicao da
 * palavra na lista); 3 = par
 * escolhido; 1 = no lugar.
 * pat0=listas pat1=rodada
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=cursor do par
 * pat7=inversoes pat8=faltam
 * pat9=movimentos restantes
 * pat10=cena pat11=rodadas
 * pat12=vidas perdidas
 * pat13=movimentos pat14=faltam
 * pat15=evento 1 lista pronta
 * 2 sem movimentos 3 troca boa
 * 4 cursor moveu 5 metade
 * 6 vida perdida 7 cota
 * 8 dica 9 movimentos baixos
 * inv0-5 ordem das 6 primeiras
 * palavras (x=ordem, on=1)
 * gate_x: cursor/inversoes/
 * movimentos/trocas da rodada
 * matches=listas nsym=cota
 * ore=trocas ore_price=perdas
 * slot=cursor sel=inversoes
 * hung=trocas da ultima lista
 * weight=listas contadas
 * limit=movimentos iniciais
 * price0=inversoes price1=aviso
 * price2=dicas
 * spar=dica ja usada (flag)
 * ammo=recarga da dica */
unsigned char grid[200];
int gate_x[4];
static int order_no[8];
static int prev_order[8];
static int nwords_no, set_no, list_dirty;
static int prev_cursor;
int ore_no, ore_price, year_no;
static int ammo_no;
static int px, py;
static int gx, gy, ex;
static int hp_no, spells_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_state, spar_x, spar_timer, spar_target;
int stock_no[3];
int price_no[3];
int port_no;
int bet_no;
long bank_no, debt_no, goal_no;
static char hud_old[3][24];
static char info_old[2][24];
static int hud_force;
static int hint_prev;
static const char *word_at(int set, int idx)
{
    if (set == 0) {
        if (idx == 0) return "ABELHA";
        if (idx == 1) return "BOLA";
        if (idx == 2) return "CASA";
        if (idx == 3) return "DADO";
        if (idx == 4) return "FACA";
        if (idx == 5) return "GATO";
        if (idx == 6) return "LUA";
        return "MESA";
    }
    if (set == 1) {
        if (idx == 0) return "NAVIO";
        if (idx == 1) return "OVO";
        if (idx == 2) return "PATO";
        if (idx == 3) return "RATO";
        if (idx == 4) return "SAPO";
        if (idx == 5) return "TATU";
        if (idx == 6) return "UVA";
        return "VACA";
    }
    if (set == 2) {
        if (idx == 0) return "ARVORE";
        if (idx == 1) return "BARCO";
        if (idx == 2) return "CAVALO";
        if (idx == 3) return "DENTE";
        if (idx == 4) return "ESTRELA";
        if (idx == 5) return "FLOR";
        if (idx == 6) return "GIRAFA";
        return "HOTEL";
    }
    if (idx == 0) return "ILHA";
    if (idx == 1) return "JANELA";
    if (idx == 2) return "LEAO";
    if (idx == 3) return "MACACO";
    if (idx == 4) return "NUVEM";
    if (idx == 5) return "OLHO";
    if (idx == 6) return "PEIXE";
    return "QUEIJO";
}
static int count_inv(void)
{
    int i, j, a, b, n;
    n = 0;
    for (i = 0; i < nwords_no; i++) {
        a = order_no[i];
        for (j = i + 1; j < nwords_no; j++) {
            b = order_no[j];
            if (a > b) n++;
        }
    }
    return n;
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
    if (hud_force || !hud_same(buf, hud_old[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_old[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void build_grid(void)
{
    int i, idx, v;
    for (i = 0; i < 200; i++) grid[i] = 0;
    for (i = 0; i < nwords_no; i++) {
        v = order_no[i];
        idx = i * 20;
        idx += v;
        grid[idx] = 2;
        if (v == i) grid[idx] = 1;
        if (i == slot_no || i == slot_no + 1)
            grid[idx] = 3;
    }
}
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "INV ");
    pair(buf, "", gate_x[1]);
    pair(buf, " MOV ", gate_x[2]);
    if (!hud_same(buf, info_old[0])) {
        panel_line(1, buf, C_ACC);
        scopy(info_old[0], buf);
    }
}
static void draw_word_row(int i, const char *buf,
                          unsigned char c)
{
    panel_line(2 + i, buf, c);
}
static void draw_list(void)
{
    char buf[24];
    int i, v, force, old_pair, new_pair;
    force = list_dirty > 1;
    for (i = 0; i < 8; i++) {
        old_pair = 0;
        new_pair = 0;
        if (i == prev_cursor) old_pair = 1;
        if (i == prev_cursor + 1) old_pair = 1;
        if (i == slot_no) new_pair = 1;
        if (i == slot_no + 1) new_pair = 1;
        if (i >= nwords_no) {
            if (force) draw_word_row(i, "", C_TXT);
        } else {
            v = order_no[i];
            if (force || prev_order[i] != v
                || old_pair != new_pair) {
                buf[0] = 0;
                if (new_pair)
                    scat(buf, ">");
                else
                    scat(buf, " ");
                pair(buf, "", i + 1);
                scat(buf, " ");
                scat(buf, word_at(set_no, v));
                if (v == i) scat(buf, "*");
                if (new_pair)
                    draw_word_row(i, buf, C_ACC);
                else
                    draw_word_row(i, buf, C_TXT);
            }
            prev_order[i] = v;
        }
    }
    prev_cursor = slot_no;
    list_dirty = 0;
}
static void draw_entities(void)
{
    if (list_dirty) {
        build_grid();
        draw_list();
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    draw_info_lines();
}
static void draw_arena(void)
{
    build_grid();
    info_old[0][0] = 0;
    info_old[1][0] = 0;
    list_dirty = 2;
    draw_list();
    draw_info_lines();
    panel_line(11, "M TROCA O DICA", C_TXT);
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
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(0, "COTA CUMPRIDA!", C_ACC);
    else
        panel_line(0, "SEM MOVIMENTOS!", C_ACC);
    panel_line(1, "ALPHABETICAL", C_TXT);
    panel_line(2, "SORTING", C_TXT);
    panel_line(3, "LISTAS", C_TXT);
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
static void sync_pat(void)
{
    int faltam, mv, i, v;
    cursor_x = slot_no;
    cursor_y = sel_no;
    px = slot_no;
    py = sel_no;
    gx = gate_x[0];
    gy = gate_x[1];
    ex = gate_x[2];
    hp_no = gate_x[2];
    spells_no = ore_no;
    peeks_no = hung_no;
    port_no = slot_no;
    mv = gate_x[2];
    if (mv < 0) mv = 0;
    if (mv > 255) mv = 255;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)slot_no;
    pat[7] = (unsigned char)gate_x[1];
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)mv;
    pat[13] = (unsigned char)mv;
    pat[14] = (unsigned char)faltam;
    sel_x = slot_no;
    sel_y = sel_no;
    bet_no = ammo_no;
    bank_no = (long)weight_no;
    goal_no = (long)nsym_no;
    round_timer = gate_x[2];
    time_left = gate_x[2];
    price_no[0] = gate_x[1];
    spar_target = gate_x[1];
    for (i = 0; i < 6; i++) {
        if (i < nwords_no) {
            v = order_no[i];
            inv_on[i] = 1;
            inv_x[i] = (unsigned char)v;
            inv_y[i] = (unsigned char)i;
        } else {
            inv_on[i] = 0;
            inv_x[i] = 0;
            inv_y[i] = 0;
        }
    }
}
static int slack_now(void)
{
    if (opt_speed == 0) return 8;
    if (opt_speed == 2) return 3;
    return 5;
}
static int words_now(void)
{
    if (opt_speed == 0) return 6;
    if (opt_speed == 2) return 8;
    return 7;
}
static void setup_round(void)
{
    int i, j, t, a, b;
    pat[11]++;
    year_no++;
    set_no = year_no - 1;
    while (set_no >= 4) set_no -= 4;
    nwords_no = words_now();
    for (i = 0; i < 8; i++) {
        order_no[i] = i;
        prev_order[i] = -1;
    }
    for (i = nwords_no - 1; i > 0; i--) {
        j = rnd(i + 1);
        a = order_no[i];
        b = order_no[j];
        order_no[i] = b;
        order_no[j] = a;
    }
    t = count_inv();
    if (t == 0) {
        a = order_no[0];
        b = order_no[1];
        order_no[0] = b;
        order_no[1] = a;
        t = count_inv();
    }
    slot_no = 0;
    sel_no = t;
    gate_x[0] = 0;
    gate_x[1] = t;
    gate_x[2] = t + slack_now();
    gate_x[3] = 0;
    limit_no = gate_x[2];
    hung_no = 0;
    spar_state = 0;
    spar_x = 0;
    spar_timer = 0;
    ammo_no = 0;
    hint_prev = 0;
    price_no[0] = t;
    price_no[1] = 0;
    price_no[2] = 0;
    stock_no[0] = 0; stock_no[1] = 0; stock_no[2] = 0;
    boom_left = 0;
    act_cool = 0;
    prev_cursor = -1;
    list_dirty = 2;
    sync_pat();
    set_msg("ORDENE A LISTA");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 4 : 6;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    weight_no = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    cursor_x = 0;
    cursor_y = 0;
    pcursor_x = cursor_x;
    pcursor_y = 0;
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
static void check_moves(void)
{
    if (phase_no != 1) return;
    if (gate_x[1] > 0 && gate_x[2] <= 0) {
        gate_x[2] = 0;
        boom_at(slot_no, sel_no, 40);
        lose_life("SEM MOVIMENTOS!", 2);
    }
}
static void spend_move(void)
{
    gate_x[2]--;
    if (gate_x[2] <= 3 && !price_no[1]
        && gate_x[2] > 0) {
        price_no[1] = 1;
        pat[15] = 9;
        set_msg("POUCOS MOVIMENTOS!");
        sfx_bad();
    }
    sync_pat();
    hud_dirty = 1;
}
static void sorted_now(void)
{
    int bonus;
    bonus = gate_x[2];
    if (bonus < 0) bonus = 0;
    total_pts += 100;
    total_pts += bonus * 10;
    weight_no++;
    hung_no = gate_x[3];
    boom_at(slot_no, 0, 40);
    pat[15] = 1;
    sfx_flag();
    sync_score();
    sync_pat();
    hud_dirty = 1;
    win_round("LISTA ORDENADA!");
}
static void swap_pair(void)
{
    int a, b, before, after;
    if (phase_no != 1) return;
    before = gate_x[1];
    a = order_no[slot_no];
    b = order_no[slot_no + 1];
    order_no[slot_no] = b;
    order_no[slot_no + 1] = a;
    gate_x[3]++;
    ore_no++;
    turns_no++;
    after = count_inv();
    gate_x[1] = after;
    sel_no = after;
    list_dirty = 1;
    spend_move();
    if (after < before) {
        total_pts += 10;
        pat[15] = 3;
        set_msg("TROCA BOA +10");
        sfx_ok();
        sync_score();
    } else {
        pat[15] = 6;
        set_msg("TROCA RUIM!");
        sfx_bad();
    }
    sync_pat();
    hud_dirty = 1;
    if (after == 0)
        sorted_now();
    else
        check_moves();
}
static void hint_now(void)
{
    int i, a, b;
    char buf[24];
    if (phase_no != 1) return;
    if (ammo_no > 0) {
        set_msg("DICA RECARGA");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    for (i = 0; i + 1 < nwords_no; i++) {
        a = order_no[i];
        b = order_no[i + 1];
        if (a > b) {
            slot_no = i;
            gate_x[0] = i;
            ammo_no = 20;
            price_no[2]++;
            spar_state = 1;
            pat[15] = 8;
            buf[0] = 0;
            scat(buf, "DICA PAR ");
            pair(buf, "", i + 1);
            set_msg(buf);
            sfx_flag();
            list_dirty = 1;
            spend_move();
            sync_pat();
            hud_dirty = 1;
            check_moves();
            return;
        }
    }
    set_msg("JA ORDENADA");
    hud_dirty = 1;
}
static void try_cursor(int dy)
{
    int ny;
    ny = slot_no + dy;
    if (ny < 0) ny = 0;
    if (ny > nwords_no - 2) ny = nwords_no - 2;
    if (ny == slot_no) return;
    slot_no = ny;
    gate_x[0] = ny;
    move_cool = 3;
    pat[15] = 4;
    list_dirty = 1;
    sync_pat();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, hint;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (boom_left > 0) boom_left--;
    if (ammo_no > 0) ammo_no--;
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        hint_prev = 0;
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
            if (input & MOVE_UP)
                try_cursor(-1);
            else if (input & MOVE_DOWN)
                try_cursor(1);
        }
        hint = 0;
        if (input & MOVE_LEFT) hint = 1;
        if (input & MOVE_RIGHT) hint = 1;
        if (phase_no == 1 && hint && !hint_prev)
            hint_now();
        hint_prev = hint;
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (phase_no == 1 && fire && !fire_prev)
            swap_pair();
        fire_prev = fire;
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
    scat(buf, opt_lives ? "4" : "6");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "ALPHABETICAL", C_ACC);
    panel_line(1, "SORTING", C_TXT);
    panel_line(2, "ORDENE AS", C_TXT);
    panel_line(3, "PALAVRAS!", C_ACC);
    panel_line(4, "A/Z ESCOLHE PAR", C_TXT);
    panel_line(5, "M TROCA O DICA", C_ACC);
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
    panel_line(1, "LISTA EMBARALHADA", C_TXT);
    panel_line(2, "DE PALAVRAS", C_ACC);
    panel_line(3, "TROQUE PARES", C_TXT);
    panel_line(4, "VIZINHOS ATE", C_ACC);
    panel_line(5, "ORDEM ALFABETICA", C_TXT);
    panel_line(6, "* = NO LUGAR", C_ACC);
    panel_line(7, "DICA CUSTA 1 MOV", C_TXT);
    panel_line(8, "TROCA BOA +10", C_ACC);
    panel_line(9, "LISTA 100 + 10", C_TXT);
    panel_line(10, "POR MOV RESTANTE", C_ACC);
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
    round_no = 31301;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 4;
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
