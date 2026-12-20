/* TREASURE HUNT ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Monkey and the Cat nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: Treasure Hunt,
 * de Paul Sherwood, type-in
 * ZX81 16K em Sinclair
 * Programs, setembro/outubro
 * de 1982, p. 14 (corpo da
 * edicao conferido: 16K ZX-81;
 * Bean Cup na mesma edicao e
 * ZX80 e Paintpad e Spectrum,
 * descartados). No original:
 * rede de 21 cavernas com
 * monstros e fungos venenosos,
 * recolher tesouro e depositar
 * na caverna de entrada, no
 * maximo 5 sacos e o peso
 * atrasa, flecha com F+direcao
 * mata monstro e abre fungo,
 * flechas novas so na entrada
 * em troca de tesouro, placar
 * monstro x5 e tesouro x10.
 * Slug treasure-hunt livre no
 * catalogo, repo e todas
 * sequencias (com/sem hifen,
 * titulo e fonte conferidos).
 * Pasta reservada
 * the-monkey-and-the-cat/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada da descricao
 * publica, adaptacoes
 * declaradas: uma caverna
 * 16x9 por vez com 4 sacos,
 * fungos que bloqueiam,
 * monstros que perseguem,
 * entrada embaixo para
 * depositar, mochila ate 5
 * pesando no passo, flecha
 * com M/fogo na direcao do
 * olhar, deposito da +100
 * por saco e repõe 1 flecha
 * por saco, monstro +50,
 * relogio por caverna, 3
 * vidas, metade da cota da
 * vida extra, nivel muda
 * monstros, fungos e tempo.
 * Q inerte no teclado (baixo
 * do joystick 1). Cota 6/10
 * sacos (B), A nivel, ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Bonus 300 cota e 100 por
 * vida. Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 265, ZX 81. Modo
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
/* CG6: fundo azul, renda amarela,
 * agulha vermelha, tecido verde */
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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
        /* teclado: O/P/A/Z passo,
         * M espia.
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
static int stars_round, repels_no, trail_no;
static int star_on, ghost_tick, star_tick;
static int invincible_left, flash_left;
static int ghost_x[3];
static int ghost_y[3];
static int ghost_d[3];
static int ghost_on[3];
static int fox_dir[3];
static int trap_x[3];
static int trap_y[3];
static int trap_on[3];
static int trap_left[3];
static int lane_no, spawn_tick;
static int star_x, star_y;
static int fall_tick;
static int sec_tick;
static int spawn_no;
unsigned char pat[16];
unsigned char inv_on[6];
unsigned char inv_x[6];
unsigned char inv_y[6];
unsigned char stun_no[6];
static char msg_buf[20];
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
#define GY(j) (5 + (j) * 3)
#define GW 4
#define GH 3
#else
#define GX(i) ((i) * 8)
#define GY(j) (28 + (j) * 11)
#define GW 8
#define GH 11
#endif

/* campo 16x9: caverna.
 * grid[j*16+i]: 0 vazio, 1 fungo/
 * rocha (bloqueia; flecha abre),
 * 2 saco de tesouro, 3 entrada.
 * pat[0]=depositados pat[1]=caverna
 * pat[2]=metade pat[3]=cota 6/10
 * pat[4]=baixo joystick
 * pat[5]=carregando>0 pat[6]=jog x
 * pat[7]=jog y pat[8]=monstros
 * pat[9]=flechas pat[10]=cena
 * pat[11]=cavernas pat[12]=mortes
 * pat[13]=tempo seg pat[14]=sacos
 * na caverna pat[15]=evento
 * 1 deposito 5 metade 7 cota
 * 8 flecha 9 morte
 * inv0 monstros inv2 sacos
 * inv5 jogador; matches=deposi-
 * tados nsym=cota turns=carre-
 * gando trail=flechas peeks=
 * flechas atiradas done=caver-
 * nas limpas */
unsigned char grid[144];
int money_no, people_no, mines_no, ore_no;
int prod_no, sat_no, ore_price, mine_price;
int food_spent, year_no;
static int vil_state[5];
static int active_k, wait_left, draw_left;
static int feint_next, window_no;
static int left_no, right_no, facing;
static int advance_left, beam_left;
static int guard_n, peek_left, steps_no;

