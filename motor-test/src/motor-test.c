/* MOTOR TEST ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Farmer and the Sea nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: Motor Test, de
 * Thomas Ballantyne, type-in
 * ZX81 de educacao (8K) na
 * revista ZX Computing,
 * fevereiro/marco de 1983,
 * pp. 74-77; a descricao da
 * edicao diz que o programa
 * ensina principios basicos
 * de eletricidade. Descartado
 * Knight Flight da mesma
 * revista (abril/maio 1983):
 * o corpo da edicao prova
 * que e ZX Spectrum 16K.
 * Slug motor-test livre no
 * catalogo, repo e todas
 * sequencias (com/sem hifen,
 * titulo e fonte revista+
 * edicao+pagina conferidos).
 * Pasta reservada
 * the-farmer-and-the-sea/
 * renomeada apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo e da
 * descricao publica, com
 * adaptacoes declaradas: o
 * programa educativo vira
 * bancada de testes - manter
 * o RPM do motor na faixa
 * alvo ajustando tensao
 * (O/P) e campo (A/Z), com
 * carga que muda sozinha,
 * corrente que esquenta e
 * queima, chave liga/desliga
 * (M/fogo), progresso,
 * relogio, niveis, vidas e
 * cota 6/10 motores (B).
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
 * Sequencia 282, ZX 81. Modo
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
/* Motor Test: bancada de
 * testes eletricos. Cada
 * motor tem faixa alvo de
 * rotacao (RPM x10 na tela
 * como numero 30..90), carga
 * no eixo que muda sozinha e
 * limite de corrente. O/P
 * (ou esq/dir) ajusta a
 * tensao 0..12V de 0,5 em
 * 0,5; A/Z ajusta o campo
 * 0..4 (mais campo: menos
 * RPM e menos corrente);
 * M/fogo liga/desliga a
 * chave. Manter o RPM na
 * faixa enche o progresso;
 * corrente acima do limite
 * esquenta e queima o motor;
 * o relogio do teste corre.
 * grid: 0 vazio, 1 moldura,
 * 2 corpo do motor, 3 pa do
 * ventilador, 4 faixa alvo,
 * 5 barra RPM/progresso,
 * 6 barra de calor, 7 chave,
 * 8 chao, 9 faisca/centro,
 * 10 peso da carga.
 * pat0=motores pat1=tentativa
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=tensao x2 pat7=falta
 * progresso pat8=faltam
 * pat9=rpm pat10=cena
 * pat11=rodadas pat12=vidas
 * perdidas pat13=progresso
 * necessario pat14=faltam
 * pat15=evento 1 motor ok
 * 3 queimou 4 na faixa
 * 5 metade 7 cota 8 tempo
 * inv0 tensao/rpm
 * inv1 carga/calor
 * inv2 progresso/vidas
 * inv3 faltam/cota ok
 * inv4 na faixa/alvo
 * inv5 necessario/progresso
 * matches=motores nsym=cota
 * ore=quadros na faixa
 * ore_price=queimas/tempos
 * sel_x=alvo sel_y=carga
 * weight=calor limit=corrente
 * x10 slot=campo hung=na
 * faixa offset=tensao x2
 * targets_total=progresso
 * necessario targets_left=
 * progresso que falta
 * scroll_interval=largura
 * da faixa round_timer=
 * quadros restantes */
