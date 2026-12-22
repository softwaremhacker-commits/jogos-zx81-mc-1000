/* DEMOLITION SQUAD ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Crow and the Dog nao tem
 * edicao ZX81/TS1000 distinta
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: Demolition Squad,
 * de Cyrus D Feyz, type-in
 * ZX81 em ZX Computing,
 * agosto/setembro de 1985,
 * p. 28 (indice de type-ins da
 * revista: Demolition Squad,
 * Cyrus D Feyz, Aug/Sep'85
 * p.028, jogo ZX81 BASIC).
 * Distinto de Demolition
 * (Phipps Associates, 1982),
 * ja convertido. Slug
 * demolition-squad livre no
 * catalogo, repo e todas
 * sequencias (variantes com/
 * sem hifen, titulo e fonte
 * revista+edicao+pagina
 * conferidos). Pasta reservada
 * cogitado-crow-dog/ renomeada
 * apos confirmar destino livre.
 * Sem ROM/codigo/arte/listagem
 * copiados; mecanica recriada
 * do titulo/descricao publica,
 * adaptacoes declaradas:
 * equipe de demolicao no
 * canteiro 20x10, pilares
 * rachados sao os alvos;
 * O/P A/Z anda, M/fogo poe
 * a carga no chao, pavio de
 * 3 s e explosao em cruz
 * (raio 2, dificil raio 1)
 * que derruba alvo e parede;
 * ficar na cruz, o tempo
 * acabar ou as cargas
 * acabarem custa vida; o
 * fiscal em patrulha, ao
 * encostar, rouba uma carga
 * e 5 s e sai atordoado. Caixa de TNT da carga
 * extra. Nivel A: facil 4
 * alvos/8 cargas/60 s, normal
 * 6/9/45, dificil 8/10/30.
 * Cota B: 3 ou 5 predios.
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
 * Sequencia 353, ZX 81. Modo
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
/* CG6: fundo azul, demolido
 * amarelo, parede e carga
 * vermelhas, alvo verde */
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
/* Demolition Squad: canteiro
 * 20x10. grid: 0 vazio,
 * 1 demolido (jogador),
 * 2 parede, 3 alvo rachado,
 * 4 entulho, 5 carga,
 * 6 explosao, 7 fiscal,
 * 8 caixa/barreira, 9 TNT,
 * 10 fiscal atordoado.
 * pat0 predios pat1 alvos
 * pat2 metade pat3 cota
 * pat4 baixo joy pat5 cota ok
 * pat6 jogador x pat7 jog y
 * pat8 predios que faltam
 * pat9 cargas pat10 cena
 * pat11 tentativas
 * pat12 vidas perdidas
 * pat13 tempo limite (s)
 * pat14 alvos no predio
 * pat15 evento 1 alvo/predio
 * 2 tnt 3 fiscal na explosao
 * 5 metade 7 cota 8 explosao
 * 9 tempo 11 sem cargas
 * 12 fiscal encostou
 * inv0 jogador inv1 fiscal
 * inv2 vidas/tempo
 * inv3 faltam/cota ok
 * inv4 predios/alvos caidos
 * inv5 nivel/cargas
 * matches=predios nsym=cota
 * cur_num=alvos que faltam
 * slot_no=cargas q_correct=raio
 * hung=alvos caidos no total
 * sel_x/sel_y=jogador */
static unsigned char tgt_x[8];
static unsigned char tgt_y[8];
static unsigned char tgt_on[8];
static int tgt_total;
static int charge_x, charge_y, charge_left;
static int blast_x, blast_y, blast_left;
static int pickup_x, pickup_y, pickup_on;
static int guard_stun;
static int opt_key_shown;
static int shown_px, shown_py, shown_gx, shown_gy;
static int shown_cx, shown_cy, charge_shown;
static int blast_shown;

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
static int target_at(int x, int y)
{
    int i, tx, ty, on;
    for (i = 0; i < 8; i++) {
        on = tgt_on[i];
        if (on) {
            tx = tgt_x[i];
            ty = tgt_y[i];
            if (tx == x) {
                if (ty == y)
                    return i;
            }
        }
    }
    return -1;
}
static int solid_at(int x, int y)
{
    int code;
    if (x < 0) return 1;
    if (x > 19) return 1;
    if (y < 0) return 1;
    if (y > 9) return 1;
    code = base_at(x, y);
    if (code == 2) return 1;
    if (code == 8) return 1;
    if (target_at(x, y) >= 0) return 1;
    return 0;
}

