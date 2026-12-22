/* HELICOPTER LANDING ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Mosquito and the Bull
 * nao tem edicao ZX81/TS1000
 * confirmada conhecida: e
 * fabula classica, sem jogo
 * ZX81 localizado.
 * Substituto: Helicopter
 * Landing, type-in ZX81 da
 * secao Program Printout da
 * Sinclair User n. 6,
 * setembro de 1982, p. 30
 * (oito paginas de programas
 * ZX81, pp. 27-34; o corpo da
 * edicao confere a secao e a
 * ordem Flycatcher, Window
 * Cleaner, Odds and Evens,
 * Helicopter Landing,
 * Ammeter and Voltmeter
 * Conversion, Rifle Range,
 * Towns e Space Trawler).
 * Slug helicopter-landing
 * livre no catalogo, repo e
 * todas as sequencias,
 * variantes com e sem hifen;
 * chopper-* sao outros jogos.
 * Pasta reservada
 * cogitado-mosquito-bull/
 * renomeada p/
 * helicopter-landing/ apos
 * confirmar destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada do titulo
 * e da descricao publica,
 * adaptacoes: pousar na pista
 * H entre predios com
 * gravidade, vento e
 * combustivel; O/P guiam,
 * A ou M/fogo dao empuxo,
 * Z freia e desce; nivel (A)
 * facil pista 5/comb 140/sem
 * vento, normal pista 4/
 * comb 110/vento -1..1,
 * dificil pista 3/comb 90/
 * vento +-1 e queda maxima
 * menor. Cota 6/10 pousos
 * (B). 3 vidas, metade da
 * cota da vida extra, bonus
 * 300 da cota e 100 por
 * vida. Q inerte no teclado
 * (baixo do joystick 1).
 * ESPACO pausa (ENTER/R/T),
 * H ajuda. Quem comeca
 * escolhe controle, sem
 * misturar. pt-BR sem
 * acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 314, ZX 81. Modo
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
/* CG6: ceu azul, heli e
 * amarelo, telhado H
 * vermelho, predios verdes */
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
/* letras de bloco 3x3 (placar SG6) */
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
 * row 0..11 nas telas; no jogo, pos e o y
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
         * M freio.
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
/* HELICOPTER LANDING: pouse o
 * helicoptero na pista H,
 * entre os predios, sem bater
 * e sem pouso duro. O/P guiam
 * (velocidade lateral), A ou
 * M/fogo dao empuxo (sobe),
 * Z freia o lado e desce.
 * Gravidade puxa p/ baixo a
 * cada passo; vento empurra
 * de lado; combustivel cai
 * com o tempo e com o empuxo
 * e, sem ele, nao ha empuxo.
 * Pouso bom: os dois esquis
 * na pista, queda e lado
 * dentro do limite do nivel.
 * Nivel (A): facil pista 5,
 * combustivel 140, sem vento,
 * predios ate 2, queda max 2;
 * normal pista 4, comb 110,
 * vento -1..1, predios ate 3,
 * queda max 2; dificil pista
 * 3, comb 90, vento +-1,
 * predios ate 3, queda max 1.
 * Pouso vale 100 + metade do
 * combustivel restante, +50
 * se suave, +25 se sem lado.
 * Cota (B): 6/10 pousos.
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida. Q
 * inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * board_no[0]=pista x
 * [1]=largura [2]=heli x
 * [3]=heli y [4]=vx [5]=vy
 * [6]=combustivel [7]=vento
 * [8]=queda maxima do pouso
 * [9]=quadros por passo
 * [10]=x inicial [11]=predio
 * maximo. card_state[0..19]=
 * altura dos predios.
 * grid 20x12: 0 ceu,
 * 1 predio, 2 pista, 3 chao.
 * pat0 pousos pat1 rodada
 * pat2 metade pat3 cota
 * pat4 baixo joy pat5 cota ok
 * pat6 heli x pat7 rotor
 * pat8 faltam pat9 pista x
 * pat10 cena pat11 rodadas
 * pat12 vidas perdidas
 * pat13 combustivel inicial
 * pat14 faltam
 * pat15 evento 1 pousou
 * 4 empuxo 5 metade 7 cota
 * 8 bateu 9 guiou
 * 10 sem combustivel
 * 11 pouso duro
 * inv0 pista x/largura
 * inv1 heli x/y
 * inv2 vx+2/vy+2
 * inv3 faltam/cota ok
 * inv4 combustivel/vento+1
 * inv5 rodada/combustivel
 * matches=pousos nsym=cota
 * ore=tentativas de pouso
 * ore_price=vidas perdidas
 * weight=combustivel
 * limit=combustivel inicial
 * hung=rodadas slot=largura
 * round_timer=combustivel
 * ncats=largura da pista */
