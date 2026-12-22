/* SPANISH CHECKERS ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Baker and the Rat nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * conto/fabula classica, sem
 * jogo ZX81 localizado.
 * Substituto: Spanish
 * Checkers, type-in ZX81 16K
 * em ZX Computing, dezembro
 * de 1982/janeiro de 1983,
 * p. 106 (Board Games For
 * Your Computer, Spanish and
 * Corner Chequers); corpo da
 * edicao confere: dois jogos
 * de tabuleiro com tela cheia
 * para o ZX81 16K, listagem
 * REM SPANISH CHECKERS.
 * Candidato descartado no
 * corpo da mesma edicao:
 * Snakes Alive In Outer
 * Space e programa Spectrum.
 * Slug spanish-checkers livre
 * no catalogo, repo e todas
 * sequencias (variantes
 * spanish/chequers/checkers
 * conferidas; Corner
 * Checkers ja convertido e
 * outro jogo). Pasta
 * reservada cogitado-baker-
 * rat/ renomeada apos
 * confirmar destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo e das
 * regras classicas das damas
 * espanholas, com adaptacoes
 * declaradas: CPU por nivel
 * (A), cota 2/3 partidas (B),
 * limite de lances por
 * partida com material
 * decidindo (empate e
 * derrota), sem a regra da
 * maioria/qualidade da
 * captura, pontos, 3 vidas,
 * metade da cota da vida
 * extra, bonus 300 da cota e
 * 100 por vida. Q inerte no
 * teclado (baixo do joystick
 * 1). ESPACO pausa
 * (ENTER/R/T), H ajuda. Quem
 * comeca escolhe controle,
 * sem misturar. pt-BR sem
 * acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 377, ZX 81. Modo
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
/* CG6: sala azul, heroi,
 * letra e cartoes amarelos,
 * sombra vermelha, vela verde */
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
/* Damas espanholas 8x8.
 * Homem anda e captura so
 * para a frente na diagonal;
 * captura obrigatoria e
 * encadeada; dama voadora
 * anda e captura a qualquer
 * distancia na diagonal;
 * promocao encerra o lance.
 * Cursor O/P/A/Z, M/fogo
 * seleciona a peca e o
 * destino. CPU por nivel (A):
 * facil sorteia, normal e
 * gulosa, dificil evita dar
 * captura. Limite de lances
 * por partida conforme o
 * nivel; no limite vence
 * quem tem mais material
 * (empate e derrota).
 * Cota 2/3 partidas (B).
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida.
 * pat0=partidas pat1=rodada
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=cursor x pat7=cursor y
 * pat8=faltam pat9=pecas voce
 * pat10=cena pat11=rodadas
 * pat12=derrotas
 * pat13=pecas cpu pat14=faltam
 * pat15=evento 1 partida
 * 3 captura 4 cpu captura
 * 5 metade 6 promocao
 * 7 cota 8 derrota 9 limite
 * inv0 cursor inv1 selecao
 * inv2 pecas/vidas
 * inv3 faltam/cota ok
 * inv4 lances/pecas voce
 * inv5 pecas cpu/vez
 * matches=partidas vencidas
 * nsym=cota ore=capturas
 * ore_price=derrotas
 * sel_no=peca selecionada
 * slot_no=vez 0 voce 1 cpu
 * hung=lances weight=pecas
 * limit=pecas cpu
 * stock0/1 pecas, 2/3 damas,
 * 4 capturas da partida
 * price0 material voce
 * price1 material cpu */
unsigned char board_no[64];
static unsigned char prev_sq[64];
static unsigned char save_board[64];
#define hint_on save_board
static unsigned char mv_from[64];
static unsigned char mv_to[64];
static signed char mv_cap[64];
int mv_n;
int ore_no, ore_price, year_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_timer;
int stock_no[5];
int price_no[5];
int port_no;
static char hud_old[3][24];
static int hud_force;
static int last_cap_val;
static int chain_no;
static int cap_round_no;
static int sb_shown;
static int sb_turn;

