/* SNAKE TRAP ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Snake and the Cat nao
 * tem edicao ZX81/TS1000
 * distinta confirmada nas
 * buscas: e fabula de Esopo,
 * sem jogo ZX81 localizado.
 * Substituto: Snake Trap, de
 * Pete Cooke, type-in ZX81 em
 * ZX Computing, junho/julho
 * de 1984, p. 129 (indice de
 * type-ins da revista: Snake
 * Trap, Pete Cooke, Jun/Jul'84
 * p.129, jogo ZX81 BASIC; o
 * corpo da edicao confere:
 * chase game, cobra do jogador
 * contra cobra do computador,
 * comida, muros e nivel).
 * Slug snake-trap livre no
 * catalogo, repo e todas
 * sequencias (variantes com/
 * sem hifen, titulo e fonte
 * revista+edicao+pagina
 * conferidos). Pasta reservada
 * cogitado-snake-cat/ renomeada
 * apos confirmar destino livre.
 * Sem ROM/codigo/arte/listagem
 * copiados; mecanica recriada
 * do titulo/descricao publica,
 * adaptacoes declaradas:
 * jardim 20x10 com muro e
 * pedras; O/P A/Z vira a cobra
 * (sem re), M/fogo corre;
 * maca +10 cresce 1, ovo
 * dourado +30 cresce 2; a
 * rival anda sozinha, vira ao
 * bater e tambem come; fecha
 * a armadilha comendo o alvo
 * de macas ou deixando a rival
 * sem saida (+100); bater em
 * muro, pedra, no proprio
 * corpo ou na rival custa
 * vida; tempo acaba e a maior
 * cobra vence a rodada.
 * Nivel A: facil alvo 5/rival
 * 8/90 s, normal 7/11/75,
 * dificil 9/14/60, rival e
 * passo mais rapidos.
 * Cota B: 3 ou 5 armadilhas.
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 354, ZX 81. Modo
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
/* CG6: jardim verde, cobra
 * amarela, rival vermelha,
 * muro azul, maca vermelha */
#define C_BG      0
#define C_FIELD   0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     0
#define C_DOT     1
#define C_EYE     0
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
#define C_SQUEEGEE  0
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
    ld      (hl), 0x00  /* jardim verde CG6 */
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
         * M corre.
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
unsigned char grid[200];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int px, py;
static int gx, gy, ex;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_state, spar_x, spar_timer, spar_target;
static int bee_x, bee_dir, bee_tick;
static int q_entry, q_pic, q_correct, q_off;
static int cur_num;
static int opt_dirty;
static char hud_old[3][20];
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
#ifdef SG6
        text_at(34, msg_buf, C_TXT);
#else
        panel_line(10, msg_buf, C_TXT);
#endif
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
/* Snake Trap: jardim 20x10.
 * grid: 0 vazio, 1 cabeca
 * do jogador, 2 muro, 3 maca,
 * 4 corpo do jogador, 6 cabeca
 * da rival, 7 corpo da rival,
 * 8 pedra, 9 ovo dourado.
 * pat0 armadilhas pat1 macas
 * que faltam pat2 metade
 * pat3 cota pat4 baixo joy
 * pat5 cota ok pat6 jog x
 * pat7 jog y pat8 faltam cota
 * pat9 macas da rodada
 * pat10 cena pat11 tentativas
 * pat12 vidas perdidas
 * pat13 tempo limite (s)
 * pat14 alvo de macas
 * pat15 evento 1 maca 2 ovo
 * 3 rival presa 5 metade
 * 7 cota 8 bateu 9 tempo
 * 11 rival comeu 12 alvo
 * inv0 jogador inv1 rival
 * inv2 vidas/tempo
 * inv3 faltam/cota ok
 * inv4 armadilhas/macas total
 * inv5 nivel/tamanho
 * matches=armadilhas nsym=cota
 * cur_num=tamanho jogador
 * q_correct=tamanho rival
 * slot_no=macas que faltam
 * hung=macas no total
 * sel_x/sel_y=jogador */