unsigned char grid[240];
int ore_no, ore_price, year_no;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int ncats_no;
int board_no[100];
int card_state[100];
static int prev_target;
static int flash_on;
static char hud_old[3][24];
static int hud_force;
static int heli_vx, heli_vy, pad_x, pad_w;
static int wind_no, land_vy, vy_max;
static int step_frames, step_left;
static int drag_count, wind_count;
static int fire_cool, fuel_out;
static int sb_shown;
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
        panel_line(11, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
#if defined(SG6)
#define K_HELI   3
#define K_PAD    1
#define K_BLD    0
#define K_GND    0
#define K_STAR   1
#define K_WIN    1
#define ARENA_X0 2
#define COLW     3
#define MAP_Y    12
#define ROWH     2
#elif defined(MONO)
#define K_HELI   0
#define K_PAD    0
#define K_BLD    0
#define K_GND    0
#define K_STAR   0
#define K_WIN    1
#define ARENA_X0 4
#define COLW     6
#define MAP_Y    48
#define ROWH     8
#else
#define K_HELI   3
#define K_PAD    1
#define K_BLD    0
#define K_GND    0
#define K_STAR   1
#define K_WIN    1
#define ARENA_X0 4
#define COLW     6
#define MAP_Y    48
#define ROWH     8
#endif
static void set_cell(int x, int y, unsigned char v)
{
    int idx;
    idx = y * 20 + x;
    grid[idx] = v;
}
static int bld_h(int x)
{
    int h;
    h = card_state[x];
    return h;
}
static void draw_cell(int x, int y)
{
    int px, py, h, top;
    px = ARENA_X0 + x * COLW;
    py = MAP_Y + y * ROWH;
    fillr(px, py, COLW, ROWH, C_BG);
    if (y == 11) {
        if (x >= pad_x) {
            if (x < pad_x + pad_w) {
                set_cell(x, y, 2);
#ifdef SG6
                fillr(px, py, COLW, ROWH, K_PAD);
#else
                fillr(px, py, COLW, 3, K_PAD);
                fillr(px, py + 5, COLW, 3, K_PAD);
                fillr(px + 1, py + 3, 1, 2, K_PAD);
                fillr(px + 4, py + 3, 1, 2, K_PAD);
#endif
                return;
            }
        }
        set_cell(x, y, 3);
        fillr(px, py, COLW, ROWH, K_GND);
        return;
    }
    h = bld_h(x);
    top = 11 - h;
    if (h > 0) {
        if (y >= top) {
            set_cell(x, y, 1);
            fillr(px, py, COLW, ROWH, K_BLD);
#ifdef SG6
            fillr(px + 1, py, 1, 1, K_WIN);
#else
            fillr(px + 1, py + 2, 1, 2, K_WIN);
            fillr(px + 4, py + 2, 1, 2, K_WIN);
            fillr(px + 1, py + 5, 1, 2, K_WIN);
            fillr(px + 4, py + 5, 1, 2, K_WIN);
#endif
            return;
        }
    }
    set_cell(x, y, 0);
    if ((x * 7 + y * 13) % 17 == 0) {
#ifdef SG6
        fillr(px + 1, py, 1, 1, K_STAR);
#else
        fillr(px + 2, py + 3, 2, 2, K_STAR);
#endif
    }
}
static void draw_heli_body(void)
{
    int px, py;
    px = ARENA_X0 + cursor_x * COLW;
    py = MAP_Y + cursor_y * ROWH;
#ifdef SG6
    if (flash_on)
        fillr(px, py, COLW * 2, 1, K_HELI);
    else
        fillr(px + 1, py, COLW * 2 - 2, 1, K_HELI);
    fillr(px + 2, py + 1, 3, 1, K_HELI);
#else
    {
        int bx, by;
        if (flash_on)
            fillr(px, py, COLW * 2, 1, K_HELI);
        else {
            bx = px + 2;
            fillr(bx, py, COLW * 2 - 4, 1, K_HELI);
        }
        bx = px + 5;
        by = py + 1;
        fillr(bx, by, 1, 2, K_HELI);
        by = py + 3;
        fillr(px, by, 4, 1, K_HELI);
        bx = px + 3;
        by = py + 2;
        fillr(bx, by, 7, 3, K_HELI);
        bx = px + 8;
        by = py + 3;
        fillr(bx, by, 2, 1, C_BG);
        bx = px + 3;
        by = py + 6;
        fillr(bx, by, 7, 1, K_HELI);
        bx = px + 4;
        by = py + 5;
        fillr(bx, by, 1, 1, K_HELI);
        bx = px + 8;
        fillr(bx, by, 1, 1, K_HELI);
    }
#endif
}
static void draw_heli(void)
{
    draw_cell(pcursor_x, pcursor_y);
    draw_cell(pcursor_x + 1, pcursor_y);
    draw_heli_body();
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
}
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "P", year_no);
    pair(buf, " COMB ", weight_no);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "VENTO ", wind_no);
    pair(buf, " VY ", heli_vy);
    panel_line(10, buf, C_TXT);
    sb_shown = weight_no * 100 + heli_vy * 10 + wind_no + 5;
}
static void draw_arena(void)
{
    int x, y;
    for (x = 0; x < 20; x++)
        for (y = 0; y < 12; y++)
            draw_cell(x, y);
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    draw_heli_body();
    panel_line(2, "POUSE NA PISTA H", C_TXT);
    panel_line(9, "O/P GUIA A SOBE", C_ACC);
    sb_shown = -1;
    draw_info_lines();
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
        panel_line(0, "POUSOS CERTOS", C_ACC);
    else
        panel_line(0, "SEM VIDAS", C_ACC);
    panel_line(1, "HELICOPTER", C_TXT);
    panel_line(2, "LANDING", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(3, buf, C_TXT);
        buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
        panel_line(4, buf, C_TXT);
        buf[0] = 0; pair(buf, "PLACAR ", total_pts);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(6, buf, C_ACC);
    }
    panel_line(7, "ENTER VOLTA", C_ACC);
    panel_line(8, "PREPARADO POR", C_TXT);
    panel_line(9, "MARCELO COELHO", C_TXT);
    panel_line(10, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void sync_pat(void)
{
    int faltam;
    sel_no = pad_x;
    peeks_no = weight_no;
    slot_no = pad_w;
    sel_x = pad_x;
    sel_y = pad_w;
    board_no[0] = pad_x;
    board_no[1] = pad_w;
    board_no[2] = cursor_x;
    board_no[3] = cursor_y;
    board_no[4] = heli_vx;
    board_no[5] = heli_vy;
    board_no[6] = weight_no;
    board_no[7] = wind_no;
    board_no[8] = land_vy;
    board_no[9] = step_frames;
    ncats_no = pad_w;
    round_timer = weight_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)pad_x;
    inv_y[0] = (unsigned char)pad_w;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)cursor_x;
    inv_y[1] = (unsigned char)cursor_y;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)(heli_vx + 2);
    inv_y[2] = (unsigned char)(heli_vy + 2);
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)weight_no;
    inv_y[4] = (unsigned char)(wind_no + 1);
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)year_no;
    inv_y[5] = (unsigned char)weight_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)(flash_on ? 1 : 0);
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)pad_x;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
}
static void setup_round(void)
{
    int i, h, bld_max;
    pat[11]++;
    year_no++;
    hung_no++;
    if (opt_speed == 0) {
        pad_w = 5;
        limit_no = 140;
        wind_no = 0;
        bld_max = 2;
        land_vy = 2;
        vy_max = 2;
        step_frames = 10;
    } else if (opt_speed == 2) {
        pad_w = 3;
        limit_no = 90;
        wind_no = rnd(2) ? 1 : -1;
        bld_max = 3;
        land_vy = 1;
        vy_max = 3;
        step_frames = 6;
    } else {
        pad_w = 4;
        limit_no = 110;
        wind_no = rnd(3) - 1;
        bld_max = 3;
        land_vy = 2;
        vy_max = 3;
        step_frames = 8;
    }
    pad_x = 7 + rnd(8);
    if (pad_x + pad_w > 19)
        pad_x = 19 - pad_w;
    for (i = 0; i < 100; i++) {
        board_no[i] = 0;
        card_state[i] = 0;
    }
    for (i = 0; i < 20; i++) {
        h = rnd(bld_max + 1);
        if (i >= pad_x) {
            if (i < pad_x + pad_w)
                h = 0;
        }
        if (i == pad_x - 1) {
            if (h > 1) h = 1;
        }
        if (i == pad_x + pad_w) {
            if (h > 1) h = 1;
        }
        if (i < 4) {
            if (h > 1) h = 1;
        }
        card_state[i] = h;
    }
    board_no[10] = 1 + rnd(3);
    board_no[11] = bld_max;
    cursor_x = board_no[10];
    cursor_y = 0;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    heli_vx = 0;
    heli_vy = 0;
    weight_no = limit_no;
    time_left = limit_no;
    fuel_out = 0;
    flash_on = 1;
    phase_no = 1;
    view_left = 0;
    act_cool = 0;
    move_cool = 0;
    fire_cool = 0;
    step_left = step_frames;
    drag_count = 0;
    wind_count = 0;
    sb_shown = -1;
    prev_target = pad_x;
    sync_pat();
    set_msg("PREPARE O POUSO");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    for (i = 0; i < 6; i++) {
        inv_on[i] = 0;
        inv_x[i] = 0;
        inv_y[i] = 0;
        stun_no[i] = 0;
    }
    nsym_no = opt_lives ? 6 : 10;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    hung_no = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    prev_target = -1;
    pcursor_x = 0;
    pcursor_y = 0;
    setup_round();
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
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
    ore_no++;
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
        draw_field();
    }
}
static void landed(void)
{
    int pts;
    ore_no++;
    matches_no++;
    done_no = matches_no;
    turns_no++;
    pts = 100 + weight_no / 2;
    if (heli_vy <= 1) pts += 50;
    if (heli_vx == 0) pts += 25;
    total_pts += pts;
    pat[15] = 1;
    set_msg("POUSO PERFEITO!");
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
    hud_dirty = 1;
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
static int cell_is_bld(int x, int y)
{
    int h, top;
    if (y >= 11) return 0;
    h = bld_h(x);
    top = 11 - h;
    if (h > 0) {
        if (y >= top) return 1;
    }
    return 0;
}
static void do_step(void)
{
    int over_pad;
    if (phase_no != 1)
        return;
    if (weight_no > 0) {
        weight_no--;
    } else if (!fuel_out) {
        fuel_out = 1;
        pat[15] = 10;
        set_msg("SEM COMBUSTIVEL!");
        sfx_bad();
    }
    heli_vy++;
    if (heli_vy > vy_max) heli_vy = vy_max;
    drag_count++;
    if (drag_count >= 3) {
        drag_count = 0;
        if (heli_vx > 0) heli_vx--;
        if (heli_vx < 0) heli_vx++;
    }
    wind_count++;
    if (wind_count >= 4) {
        wind_count = 0;
        cursor_x += wind_no;
    }
    cursor_x += heli_vx;
    cursor_y += heli_vy;
    if (cursor_x < 0) {
        cursor_x = 0;
        heli_vx = 0;
    }
    if (cursor_x > 18) {
        cursor_x = 18;
        heli_vx = 0;
    }
    if (cursor_y < 0) {
        cursor_y = 0;
        heli_vy = 0;
    }
    if (cursor_y > 10)
        cursor_y = 10;
    draw_heli();
    sync_pat();
    hud_dirty = 1;
    if (cell_is_bld(cursor_x, cursor_y)) {
        lose_life("BATEU NO PREDIO!", 8);
        return;
    }
    if (cell_is_bld(cursor_x + 1, cursor_y)) {
        lose_life("BATEU NO PREDIO!", 8);
        return;
    }
    if (cursor_y >= 10) {
        over_pad = 0;
        if (cursor_x >= pad_x) {
            if (cursor_x + 1 < pad_x + pad_w)
                over_pad = 1;
        }
        if (!over_pad) {
            lose_life("FORA DA PISTA!", 8);
            return;
        }
        if (heli_vy > land_vy) {
            lose_life("POUSO DURO!", 11);
            return;
        }
        if (heli_vx > 1) {
            lose_life("POUSO DURO!", 11);
            return;
        }
        if (heli_vx < -1) {
            lose_life("POUSO DURO!", 11);
            return;
        }
        landed();
    }
}
static void steer(int d)
{
    int nvx;
    nvx = heli_vx + d;
    if (nvx > 2) nvx = 2;
    if (nvx < -2) nvx = -2;
    if (nvx != heli_vx) {
        heli_vx = nvx;
        if (weight_no > 0) weight_no--;
        pat[15] = 9;
        sync_pat();
        hud_dirty = 1;
    }
}
static void thrust(void)
{
    if (weight_no <= 0)
        return;
    heli_vy = -1;
    weight_no -= 3;
    if (weight_no < 0) weight_no = 0;
    pat[15] = 4;
    sfx_flag();
    sync_pat();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, now_sb, novo_flash;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (phase_no == 2) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else {
        novo_flash = (frame_no % 30) < 15 ? 1 : 0;
        if (novo_flash != flash_on) {
            flash_on = novo_flash;
            draw_heli();
            pat[7] = (unsigned char)flash_on;
        }
        if (move_cool > 0) move_cool--;
        if (fire_cool > 0) fire_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                steer(-1);
                move_cool = 4;
            } else if (input & MOVE_RIGHT) {
                steer(1);
                move_cool = 4;
            } else if (input & MOVE_DOWN) {
                if (heli_vx > 0) heli_vx--;
                if (heli_vx < 0) heli_vx++;
                heli_vy++;
                if (heli_vy > vy_max) heli_vy = vy_max;
                pat[15] = 9;
                move_cool = 4;
                sync_pat();
                hud_dirty = 1;
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (input & MOVE_UP) fire = 1;
        if (fire) {
            if (fire_cool == 0) {
                thrust();
                fire_cool = 6;
            }
        }
        fire_prev = fire;
        step_left--;
        if (step_left <= 0) {
            step_left = step_frames;
            do_step();
        }
        if (phase_no == 1)
            sync_pat();
    }
    now_sb = weight_no * 100 + heli_vy * 10 + wind_no + 5;
    if (now_sb != sb_shown)
        draw_info_lines();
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
    panel_line(0, "HELICOPTER", C_ACC);
    panel_line(1, "LANDING", C_TXT);
    panel_line(2, "POUSE NA PISTA", C_ACC);
    panel_line(3, "SEM BATER", C_TXT);
    panel_line(4, "O/P GUIA", C_ACC);
    panel_line(5, "A OU M SOBE", C_TXT);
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
    panel_line(1, "POUSE NA PISTA H", C_TXT);
    panel_line(2, "O/P GUIA O LADO", C_ACC);
    panel_line(3, "A OU M EMPURRA", C_TXT);
    panel_line(4, "Z FREIA E DESCE", C_ACC);
    panel_line(5, "GRAVIDADE PUXA", C_TXT);
    panel_line(6, "VENTO EMPURRA", C_ACC);
    panel_line(7, "COMBUSTIVEL CAI", C_TXT);
    panel_line(8, "SEM ELE NAO SOBE", C_ACC);
    panel_line(9, "POUSO SUAVE", C_TXT);
    panel_line(10, "PREDIO E CHAO", C_ACC);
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
    round_no = 31401;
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
    set_msg("POUSE NO H!");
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
