/* CATCH A STAR ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Soldier and His Horse
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado com esse
 * titulo. Substituto:
 * Catch a Star, de Jan van
 * den Broeck, type-in ZX81
 * em ZX Computing, agosto/
 * setembro de 1983, p. 26
 * (indice de type-ins The
 * Type Fantastic conferido:
 * secao ZX80/81, computador
 * 81, genero jogo, BASIC).
 * O slug catch-a-star estava
 * livre no catalogo, no repo
 * e em todas as sequencias
 * (conferido antes de fixar,
 * com/sem hifen e a fonte
 * revista+edicao+pagina).
 * A pasta reservada
 * the-soldier-and-his-horse/
 * foi renomeada para
 * catch-a-star/ apos
 * confirmar que o destino
 * nao existia.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo.
 * Adaptacoes declaradas:
 * cesta na fileira de baixo
 * de uma grade 16x9, move na
 * horizontal; 4 estrelas
 * cadentes caem derivando de
 * lado; estrela que pousa na
 * cesta vale +50 (dourada
 * +150), a que pousa fora
 * se apaga e 3 apagadas
 * custam uma das 3 vidas;
 * M/fogo lanca a rede na
 * coluna e pega a estrela
 * mais baixa dela; o cometa
 * cai em diagonal: se pousa
 * na cesta custa uma vida,
 * mas a rede o desvia (+25);
 * relogio por rodada conforme
 * o nivel (90/60/30 s), tempo
 * esgotado custa uma vida e
 * as estrelas ja pegas
 * ficam; na metade da cota o
 * relogio drena o dobro e as
 * estrelas caem mais depressa.
 * Q inerte no teclado (e o
 * baixo do joystick 1).
 * Cota 10/20 estrelas (B), A
 * nivel, ESPACO pausa
 * (R recomeca, T titulo),
 * H ajuda. Bonus de 300 pela
 * cota, 100 por vida e 2 por
 * segundo restante.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 250, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6
 * (ceu azul, estrelas e rede
 * amarelas, cesta e chao
 * verdes, dourada e cometa
 * vermelhos), RG6 -DMONO
 * (preto sobre branco), SG6
 * -DSG6 (placar em blocos,
 * EMU1000 nao renderiza
 * SG6). BSS<$4000.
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
#define C_FIELD   4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    4
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    3
#define C_FRIGHT  3
#define C_FLY   1
#define C_WASP   3
#define C_BIRD  0
#define C_GOLD    3
#define C_BRANCH  0
#define C_TONGUE  1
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
#define C_FLY   0
#define C_WASP   0
#define C_BIRD  0
#define C_GOLD    0
#define C_BRANCH  0
#define C_TONGUE  0
#else
/* CG6: ceu azul, textos
 * amarelos, chao verde */
#define C_BG      2
#define C_FIELD   2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    0
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    3
#define C_FRIGHT  3
#define C_FLY   1
#define C_WASP   3
#define C_BIRD  0
#define C_GOLD    3
#define C_BRANCH  0
#define C_TONGUE  1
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
        /* teclado: O/P move a cesta,
         * M lanca a rede.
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
static int man_dir;
static int escapes_no, streak_no;
static int round_caught, spawn_no;
static int fly_tick, descend_tick;
static int tongue_left, tongue_col, tongue_top;
static int fly_x[4], fly_y[4], fly_dir[4], fly_type[4];
static int wasp_x, wasp_y, wasp_dir, wasp_vy, wasp_tick;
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

/* grade 16x9: 0 vazio, 1 estrela,
 * 2 cesta, 3 cometa,
 * 4 estrela dourada.
 * Cesta na fileira 8 (chao).
 * pat[0]=estrelas pegas
 * pat[1]=rodada
 * pat[2]=metade da cota
 *   (relogio drena o dobro)
 * pat[3]=cota (10/20)
 * pat[4]=baixo do joystick
 * pat[5]=coluna da cesta
 * pat[6]=fileira da cesta
 * pat[7]=estrelas na tela
 * pat[8]=fugas da rodada
 * pat[9]=pegas na rodada
 * pat[10]=cena visivel
 * pat[11]=rodadas montadas
 * pat[12]=vidas perdidas
 * pat[13]=tempo inicial (s)
 * pat[14]=faltam p a cota
 * pat[15]=ultimo evento
 *   1 estrela 2 dourada 3 cometa
 *   4 fuga 5 metade 7 cota
 *   9 vida perdida
 * cursor_x/y = cesta
 * inv 0..3 = estrelas, inv 4 =
 * cometa, inv 5 = cesta
 * sel_on=cena, sel_x=pegas,
 * sel_y=perdas
 * stun_no[1]=movimentos
 * stun_no[5]=pendente
 *   3 cota cumprida
 * matches=pegas, nsym=cota
 * peeks=redes, turns=mov.
 * done_no=maior sequencia
 * time_left=quadros da rodada
 * phase 0 prepare 1 jogando
 * 2 resultado
 * money=estrelas na tela
 * people=fugas, mines=pegas+1
 * ore=pegas na rodada, prod=
 * fugas, sat=sequencia atual
 * ore_price=tempo inicial
 * mine_price=coluna cesta
 * food_spent=perdas
 * year=rodada */