static int mon_no(void)
{
    if (opt_speed == 0) return 1;
    if (opt_speed == 2) return 3;
    return 2;
}
static int cave_time(void)
{
    if (opt_speed == 0) return 2700;
    if (opt_speed == 2) return 1800;
    return 2250;
}
static int mon_period(void)
{
    if (opt_speed == 0) return 50;
    if (opt_speed == 2) return 26;
    return 38;
}
static int cell_at(int i, int j)
{
    int v;
    if (i < 0 || i > 15 || j < 0 || j > 8) return 1;
    v = grid[j * 16 + i];
    return v;
}
static int bags_left(void)
{
    int i, n;
    n = 0;
    for (i = 0; i < 144; i++)
        if (grid[i] == 2) n++;
    return n;
}
static int mon_at(int i, int j)
{
    int k;
    for (k = 0; k < 3; k++)
        if (ghost_on[k] && ghost_x[k] == i
            && ghost_y[k] == j)
            return k;
    return -1;
}
static char hud_cache[4][20];
static int hud_force;
static int hud_same(const char *a, const char *b)
{
    int i;
    for (i = 0; i < 20; i++) {
        if (a[i] != b[i]) return 0;
        if (a[i] == 0) return 1;
    }
    return 1;
}
static void draw_bar(void)
{
    int w;
#ifdef SG6
    fillr(0, 4, 64, 1, C_BG);
    if (nsym_no > 0) {
        w = matches_no * 64 / nsym_no;
        if (w > 64) w = 64;
        if (w > 0) fillr(0, 4, w, 1, C_ACC);
    }
#else
    fillr(0, 24, 128, 3, C_BG);
    if (nsym_no > 0) {
        w = matches_no * 128 / nsym_no;
        if (w > 128) w = 128;
        if (w > 0) fillr(0, 24, w, 3, C_ACC);
    }
#endif
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " V", lives_no);
    pair(buf, " T", time_left / 30);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    draw_bar();
    hud_force = 0;
    hud_dirty = 0;
}
static void small_text(int x, int y, const char *s,
                       unsigned char c)
{
#ifdef SG6
    mini_text(x, y, s, c);
#else
    draw_text_xy(x, y, s, c, 1);
#endif
}
static void draw_cell(int i, int j)
{
    int x, y, v, k;
    x = GX(i); y = GY(j);
    fillr(x, y, GW, GH, C_BG);
    v = cell_at(i, j);
    if (v == 1) {
        /* fungo/rocha */
#ifdef SG6
        fillr(x, y + 1, 4, 2, C_GHOST);
        fillr(x + 1, y, 2, 1, C_GHOST);
#else
        fillr(x + 1, y + 4, 6, 6, C_GHOST);
        fillr(x + 2, y + 1, 4, 3, C_GHOST);
        fillr(x + 3, y + 5, 2, 2, C_BG);
#endif
    } else if (v == 2) {
        /* saco de tesouro */
#ifdef SG6
        fillr(x + 1, y, 2, 1, C_ACC);
        fillr(x, y + 1, 4, 2, C_GOLD);
#else
        fillr(x + 3, y + 1, 2, 2, C_ACC);
        fillr(x + 1, y + 3, 6, 7, C_GOLD);
        fillr(x + 3, y + 5, 2, 2, C_ACC);
#endif
    } else if (v == 3) {
        /* entrada da caverna */
#ifdef SG6
        fillr(x, y, 4, 1, C_TXT);
        fillr(x, y + 2, 4, 1, C_TXT);
#else
        fillr(x, y, 8, 2, C_TXT);
        fillr(x, y + 9, 8, 2, C_TXT);
        fillr(x + 3, y + 3, 2, 5, C_TXT);
#endif
    }
    k = mon_at(i, j);
    if (k >= 0) {
        /* monstro */
#ifdef SG6
        fillr(x, y, 4, 3, C_FRIGHT);
        fillr(x + 1, y + 1, 1, 1, C_EYE);
        fillr(x + 2, y + 1, 1, 1, C_EYE);
#else
        fillr(x + 1, y + 1, 6, 9, C_FRIGHT);
        fillr(x + 2, y + 3, 1, 2, C_EYE);
        fillr(x + 5, y + 3, 1, 2, C_EYE);
        fillr(x + 2, y + 7, 4, 1, C_EYE);
#endif
    }
    if (i == cursor_x && j == cursor_y) {
        /* explorador */
#ifdef SG6
        fillr(x + 1, y, 2, 1, C_SKIN);
        fillr(x, y + 1, 4, 2, C_TXT);
#else
        fillr(x + 3, y, 2, 3, C_SKIN);
        fillr(x + 2, y + 3, 4, 4, C_TXT);
        fillr(x + 2, y + 7, 2, 4, C_ACC);
        fillr(x + 4, y + 7, 2, 4, C_ACC);
        if (turns_no > 0)
            fillr(x + 6, y + 4, 2, 3, C_GOLD);
#endif
    }
}
static void draw_board(void)
{
    int i, j;
    for (j = 0; j <= 8; j++)
        for (i = 0; i <= 15; i++)
            draw_cell(i, j);
}
static void draw_arena(void)
{
    draw_board();
#ifdef SG6
    fillr(0, GY(8) + 3, 64, 1, C_TXT);
#else
    fillr(0, GY(8) + 11, 128, 2, C_TXT);
#endif
    panel_line(11, "M FLECHA", C_TXT);
    pat[10] = 1;
    sel_on = 1;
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
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "TESOURO SALVO!", C_ACC);
    else
        panel_line(1, "CAVERNA VENCEU!", C_ACC);
    panel_line(2, "TREASURE HUNT", C_TXT);
    panel_line(3, "SACOS", C_TXT);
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
    int n, k;
    n = 0;
    for (k = 0; k < 3; k++)
        if (ghost_on[k]) n++;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)n;
    inv_y[0] = (unsigned char)turns_no;
    inv_on[1] = (unsigned char)(turns_no ? 1 : 0);
    inv_x[1] = (unsigned char)trail_no;
    inv_y[1] = (unsigned char)(peeks_no & 1);
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)bags_left();
    inv_y[2] = (unsigned char)cursor_y;
    inv_on[3] = 0; inv_on[4] = 0;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = turns_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)cursor_y;
    pat[8] = (unsigned char)n;
    pat[9] = (unsigned char)trail_no;
    pat[13] = (unsigned char)(time_left / 30);
    pat[14] = (unsigned char)bags_left();
    money_no = turns_no;
    people_no = year_no;
    mines_no = matches_no + 1;
    ore_no = trail_no;
    prod_no = pat[11];
    sat_no = done_no;
    ore_price = time_left / 30;
    mine_price = cursor_x;
    left_no = trail_no;
    right_no = turns_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)cursor_x;
    inv_y[5] = (unsigned char)cursor_y;
    stun_no[0] = act_cool > 255
        ? 255 : (unsigned char)act_cool;
    sel_x = matches_no;
}
static void place_free(int v)
{
    int i, j, t;
    for (t = 0; t < 200; t++) {
        i = rnd(16); j = rnd(8);
        if (cell_at(i, j) == 0
            && !(i == cursor_x && j == cursor_y)) {
            grid[j * 16 + i] = (unsigned char)v;
            return;
        }
    }
}
static void setup_round(void)
{
    int i, k, rocks;
    pat[11]++;
    year_no++;
    for (i = 0; i < 144; i++) grid[i] = 0;
    cursor_x = 7; cursor_y = 8;
    pcursor_x = cursor_x; pcursor_y = cursor_y;
    grid[8 * 16 + 7] = 3;
    grid[8 * 16 + 8] = 3;
    rocks = 12 + opt_speed * 4;
    for (i = 0; i < rocks; i++) place_free(1);
    for (i = 0; i < 4; i++) place_free(2);
    for (k = 0; k < 3; k++) {
        ghost_on[k] = 0;
        ghost_x[k] = 0; ghost_y[k] = 0;
    }
    for (k = 0; k < mon_no(); k++) {
        int t, i2, j2;
        for (t = 0; t < 200; t++) {
            i2 = rnd(16); j2 = rnd(5);
            if (cell_at(i2, j2) == 0
                && mon_at(i2, j2) < 0) {
                ghost_x[k] = i2;
                ghost_y[k] = j2;
                ghost_on[k] = 1;
                break;
            }
        }
    }
    turns_no = 0;
    facing = 0;
    steps_no = 0;
    ghost_tick = 0;
    time_left = cave_time();
    act_cool = 0;
    sync_pat();
    set_msg("PEGUE OS SACOS");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 6 : 10;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    trail_no = 5;
    matches_no = 0;
    done_no = 0;
    repels_no = 0;
    stars_round = 0;
    lives_no = 3;
    total_pts = 0;
    food_spent = 0;
    sat_no = 0;
    year_no = 0;
    spawn_no = 0;
    cursor_x = 7;
    cursor_y = 8;
    pcursor_x = 7;
    pcursor_y = 8;
    setup_round();
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 20;
    sync_score();
    game_state = 2;
    draw_field();
}
static void lose_life(const char *msg, int ev)
{
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    pat[15] = (unsigned char)ev;
    food_spent++;
    repels_no++;
    draw_board();
    sync_pat();
    sfx_bad();
    last_result = 0;
    phase_no = 2;
    view_left = 45;
    set_msg(msg);
    hud_dirty = 1;
}
static void round_done(void)
{
    total_pts += 300;
    pat[15] = 7;
    sync_pat();
    sync_score();
    sfx_fanfare();
    last_result = 1;
    phase_no = 2;
    view_left = 45;
    stun_no[5] = 3;
    act_cool = 20;
    set_msg("COTA CUMPRIDA!");
    hud_dirty = 1;
}
static void apply_pending(void)
{
    int p;
    p = stun_no[5];
    stun_no[5] = 0;
    if (p == 3) {
        total_pts += lives_no * 100;
        sync_score();
        phase_no = 2;
        view_left = 45;
    }
}
static void deposit(void)
{
    int n;
    n = turns_no;
    if (n <= 0) return;
    turns_no = 0;
    matches_no += n;
    total_pts += n * 100;
    trail_no += n;
    if (trail_no > 9) trail_no = 9;
    pat[15] = 1;
    set_msg("DEPOSITO! +100");
    sfx_ok();
    if (matches_no * 2 >= nsym_no && !pat[2]) {
        pat[2] = 1;
        if (lives_no < 9) lives_no++;
        pat[15] = 5;
        set_msg("METADE! VIDA +1");
        sfx_flag();
    }
    sync_pat();
    sync_score();
    hud_dirty = 1;
    draw_cell(cursor_x, cursor_y);
    if (matches_no >= nsym_no) {
        round_done();
        return;
    }
    if (bags_left() == 0) {
        done_no++;
        phase_no = 2;
        view_left = 45;
        set_msg("CAVERNA LIMPA!");
    }
}
static void try_arrow(void)
{
    int dx, dy, i, j, k, v;
    if (phase_no != 1) return;
    if (trail_no <= 0) {
        set_msg("SEM FLECHAS!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    trail_no--;
    peeks_no++;
    pat[15] = 8;
    dx = 0; dy = 0;
    if (facing == 0) dy = -1;
    if (facing == 1) dx = 1;
    if (facing == 2) dy = 1;
    if (facing == 3) dx = -1;
    i = cursor_x; j = cursor_y;
    for (;;) {
        i += dx; j += dy;
        if (i < 0 || i > 15 || j < 0 || j > 8) break;
        k = mon_at(i, j);
        if (k >= 0) {
            ghost_on[k] = 0;
            total_pts += 50;
            set_msg("MONSTRO! +50");
            sfx_flag();
            draw_cell(i, j);
            break;
        }
        v = cell_at(i, j);
        if (v == 1) {
            grid[j * 16 + i] = 0;
            set_msg("FUNGO ABERTO");
            sfx_ok();
            draw_cell(i, j);
            break;
        }
        if (v == 2) {
            set_msg("FLECHA NO SACO");
            break;
        }
    }
    if (msg_tick <= 0) set_msg("FLECHA PERDIDA");
    sync_pat();
    sync_score();
    hud_dirty = 1;
}
static void try_move(int dx, int dy)
{
    int nx, ny, ox, oy, v;
    if (phase_no != 1) return;
    if (dx == 0 && dy == 0) return;
    if (dy < 0) facing = 0;
    if (dx > 0) facing = 1;
    if (dy > 0) facing = 2;
    if (dx < 0) facing = 3;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    if (nx < 0 || nx > 15 || ny < 0 || ny > 8)
        return;
    v = cell_at(nx, ny);
    if (v == 1) {
        move_cool = 3;
        return;
    }
    if (mon_at(nx, ny) >= 0) {
        lose_life("MONSTRO PEGOU!", 9);
        return;
    }
    ox = cursor_x; oy = cursor_y;
    cursor_x = nx;
    cursor_y = ny;
    /* saco pesa: anda mais devagar */
    move_cool = 3 + turns_no;
    stun_no[1]++;
    steps_no++;
    if (v == 2) {
        if (turns_no < 5) {
            grid[ny * 16 + nx] = 0;
            turns_no++;
            set_msg("SACO NA MOCHILA");
            sfx_ok();
        } else {
            set_msg("MOCHILA CHEIA!");
            sfx_bad();
        }
    }
    draw_cell(ox, oy);
    draw_cell(nx, ny);
    sync_pat();
    hud_dirty = 1;
    if (v == 3) deposit();
}
static void move_monsters(void)
{
    int k, dx, dy, nx, ny, ox, oy;
    for (k = 0; k < 3; k++) {
        if (!ghost_on[k]) continue;
        dx = 0; dy = 0;
        if (cursor_x > ghost_x[k]) dx = 1;
        if (cursor_x < ghost_x[k]) dx = -1;
        if (cursor_y > ghost_y[k]) dy = 1;
        if (cursor_y < ghost_y[k]) dy = -1;
        /* um eixo por vez, o maior */
        if (dx != 0 && dy != 0) {
            int ax, ay;
            ax = cursor_x - ghost_x[k];
            if (ax < 0) ax = -ax;
            ay = cursor_y - ghost_y[k];
            if (ay < 0) ay = -ay;
            if (ax >= ay) dy = 0; else dx = 0;
        }
        nx = ghost_x[k] + dx;
        ny = ghost_y[k] + dy;
        if (cell_at(nx, ny) == 1
            || cell_at(nx, ny) == 3
            || mon_at(nx, ny) >= 0) {
            /* tenta o outro eixo */
            nx = ghost_x[k];
            ny = ghost_y[k];
            if (dx != 0) {
                if (cursor_y > ghost_y[k]) ny++;
                if (cursor_y < ghost_y[k]) ny--;
            } else if (dy != 0) {
                if (cursor_x > ghost_x[k]) nx++;
                if (cursor_x < ghost_x[k]) nx--;
            }
            if (cell_at(nx, ny) == 1
                || cell_at(nx, ny) == 3
                || mon_at(nx, ny) >= 0)
                continue;
        }
        ox = ghost_x[k]; oy = ghost_y[k];
        ghost_x[k] = nx;
        ghost_y[k] = ny;
        draw_cell(ox, oy);
        draw_cell(nx, ny);
        if (nx == cursor_x && ny == cursor_y) {
            lose_life("MONSTRO PEGOU!", 9);
            return;
        }
    }
    sync_pat();
}
static void play_frame(int input)
{
    int fire, dx, dy;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (stun_no[5] && act_cool == 0)
            apply_pending();
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            if (matches_no >= nsym_no) {
                finish_game(1);
                return;
            }
            if (lives_no <= 0) {
                finish_game(0);
                return;
            }
            setup_round();
            last_result = 0;
            phase_no = 0;
            view_left = 10;
            draw_field();
            hud_dirty = 1;
        }
    } else {
        if (move_cool > 0) move_cool--;
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev)
            try_arrow();
        fire_prev = fire;
        if (phase_no == 1 && move_cool == 0) {
            dx = 0; dy = 0;
            if (input & MOVE_LEFT) dx = -1;
            if (input & MOVE_RIGHT) dx = 1;
            if (input & MOVE_UP) dy = -1;
            if (input & MOVE_DOWN) dy = 1;
            if (dx != 0 && dy != 0) dy = 0;
            try_move(dx, dy);
        }
        if (phase_no == 1) {
            ghost_tick++;
            if (ghost_tick >= mon_period()) {
                ghost_tick = 0;
                move_monsters();
            }
        }
        if (phase_no == 1) {
            if (time_left > 0) time_left--;
            if (time_left % 30 == 0) {
                sync_pat();
                hud_dirty = 1;
            }
            if (time_left == 0)
                lose_life("TEMPO ESGOTADO!", 9);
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
    buf[0] = 0; scat(buf, "B COTA ");
    scat(buf, opt_lives ? "6" : "10");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "TREASURE", C_ACC);
    panel_line(1, "HUNT", C_TXT);
    panel_line(2, "SACOS NA", C_ACC);
    panel_line(3, "CAVERNA", C_TXT);
    panel_line(4, "M FLECHA", C_ACC);
    panel_line(5, "H AJUDA", C_TXT);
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
    panel_line(1, "PEGUE SACOS", C_TXT);
    panel_line(2, "ATE 5 NA", C_ACC);
    panel_line(3, "MOCHILA", C_TXT);
    panel_line(4, "DEPOSITE NA", C_ACC);
    panel_line(5, "ENTRADA EMBAIXO", C_TXT);
    panel_line(6, "A/Z/O/P ANDA", C_ACC);
    panel_line(7, "M FLECHA NO OLHAR", C_TXT);
    panel_line(8, "MONSTRO MATA", C_ACC);
    panel_line(9, "SACO PESA", C_TXT);
    panel_line(10, "Q INERTE", C_ACC);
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
    round_no = 26501;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 7; cursor_y = 8;
    pcursor_x = 7; pcursor_y = 8;
    lives_no = 3; nsym_no = 6;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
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