static int tgt_total;
static int charge_x, charge_y, charge_left;
static int opt_key_shown;
static int shown_px, shown_py, shown_gx, shown_gy;
static unsigned char psx[44];
static unsigned char psy[44];
static unsigned char csx[30];
static unsigned char csy[30];
static int plen, pdir, pnext, grow_p;
static int clen, cdir, grow_c;
static int food_x, food_y, food_kind, food_seq;
static int step_tick, step_period;
static int foods_round, foods_target;
static int dirty_x[16];
static int dirty_y[16];
static int dirty_n;
static const int dirx[4] = {1, 0, -1, 0};
static const int diry[4] = {0, 1, 0, -1};

static int cell_idx(int x, int y)
{
    int idx;
    idx = y * 20;
    idx = idx + x;
    return idx;
}
static int base_at(int x, int y)
{
    int idx, code;
    idx = cell_idx(x, y);
    code = grid[idx];
    return code;
}
static void base_set(int x, int y, int code)
{
    int idx;
    idx = cell_idx(x, y);
    grid[idx] = (unsigned char)code;
}
static void mark_dirty(int x, int y)
{
    if (dirty_n < 16) {
        dirty_x[dirty_n] = x;
        dirty_y[dirty_n] = y;
        dirty_n++;
    }
}
static int is_ptail(int x, int y)
{
    int tx, ty;
    tx = psx[plen - 1];
    ty = psy[plen - 1];
    if (tx == x) {
        if (ty == y)
            return 1;
    }
    return 0;
}
static int is_ctail(int x, int y)
{
    int tx, ty;
    tx = csx[clen - 1];
    ty = csy[clen - 1];
    if (tx == x) {
        if (ty == y)
            return 1;
    }
    return 0;
}
/* bloqueado para quem se move;
 * a ponta da cauda que vai
 * sair nao bloqueia */
static int blocked_at(int x, int y, int who)
{
    int code;
    if (x < 0) return 1;
    if (x > 19) return 1;
    if (y < 0) return 1;
    if (y > 9) return 1;
    code = base_at(x, y);
    if (code == 2) return 1;
    if (code == 8) return 1;
    if (code == 1) return 1;
    if (code == 6) return 1;
    if (code == 4) {
        if (who == 0) {
            if (grow_p == 0) {
                if (is_ptail(x, y))
                    return 0;
            }
        }
        return 1;
    }
    if (code == 7) {
        if (who == 1) {
            if (grow_c == 0) {
                if (is_ctail(x, y))
                    return 0;
            }
        }
        return 1;
    }
    return 0;
}

