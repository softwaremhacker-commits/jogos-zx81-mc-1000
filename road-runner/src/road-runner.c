/* ROAD RUNNER ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Valiant Little Tailor
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * conto dos Grimm, sem jogo
 * ZX81 localizado com esse
 * titulo.
 * Substituto: Road Runner, de
 * Tim Hartnell, type-in ZX81
 * em ZX Computing, dezembro
 * de 1982/janeiro de 1983,
 * p. 13 (indice ZX80/81 da
 * revista; tambem Spectrum).
 * Slug road-runner livre no
 * catalogo, no repo e nas
 * sequencias (conferido antes
 * de fixar); pasta renomeada
 * de the-valiant-little-
 * tailor/.
 * Sem ROM/codigo/arte/listagem
 * copiados; mecanica recriada
 * do titulo, adaptacoes
 * declaradas: estrada que
 * rola e curva em cx 2..13,
 * cy 1..8; esterco O/P ou
 * joystick, A acelera, Z
 * freia, M/fogo turbo; sair
 * da pista ou bater no cone
 * custa vida (3); galao de
 * combustivel vale 50 e 3s;
 * cone desviado vale 10;
 * rolagem vale 5; trecho de
 * 60 rolagens (600 m) vale
 * 100 mais o tempo restante;
 * cota 3 ou 6 trechos, bonus
 * de 100 por vida ao fechar;
 * nivel muda largura da pista
 * (7/6/5), periodo da rolagem
 * (14/11/8), cones e tempo
 * (45/35/25).
 * A nivel, B cota, ESPACO
 * pausa (R recomeca, T
 * titulo), H ajuda. Q inerte
 * no teclado (baixo do
 * joystick 1: freia). Quem
 * comeca escolhe o controle;
 * nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 210, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental (so a
 * pista rola; carro redesenha
 * so ao estercar). CG6, RG6
 * -DMONO (preto sobre branco),
 * SG6 -DSG6 (A/S global,
 * placar em blocos, EMU1000
 * nao renderiza SG6).
 * BSS<$4000.
 * Sem soma de comparacoes
 * booleanas.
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
#define C_TREE    0
#define C_ROAD    2
#define C_EDGE    1
#define C_CAR     3
#define C_CARWIN  1
#define C_OBS     1
#define C_FUEL    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_TREE    0
#define C_ROAD    0
#define C_EDGE    1
#define C_CAR     1
#define C_CARWIN  0
#define C_OBS     1
#define C_FUEL    1
#else
/* CG6: grama verde, pista
 * azul, faixa e cone amarelos,
 * carro e galao vermelhos */
#define C_BG      0
#define C_TXT     1
#define C_ACC     3
#define C_TREE    2
#define C_ROAD    2
#define C_EDGE    1
#define C_CAR     3
#define C_CARWIN  1
#define C_OBS     1
#define C_FUEL    3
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
    ld      (hl), 0x00  /* grama CG6 */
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
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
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
         * Z desce, M turbo. Q nao e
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
 * principal desliga (pintar e erro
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
unsigned char pat[16];
unsigned char inv_on[16];
unsigned char inv_x[20];
unsigned char inv_y[20];
unsigned char inv_ch[16];
unsigned char fish_dir[5];
unsigned char stun_no[5];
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
static void fillr(int x, int y, int w, int h,
                  unsigned char c)
{
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x, y, w, h, c);
#endif
}

#ifdef SG6
#define GX(i) ((i) * 4)
#define GY(j) (6 + (j) * 3)
#define GW 4
#define GH 3
#define MSG_Y 39
#else
#define GX(i) ((i) * 8)
#define GY(j) (32 + (j) * 12)
#define GW 8
#define GH 12
#define MSG_Y 164
#endif

/* Estrada em cx 2..13, cy 1..8
 * (8 fileiras que rolam).
 * pat[0]=carro col pat[1]=8
 * pat[2]=subsegundo do tempo
 * pat[3]=timer da rolagem
 * pat[4]=baixo do joystick
 * pat[5]=invulneravel pos-batida
 * pat[6]=combustiveis no trecho
 * pat[7]=turbos usados
 * pat[8]=carro desenhado col
 * pat[9]=rolagens no trecho
 * pat[10]=cones postos
 * pat[11]=cones na tela
 * pat[12]=vidas perdidas
 * pat[13]=ritmo 0 freio 1 normal
 *         2 acelera
 * pat[14]=trecho (0..)
 * pat[15]=timer do turbo
 * inv_on[8]: borda esq. da pista
 *   por fileira (cy 1..8)
 * inv_ch[8]: cone col ou 0
 * inv_x[8]: combustivel col ou 0
 * sel_x=largura da pista
 * sel_y=periodo base da rolagem
 * matches=trechos nsym=cota
 * done=combustiveis peeks=desvios
 * turns=esterco time=segundos
 * phase 1 jogo 2 fim */