unsigned char grid[144];
int money_no, people_no, mines_no, ore_no;
int prod_no, sat_no, ore_price, mine_price;
int food_spent, year_no;

static int round_seconds(void)
{
    if (opt_speed == 0) return 90;
    if (opt_speed == 2) return 30;
    return 60;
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
static void draw_hud(void)
{
    char buf[24];
    int secs;
    secs = time_left / 30;
    buf[0] = 0;
    pair(buf, "", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " V", lives_no);
    pair(buf, " ", secs);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void draw_cell(int cx, int cy)
{
    int x, y, idx, v;
    x = GX(cx);
    y = GY(cy);
    idx = cy * 16 + cx;
    v = grid[idx];
    fillr(x, y, GW, GH, C_BG);
    if (cy == 8) {
        /* chao */
#ifdef SG6
        fillr(x, y + 2, GW, 1, C_BRANCH);
#else
        fillr(x, y + 9, GW, 2, C_BRANCH);
#endif
    }
    if (v == 1 || v == 4) {
        /* estrela cadente: cruz */
        unsigned char c;
        c = (v == 4) ? C_GOLD : C_FLY;
#ifdef SG6
        fillr(x + 1, y, 2, 1, c);
        fillr(x, y + 1, GW, 1, c);
        fillr(x + 1, y + 2, 2, 1, c);
#else
        fillr(x + 3, y, 2, 3, c);
        fillr(x, y + 4, 8, 3, c);
        fillr(x + 3, y + 7, 2, 3, c);
        fillr(x + 1, y + 1, 2, 2, c);
        fillr(x + 5, y + 1, 2, 2, c);
#endif
    } else if (v == 3) {
        /* cometa com cauda */
#ifdef SG6
        fillr(x + 2, y + 1, 2, 2, C_WASP);
        fillr(x, y, 2, 1, C_WASP);
#else
        fillr(x + 4, y + 5, 4, 4, C_WASP);
        fillr(x + 2, y + 3, 3, 2, C_WASP);
        fillr(x, y, 3, 2, C_WASP);
        fillr(x + 5, y + 6, 1, 1, C_BG);
#endif
    } else if (v == 2) {
        /* cesta no chao */
#ifdef SG6
        fillr(x, y, GW, 1, C_BIRD);
        fillr(x + 1, y + 1, 2, 1, C_BIRD);
#else
        fillr(x, y + 1, 8, 2, C_BIRD);
        fillr(x + 1, y + 3, 6, 5, C_BIRD);
        fillr(x + 2, y + 4, 1, 3, C_BG);
        fillr(x + 5, y + 4, 1, 3, C_BG);
#endif
    }
}
static void rebuild_grid(void)
{
    int i, idx;
    for (i = 0; i < 144; i++) grid[i] = 0;
    for (i = 0; i < 4; i++) {
        idx = fly_y[i] * 16 + fly_x[i];
        grid[idx] = (unsigned char)(fly_type[i] == 2 ? 4 : 1);
    }
    idx = wasp_y * 16 + wasp_x;
    grid[idx] = 3;
    idx = cursor_y * 16 + cursor_x;
    grid[idx] = 2;
}
static void draw_arena(void)
{
    int i, j;
    rebuild_grid();
    for (j = 0; j < 9; j++)
        for (i = 0; i < 16; i++)
            draw_cell(i, j);
#ifdef SG6
    fillr(0, GY(9), 64, 1, C_TXT);
#else
    fillr(0, GY(9), 128, 2, C_TXT);
#endif
    panel_line(11, "O P M REDE", C_TXT);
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
        panel_line(1, "VOCE VENCEU!", C_ACC);
    else
        panel_line(1, "FIM DO JOGO", C_ACC);
    panel_line(3, "CATCH A STAR", C_TXT);
    panel_line(4, "ESTRELAS PEGAS", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "ESTRELAS ", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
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
static void sync_pat(void)
{
    int faltam, i;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[3] = (unsigned char)nsym_no;
    pat[5] = (unsigned char)cursor_x;
    pat[6] = (unsigned char)cursor_y;
    pat[7] = 4;
    pat[8] = (unsigned char)escapes_no;
    pat[9] = (unsigned char)round_caught;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    if (faltam > 40) faltam = 40;
    pat[14] = (unsigned char)faltam;
    money_no = 4;
    people_no = escapes_no;
    mines_no = matches_no + 1;
    ore_no = round_caught;
    prod_no = escapes_no;
    sat_no = streak_no;
    mine_price = cursor_x;
    for (i = 0; i < 4; i++) {
        inv_on[i] = 1;
        inv_x[i] = (unsigned char)fly_x[i];
        inv_y[i] = (unsigned char)fly_y[i];
    }
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)wasp_x;
    inv_y[4] = (unsigned char)wasp_y;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)cursor_x;
    inv_y[5] = (unsigned char)cursor_y;
    sel_x = matches_no;
}
static void spawn_fly(int i)
{
    spawn_no++;
    fly_x[i] = rnd(16);
    fly_y[i] = rnd(2);
    fly_dir[i] = (i & 1) ? -1 : 1;
    fly_type[i] = 1;
    if (spawn_no % 6 == 0)
        fly_type[i] = 2;
}
static void setup_round(void)
{
    int i;
    static const int sx[4] = {2, 6, 10, 14};
    static const int sy[4] = {0, 2, 4, 6};
    pat[11]++;
    year_no++;
    for (i = 0; i < 4; i++) {
        fly_x[i] = sx[i];
        fly_y[i] = sy[i];
        fly_dir[i] = (i & 1) ? -1 : 1;
        fly_type[i] = 1;
    }
    wasp_x = 0;
    wasp_y = 1;
    wasp_dir = 1;
    wasp_vy = 1;
    cursor_x = 7;
    cursor_y = 8;
    pcursor_x = 7;
    pcursor_y = 8;
    escapes_no = 0;
    round_caught = 0;
    fly_tick = 0;
    descend_tick = 0;
    wasp_tick = 0;
    tongue_left = 0;
    ore_price = round_seconds();
    pat[13] = (unsigned char)ore_price;
    time_left = ore_price * 30;
    rebuild_grid();
    sync_pat();
    set_msg("PEGA AS ESTRELAS!");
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
    nsym_no = opt_lives ? 10 : 20;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    done_no = 0;
    lives_no = 3;
    total_pts = 0;
    food_spent = 0;
    sat_no = 0;
    year_no = 0;
    streak_no = 0;
    spawn_no = 0;
    man_dir = 1;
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
    streak_no = 0;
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
        total_pts += (time_left / 30) * 2;
        sync_score();
        phase_no = 2;
        view_left = 45;
    }
}
static void draw_tongue(void)
{
    int x, y0, y1;
#ifdef SG6
    x = GX(tongue_col) + 1;
    y0 = GY(tongue_top);
    y1 = GY(8);
    fillr(x, y0, 2, y1 - y0 + 1, C_TONGUE);
#else
    x = GX(tongue_col) + 3;
    y0 = GY(tongue_top) + 2;
    y1 = GY(8) + 2;
    fillr(x, y0, 2, y1 - y0, C_TONGUE);
#endif
}
static void erase_tongue(void)
{
    int j;
    rebuild_grid();
    for (j = tongue_top; j <= 8; j++)
        draw_cell(tongue_col, j);
}
static void catch_star(int i)
{
    int metade;
    matches_no++;
    round_caught++;
    streak_no++;
    if (streak_no > done_no) done_no = streak_no;
    if (fly_type[i] == 2) {
        total_pts += 150;
        pat[15] = 2;
        set_msg("DOURADA +150");
    } else {
        total_pts += 50;
        pat[15] = 1;
        set_msg("ESTRELA +50");
    }
    sfx_ok();
    spawn_fly(i);
    rebuild_grid();
    metade = pat[2];
    if (!metade) {
        if (matches_no * 2 >= nsym_no) {
            pat[2] = 1;
            pat[15] = 5;
            set_msg("METADE TEMPO X2");
            sfx_flag();
        }
    }
    sync_pat();
    sync_score();
    hud_dirty = 1;
    if (matches_no >= nsym_no)
        round_done();
}
static void fire_tongue(void)
{
    int i, best, best_y;
    if (act_cool > 0) return;
    if (phase_no != 1) return;
    peeks_no++;
    act_cool = 12;
    tongue_col = cursor_x;
    tongue_left = 6;
    if (wasp_x == cursor_x) {
        /* rede desvia o cometa */
        tongue_top = wasp_y;
        draw_tongue();
        pat[15] = 3;
        total_pts += 25;
        set_msg("COMETA DESVIADO");
        sfx_flag();
        wasp_x = rnd(16);
        wasp_y = 0;
        rebuild_grid();
        sync_pat();
        sync_score();
        hud_dirty = 1;
        return;
    }
    best = -1;
    best_y = -1;
    for (i = 0; i < 4; i++) {
        if (fly_x[i] == cursor_x) {
            if (fly_y[i] > best_y) {
                best_y = fly_y[i];
                best = i;
            }
        }
    }
    if (best < 0) {
        tongue_top = 0;
        draw_tongue();
        streak_no = 0;
        set_msg("REDE VAZIA!");
        sfx_flag();
        sync_pat();
        hud_dirty = 1;
        return;
    }
    tongue_top = best_y;
    draw_tongue();
    catch_star(best);
}
static void move_player(int dx)
{
    int nx;
    if (phase_no != 1) return;
    nx = cursor_x + dx;
    if (nx < 0 || nx > 15) return;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    cursor_x = nx;
    man_dir = dx;
    rebuild_grid();
    draw_cell(pcursor_x, pcursor_y);
    draw_cell(cursor_x, cursor_y);
    turns_no++;
    stun_no[1]++;
    move_cool = 3;
    if (opt_speed == 0) move_cool = 4;
    if (opt_speed == 2) move_cool = 2;
    sync_pat();
    hud_dirty = 1;
}
static int fly_interval(void)
{
    int base, metade;
    base = 30;
    if (opt_speed == 0) base = 40;
    if (opt_speed == 2) base = 22;
    metade = pat[2];
    if (metade) base = base / 2;
    if (base < 4) base = 4;
    return base;
}
static void step_flies(void)
{
    int i, ox[4], oy[4];
    for (i = 0; i < 4; i++) {
        ox[i] = fly_x[i];
        oy[i] = fly_y[i];
        fly_x[i] += fly_dir[i];
        if (fly_x[i] < 0) fly_x[i] = 15;
        if (fly_x[i] > 15) fly_x[i] = 0;
    }
    rebuild_grid();
    for (i = 0; i < 4; i++) {
        draw_cell(ox[i], oy[i]);
        draw_cell(fly_x[i], fly_y[i]);
    }
    sync_pat();
}
static void descend_flies(void)
{
    int i, ox[4], oy[4], apagou;
    apagou = 0;
    for (i = 0; i < 4; i++) {
        ox[i] = fly_x[i];
        oy[i] = fly_y[i];
    }
    for (i = 0; i < 4; i++) {
        if (phase_no != 1) break;
        fly_y[i]++;
        if (fly_y[i] > 7) {
            if (fly_x[i] == cursor_x) {
                catch_star(i);
            } else {
                escapes_no++;
                apagou = 1;
                spawn_fly(i);
            }
        }
    }
    rebuild_grid();
    for (i = 0; i < 4; i++) {
        draw_cell(ox[i], oy[i]);
        draw_cell(fly_x[i], fly_y[i]);
    }
    if (apagou && phase_no == 1) {
        pat[15] = 4;
        streak_no = 0;
        set_msg("ESTRELA APAGOU!");
        sfx_flag();
    }
    sync_pat();
    hud_dirty = 1;
    if (phase_no == 1 && escapes_no >= 3)
        lose_life("3 APAGADAS -1 VIDA", 9);
}
static void step_wasp(void)
{
    int ox, oy;
    ox = wasp_x;
    oy = wasp_y;
    wasp_x += wasp_dir;
    if (wasp_x < 0) wasp_x = 15;
    if (wasp_x > 15) wasp_x = 0;
    wasp_y++;
    if (wasp_y > 7) {
        if (wasp_x == cursor_x) {
            wasp_x = rnd(16);
            wasp_y = 0;
            rebuild_grid();
            draw_cell(ox, oy);
            draw_cell(wasp_x, wasp_y);
            sync_pat();
            lose_life("COMETA NA CESTA!", 9);
            return;
        }
        set_msg("COMETA CAIU");
        wasp_x = rnd(16);
        wasp_y = 0;
    }
    rebuild_grid();
    draw_cell(ox, oy);
    draw_cell(wasp_x, wasp_y);
    sync_pat();
}
static void play_frame(int input)
{
    int fire, dreno, metade, limite;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (tongue_left > 0) {
        tongue_left--;
        if (tongue_left == 0 && phase_no == 1)
            erase_tongue();
    }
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
        if (move_cool == 0) {
            if (input & MOVE_LEFT)
                move_player(-1);
            else if (input & MOVE_RIGHT)
                move_player(1);
        }
        if (phase_no == 1) {
            fire = (input & MOVE_FIRE) ? 1 : 0;
            if (fire && !fire_prev)
                fire_tongue();
            fire_prev = fire;
        }
        if (phase_no == 1) {
            fly_tick++;
            if (fly_tick >= fly_interval()) {
                fly_tick = 0;
                step_flies();
            }
        }
        if (phase_no == 1) {
            wasp_tick++;
            if (wasp_tick >= 16) {
                wasp_tick = 0;
                step_wasp();
            }
            descend_tick++;
            limite = 26;
            if (opt_speed == 0) limite = 34;
            if (opt_speed == 2) limite = 18;
            metade = pat[2];
            if (metade) limite = limite / 2;
            if (limite < 8) limite = 8;
            if (descend_tick >= limite) {
                descend_tick = 0;
                descend_flies();
            }
        }
        if (phase_no == 1) {
            dreno = 1;
            metade = pat[2];
            if (metade) dreno = 2;
            time_left -= dreno;
            if (time_left <= 0) {
                time_left = 0;
                lose_life("TEMPO ESGOTOU!", 9);
            }
            hud_dirty = 1;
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
    scat(buf, opt_lives ? "10" : "20");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "CATCH A STAR", C_ACC);
    panel_line(1, "PEGA A", C_ACC);
    panel_line(2, "ESTRELA", C_TXT);
    panel_line(3, "CESTA E REDE", C_TXT);
    panel_line(4, "NAS CADENTES!", C_ACC);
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
    panel_line(1, "O P MOVE A", C_TXT);
    panel_line(2, "CESTA", C_ACC);
    panel_line(3, "M REDE PEGA", C_TXT);
    panel_line(4, "ESTRELA +50", C_ACC);
    panel_line(5, "DOURADA +150", C_TXT);
    panel_line(6, "COMETA NA CESTA", C_ACC);
    panel_line(7, "-1 VIDA", C_TXT);
    panel_line(8, "3 APAGADAS -1 VIDA", C_ACC);
    panel_line(9, "Q INERTE", C_TXT);
    panel_line(10, "CTRL SEPARADO", C_TXT);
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
    round_no = 25001;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 7; cursor_y = 8;
    pcursor_x = 7; pcursor_y = 8;
    lives_no = 3; nsym_no = 10;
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