#ifdef SG6
static const unsigned char cell_colors[11] = {
    4, 1, 3, 0, 2, 3, 1, 0, 2, 1, 2
};
#elif defined(MONO)
static const unsigned char cell_colors[11] = {
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
#else
static const unsigned char cell_colors[11] = {
    2, 1, 3, 0, 0, 3, 1, 0, 0, 1, 3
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
    if (code != 0)
        fillr(x, y, 3, 1, cell_color(code));
#else
    x = 4 + col * 6;
    y = 48 + row * 8;
    fillr(x, y, 6, 8, C_BG);
    if (code == 1) {
        /* demolido: capacete e corpo */
        fillr(x + 1, y, 4, 2, cell_color(code));
        fillr(x + 2, y + 2, 2, 3, cell_color(code));
        fillr(x + 1, y + 5, 1, 3, cell_color(code));
        fillr(x + 4, y + 5, 1, 3, cell_color(code));
    } else if (code == 2) {
        /* parede de tijolos */
        fillr(x, y, 6, 8, cell_color(code));
#ifdef MONO
        fillr(x, y + 3, 6, 1, 1);
        fillr(x, y + 7, 6, 1, 1);
#else
        fillr(x, y + 3, 6, 1, C_BG);
        fillr(x, y + 7, 6, 1, C_BG);
#endif
    } else if (code == 3) {
        /* alvo rachado: pilar com X */
        fillr(x + 1, y, 4, 8, cell_color(code));
#ifdef MONO
        fillr(x + 1, y + 3, 4, 2, 1);
        fillr(x + 2, y, 2, 8, 0);
#else
        fillr(x, y + 3, 6, 2, 3);
#endif
    } else if (code == 4) {
        /* entulho baixo */
        fillr(x, y + 6, 6, 2, cell_color(code));
        fillr(x + 1, y + 4, 2, 2, cell_color(code));
        fillr(x + 4, y + 5, 1, 1, cell_color(code));
    } else if (code == 5) {
        /* carga com pavio */
        fillr(x + 1, y + 3, 4, 4, cell_color(code));
        fillr(x + 2, y + 1, 1, 2, cell_color(code));
#ifdef MONO
        fillr(x + 3, y, 2, 1, 0);
#else
        fillr(x + 3, y, 2, 1, 1);
#endif
    } else if (code == 6) {
        fillr(x, y, 6, 8, cell_color(code));
#ifdef MONO
        fillr(x + 2, y + 2, 2, 4, 1);
#else
        fillr(x + 2, y + 2, 2, 4, 3);
#endif
    } else if (code == 7 || code == 10) {
        /* fiscal de colete */
        fillr(x + 2, y, 2, 2, cell_color(code));
        fillr(x + 1, y + 2, 4, 3, cell_color(code));
        fillr(x + 1, y + 5, 1, 3, cell_color(code));
        fillr(x + 4, y + 5, 1, 3, cell_color(code));
    } else if (code == 8) {
        /* barreira */
        fillr(x, y + 2, 6, 3, cell_color(code));
        fillr(x + 1, y + 5, 1, 3, cell_color(code));
        fillr(x + 4, y + 5, 1, 3, cell_color(code));
    } else if (code == 9) {
        /* caixa de TNT */
        fillr(x, y + 2, 6, 5, cell_color(code));
#ifdef MONO
        fillr(x + 1, y + 4, 4, 1, 1);
#else
        fillr(x + 1, y + 4, 4, 1, 3);
#endif
    }
#endif
}
static int display_code(int x, int y)
{
    int d;
    if (x == px) {
        if (y == py)
            return 1;
    }
    if (blast_left > 0) {
        if (y == blast_y) {
            d = x - blast_x;
            if (d < 0) d = 0 - d;
            if (d <= q_correct)
                return 6;
        }
        if (x == blast_x) {
            d = y - blast_y;
            if (d < 0) d = 0 - d;
            if (d <= q_correct)
                return 6;
        }
    }
    if (x == bee_x) {
        if (y == spar_target) {
            if (guard_stun > 0)
                return 10;
            return 7;
        }
    }
    if (charge_left > 0) {
        if (x == charge_x) {
            if (y == charge_y)
                return 5;
        }
    }
    if (pickup_on) {
        if (x == pickup_x) {
            if (y == pickup_y)
                return 9;
        }
    }
    if (target_at(x, y) >= 0)
        return 3;
    return base_at(x, y);
}
static void draw_options(void)
{
    char buf[16];
    int fuse_s;
#ifdef SG6
    rect_el(0, 22, 64, 5, C_BG);
    rect_el(0, 28, 64, 5, C_BG);
#else
    rect(0, 130, 128, 14, C_BG);
    rect(0, 144, 128, 14, C_BG);
#endif
    buf[0] = 0;
    pair(buf, "CARGA ", slot_no);
#ifdef SG6
    draw_text_xy(1, 22, buf, C_TXT, 1);
#else
    draw_text_xy(2, 132, buf, C_TXT, 2);
#endif
    buf[0] = 0;
    pair(buf, "ALVO ", cur_num);
#ifdef SG6
    draw_text_xy(33, 22, buf, C_ACC, 1);
#else
    draw_text_xy(66, 132, buf, C_ACC, 2);
#endif
    buf[0] = 0;
    if (charge_left > 0) {
        fuse_s = charge_left / 30;
        fuse_s = fuse_s + 1;
        pair(buf, "PAVIO ", fuse_s);
    } else {
        scat(buf, "PAVIO -");
    }
#ifdef SG6
    draw_text_xy(1, 28, buf, C_ACC, 1);
#else
    draw_text_xy(2, 146, buf, C_ACC, 2);
#endif
    buf[0] = 0;
    pair(buf, "RAIO ", q_correct);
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
    panel_line(1, "DEMOLIR PREDIO", C_ACC);
    buf[0] = 0;
    pair(buf, "PRED ", year_no);
    pair(buf, " TEMPO ", round_timer / 30);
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
    int key, okey, d;
    /* desenho incremental: so as
     * celulas que podem mudar
     * (jogador, fiscal, carga,
     * explosao, TNT) */
    refresh_cell(shown_px, shown_py);
    refresh_cell(px, py);
    shown_px = px;
    shown_py = py;
    refresh_cell(shown_gx, shown_gy);
    refresh_cell(bee_x, spar_target);
    shown_gx = bee_x;
    shown_gy = spar_target;
    if (charge_left > 0) {
        refresh_cell(charge_x, charge_y);
        shown_cx = charge_x;
        shown_cy = charge_y;
        charge_shown = 1;
    } else if (charge_shown) {
        refresh_cell(shown_cx, shown_cy);
        charge_shown = 0;
    }
    if (blast_left > 0) {
        for (d = 0 - q_correct; d <= q_correct; d++) {
            refresh_cell(blast_x + d, blast_y);
            refresh_cell(blast_x, blast_y + d);
        }
        blast_shown = 1;
    } else if (blast_shown) {
        for (d = 0 - q_correct; d <= q_correct; d++) {
            refresh_cell(blast_x + d, blast_y);
            refresh_cell(blast_x, blast_y + d);
        }
        blast_shown = 0;
    }
    refresh_cell(pickup_x, pickup_y);
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    key = round_timer / 30 + year_no * 100
        + opt_speed * 10000;
    if (sb_shown != key)
        draw_info_lines();
    okey = slot_no * 1000 + cur_num * 100
        + charge_left / 30;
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
    charge_shown = 0;
    blast_shown = 0;
    draw_info_lines();
    draw_options();
    opt_key_shown = slot_no * 1000 + cur_num * 100
        + charge_left / 30;
#ifdef SG6
    text_at(38, "O/P A/Z M CARGA", C_TXT);
#else
    panel_line(11, "O/P A/Z M CARGA", C_TXT);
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
        panel_line(1, "FIM DA OBRA!", C_ACC);
    panel_line(2, "DEMOLITION", C_TXT);
    panel_line(3, "PREDIOS", C_TXT);
    buf[0] = 0; pair(buf, "", matches_no);
    pair(buf, "/", nsym_no);
    panel_line(4, buf, C_TXT);
    buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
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
    int faltam;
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
    inv_y[5] = (unsigned char)slot_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)cur_num;
    if (matches_no >= nsym_no)
        pat[5] = 1;
    else
        pat[5] = 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)px;
    pat[7] = (unsigned char)py;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)slot_no;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)tgt_total;
    sel_x = px;
    sel_y = py;
    time_left = round_timer;
    weight_no = matches_no;
    sel_no = opt_speed;
}
/* posicoes dos alvos: lista
 * fixa rodada pelo predio */