#ifdef SG6
static const unsigned char cell_colors[11] = {
    4, 0, 2, 1, 0, 1, 3, 3, 2, 1, 3
};
#elif defined(MONO)
static const unsigned char cell_colors[11] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
#else
static const unsigned char cell_colors[11] = {
    0, 1, 2, 3, 1, 1, 3, 3, 2, 1, 3
};
#endif
static unsigned char cell_color(int code)
{
    unsigned char c;
    c = cell_colors[code];
    return c;
}
static void draw_cell(int col, int row, int code)
{
    int x, y;
#ifdef SG6
    x = 2 + col * 3;
    y = 11 + row;
    fillr(x, y, 3, 1, C_BG);
    if (code == 4 || code == 7)
        fillr(x + 1, y, 1, 1, cell_color(code));
    else if (code != 0)
        fillr(x, y, 3, 1, cell_color(code));
#else
    x = 4 + col * 6;
    y = 48 + row * 8;
    fillr(x, y, 6, 8, C_BG);
    if (code == 1 || code == 6) {
        /* cabeca com olho */
        fillr(x, y + 1, 6, 6, cell_color(code));
        fillr(x + 1, y, 4, 1, cell_color(code));
        fillr(x + 1, y + 7, 4, 1, cell_color(code));
#ifdef MONO
        fillr(x + 2, y + 2, 2, 2, 1);
#else
        fillr(x + 2, y + 2, 2, 2, C_BG);
#endif
    } else if (code == 4 || code == 7) {
        /* corpo com faixa */
        fillr(x + 1, y + 1, 4, 6, cell_color(code));
#ifdef MONO
        fillr(x + 1, y + 3, 4, 2, 1);
#else
        if (code == 4)
            fillr(x + 1, y + 3, 4, 2, 3);
        else
            fillr(x + 1, y + 3, 4, 2, 1);
#endif
    } else if (code == 2) {
        /* muro de tijolos */
        fillr(x, y, 6, 8, cell_color(code));
#ifdef MONO
        fillr(x, y + 3, 6, 1, 1);
        fillr(x, y + 7, 6, 1, 1);
#else
        fillr(x, y + 3, 6, 1, C_BG);
        fillr(x, y + 7, 6, 1, C_BG);
#endif
    } else if (code == 3) {
        /* maca com cabinho */
        fillr(x + 1, y + 2, 4, 5, cell_color(code));
        fillr(x + 2, y + 1, 1, 1, cell_color(code));
        fillr(x + 3, y, 2, 1, cell_color(code));
    } else if (code == 8) {
        /* pedra */
        fillr(x, y + 2, 6, 5, cell_color(code));
        fillr(x + 1, y + 1, 4, 1, cell_color(code));
#ifdef MONO
        fillr(x + 2, y + 4, 2, 1, 1);
#else
        fillr(x + 2, y + 4, 2, 1, C_BG);
#endif
    } else if (code == 9) {
        /* ovo dourado */
        fillr(x + 1, y + 1, 4, 6, cell_color(code));
        fillr(x + 2, y, 2, 1, cell_color(code));
        fillr(x + 2, y + 7, 2, 1, cell_color(code));
#ifdef MONO
        fillr(x + 2, y + 3, 2, 2, 1);
#else
        fillr(x + 2, y + 3, 2, 2, 3);
#endif
    }
#endif
}
static int display_code(int x, int y)
{
    return base_at(x, y);
}
static void draw_options(void)
{
    char buf[16];
    int falta;
#ifdef SG6
    rect_el(0, 22, 64, 5, C_BG);
    rect_el(0, 28, 64, 5, C_BG);
#else
    rect(0, 130, 128, 14, C_BG);
    rect(0, 144, 128, 14, C_BG);
#endif
    falta = foods_target - foods_round;
    if (falta < 0) falta = 0;
    buf[0] = 0;
    pair(buf, "FALTA ", falta);
#ifdef SG6
    draw_text_xy(1, 22, buf, C_TXT, 1);
#else
    draw_text_xy(2, 132, buf, C_TXT, 2);
#endif
    buf[0] = 0;
    pair(buf, "TAM ", plen);
#ifdef SG6
    draw_text_xy(33, 22, buf, C_ACC, 1);
#else
    draw_text_xy(66, 132, buf, C_ACC, 2);
#endif
    buf[0] = 0;
    pair(buf, "RIVAL ", clen);
#ifdef SG6
    draw_text_xy(1, 28, buf, C_ACC, 1);
#else
    draw_text_xy(2, 146, buf, C_ACC, 2);
#endif
    buf[0] = 0;
    pair(buf, "COME ", foods_round);
#ifdef SG6
    draw_text_xy(33, 28, buf, C_TXT, 1);
#else
    draw_text_xy(66, 146, buf, C_TXT, 2);
#endif
    opt_dirty = 0;
}
static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    panel_line(1, "ARMADILHA", C_ACC);
    buf[0] = 0;
    pair(buf, "JARD ", year_no);
    pair(buf, " T ", round_timer / 30);
    panel_line(2, buf, C_ACC);
    sb_shown = round_timer / 30 + year_no * 100
        + opt_speed * 10000;
}
static void refresh_cell(int x, int y)
{
    int code, idx;
    if (x < 0) return;
    if (x > 19) return;
    if (y < 0) return;
    if (y > 9) return;
    code = display_code(x, y);
    idx = cell_idx(x, y);
    if (prev_grid[idx] != code) {
        draw_cell(x, y, code);
        prev_grid[idx] = (unsigned char)code;
    }
}
static void draw_entities(void)
{
    int i, key, okey;
    /* desenho incremental: so as
     * celulas marcadas no passo
     * (cabecas, caudas, comida) */
    for (i = 0; i < dirty_n; i++)
        refresh_cell(dirty_x[i], dirty_y[i]);
    dirty_n = 0;
    refresh_cell(food_x, food_y);
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    key = round_timer / 30 + year_no * 100
        + opt_speed * 10000;
    if (sb_shown != key)
        draw_info_lines();
    okey = foods_round * 1000 + plen * 10 + clen;
    if (okey != opt_key_shown)
        opt_dirty = 1;
    if (opt_dirty) {
        draw_options();
        opt_key_shown = okey;
    }
}
static void draw_arena(void)
{
    int i, col, row, code;
#ifdef SG6
    fillr(0, 21, 64, 1, C_TXT);
#else
    fillr(2, 46, 124, 2, C_TXT);
    fillr(2, 128, 124, 2, C_TXT);
#endif
    for (i = 0; i < 200; i++) {
        col = i;
        row = 0;
        while (col >= 20) { col -= 20; row++; }
        code = display_code(col, row);
        draw_cell(col, row, code);
        prev_grid[i] = (unsigned char)code;
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    shown_px = px;
    shown_py = py;
    shown_gx = bee_x;
    shown_gy = spar_target;
    dirty_n = 0;
    draw_info_lines();
    draw_options();
    opt_key_shown = foods_round * 1000 + plen * 10 + clen;
#ifdef SG6
    text_at(38, "O/P A/Z M CORRE", C_TXT);
#else
    panel_line(11, "O/P A/Z M CORRE", C_TXT);
#endif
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
    char buf[24];
    last_result = won;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "COTA CUMPRIDA!", C_ACC);
    else
        panel_line(1, "COBRA SOLTA!", C_ACC);
    panel_line(2, "SNAKE TRAP", C_TXT);
    panel_line(3, "ARMADILHAS", C_TXT);
    buf[0] = 0; pair(buf, "", matches_no);
    pair(buf, "/", nsym_no);
    panel_line(4, buf, C_TXT);
    buf[0] = 0; pair(buf, "MACAS ", hung_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0; pair(buf, "PLACAR ", total_pts);
    panel_line(6, buf, C_TXT);
    buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
    panel_line(7, buf, C_ACC);
    panel_line(8, "ENTER VOLTA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void sync_pat(void)
{
    int faltam, falta;
    cursor_x = px;
    cursor_y = py;
    gx = bee_x;
    gy = spar_target;
    ex = spar_x;
    peeks_no = hung_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)px;
    inv_y[0] = (unsigned char)py;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)bee_x;
    inv_y[1] = (unsigned char)spar_target;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)lives_no;
    inv_y[2] = (unsigned char)(round_timer / 30);
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    if (matches_no >= nsym_no)
        inv_y[3] = 1;
    else
        inv_y[3] = 0;
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)matches_no;
    inv_y[4] = (unsigned char)hung_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)opt_speed;
    inv_y[5] = (unsigned char)plen;
    pat[0] = (unsigned char)matches_no;
    falta = foods_target - foods_round;
    if (falta < 0) falta = 0;
    pat[1] = (unsigned char)falta;
    if (matches_no >= nsym_no)
        pat[5] = 1;
    else
        pat[5] = 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)px;
    pat[7] = (unsigned char)py;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)foods_round;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)foods_target;
    sel_x = px;
    sel_y = py;
    time_left = round_timer;
    weight_no = matches_no;
    sel_no = opt_speed;
    slot_no = falta;
    cur_num = plen;
    q_correct = clen;
    charge_x = food_x;
    charge_y = food_y;
    charge_left = food_kind;
}
/* posicoes da comida: lista
 * fixa rodada a cada spawn */