#define ROAD_X0 2
#define ROAD_X1 13
#define CAR_ROW 7
#define STAGE_LEN 60
static int lvl_width(void)
{
    if (opt_speed == 0) return 7;
    if (opt_speed == 2) return 5;
    return 6;
}
static int lvl_time(void)
{
    if (opt_speed == 0) return 45;
    if (opt_speed == 2) return 25;
    return 35;
}
static int lvl_period(void)
{
    if (opt_speed == 0) return 14;
    if (opt_speed == 2) return 8;
    return 11;
}
static int lvl_cone(void)
{
    if (opt_speed == 0) return 16;
    if (opt_speed == 2) return 34;
    return 25;
}
static int iabs(int v) { return v < 0 ? -v : v; }
static int row_left(int r)
{
    int v;
    v = inv_on[r];
    return v;
}
static int car_safe_col(void)
{
    return row_left(CAR_ROW) + sel_x / 2;
}
static void draw_cell(int cx, int cy)
{
    int x, y, r, left, right, cone, fuel, car;
    x = GX(cx); y = GY(cy);
    if (cy == 0) {
        /* ceu com nuvens e sol */
        fillr(x, y, GW, GH, C_BG);
#ifdef SG6
        if ((cx % 4) == 1)
            fillr(x + 1, y + 1, 2, 1, C_TXT);
        if (cx == 13)
            fillr(x + 1, y, 2, 2, C_ACC);
#else
        if ((cx % 4) == 1) {
            fillr(x, y + 4, GW, 3, C_TXT);
            fillr(x + 2, y + 2, 4, 2, C_TXT);
        }
        if (cx == 13) {
            fillr(x + 2, y + 1, 4, 4, C_ACC);
            fillr(x + 3, y, 2, 6, C_ACC);
        }
#endif
        return;
    }
    if (cy >= 9) {
        /* acostamento de baixo */
        fillr(x, y, GW, GH, C_BG);
#ifdef SG6
        if ((cx % 3) == 0)
            fillr(x + 1, y + 1, 2, 1, C_TREE);
#else
        if ((cx % 3) == 0) {
            fillr(x + 3, y + 3, 2, 6, C_TREE);
            fillr(x + 1, y + 5, 6, 2, C_TREE);
        }
        if (cy == 9)
            fillr(x, y, GW, 1, C_EDGE);
#endif
        return;
    }
    r = cy - 1;
    left = row_left(r);
    right = left + sel_x - 1;
    cone = inv_ch[r];
    fuel = inv_x[r];
    car = 0;
    if (r == CAR_ROW && cx == pat[0]) car = 1;
    if (cx < left || cx > right) {
        /* grama com arvores */
        fillr(x, y, GW, GH, C_BG);
#ifdef SG6
        if (((cx + r) % 3) == 0)
            fillr(x + 1, y + 1, 2, 1, C_TREE);
#else
        if (((cx * 3 + r) % 4) == 0) {
            fillr(x + 3, y + 7, 2, 5, C_TREE);
            fillr(x + 1, y + 1, 6, 6, C_TREE);
            fillr(x + 3, y + 3, 2, 2, C_BG);
        } else if (((cx + r) % 3) == 0) {
            fillr(x + 3, y + 6, 2, 4, C_TREE);
        }
#endif
        if (car) {
            /* carro fora da pista */
#ifdef SG6
            fillr(x + 1, y, 2, 3, C_ACC);
#else
            fillr(x + 1, y + 2, 6, 9, C_ACC);
            fillr(x + 2, y + 4, 4, 3, C_TXT);
            fillr(x, y + 3, 1, 3, C_TXT);
            fillr(x + 7, y + 3, 1, 3, C_TXT);
            fillr(x, y + 8, 1, 3, C_TXT);
            fillr(x + 7, y + 8, 1, 3, C_TXT);
#endif
        }
        return;
    }
    /* asfalto */
#ifdef SG6
    fillr(x, y, GW, GH, C_ROAD);
    if (cx == left + sel_x / 2
        && ((r + pat[9]) & 1) == 0)
        fillr(x + 1, y + 1, 2, 1, C_TXT);
    if (cone == cx)
        fillr(x + 1, y, 2, 3, C_OBS);
    if (fuel == cx)
        fillr(x + 1, y + 1, 2, 2, C_FUEL);
    if (car)
        fillr(x + 1, y, 2, 3, C_ACC);
    return;
#else
    fillr(x, y, GW, GH, C_ROAD);
    if (cx == left)
        fillr(x, y, 1, GH, C_EDGE);
    if (cx == right)
        fillr(x + GW - 1, y, 1, GH, C_EDGE);
    if (cx == left + sel_x / 2
        && ((r + pat[9]) & 1) == 0)
        fillr(x + 3, y + 2, 2, 7, C_EDGE);
    if (fuel == cx) {
        /* galao de combustivel */
        fillr(x + 2, y + 3, 4, 7, C_FUEL);
        fillr(x + 3, y + 1, 2, 2, C_FUEL);
        fillr(x + 3, y + 5, 2, 2, C_TXT);
    }
    if (cone == cx) {
        /* cone de transito */
        fillr(x + 3, y + 1, 2, 3, C_OBS);
        fillr(x + 2, y + 4, 4, 3, C_ACC);
        fillr(x + 1, y + 7, 6, 3, C_OBS);
        fillr(x, y + 10, GW, 2, C_ACC);
    }
    if (car) {
        /* carro visto de cima */
        fillr(x + 1, y + 1, 6, 10, C_CAR);
        fillr(x + 2, y + 4, 4, 3, C_CARWIN);
        fillr(x + 2, y + 2, 4, 1, C_CARWIN);
        fillr(x, y + 2, 1, 3, C_TXT);
        fillr(x + 7, y + 2, 1, 3, C_TXT);
        fillr(x, y + 8, 1, 3, C_TXT);
        fillr(x + 7, y + 8, 1, 3, C_TXT);
        if (pat[15] > 0)
            fillr(x + 3, y + 11, 2, 1, C_ACC);
    }
#endif
}
static char hud_cache[3][24];
static int hud_force;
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
    pair(buf, "P", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        text_at(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "V", lives_no);
    pair(buf, " T", time_left);
    pair(buf, " M", pat[9] * 10);
    if (hud_force || !hud_same(buf, hud_cache[1])) {
#ifdef SG6
        text_at(43, buf, C_TXT);
#else
        text_at(16, buf, C_TXT);
#endif
        scopy(hud_cache[1], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        text_at(MSG_Y, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void draw_board(void)
{
    int i, j;
    for (j = 1; j < 9; j++)
        for (i = ROAD_X0; i <= ROAD_X1; i++)
            draw_cell(i, j);
    hud_dirty = 1;
}
static void draw_field(void)
{
    int i, j;
    clear_screen();
    for (j = 0; j < 11; j++)
        for (i = 0; i < 16; i++)
            draw_cell(i, j);
    pat[8] = pat[0];
    hud_force = 1;
    draw_hud();
}
static void finish_game(int won)
{
    last_result = won;
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "JOGO VENCIDO!", C_ACC);
    else
        panel_line(1, "FIM DE JOGO", C_ACC);
    panel_line(2, "ROAD RUNNER", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "TRECHOS ", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
        buf[0] = 0; pair(buf, "COMBUST ", done_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "DESVIOS ", peeks_no);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "PLACAR ", total_pts);
        panel_line(7, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(8, buf, C_ACC);
    }
    panel_line(9, "ENTER VOLTA", C_ACC);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void clear_traffic(void)
{
    int r;
    for (r = 0; r < 8; r++) {
        inv_ch[r] = 0;
        inv_x[r] = 0;
    }
    pat[11] = 0;
}
static void new_stage(void)
{
    int r, left;
    sel_x = lvl_width();
    sel_y = lvl_period();
    left = ROAD_X0 + (12 - sel_x) / 2;
    for (r = 0; r < 8; r++) {
        inv_on[r] = (unsigned char)left;
        inv_ch[r] = 0;
        inv_x[r] = 0;
    }
    pat[14] = (unsigned char)matches_no;
    pat[0] = (unsigned char)car_safe_col();
    pat[1] = 8;
    pat[2] = 0; pat[3] = 0;
    pat[5] = 0; pat[6] = 0;
    pat[9] = 0; pat[11] = 0;
    pat[13] = 1; pat[15] = 0;
    /* primeiro galao na frente
     * do carro, fileira cy 3 */
    { int v; v = pat[0];
      inv_x[2] = (unsigned char)v; }
    cursor_x = pat[0]; cursor_y = 8;
    time_left = lvl_time();
    phase_no = 1;
    fire_prev = 1;
    move_cool = 4;
    act_cool = 0;
    set_msg("NAO SAIA DA PISTA");
    hud_dirty = 1;
}
static void lose_life(const char *msg, int reset_stage)
{
    int r;
    if (phase_no != 1) return;
    lives_no--;
    pat[12]++;
    sfx_bad();
    if (lives_no <= 0) {
        last_result = 0;
        phase_no = 2;
        view_left = 60;
        set_msg(msg);
    } else {
        pat[5] = 45;
        pat[13] = 1; pat[15] = 0;
        for (r = 0; r < 8; r++)
            inv_ch[r] = 0;
        pat[11] = 0;
        pat[0] = (unsigned char)car_safe_col();
        cursor_x = pat[0];
        if (reset_stage) {
            pat[9] = 0;
            time_left = lvl_time();
            pat[2] = 0;
        }
        move_cool = 4;
        fire_prev = 1;
        draw_board();
        set_msg(msg);
    }
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    nsym_no = opt_lives ? 3 : 6;
    done_no = 0; peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    lives_no = 3;
    total_pts = 0;
    pcursor_x = 8; pcursor_y = 8;
    last_result = 0; end_reason = 0;
    act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    sync_score();
    game_state = 2;
    new_stage();
    draw_field();
}
static void stage_done(void)
{
    matches_no++;
    total_pts += 100 + time_left;
    sync_score();
    sfx_flag();
    if (matches_no >= nsym_no) {
        total_pts += lives_no * 100;
        sync_score();
        last_result = 1;
        phase_no = 2;
        view_left = 60;
        set_msg("TRECHO! COTA FEITA");
    } else {
        new_stage();
        draw_board();
        set_msg("TRECHO! OUTRO");
    }
    hud_dirty = 1;
}
static int check_car_cell(void)
{
    int left, right, cone, fuel;
    if (phase_no != 1) return 0;
    left = row_left(CAR_ROW);
    right = left + sel_x - 1;
    fuel = inv_x[CAR_ROW];
    if (fuel == pat[0]) {
        inv_x[CAR_ROW] = 0;
        pat[6]++;
        done_no++;
        total_pts += 50;
        time_left += 3;
        sync_score();
        sfx_flag();
        set_msg("COMBUSTIVEL +50");
        draw_cell(pat[0], 8);
        hud_dirty = 1;
    }
    if (pat[5] > 0) return 0;
    cone = inv_ch[CAR_ROW];
    if (pat[0] < left || pat[0] > right) {
        lose_life("SAIU DA PISTA!", 0);
        return 1;
    }
    if (cone == pat[0]) {
        lose_life("BATEU NO CONE!", 0);
        return 1;
    }
    return 0;
}
static void scroll_step(void)
{
    int r, left, drift, col, fuel_on;
    int old_cone;
    old_cone = inv_ch[CAR_ROW];
    if (old_cone) {
        /* cone passou pelo carro */
        peeks_no++;
        total_pts += 10;
        pat[11]--;
    }
    for (r = 7; r > 0; r--) {
        int v1, v2, v3;
        v1 = inv_on[r - 1];
        v2 = inv_ch[r - 1];
        v3 = inv_x[r - 1];
        inv_on[r] = (unsigned char)v1;
        inv_ch[r] = (unsigned char)v2;
        inv_x[r] = (unsigned char)v3;
    }
    left = row_left(1);
    drift = rnd(3) - 1;
    left += drift;
    if (left < ROAD_X0) left = ROAD_X0;
    if (left > ROAD_X1 - sel_x + 1)
        left = ROAD_X1 - sel_x + 1;
    inv_on[0] = (unsigned char)left;
    inv_ch[0] = 0;
    inv_x[0] = 0;
    pat[9]++;
    total_pts += 5;
    sync_score();
    /* cone novo no topo, longe
     * do comeco do trecho */
    if (pat[9] > 8 && rnd(100) < lvl_cone()) {
        col = left + rnd(sel_x);
        inv_ch[0] = (unsigned char)col;
        pat[10]++;
        pat[11]++;
    }
    fuel_on = 0;
    for (r = 0; r < 8; r++)
        if (inv_x[r]) fuel_on = 1;
    if (!fuel_on && rnd(100) < 9) {
        col = left + rnd(sel_x);
        if (col != inv_ch[0])
            inv_x[0] = (unsigned char)col;
    }
    draw_board();
    pat[8] = pat[0];
    hud_dirty = 1;
    if (check_car_cell()) return;
    if (pat[9] >= STAGE_LEN)
        stage_done();
}
static void play_frame(int input)
{
    int fire, period, ox, nx;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            finish_game(last_result);
            return;
        }
    } else if (phase_no == 1) {
        if (pat[5] > 0) pat[5]--;
        if (pat[15] > 0) pat[15]--;
        pat[2]++;
        if (pat[2] >= 30) {
            pat[2] = 0;
            time_left--;
            hud_dirty = 1;
            if (time_left <= 0) {
                lose_life("SEM TEMPO!", 1);
                if (msg_tick > 0) msg_tick--;
                if (hud_dirty) draw_hud();
                return;
            }
        }
        /* ritmo: sobe acelera,
         * desce freia */
        if (input & MOVE_UP) pat[13] = 2;
        else if (input & MOVE_DOWN) pat[13] = 0;
        else pat[13] = 1;
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            ox = pat[0];
            nx = ox;
            if (input & MOVE_LEFT) nx--;
            else if (input & MOVE_RIGHT) nx++;
            if (nx < ROAD_X0) nx = ROAD_X0;
            if (nx > ROAD_X1) nx = ROAD_X1;
            if (nx != ox) {
                move_cool = 2;
                pat[0] = (unsigned char)nx;
                cursor_x = nx;
                turns_no++;
                draw_cell(nx, 8);
                draw_cell(ox, 8);
                pat[8] = pat[0];
                if (check_car_cell()) {
                    if (msg_tick > 0) msg_tick--;
                    if (hud_dirty) draw_hud();
                    return;
                }
                hud_dirty = 1;
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev && pat[15] == 0) {
            pat[15] = 90;
            pat[7]++;
            sfx_ok();
            set_msg("TURBO!");
            draw_cell(pat[0], 8);
        }
        fire_prev = fire;
        if (phase_no == 1) {
            period = sel_y;
            if (pat[13] == 2) period -= 3;
            if (pat[13] == 0) period += 6;
            if (pat[15] > 0) period -= 2;
            if (period < 4) period = 4;
            pat[3]++;
            if (pat[3] >= period) {
                pat[3] = 0;
                scroll_step();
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
    panel_line(5, buf, C_TXT);
    buf[0] = 0; scat(buf, "B COTA ");
    scat(buf, opt_lives ? "3" : "6");
    panel_line(6, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "ROAD RUNNER", C_ACC);
    panel_line(1, "ESTRADA QUE", C_TXT);
    panel_line(2, "ROLA E CURVA", C_TXT);
    panel_line(3, "DESVIE CONES", C_TXT);
    panel_line(4, "H AJUDA", C_TXT);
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
    panel_line(1, "O P ESQ DIR", C_TXT);
    panel_line(2, "A ACELERA", C_ACC);
    panel_line(3, "Z FREIA", C_TXT);
    panel_line(4, "M TURBO", C_TXT);
    panel_line(5, "CONE E FORA DA", C_ACC);
    panel_line(6, "PISTA CUSTA VIDA", C_TXT);
    panel_line(7, "GALAO VALE 50", C_TXT);
    panel_line(8, "E 3 SEGUNDOS", C_ACC);
    panel_line(9, "JOY DIRIGE", C_TXT);
    panel_line(10, "FOGO TURBO", C_TXT);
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
    round_no = 21001;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 8; cursor_y = 8;
    pcursor_x = 8; pcursor_y = 8;
    lives_no = 3; nsym_no = 3;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("NAO SAIA DA PISTA");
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