unsigned char grid[200];
static unsigned char prev_grid[200];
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
int slot_item[9];
int offset_no, targets_left, targets_total;
int scroll_timer, scroll_interval, prev_input;
static int volt_no, rpm_no, load_no, field_no;
static int target_no, band_lo, band_hi;
static int heat_no, prog_no, power_no, curr_no;
static int curr_lim, fan_phase, disturb_timer;
static int phys_timer, inband_no;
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
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static unsigned char cell_color(int code)
{
#ifdef SG6
    if (code == 1) return 2;
    if (code == 2) return 1;
    if (code == 3) return 3;
    if (code == 4) return 0;
    if (code == 5) return 1;
    if (code == 6) return 3;
    if (code == 7) return 1;
    if (code == 8) return 2;
    if (code == 9) return 1;
    if (code == 10) return 3;
    return 4;
#elif defined(MONO)
    if (code == 0) return 1;
    return 0;
#else
    if (code == 1) return 1;
    if (code == 2) return 3;
    if (code == 3) return 1;
    if (code == 4) return 0;
    if (code == 5) return 1;
    if (code == 6) return 3;
    if (code == 7) return 0;
    if (code == 8) return 0;
    if (code == 9) return 1;
    if (code == 10) return 3;
    return 2;
#endif
}
static void draw_cell(int col, int row)
{
    int code, x, y;
    code = grid[row * 20 + col];
#ifdef SG6
    x = 2 + col * 3;
    y = 12 + row * 2;
    fillr(x, y, 3, 2, C_BG);
    if (code == 1 || code == 4 || code == 5
        || code == 6 || code == 8) {
        fillr(x, y, 3, 1, cell_color(code));
        if (code == 4 || code == 6)
            fillr(x, y + 1, 3, 1, cell_color(code));
    } else if (code == 2 || code == 10) {
        fillr(x, y, 3, 2, cell_color(code));
    } else if (code == 3 || code == 7) {
        fillr(x + 1, y, 1, 2, cell_color(code));
        fillr(x, y, 3, 1, cell_color(code));
    } else if (code == 9) {
        fillr(x + 1, y, 1, 1, cell_color(code));
    }
#else
    x = 4 + col * 6;
    y = 48 + row * 10;
    fillr(x, y, 6, 10, C_BG);
    if (code == 1) {
        fillr(x, y + 4, 6, 2, cell_color(code));
    } else if (code == 2) {
        fillr(x, y + 1, 6, 8, cell_color(code));
#ifdef MONO
        fillr(x + 2, y + 3, 2, 4, 1);
#else
        fillr(x + 2, y + 3, 2, 4, C_BG);
#endif
    } else if (code == 3) {
        fillr(x + 2, y, 2, 10, cell_color(code));
        fillr(x, y + 4, 6, 2, cell_color(code));
    } else if (code == 4) {
        fillr(x, y + 2, 6, 6, cell_color(code));
    } else if (code == 5) {
        fillr(x, y + 3, 6, 4, cell_color(code));
    } else if (code == 6) {
        fillr(x, y + 2, 6, 6, cell_color(code));
    } else if (code == 7) {
        fillr(x + 2, y, 2, 10, cell_color(code));
        fillr(x, y, 6, 3, cell_color(code));
    } else if (code == 8) {
        fillr(x, y + 6, 6, 4, cell_color(code));
    } else if (code == 9) {
        fillr(x + 2, y + 3, 2, 3, cell_color(code));
        fillr(x, y + 4, 6, 1, cell_color(code));
    } else if (code == 10) {
        fillr(x, y + 1, 6, 8, cell_color(code));
        fillr(x + 2, y, 2, 2, cell_color(code));
    }
#endif
}
static void set_cell(int col, int row, int code)
{
    if (col < 0 || col > 19) return;
    if (row < 0 || row > 9) return;
    grid[row * 20 + col] = (unsigned char)code;
}
static void build_grid(void)
{
    int i, col, row, n;
    for (i = 0; i < 200; i++) grid[i] = 0;
    for (col = 0; col < 20; col++) {
        set_cell(col, 0, 1);
        set_cell(col, 9, 8);
    }
    /* barra de RPM (linha 1) e
     * faixa alvo (linha 2):
     * escala 0..120 em 20 cols */
    n = rpm_no / 6;
    if (n > 20) n = 20;
    for (col = 0; col < n; col++)
        set_cell(col, 1, 5);
    for (col = band_lo / 6; col <= band_hi / 6; col++)
        set_cell(col, 2, 4);
    set_cell(target_no / 6, 2, 9);
    /* corpo do motor cols 1-5,
     * linhas 4-7; eixo col 6 */
    for (row = 4; row <= 7; row++)
        for (col = 1; col <= 5; col++)
            set_cell(col, row, 2);
    set_cell(6, 5, 1);
    set_cell(6, 6, 1);
    /* ventilador cols 7-9,
     * centro (8,5): pas giram */
    set_cell(8, 5, 3);
    if (fan_phase == 0) {
        set_cell(8, 4, 3); set_cell(8, 6, 3);
        set_cell(7, 5, 3); set_cell(9, 5, 3);
    } else if (fan_phase == 1) {
        set_cell(7, 4, 3); set_cell(9, 6, 3);
        set_cell(9, 4, 3); set_cell(7, 6, 3);
    } else if (fan_phase == 2) {
        set_cell(8, 4, 3); set_cell(8, 6, 3);
        set_cell(7, 5, 3); set_cell(9, 5, 3);
    } else {
        set_cell(7, 4, 3); set_cell(9, 6, 3);
        set_cell(9, 4, 3); set_cell(7, 6, 3);
    }
    /* pesos da carga cols 13-15 */
    n = load_no / 2;
    for (i = 0; i < n; i++) {
        row = 7 - i;
        if (row >= 3) {
            set_cell(13, row, 10);
            set_cell(14, row, 10);
            set_cell(15, row, 10);
        }
    }
    /* chave em (18,5) e faisca
     * quando esquenta */
    if (power_no) set_cell(18, 5, 7);
    else set_cell(18, 6, 7);
    set_cell(18, 4, 1);
    set_cell(18, 7, 1);
    if (heat_no > 70) {
        set_cell(3, 3, 9);
        set_cell(5, 3, 9);
    }
    if (boom_left > 0)
        set_cell(boom_x, boom_y, 9);
    /* barra de calor linha 8 */
    n = heat_no / 5;
    if (n > 20) n = 20;
    for (col = 0; col < n; col++)
        set_cell(col, 8, 6);
    /* progresso sobre o chao */
    n = prog_no * 20;
    n = n / targets_total;
    if (n > 20) n = 20;
    for (col = 0; col < n; col++)
        set_cell(col, 9, 4);
}
static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "MOTOR ", matches_no + 1);
    pair(buf, " ALVO ", target_no);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "V", volt_no / 2);
    scat(buf, volt_no & 1 ? ".5" : ".0");
    pair(buf, " A", curr_no / 10);
    scat(buf, ".");
    pair(buf, "", curr_no - (curr_no / 10) * 10);
    pair(buf, " RPM", rpm_no);
    panel_line(2, buf, C_ACC);
    sb_shown = volt_no * 100000 + curr_no * 1000
        + (rpm_no / 6) * 10 + matches_no;
}
static void draw_entities(void)
{
    int i, col, row, key;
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
    key = volt_no * 100000 + curr_no * 1000
        + (rpm_no / 6) * 10 + matches_no;
    if (sb_shown != key)
        draw_info_lines();
}
static void draw_arena(void)
{
    int i, col, row;
#ifdef SG6
    fillr(0, 32, 64, 1, C_TXT);
#else
    fillr(2, 46, 124, 2, C_TXT);
    fillr(2, 148, 124, 2, C_TXT);
#endif
    build_grid();
    for (i = 0; i < 200; i++) {
        col = i;
        row = 0;
        while (col >= 20) { col -= 20; row++; }
        draw_cell(col, row);
        prev_grid[i] = grid[i];
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    draw_info_lines();
    panel_line(11, "O/P VOLT M LIGA", C_TXT);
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
        panel_line(1, "BANCADA OK!", C_ACC);
    else
        panel_line(1, "QUEIMOU TUDO!", C_ACC);
    panel_line(2, "MOTOR TEST", C_TXT);
    panel_line(3, "MOTORES OK", C_TXT);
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
    int faltam;
    cursor_x = volt_no;
    cursor_y = rpm_no;
    px = volt_no;
    py = rpm_no;
    gx = load_no;
    gy = heat_no;
    ex = target_no;
    hp_no = prog_no;
    ammo_no = volt_no;
    spells_no = prog_no;
    peeks_no = inband_no;
    weight_no = heat_no;
    limit_no = curr_no;
    slot_no = field_no;
    sel_no = load_no;
    spar_x = volt_no;
    spar_state = inband_no;
    offset_no = volt_no;
    hung_no = inband_no;
    targets_left = targets_total - prog_no;
    if (targets_left < 0) targets_left = 0;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)volt_no;
    inv_y[0] = (unsigned char)rpm_no;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)load_no;
    inv_y[1] = (unsigned char)heat_no;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)prog_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)inband_no;
    inv_y[4] = (unsigned char)target_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)targets_total;
    inv_y[5] = (unsigned char)prog_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)volt_no;
    pat[7] = (unsigned char)targets_left;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)rpm_no;
    pat[13] = (unsigned char)targets_total;
    pat[14] = (unsigned char)faltam;
    sel_x = target_no;
    sel_y = load_no;
    time_left = round_timer / 30;
}
static void setup_round(void)
{
    pat[11]++;
    year_no++;
    if (opt_speed == 0) {
        scroll_interval = 18;
        targets_total = 60;
        curr_lim = 60;
        disturb_timer = 200;
        round_timer = 30 * 60;
    } else if (opt_speed == 2) {
        scroll_interval = 10;
        targets_total = 100;
        curr_lim = 45;
        disturb_timer = 110;
        round_timer = 30 * 40;
    } else {
        scroll_interval = 14;
        targets_total = 80;
        curr_lim = 52;
        disturb_timer = 150;
        round_timer = 30 * 50;
    }
    target_no = 36 + rnd(49);
    band_lo = target_no - scroll_interval / 2;
    band_hi = target_no + scroll_interval / 2;
    load_no = 2 + rnd(6);
    field_no = 2;
    volt_no = 0;
    rpm_no = 0;
    heat_no = 0;
    prog_no = 0;
    power_no = 1;
    curr_no = 0;
    inband_no = 0;
    fan_phase = 0;
    phys_timer = 0;
    boom_left = 0;
    sb_shown = -1;
    act_cool = 0;
    prev_input = 0;
    sync_pat();
    set_msg("TESTE O MOTOR!");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 6 : 10;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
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
    boom_x = 3; boom_y = 3; boom_left = 40;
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
    total_pts += 100;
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
static void physics(void)
{
    int want, d;
    /* corrente x10: tensao sobre
     * resistencia do motor mais
     * campo; desligado = zero.
     * Passos simples (sccz80). */
    if (power_no) {
        curr_no = volt_no * 15;
        d = 4 + field_no;
        curr_no = curr_no / d;
        curr_no = curr_no + load_no * 2;
    } else {
        curr_no = 0;
    }
    /* RPM de regime: tensao
     * empurra, carga e campo
     * seguram */
    if (power_no) {
        want = volt_no * 5;
        want = want - load_no * 3;
        want = want - field_no * 4;
    } else {
        want = 0;
    }
    if (want < 0) want = 0;
    if (want > 120) want = 120;
    if (rpm_no < want) {
        rpm_no += 2;
        if (rpm_no > want) rpm_no = want;
    } else if (rpm_no > want) {
        rpm_no -= 2;
        if (rpm_no < want) rpm_no = want;
    }
    if (rpm_no > 0) {
        fan_phase++;
        if (fan_phase > 3) fan_phase = 0;
    }
    /* calor: corrente acima do
     * limite esquenta, senao
     * esfria */
    if (curr_no > curr_lim) {
        heat_no += 2;
        if (heat_no > 100) heat_no = 100;
    } else if (heat_no > 0) {
        heat_no--;
    }
    inband_no = 0;
    if (rpm_no >= band_lo && rpm_no <= band_hi
        && power_no) {
        inband_no = 1;
        prog_no += 2;
        ore_no++;
        total_pts += 1;
        pat[15] = 4;
        sync_score();
    } else if (prog_no > 0) {
        prog_no--;
    }
    sync_pat();
    hud_dirty = 1;
    if (heat_no >= 100) {
        lose_life("MOTOR QUEIMOU!", 3);
        return;
    }
    if (prog_no >= targets_total) {
        win_round("MOTOR APROVADO!");
        return;
    }
}
static void play_frame(int input)
{
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (move_cool > 0) move_cool--;
    if (boom_left > 0) boom_left--;
    if (phase_no == 0) {
        prev_input = input;
        fire_prev = input & MOVE_FIRE ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        prev_input = input;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else {
        /* tensao e campo com
         * repeticao suave */
        if (move_cool == 0) {
            if (input & MOVE_RIGHT) {
                if (volt_no < 24) volt_no++;
                move_cool = 4;
                turns_no++;
            } else if (input & MOVE_LEFT) {
                if (volt_no > 0) volt_no--;
                move_cool = 4;
                turns_no++;
            } else if (input & MOVE_UP) {
                if (field_no < 4) field_no++;
                move_cool = 6;
                turns_no++;
            } else if (input & MOVE_DOWN) {
                if (field_no > 0) field_no--;
                move_cool = 6;
                turns_no++;
            }
        }
        /* chave liga/desliga */
        if ((input & MOVE_FIRE) && !fire_prev
            && act_cool == 0) {
            power_no = power_no ? 0 : 1;
            act_cool = 10;
            turns_no++;
            set_msg(power_no ? "LIGADO!" : "DESLIGADO!");
            sfx_flag();
        }
        fire_prev = input & MOVE_FIRE ? 1 : 0;
        prev_input = input;
        /* relogio do teste */
        if (round_timer > 0) round_timer--;
        if (round_timer == 0) {
            lose_life("TEMPO ESGOTADO!", 8);
            draw_entities();
            if (hud_dirty) draw_hud();
            return;
        }
        /* carga muda sozinha */
        disturb_timer--;
        if (disturb_timer <= 0) {
            if (opt_speed == 0) disturb_timer = 200;
            else if (opt_speed == 2) disturb_timer = 110;
            else disturb_timer = 150;
            load_no += rnd(5) - 2;
            if (load_no < 0) load_no = 0;
            if (load_no > 10) load_no = 10;
            set_msg("CARGA MUDOU!");
            sfx_bad();
        }
        phys_timer++;
        if (phys_timer >= 2) {
            phys_timer = 0;
            physics();
            if (phase_no != 1) {
                draw_entities();
                if (hud_dirty) draw_hud();
                return;
            }
        }
        sync_pat();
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
    scat(buf, opt_lives ? "6" : "10");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "MOTOR", C_ACC);
    panel_line(1, "TEST", C_TXT);
    panel_line(2, "TESTE ELETRICO", C_ACC);
    panel_line(3, "RPM NA FAIXA!", C_TXT);
    panel_line(4, "VOLTS E CAMPO", C_ACC);
    panel_line(5, "M LIGA DESLIGA", C_TXT);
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
    panel_line(1, "CADA MOTOR TEM", C_TXT);
    panel_line(2, "FAIXA DE RPM", C_ACC);
    panel_line(3, "O/P MUDA VOLTS", C_TXT);
    panel_line(4, "A/Z MUDA CAMPO", C_ACC);
    panel_line(5, "CARGA MUDA SOLTA", C_TXT);
    panel_line(6, "CORRENTE ALTA", C_ACC);
    panel_line(7, "ESQUENTA QUEIMA", C_TXT);
    panel_line(8, "M DESLIGA ESFRIA", C_ACC);
    panel_line(9, "ENCHA PROGRESSO", C_TXT);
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
    round_no = 28201;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 6;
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