static const unsigned char food_pos[12][2] = {
    {10, 2}, {5, 7}, {14, 7}, {10, 5},
    {3, 2}, {16, 2}, {3, 7}, {16, 7},
    {7, 5}, {12, 3}, {7, 2}, {12, 7}
};
static void stamp_snakes(void)
{
    int i, x, y, code;
    for (i = 0; i < 200; i++) {
        code = grid[i];
        if (code == 1) grid[i] = 0;
        if (code == 4) grid[i] = 0;
        if (code == 6) grid[i] = 0;
        if (code == 7) grid[i] = 0;
    }
    for (i = plen - 1; i >= 1; i--) {
        x = psx[i];
        y = psy[i];
        base_set(x, y, 4);
    }
    base_set(px, py, 1);
    for (i = clen - 1; i >= 1; i--) {
        x = csx[i];
        y = csy[i];
        base_set(x, y, 7);
    }
    base_set(bee_x, spar_target, 6);
}
static void spawn_food(void)
{
    int i, src, x, y, code;
    food_seq++;
    for (i = 0; i < 12; i++) {
        src = food_seq + i;
        while (src > 11) src -= 12;
        x = food_pos[src][0];
        y = food_pos[src][1];
        code = base_at(x, y);
        if (code == 0) {
            food_x = x;
            food_y = y;
            if (food_seq == 4) food_kind = 9;
            else if (food_seq == 8) food_kind = 9;
            else food_kind = 3;
            base_set(x, y, food_kind);
            mark_dirty(x, y);
            return;
        }
    }
    food_x = 10;
    food_y = 5;
    food_kind = 3;
}
static void setup_round(void)
{
    int i, x, y, pat_rock;
    pat[11]++;
    for (i = 0; i < 200; i++)
        grid[i] = 0;
    /* muro em volta do jardim */
    for (x = 0; x < 20; x++) {
        base_set(x, 0, 2);
        base_set(x, 9, 2);
    }
    for (y = 0; y < 10; y++) {
        base_set(0, y, 2);
        base_set(19, y, 2);
    }
    /* pedras: desenho roda por
     * jardim, sem fechar caminho */
    pat_rock = year_no;
    while (pat_rock > 2) pat_rock -= 3;
    if (pat_rock == 1) {
        base_set(6, 2, 8);
        base_set(6, 3, 8);
        base_set(13, 6, 8);
        base_set(13, 7, 8);
        base_set(10, 4, 8);
    } else if (pat_rock == 2) {
        base_set(4, 2, 8);
        base_set(5, 6, 8);
        base_set(14, 3, 8);
        base_set(14, 4, 8);
        base_set(9, 7, 8);
    } else {
        base_set(7, 3, 8);
        base_set(12, 6, 8);
        base_set(7, 6, 8);
        base_set(12, 3, 8);
        base_set(10, 5, 8);
    }
    if (opt_speed == 0) {
        foods_target = 5;
        clen = 8;
        round_timer = 2700;
        step_period = 10;
    } else if (opt_speed == 2) {
        foods_target = 9;
        clen = 14;
        round_timer = 1800;
        step_period = 6;
    } else {
        foods_target = 7;
        clen = 11;
        round_timer = 2250;
        step_period = 8;
    }
    limit_no = round_timer / 30;
    tgt_total = foods_target;
    /* jogador a esquerda, indo
     * para a direita */
    plen = 4;
    pdir = 0;
    pnext = 0;
    grow_p = 0;
    px = 4;
    py = 5;
    for (i = 0; i < plen; i++) {
        psx[i] = (unsigned char)(px - i);
        psy[i] = (unsigned char)py;
    }
    /* rival a direita, indo para
     * a esquerda, corpo atras */
    cdir = 2;
    grow_c = 0;
    bee_x = 15;
    spar_target = 4;
    for (i = 0; i < clen; i++) {
        x = bee_x + i;
        if (x > 18) x = 18;
        csx[i] = (unsigned char)x;
        csy[i] = (unsigned char)spar_target;
    }
    /* corpo inicial da rival pode
     * dobrar na ponta: refaz em
     * fileira dupla simples */
    for (i = 0; i < clen; i++) {
        if (i < 4) {
            csx[i] = (unsigned char)(15 + i);
            csy[i] = 4;
        } else {
            csx[i] = (unsigned char)(18 - (i - 4));
            csy[i] = 3;
        }
    }
    spar_x = bee_x;
    spar_state = 0;
    spar_timer = cdir;
    bee_dir = -1;
    bee_tick = 0;
    foods_round = 0;
    food_seq = year_no - 1;
    boom_left = 0;
    step_tick = 0;
    dirty_n = 0;
    sb_shown = -1;
    opt_dirty = 1;
    act_cool = 0;
    stamp_snakes();
    spawn_food();
    sync_pat();
    set_msg("COMA E PRENDA!");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_x = 0;
    sel_y = 0;
    if (opt_lives)
        nsym_no = 3;
    else
        nsym_no = 5;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 1;
    turns_no = 0;
    hung_no = 0;
    weight_no = 0;
    q_off = 0;
    cursor_x = 0;
    cursor_y = 0;
    pcursor_x = 0;
    pcursor_y = 0;
    setup_round();
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 12;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_round_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 30;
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
    ore_no++;
    last_result = 1;
    set_msg(msg);
    sfx_ok();
    if (matches_no * 2 >= nsym_no) {
        if (!pat[2]) {
            pat[2] = 1;
            if (lives_no < 9) lives_no++;
            pat[15] = 5;
            set_msg("METADE! VIDA +1");
            sfx_flag();
        }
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
        end_round_pending(4);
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
        if (p == 4)
            year_no++;
        setup_round();
        phase_no = 0;
        view_left = 12;
        draw_field();
    }
}
static void boom_at(int x, int y, int left)
{
    boom_x = x;
    boom_y = y;
    boom_left = left;
}
/* avanca o corpo nos arrays;
 * quem cresce mantem a cauda */