static const unsigned char tgt_pos[8][2] = {
    {4, 2}, {9, 1}, {15, 2}, {17, 6},
    {10, 5}, {4, 7}, {15, 8}, {8, 8}
};
static const unsigned char pickup_pos[4][2] = {
    {1, 1}, {18, 1}, {1, 5}, {18, 8}
};
static void setup_round(void)
{
    int i, x, y, gap1, gap2, rot, src, code;
    pat[11]++;
    for (i = 0; i < 200; i++)
        grid[i] = 0;
    /* paredes com vao que muda
     * a cada predio */
    gap1 = 3 + year_no;
    while (gap1 > 7) gap1 -= 5;
    gap2 = gap1 + 2;
    if (gap2 > 8) gap2 -= 6;
    for (y = 0; y < 10; y++) {
        if (y != gap1) {
            if (y != gap1 + 1)
                base_set(6, y, 2);
        }
        if (y != gap2) {
            if (y != gap2 + 1)
                base_set(13, y, 2);
        }
    }
    base_set(3, 5, 8);
    base_set(11, 2, 8);
    base_set(16, 4, 8);
    if (opt_speed == 0) {
        tgt_total = 4;
        slot_no = 8;
        round_timer = 1800;
        q_correct = 2;
    } else if (opt_speed == 2) {
        tgt_total = 8;
        slot_no = 10;
        round_timer = 900;
        q_correct = 1;
    } else {
        tgt_total = 6;
        slot_no = 9;
        round_timer = 1350;
        q_correct = 2;
    }
    limit_no = round_timer / 30;
    rot = year_no - 1;
    while (rot > 7) rot -= 8;
    for (i = 0; i < 8; i++) {
        if (i < tgt_total) {
            src = i + rot;
            while (src > 7) src -= 8;
            x = tgt_pos[src][0];
            y = tgt_pos[src][1];
            tgt_x[i] = (unsigned char)x;
            tgt_y[i] = (unsigned char)y;
            tgt_on[i] = 1;
            code = base_at(x, y);
            if (code != 0)
                base_set(x, y, 0);
        } else {
            tgt_on[i] = 0;
            tgt_x[i] = 0;
            tgt_y[i] = 0;
        }
    }
    cur_num = tgt_total;
    src = year_no - 1;
    while (src > 3) src -= 4;
    pickup_x = pickup_pos[src][0];
    pickup_y = pickup_pos[src][1];
    pickup_on = 1;
    px = 1;
    py = 8;
    bee_x = 18;
    spar_x = 18;
    spar_target = 0;
    spar_state = 0;
    spar_timer = 1;
    guard_stun = 0;
    bee_dir = -1;
    bee_tick = 0;
    charge_left = 0;
    blast_left = 0;
    boom_left = 0;
    sb_shown = -1;
    opt_dirty = 1;
    act_cool = 0;
    sync_pat();
    set_msg("DEMOLIR ALVOS!");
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
    pat[15] = 1;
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
static int in_blast(int x, int y)
{
    int dx, dy;
    dx = x - charge_x;
    if (dx < 0) dx = 0 - dx;
    dy = y - charge_y;
    if (dy < 0) dy = 0 - dy;
    if (y == charge_y) {
        if (dx <= q_correct)
            return 1;
    }
    if (x == charge_x) {
        if (dy <= q_correct)
            return 1;
    }
    return 0;
}
static void explode(void)
{
    int d, x, y, ti, code, hit, pts;
    blast_x = charge_x;
    blast_y = charge_y;
    blast_left = 24;
    boom_at(charge_x, charge_y, 24);
    hit = 0;
    for (d = 0 - q_correct; d <= q_correct; d++) {
        x = charge_x + d;
        y = charge_y;
        if (x >= 0) {
            if (x < 20) {
                ti = target_at(x, y);
                if (ti >= 0) {
                    tgt_on[ti] = 0;
                    cur_num--;
                    hung_no++;
                    hit++;
                    base_set(x, y, 4);
                }
                code = base_at(x, y);
                if (code == 2)
                    base_set(x, y, 4);
            }
        }
        x = charge_x;
        y = charge_y + d;
        if (y >= 0) {
            if (y < 10) {
                ti = target_at(x, y);
                if (ti >= 0) {
                    tgt_on[ti] = 0;
                    cur_num--;
                    hung_no++;
                    hit++;
                    base_set(x, y, 4);
                }
                code = base_at(x, y);
                if (code == 2)
                    base_set(x, y, 4);
            }
        }
    }
    if (pickup_on) {
        if (in_blast(pickup_x, pickup_y))
            pickup_on = 0;
    }
    charge_left = 0;
    sfx_boom();
    if (hit > 0) {
        pts = hit * 50;
        total_pts += pts;
        pat[15] = 1;
        set_msg("ALVO NO CHAO!");
        sync_score();
    }
    if (in_blast(bee_x, spar_target)) {
        total_pts += 30;
        pat[15] = 3;
        set_msg("FISCAL ATORDOADO!");
        guard_stun = 150;
        bee_x = 18;
        spar_x = 18;
        spar_target = 0;
        sync_score();
    }
    sync_pat();
    hud_dirty = 1;
    opt_dirty = 1;
    if (in_blast(px, py)) {
        lose_life("EXPLOSAO PEGOU!", 8);
        return;
    }
    if (cur_num <= 0) {
        pts = 100 + round_timer / 30;
        total_pts += pts;
        sync_score();
        win_round("PREDIO NO CHAO!");
        return;
    }
    if (slot_no <= 0) {
        lose_life("SEM CARGAS!", 11);
        return;
    }
}
static void place_charge(void)
{
    if (charge_left > 0) {
        set_msg("PAVIO ACESO!");
        return;
    }
    if (slot_no <= 0) {
        set_msg("SEM CARGAS!");
        return;
    }
    slot_no--;
    charge_x = px;
    charge_y = py;
    charge_left = 90;
    turns_no++;
    pat[15] = 2;
    set_msg("CORRA! PAVIO 3S");
    sfx_flag();
    sync_pat();
    hud_dirty = 1;
    opt_dirty = 1;
}
static void guard_step(void)
{
    int period, nx, ny;
    if (guard_stun > 0) {
        guard_stun--;
        return;
    }
    if (opt_speed == 0) period = 36;
    else if (opt_speed == 2) period = 18;
    else period = 26;
    bee_tick++;
    if (bee_tick < period) return;
    bee_tick = 0;
    /* fiscal patrulha na
     * horizontal e muda de
     * fileira ao bater na
     * parede ou na ponta;
     * spar_timer = sentido da
     * fileira (+1/-1) */
    nx = bee_x + bee_dir;
    if (solid_at(nx, spar_target)) {
        bee_dir = 0 - bee_dir;
        ny = spar_target + spar_timer;
        if (ny > 9) {
            ny = 8;
            spar_timer = -1;
        }
        if (ny < 0) {
            ny = 1;
            spar_timer = 1;
        }
        if (!solid_at(bee_x, ny))
            spar_target = ny;
        nx = bee_x + bee_dir;
        if (!solid_at(nx, spar_target))
            bee_x = nx;
    } else {
        bee_x = nx;
    }
    spar_x = bee_x;
    spar_state = guard_stun;
    sync_pat();
}
static int guard_touch(void)
{
    if (guard_stun > 0) return 0;
    if (bee_x == px) {
        if (spar_target == py)
            return 1;
    }
    return 0;
}
static void guard_caught(void)
{
    /* fiscal encostou: rouba
     * uma carga e 5 s, e sai
     * atordoado para a ponta */
    if (slot_no > 0)
        slot_no--;
    if (round_timer > 150)
        round_timer -= 150;
    else
        round_timer = 30;
    pat[15] = 12;
    set_msg("FISCAL ROUBOU!");
    sfx_bad();
    guard_stun = 120;
    bee_x = 18;
    spar_x = 18;
    spar_target = 0;
    sync_pat();
    hud_dirty = 1;
    opt_dirty = 1;
    if (slot_no <= 0) {
        if (charge_left <= 0)
            lose_life("SEM CARGAS!", 11);
    }
}
static void play_frame(int input)
{
    int fire, nx, ny;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (boom_left > 0) boom_left--;
    if (blast_left > 0) blast_left--;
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
            nx = px;
            ny = py;
            if (input & MOVE_LEFT) nx = px - 1;
            else if (input & MOVE_RIGHT) nx = px + 1;
            else if (input & MOVE_UP) ny = py - 1;
            else if (input & MOVE_DOWN) ny = py + 1;
            fire = 0;
            if (nx != px) fire = 1;
            if (ny != py) fire = 1;
            if (fire) {
                if (!solid_at(nx, ny)) {
                    px = nx;
                    py = ny;
                    move_cool = 5;
                    sync_pat();
                    hud_dirty = 1;
                    if (pickup_on) {
                        if (px == pickup_x) {
                            if (py == pickup_y) {
                                pickup_on = 0;
                                slot_no++;
                                total_pts += 20;
                                pat[15] = 2;
                                set_msg("TNT! CARGA +1");
                                sfx_ok();
                                sync_score();
                                sync_pat();
                                opt_dirty = 1;
                            }
                        }
                    }
                } else {
                    move_cool = 3;
                }
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (phase_no == 1 && fire && !fire_prev)
            place_charge();
        fire_prev = fire;
        if (phase_no == 1) {
            if (guard_touch()) {
                guard_caught();
            } else {
                guard_step();
                if (guard_touch())
                    guard_caught();
            }
        }
        if (phase_no == 1) {
            if (charge_left > 0) {
                charge_left--;
                if (charge_left == 30) {
                    set_msg("PAVIO 1S!");
                    sfx_bad();
                }
                if (charge_left == 0)
                    explode();
            }
        }
        if (phase_no == 1) {
            if (round_timer > 0) round_timer--;
            if (round_timer == 300) {
                set_msg("TEMPO ACABANDO!");
                sfx_bad();
            }
            if (round_timer == 0)
                lose_life("TEMPO ESGOTADO!", 9);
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
    panel_line(0, "DEMOLITION", C_ACC);
    panel_line(1, "SQUAD", C_TXT);
    panel_line(2, "DEMOLIR PREDIOS", C_ACC);
    panel_line(3, "ALVOS RACHADOS", C_TXT);
    panel_line(4, "CARGA E CORRA", C_ACC);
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
    panel_line(1, "ANDE O/P A/Z", C_TXT);
    panel_line(2, "M POE A CARGA", C_ACC);
    panel_line(3, "PAVIO DE 3S", C_TXT);
    panel_line(4, "EXPLOSAO EM CRUZ", C_ACC);
    panel_line(5, "SAIA DA CRUZ!", C_TXT);
    panel_line(6, "ALVO RACHADO CAI", C_ACC);
    panel_line(7, "FISCAL ROUBA", C_TXT);
    panel_line(8, "TNT DA CARGA +1", C_ACC);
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
    round_no = 3531;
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