static const signed char dir_x[4] = {-1, 1, -1, 1};
static const signed char dir_y[4] = {-1, -1, 1, 1};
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
#define bidx(x, y) ((y) * 8 + (x))
static int getb(int x, int y)
{
    int i, v;
    if (x < 0) return -1;
    if (x > 7) return -1;
    if (y < 0) return -1;
    if (y > 7) return -1;
    i = bidx(x, y);
    v = board_no[i];
    return v;
}
static int is_mine(int v, int side)
{
    if (side == 0) {
        if (v == 1) return 1;
        if (v == 2) return 1;
        return 0;
    }
    if (v == 3) return 1;
    if (v == 4) return 1;
    return 0;
}
static int is_enemy(int v, int side)
{
    if (v <= 0) return 0;
    if (is_mine(v, side)) return 0;
    return 1;
}
static int is_king(int v)
{
    if (v == 2) return 1;
    if (v == 4) return 1;
    return 0;
}
static int piece_val(int v)
{
    if (v == 0) return 0;
    if (is_king(v)) return 3;
    return 1;
}
static void add_move(int from, int to, int cap)
{
    if (mv_n >= 64) return;
    mv_from[mv_n] = (unsigned char)from;
    mv_to[mv_n] = (unsigned char)to;
    mv_cap[mv_n] = (signed char)cap;
    mv_n++;
}
static void gen_pass(int side, int only_from,
                     int pass)
{
    int x, y, d, v, dir, nx, ny, mv2;
    int step, seen, maxstep, king;
    mv_n = 0;
    dir = side == 0 ? -1 : 1;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            if (only_from >= 0) {
                if (bidx(x, y) != only_from)
                    continue;
            }
            v = getb(x, y);
            if (!is_mine(v, side)) continue;
            king = is_king(v);
            if (king) maxstep = 7;
            else if (pass == 0) maxstep = 2;
            else maxstep = 1;
            for (d = 0; d < 4; d++) {
                if (!king) {
                    if (dir_y[d] != dir) continue;
                }
                seen = -1;
                for (step = 1; step <= maxstep;
                     step++) {
                    nx = x + dir_x[d] * step;
                    ny = y + dir_y[d] * step;
                    mv2 = getb(nx, ny);
                    if (mv2 < 0) break;
                    if (pass == 1) {
                        if (mv2 != 0) break;
                        add_move(bidx(x, y),
                                 bidx(nx, ny), -1);
                        continue;
                    }
                    if (seen < 0) {
                        if (mv2 == 0) {
                            if (king) continue;
                            break;
                        }
                        if (is_mine(mv2, side))
                            break;
                        seen = bidx(nx, ny);
                    } else {
                        if (mv2 != 0) break;
                        add_move(bidx(x, y),
                                 bidx(nx, ny), seen);
                        if (!king) break;
                    }
                }
            }
        }
    }
}
static void gen_captures(int side, int only_from)
{
    gen_pass(side, only_from, 0);
}
static void gen_moves(int side, int only_from)
{
    gen_pass(side, only_from, 0);
    if (mv_n > 0) return;
    if (only_from >= 0) {
        if (chain_no >= 0) return;
    }
    gen_pass(side, only_from, 1);
}
static int stat_side(int side, int kind)
{
    int i, v, n;
    n = 0;
    for (i = 0; i < 64; i++) {
        v = board_no[i];
        if (is_mine(v, side)) {
            if (kind == 0) n++;
            else if (kind == 1) {
                if (is_king(v)) n++;
            } else n = n + piece_val(v);
        }
    }
    return n;
}
#define count_pieces(side) stat_side(side, 0)
#define count_kings(side) stat_side(side, 1)
#define material(side) stat_side(side, 2)
static int apply_move(int mi)
{
    int from, to, cap, v, cv, ty, promoted;
    from = mv_from[mi];
    to = mv_to[mi];
    cap = mv_cap[mi];
    v = board_no[from];
    board_no[from] = 0;
    last_cap_val = 0;
    if (cap >= 0) {
        cv = board_no[cap];
        last_cap_val = cv;
        board_no[cap] = 0;
        boom_x = cap;
        boom_y = 0;
        while (boom_x >= 8) {
            boom_x = boom_x - 8;
            boom_y++;
        }
        boom_left = 25;
    }
    promoted = 0;
    ty = to / 8;
    if (v == 1) {
        if (ty == 0) { v = 2; promoted = 1; }
    }
    if (v == 3) {
        if (ty == 7) { v = 4; promoted = 1; }
    }
    board_no[to] = (unsigned char)v;
    return promoted;
}
static void sync_pat(void)
{
    int faltam, pp, cp;
    pp = count_pieces(0);
    cp = count_pieces(1);
    weight_no = pp;
    limit_no = cp;
    stock_no[0] = pp;
    stock_no[1] = cp;
    stock_no[2] = count_kings(0);
    stock_no[3] = count_kings(1);
    stock_no[4] = cap_round_no;
    price_no[0] = material(0);
    price_no[1] = material(1);
    price_no[2] = round_timer;
    price_no[3] = hung_no;
    price_no[4] = sel_no;
    port_no = slot_no;
    { int ii; for (ii = 0; ii < 6; ii++) inv_on[ii] = 1; }
    peeks_no = hung_no;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    if (sel_no >= 0) {
        int sx, sy;
        sx = sel_no;
        sy = 0;
        while (sx >= 8) { sx = sx - 8; sy++; }
        inv_x[1] = (unsigned char)sx;
        inv_y[1] = (unsigned char)sy;
    } else {
        inv_x[1] = 9;
        inv_y[1] = 9;
    }
    inv_x[2] = (unsigned char)pp;
    inv_y[2] = (unsigned char)lives_no;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_x[4] = (unsigned char)hung_no;
    inv_y[4] = (unsigned char)pp;
    inv_x[5] = (unsigned char)cp;
    inv_y[5] = (unsigned char)slot_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)cursor_y;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)pp;
    pat[13] = (unsigned char)cp;
    pat[14] = (unsigned char)faltam;
    sel_x = cursor_x;
    sel_y = cursor_y;
    time_left = round_timer;
}
static void compute_hints(void)
{
    int i, mi, to;
    for (i = 0; i < 64; i++) hint_on[i] = 0;
    if (sel_no >= 0) {
        if (slot_no == 0) {
            gen_moves(0, sel_no);
            for (mi = 0; mi < mv_n; mi++) {
                to = mv_to[mi];
                hint_on[to] = 1;
            }
        }
    }
}
static int sq_state(int x, int y)
{
    int v, code, i;
    v = getb(x, y);
    i = bidx(x, y);
    if ((x + y) % 2 == 0) code = 1;
    else code = 2;
    if (v == 1) code = 3;
    if (v == 3) code = 4;
    if (v == 2) code = 5;
    if (v == 4) code = 6;
    if (hint_on[i]) {
        if (code == 2) code = 7;
    }
    if (boom_left > 0) {
        if (boom_x == x) {
            if (boom_y == y) code = code + 40;
        }
    }
    if (i == sel_no) code = code + 20;
    if (x == cursor_x) {
        if (y == cursor_y) code = code + 10;
    }
    return code;
}
static void frame_rect(int bx, int by, int bw,
                       int bh, int c, int thick)
{
    fillr(bx, by, bw, 1, (unsigned char)c);
    fillr(bx, by + bh - 1, bw, 1, (unsigned char)c);
    fillr(bx, by, 1, bh, (unsigned char)c);
    fillr(bx + bw - 1, by, 1, bh, (unsigned char)c);
    if (thick) {
        fillr(bx + 1, by + 1, bw - 2, 1,
              (unsigned char)c);
        fillr(bx + 1, by + bh - 2, bw - 2, 1,
              (unsigned char)c);
    }
}
static void draw_square(int x, int y, int code)
{
    int base, sqc, pc, dotc, curc, frame;
    int bx, by, bw, bh;
    base = code;
    frame = 0;
    if (base >= 40) base = base - 40;
    if (base >= 30) { base = base - 30; frame = 2; }
    else if (base >= 20) { base = base - 20; frame = 2; }
    else if (base >= 10) { base = base - 10; frame = 1; }
#ifdef SG6
    bx = 8 + x * 6;
    by = 12 + y * 3;
    bw = 6;
    bh = 3;
    sqc = base == 1 ? 1 : 2;
    pc = 0;
    dotc = 1;
    curc = frame == 2 ? 3 : 1;
    fillr(bx, by, bw, bh, (unsigned char)sqc);
    if (base == 3) pc = 3;
    if (base == 5) pc = 3;
    if (base == 4) pc = 0;
    if (base == 6) pc = 0;
    if (pc >= 0) {
        if (base >= 3) {
            if (base <= 6) {
                fillr(bx + 1, by, 4, 2,
                      (unsigned char)pc);
                if (base >= 5)
                    fillr(bx + 2, by + 1, 2, 1,
                          (unsigned char)dotc);
            }
        }
    }
    if (base == 7)
        fillr(bx + 2, by + 1, 2, 1, 3);
    if (code >= 40)
        fillr(bx + 2, by + 1, 2, 1, 1);
    if (frame)
        frame_rect(bx, by, bw, bh, curc, 0);
#else
    bx = 16 + x * 12;
    by = 56 + y * 10;
    bw = 12;
    bh = 10;
#ifdef MONO
    sqc = base == 1 ? 1 : 0;
    fillr(bx, by, bw, bh, (unsigned char)sqc);
    if (base == 3 || base == 5) {
        fillr(bx + 2, by + 1, 8, 8, 1);
        fillr(bx + 4, by + 3, 4, 4, 0);
        if (base == 5)
            fillr(bx + 5, by + 4, 2, 2, 1);
    }
    if (base == 4 || base == 6) {
        fillr(bx + 2, by + 1, 8, 8, 1);
        fillr(bx + 3, by + 2, 6, 6, 0);
        if (base == 6)
            fillr(bx + 5, by + 4, 2, 2, 1);
    }
    if (base == 7)
        fillr(bx + 5, by + 4, 2, 2, 1);
    if (code >= 40)
        fillr(bx + 4, by + 3, 4, 4, 1);
    curc = sqc ? 0 : 1;
    if (frame == 2) curc = sqc ? 0 : 1;
#else
    sqc = base == 1 ? 1 : 0;
    fillr(bx, by, bw, bh, (unsigned char)sqc);
    pc = -1;
    if (base == 3) pc = 3;
    if (base == 5) pc = 3;
    if (base == 4) pc = 2;
    if (base == 6) pc = 2;
    if (pc >= 0) {
        fillr(bx + 2, by + 1, 8, 8,
              (unsigned char)pc);
        fillr(bx + 4, by + 3, 4, 4, 1);
        if (base >= 5)
            fillr(bx + 5, by + 4, 2, 2,
                  (unsigned char)pc);
    }
    if (base == 7)
        fillr(bx + 5, by + 4, 2, 2, 3);
    if (code >= 40)
        fillr(bx + 4, by + 3, 4, 4, 1);
    curc = frame == 2 ? 3 : 1;
    if (frame == 1) {
        if (base == 1) curc = 3;
    }
#endif
    if (frame)
        frame_rect(bx, by, bw, bh, curc,
                   frame == 2);
#endif
}
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "VOCE ", stock_no[0]);
    pair(buf, " CPU ", stock_no[1]);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    if (slot_no == 0) scat(buf, "SUA VEZ");
    else scat(buf, "CPU JOGA");
    pair(buf, " L", round_timer);
    panel_line(2, buf, C_ACC);
    sb_shown = stock_no[0] * 100 + stock_no[1];
    sb_turn = slot_no * 1000 + round_timer;
}
static void draw_entities(void)
{
    int x, y, code, i;
    compute_hints();
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            code = sq_state(x, y);
            i = bidx(x, y);
            if (prev_sq[i] != code) {
                draw_square(x, y, code);
                prev_sq[i] = (unsigned char)code;
            }
        }
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    if (sb_shown != stock_no[0] * 100 + stock_no[1])
        draw_info_lines();
    else if (sb_turn != slot_no * 1000 + round_timer)
        draw_info_lines();
}
static void draw_arena(void)
{
    int x, y, code, i;
#ifdef SG6
    fillr(7, 11, 50, 1, C_TXT);
    fillr(7, 36, 50, 1, C_TXT);
#else
    fillr(14, 54, 100, 2, C_TXT);
    fillr(14, 136, 100, 2, C_TXT);
    fillr(14, 54, 2, 84, C_TXT);
    fillr(112, 54, 2, 84, C_TXT);
#endif
    compute_hints();
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            code = sq_state(x, y);
            i = bidx(x, y);
            draw_square(x, y, code);
            prev_sq[i] = (unsigned char)code;
        }
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    draw_info_lines();
    panel_line(11, "O/P A/Z M LANCE", C_TXT);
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
        panel_line(1, "COTA CUMPRIDA!", C_ACC);
    else
        panel_line(1, "SEM VIDAS!", C_ACC);
    panel_line(2, "SPANISH CHECKERS", C_TXT);
    panel_line(3, "PARTIDAS", C_TXT);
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
static void setup_round(void)
{
    int x, y, i;
    pat[11]++;
    year_no++;
    for (i = 0; i < 64; i++) board_no[i] = 0;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            if ((x + y) % 2 == 1) {
                i = bidx(x, y);
                if (y < 3) board_no[i] = 3;
                if (y > 4) board_no[i] = 1;
            }
        }
    }
    cursor_x = 2;
    cursor_y = 5;
    sel_no = -1;
    chain_no = -1;
    slot_no = 0;
    hung_no = 0;
    cap_round_no = 0;
    if (opt_speed == 0) round_timer = 70;
    else if (opt_speed == 2) round_timer = 50;
    else round_timer = 60;
    spar_timer = 6;
    boom_left = 0;
    sb_shown = -1;
    sb_turn = -1;
    set_msg("SUA VEZ");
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
    nsym_no = opt_lives ? 2 : 3;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    cursor_x = 2;
    cursor_y = 5;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    setup_round();
    last_result = 0;
    fire_prev = 1; move_cool = 0;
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
    total_pts += 500 + round_timer * 5;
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
static int side_has_move(int side)
{
    gen_moves(side, -1);
    if (mv_n > 0) return 1;
    return 0;
}
static void after_ply(int side, int promoted,
                      int landed)
{
    int other;
    hung_no++;
    turns_no++;
    round_timer--;
    other = side == 0 ? 1 : 0;
    if (last_cap_val > 0) {
        if (!promoted) {
            gen_captures(side, landed);
            if (mv_n > 0) {
                chain_no = landed;
                if (side == 0) {
                    sel_no = landed;
                    set_msg("CAPTURE DE NOVO");
                } else {
                    spar_timer = 14;
                    set_msg("CPU CAPTURA");
                }
                sync_pat();
                hud_dirty = 1;
                return;
            }
        }
    }
    chain_no = -1;
    sel_no = -1;
    if (count_pieces(other) == 0) {
        if (side == 0) win_round("PARTIDA SUA!");
        else lose_life("CPU VENCEU!", 8);
        return;
    }
    if (!side_has_move(other)) {
        if (side == 0) win_round("CPU SEM LANCE!");
        else lose_life("SEM LANCE!", 8);
        return;
    }
    if (round_timer <= 0) {
        if (material(0) > material(1))
            win_round("LIMITE: MATERIAL");
        else
            lose_life("LIMITE: DERROTA", 9);
        return;
    }
    slot_no = other;
    if (slot_no == 1) {
        spar_timer = 16;
        set_msg("CPU JOGA");
    } else {
        set_msg("SUA VEZ");
    }
    sync_pat();
    hud_dirty = 1;
}
static int try_select(int idx)
{
    int mi, from;
    gen_moves(0, -1);
    for (mi = 0; mi < mv_n; mi++) {
        from = mv_from[mi];
        if (from == idx) {
            sel_no = idx;
            set_msg("DESTINO?");
            sync_pat();
            hud_dirty = 1;
            return 1;
        }
    }
    return 0;
}
static void player_fire(void)
{
    int idx, v, mi, to, cap, promoted;
    idx = bidx(cursor_x, cursor_y);
    v = board_no[idx];
    if (sel_no < 0) {
        if (!is_mine(v, 0)) {
            set_msg("SUA PECA!");
            sfx_bad();
            hud_dirty = 1;
            return;
        }
        if (try_select(idx)) {
            sfx_ok();
            return;
        }
        set_msg("CAPTURA OBRIGA");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    if (idx == sel_no) {
        if (chain_no < 0) {
            sel_no = -1;
            set_msg("SUA VEZ");
            sync_pat();
            hud_dirty = 1;
        }
        return;
    }
    gen_moves(0, sel_no);
    for (mi = 0; mi < mv_n; mi++) {
        to = mv_to[mi];
        if (to == idx) {
            cap = mv_cap[mi];
            promoted = apply_move(mi);
            if (cap >= 0) {
                ore_no++;
                cap_round_no++;
                pat[15] = 3;
                total_pts += 50;
                if (is_king(last_cap_val))
                    total_pts += 30;
                set_msg("CAPTUROU!");
                sfx_flag();
            } else {
                set_msg("LANCE FEITO");
                sfx_ok();
            }
            if (promoted) {
                pat[15] = 6;
                total_pts += 30;
                set_msg("VIRA DAMA!");
                sfx_fanfare();
            }
            sync_score();
            after_ply(0, promoted, idx);
            return;
        }
    }
    if (chain_no < 0) {
        if (is_mine(v, 0)) {
            if (try_select(idx)) return;
        }
    }
    set_msg("LANCE ILEGAL");
    sfx_bad();
    hud_dirty = 1;
}
static void copy_board(unsigned char *dst,
                       unsigned char *src)
{
    int i, v;
    for (i = 0; i < 64; i++) {
        v = src[i];
        dst[i] = (unsigned char)v;
    }
}
static int cpu_choose(void)
{
    int mi, best, best_score, score, cap, to;
    int v, promoted, only;
    only = chain_no;
    gen_moves(1, only);
    if (mv_n == 0) return -1;
    if (opt_speed == 0) {
        if (chain_no < 0) {
            /* facil: sorteia o lance */
            return rnd(mv_n);
        }
    }
    best = 0;
    best_score = -9999;
    for (mi = 0; mi < mv_n; mi++) {
        copy_board(save_board, board_no);
        cap = mv_cap[mi];
        to = mv_to[mi];
        promoted = apply_move(mi);
        score = material(1) * 10
            - material(0) * 10;
        if (cap >= 0) score = score + 5;
        if (promoted) score = score + 25;
        score = score + to / 8;
        if (opt_speed == 2) {
            gen_captures(0, -1);
            if (mv_n > 0) score = score - 27;
        }
        score = score + rnd(3);
        copy_board(board_no, save_board);
        boom_left = 0;
        if (score > best_score) {
            best_score = score;
            best = mi;
        }
        gen_moves(1, only);
    }
    gen_moves(1, only);
    return best;
}
static void cpu_step(void)
{
    int mi, to, cap, promoted;
    mi = cpu_choose();
    if (mi < 0) {
        win_round("CPU SEM LANCE!");
        return;
    }
    to = mv_to[mi];
    cap = mv_cap[mi];
    promoted = apply_move(mi);
    if (cap >= 0) {
        pat[15] = 4;
        set_msg("CPU CAPTURA");
        sfx_boom();
    } else {
        set_msg("CPU JOGOU");
        sfx_ok();
    }
    if (promoted) {
        pat[15] = 6;
        set_msg("CPU VIRA DAMA");
    }
    after_ply(1, promoted, to);
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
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
        if (slot_no == 1) {
            if (spar_timer > 0) spar_timer--;
            if (spar_timer == 0) cpu_step();
            fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        } else {
            if (move_cool > 0) move_cool--;
            if (move_cool == 0) {
                if (input & MOVE_LEFT) {
                    cursor_x--;
                    if (cursor_x < 0) cursor_x = 7;
                    move_cool = 4;
                    sync_pat();
                } else if (input & MOVE_RIGHT) {
                    cursor_x++;
                    if (cursor_x > 7) cursor_x = 0;
                    move_cool = 4;
                    sync_pat();
                } else if (input & MOVE_UP) {
                    cursor_y--;
                    if (cursor_y < 0) cursor_y = 7;
                    move_cool = 4;
                    sync_pat();
                } else if (input & MOVE_DOWN) {
                    cursor_y++;
                    if (cursor_y > 7) cursor_y = 0;
                    move_cool = 4;
                    sync_pat();
                }
            }
            fire = (input & MOVE_FIRE) ? 1 : 0;
            if (phase_no == 1) {
                if (fire) {
                    if (!fire_prev) player_fire();
                }
            }
            fire_prev = fire;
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
    scat(buf, opt_lives ? "2" : "3");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "SPANISH", C_ACC);
    panel_line(1, "CHECKERS", C_TXT);
    panel_line(2, "DAMAS ESPANHA", C_ACC);
    panel_line(3, "CAPTURA OBRIGA", C_TXT);
    panel_line(4, "DAMA VOA LONGE", C_ACC);
    panel_line(5, "M SELECIONA", C_TXT);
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
    panel_line(1, "HOMEM SO FRENTE", C_TXT);
    panel_line(2, "CAPTURA OBRIGA", C_ACC);
    panel_line(3, "E ENCADEIA", C_TXT);
    panel_line(4, "DAMA VOA NA", C_ACC);
    panel_line(5, "DIAGONAL TODA", C_TXT);
    panel_line(6, "CURSOR E M", C_ACC);
    panel_line(7, "PECA E DESTINO", C_TXT);
    panel_line(8, "LIMITE DE LANCES", C_ACC);
    panel_line(9, "MATERIAL DECIDE", C_TXT);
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
    round_no = 3773;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 2;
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