static void shift_player(int nx, int ny)
{
    int i, tx, ty;
    tx = psx[plen - 1];
    ty = psy[plen - 1];
    mark_dirty(tx, ty);
    mark_dirty(px, py);
    mark_dirty(nx, ny);
    if (grow_p > 0) {
        grow_p--;
        if (plen < 42) plen++;
    }
    for (i = plen - 1; i >= 1; i--) {
        psx[i] = psx[i - 1];
        psy[i] = psy[i - 1];
    }
    px = nx;
    py = ny;
    psx[0] = (unsigned char)px;
    psy[0] = (unsigned char)py;
}
static void shift_cpu(int nx, int ny)
{
    int i, tx, ty;
    tx = csx[clen - 1];
    ty = csy[clen - 1];
    mark_dirty(tx, ty);
    mark_dirty(bee_x, spar_target);
    mark_dirty(nx, ny);
    if (grow_c > 0) {
        grow_c--;
        if (clen < 28) clen++;
    }
    for (i = clen - 1; i >= 1; i--) {
        csx[i] = csx[i - 1];
        csy[i] = csy[i - 1];
    }
    bee_x = nx;
    spar_target = ny;
    spar_x = bee_x;
    csx[0] = (unsigned char)bee_x;
    csy[0] = (unsigned char)spar_target;
}
static int step_player(void)
{
    int nx, ny, code, dx, dy;
    pdir = pnext;
    dx = dirx[pdir];
    dy = diry[pdir];
    nx = px + dx;
    ny = py + dy;
    if (blocked_at(nx, ny, 0)) {
        lose_life("BATEU! VIDA -1", 8);
        return 0;
    }
    code = base_at(nx, ny);
    shift_player(nx, ny);
    turns_no++;
    if (code == 3 || code == 9) {
        foods_round++;
        hung_no++;
        if (code == 9) {
            total_pts += 30;
            grow_p += 2;
            pat[15] = 2;
            set_msg("OVO DOURADO +30");
        } else {
            total_pts += 10;
            grow_p += 1;
            pat[15] = 1;
            set_msg("MACA +10");
        }
        sfx_ok();
        sync_score();
        base_set(nx, ny, 0);
        if (foods_round >= foods_target) {
            total_pts += 100;
            total_pts += round_timer / 30;
            pat[15] = 12;
            sync_score();
            stamp_snakes();
            sync_pat();
            win_round("ARMADILHA FECHOU!");
            return 0;
        }
        stamp_snakes();
        spawn_food();
    }
    stamp_snakes();
    sync_pat();
    hud_dirty = 1;
    opt_dirty = 1;
    return 1;
}
static int cpu_try(int d)
{
    int nx, ny, dx, dy;
    dx = dirx[d];
    dy = diry[d];
    nx = bee_x + dx;
    ny = spar_target + dy;
    if (blocked_at(nx, ny, 1))
        return 0;
    return 1;
}
static void step_cpu(void)
{
    int d, left, right, first, second, nx, ny;
    int code, dx, dy, turn;
    left = cdir - 1;
    if (left < 0) left = 3;
    right = cdir + 1;
    if (right > 3) right = 0;
    if (rnd(2) == 0) {
        first = left;
        second = right;
    } else {
        first = right;
        second = left;
    }
    d = -1;
    turn = rnd(8);
    if (turn == 0) {
        if (cpu_try(first)) d = first;
    }
    if (d < 0) {
        if (cpu_try(cdir)) d = cdir;
    }
    if (d < 0) {
        if (cpu_try(first)) d = first;
    }
    if (d < 0) {
        if (cpu_try(second)) d = second;
    }
    if (d < 0) {
        /* rival sem saida: presa */
        total_pts += 100;
        total_pts += round_timer / 30;
        pat[15] = 3;
        sync_score();
        win_round("RIVAL PRESA +100");
        return;
    }
    cdir = d;
    spar_timer = cdir;
    dx = dirx[d];
    dy = diry[d];
    nx = bee_x + dx;
    ny = spar_target + dy;
    code = base_at(nx, ny);
    shift_cpu(nx, ny);
    if (code == 3 || code == 9) {
        grow_c += 1;
        pat[15] = 11;
        set_msg("RIVAL COMEU!");
        sfx_bad();
        base_set(nx, ny, 0);
        stamp_snakes();
        spawn_food();
    }
    stamp_snakes();
    sync_pat();
    opt_dirty = 1;
}
static void play_frame(int input)
{
    int fire, period, rev;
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
        rev = pdir + 2;
        if (rev > 3) rev -= 4;
        if (input & MOVE_LEFT) {
            if (rev != 2) pnext = 2;
        } else if (input & MOVE_RIGHT) {
            if (rev != 0) pnext = 0;
        } else if (input & MOVE_UP) {
            if (rev != 3) pnext = 3;
        } else if (input & MOVE_DOWN) {
            if (rev != 1) pnext = 1;
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        fire_prev = fire;
        period = step_period;
        if (fire) {
            period = step_period / 2;
            if (period < 3) period = 3;
        }
        step_tick++;
        if (step_tick >= period) {
            step_tick = 0;
            if (step_player()) {
                if (phase_no == 1)
                    step_cpu();
            }
        }
        if (phase_no == 1) {
            if (round_timer > 0) round_timer--;
            if (round_timer == 300) {
                set_msg("TEMPO ACABANDO!");
                sfx_bad();
            }
            if (round_timer == 0) {
                if (plen > clen) {
                    total_pts += 100;
                    pat[15] = 9;
                    sync_score();
                    win_round("MAIOR COBRA VENCE!");
                } else {
                    lose_life("TEMPO ESGOTADO!", 9);
                }
            }
            sync_pat();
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
    hud_force = 1;
    clear_screen();
    panel_line(0, "SNAKE TRAP", C_ACC);
    panel_line(1, "COBRA X COBRA", C_TXT);
    panel_line(2, "COMA AS MACAS", C_ACC);
    panel_line(3, "PRENDA A RIVAL", C_TXT);
    panel_line(4, "SEM BATER!", C_ACC);
    panel_line(5, "O/P A/Z M", C_TXT);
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
    panel_line(1, "VIRA O/P A/Z", C_TXT);
    panel_line(2, "M CORRE MAIS", C_ACC);
    panel_line(3, "MACA +10 CRESCE", C_TXT);
    panel_line(4, "OVO +30 CRESCE 2", C_ACC);
    panel_line(5, "ALVO FECHA TRAP", C_TXT);
    panel_line(6, "RIVAL SEM SAIDA", C_ACC);
    panel_line(7, "VALE +100", C_TXT);
    panel_line(8, "BATER CUSTA VIDA", C_ACC);
    panel_line(9, "COTA 3 OU 5", C_TXT);
    panel_line(10, "METADE VIDA +1", C_ACC);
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
    round_no = 3541;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 0; opt_lives = 1;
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
