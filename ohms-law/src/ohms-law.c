/* OHMS LAW ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Astronomer nao tem
 * edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo; Astronomer
 * localizado e do Spectrum
 * (1983/1984), nao do ZX81.
 * Substituto: Ohm's Law, de
 * Ken North, type-in em
 * Sinclair Programs, edicao
 * de maio/junho de 1982,
 * pagina 29; corpo da edicao
 * confere: listagem BASIC
 * com PRINT AT (ZX81) que
 * pede volts, amps e ohms
 * com 0 para a incognita e
 * calcula a que falta
 * (V=I*R, R=V/I, I=V/R).
 * Slug ohms-law livre no
 * catalogo, em repo/ e em
 * todas as sequencias
 * (variantes ohm, ohms e
 * fonte revista+edicao+pagina
 * conferidas; Physics e
 * Ammeter/Voltmeter sao
 * outros programas;
 * descartados Compound
 * Interest, reivindicado por
 * outro conversor da mesma
 * sequencia, Cover the Box
 * (= Shut the Box ja
 * convertido), Fire Brigade
 * (= Fire Escape do corpo) e
 * Paintpad/Clearance/
 * Generate, Spectrum).
 * Pasta reservada
 * cogitado-astronomer/ foi
 * renomeada para o primeiro
 * substituto e abandonada na
 * colisao; esta pasta nasceu
 * com o slug apos confirmar
 * destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do corpo da
 * edicao, com adaptacoes
 * declaradas: circuito com
 * dois valores dados e um
 * pedido (V, R ou I em
 * decimos de ampere), palpite
 * ajustavel, O/P muda 10 e
 * A/Z muda 100, M/fogo
 * confirma, 3 chances com
 * dica BAIXO/ALTO DEMAIS,
 * cofre fecha na 3a errada
 * mostrando o valor certo,
 * pontos, vidas e cota 6/10
 * acertos (B). A nivel:
 * facil I 2-6 R 20-80,
 * normal I 3-12 R 30-150,
 * dificil I 5-20 R 40-120;
 * tolerancia do V 50/30/10,
 * de R e I 20/10/5. 3 vidas,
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
 * Sequencia 325, ZX 81. Modo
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
/* CG6: ceu azul, banco e
 * barras verdes, moeda e
 * textos amarelos, telhado,
 * marcador e cofre vermelhos */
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
         * M confirma.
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
/* Ohms Law: ore=V (volts),
 * rate=I (amps), years=R
 * (ohms), slot=resposta certa
 * (V, R ou I em decimos),
 * weight=palpite.
 * O/P muda 10, A/Z muda 100,
 * M/fogo confirma. 3 chances,
 * BAIXO/ALTO DEMAIS; na 3a
 * errada o cofre fecha.
 * Nivel (A) e cota (B) no
 * cabecalho. pat0=acertos
 * pat1=rodada pat2=metade
 * pat3=cota pat4=baixo joy
 * pat5=cota ok pat6=palpite/20
 * pat7=tentativas pat8=faltam
 * pat9=V/100 pat10=cena
 * pat11=rodadas pat12=vidas
 * perdidas pat13=tolerancia/10
 * pat14=faltam pat15=evento
 * 1 acerto 3 limite 4 ajuste
 * 5 metade 7 cota 8 cofre
 * 9 calculando 10 baixo
 * 11 alto. inv0 palpite/20/
 * tentativas inv1 V/100
 * /tolerancia/10 inv2 acertos
 * /vidas inv3 faltam/cota ok
 * inv4 tentativas/palpite/20
 * inv5 rodada/V/100
 * matches=acertos nsym=cota
 * ore_price=vidas perdidas
 * limit=tolerancia hung=tent.
 * round_timer=valor da moeda
 * board0 V 1 certa 2 palpite
 * 3 tentativas 4 tolerancia
 * 5 moeda 6 codigo anterior
 * 7 desfecho 8 alvo da moeda
 * 9 I 10 R 11 tipo pedido
 * (0 V 1 R 2 I em decimos) */
unsigned char grid[200];
int ore_no, ore_price, year_no;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int board_no[36];
int rate_no, years_no;
int card_state[36];
static int best_no;
static char hud_old[3][24];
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
#if defined(SG6)
#define K_SKY     4
#define K_GRASS   0
#define K_ROAD    2
#define K_CAR     1
#define K_FLAG    3
#define K_SUN     1
#define K_LINE    1
#define K_WALL    3
#define K_SIGN    1
#define K_SIGNTXT 4
#define K_WHEEL   4
#elif defined(MONO)
#define K_SKY     1
#define K_GRASS   0
#define K_ROAD    1
#define K_CAR     0
#define K_FLAG    0
#define K_SUN     0
#define K_LINE    0
#define K_WALL    0
#define K_SIGN    0
#define K_SIGNTXT 1
#define K_WHEEL   1
#else
#define K_SKY     2
#define K_GRASS   0
#define K_ROAD    3
#define K_CAR     1
#define K_FLAG    3
#define K_SUN     1
#define K_LINE    1
#define K_WALL    3
#define K_SIGN    1
#define K_SIGNTXT 2
#define K_WHEEL   2
#endif
/* cena em unidades 64x48;
 * CG6/RG6: x*2, y*4 */
static void fillu(int x, int y, int w, int h,
                  unsigned char c)
{
    int px, py, pw, ph;
#ifdef SG6
    fillr(x, y, w, h, c);
#else
    px = x * 2; py = y * 4;
    pw = w * 2; ph = h * 4;
    fillr(px, py, pw, ph, c);
#endif
}
static void textu(int x, int y, const char *s,
                  unsigned char c)
{
    int px, py;
#ifdef SG6
    mini_text(x, y, s, c);
#else
    px = x * 2; py = y * 4;
    draw_text_xy(px, py, s, c, 1);
#endif
}
static void set_cell(int cx, int cy, unsigned char v)
{
    int idx;
    idx = cy * 20 + cx;
    grid[idx] = v;
}
static int map_x(int dist)
{
    int x;
    x = (int)((long)dist * 36L / 3000L);
    return 24 + x;
}
static void draw_baseline(void)
{
    int x;
    fillu(22, 36, 40, 1, K_LINE);
    for (x = 24; x <= 56; x += 8)
        fillu(x, 37, 1, 2, K_LINE);
}
static void draw_bars(void)
{
    int h;
    /* tres barras: V, I e R */
    h = ore_no / 150 + 2;
    if (h > 16) h = 16;
    fillu(28, 36 - h, 6, h, K_GRASS);
    fillu(28, 36 - h, 6, 1, K_SUN);
    h = rate_no * 3 / 4 + 2;
    if (h > 16) h = 16;
    fillu(38, 36 - h, 6, h, K_FLAG);
    fillu(38, 36 - h, 6, 1, K_SUN);
    h = years_no / 12 + 2;
    if (h > 16) h = 16;
    fillu(48, 36 - h, 6, h, K_GRASS);
    fillu(48, 36 - h, 6, 1, K_SUN);
}
static void draw_flag_at(int dist)
{
    int x;
    x = map_x(dist);
    fillu(x, 18, 1, 18, K_LINE);
    fillu(x + 1, 18, 3, 2, K_FLAG);
    fillu(x + 1, 20, 2, 1, K_FLAG);
}
static void erase_flag_at(int dist)
{
    int x;
    x = map_x(dist);
    fillu(x, 17, 4, 20, K_SKY);
    fillu(x, 36, 4, 4, K_ROAD);
    draw_bars();
    draw_baseline();
}
static void draw_car_at(int dist)
{
    int x;
    x = map_x(dist) - 2;
    if (x < 0) x = 0;
    fillu(x, 32, 4, 3, K_CAR);
    fillu(x + 1, 33, 2, 1, K_WHEEL);
    fillu(x + 1, 31, 2, 1, K_CAR);
}
static void erase_car_at(int dist)
{
    int x;
    x = map_x(dist) - 2;
    if (x < 0) x = 0;
    fillu(x, 31, 4, 6, K_SKY);
    fillu(x, 36, 4, 4, K_ROAD);
    draw_bars();
    draw_baseline();
}
static void draw_wall(void)
{
    int x;
    x = map_x(slot_no) - 2;
    fillu(x, 26, 5, 10, K_WALL);
    fillu(x + 1, 28, 3, 3, K_LINE);
    fillu(x + 2, 29, 1, 1, K_WALL);
    fillu(x, 33, 5, 1, K_LINE);
}
static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    int tent;
    tent = hung_no + 1;
    if (tent > 3) tent = 3;
    buf[0] = 0;
    if (board_no[11] == 0) {
        pair(buf, "I", rate_no);
        pair(buf, " R", years_no);
        scat(buf, " V=?");
    } else if (board_no[11] == 1) {
        pair(buf, "V", ore_no);
        pair(buf, " I", rate_no);
        scat(buf, " R=?");
    } else {
        pair(buf, "V", ore_no);
        pair(buf, " R", years_no);
        scat(buf, " I=?");
    }
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "PALP ", weight_no);
    if (board_no[11] == 2) scat(buf, "D");
    scat(buf, " T");
    pair(buf, "", tent);
    scat(buf, "/3");
    panel_line(2, buf, C_ACC);
    sb_shown = weight_no * 10 + hung_no;
}
static void draw_arena(void)
{
    int i;
    for (i = 0; i < 200; i++) grid[i] = 0;
    fillu(0, 12, 64, 25, K_SKY);
    fillu(53, 13, 7, 3, K_SUN);
    fillu(55, 12, 3, 1, K_SUN);
    fillu(55, 16, 3, 1, K_SUN);
    /* banco: telhado e colunas */
    fillu(2, 14, 18, 2, K_FLAG);
    fillu(5, 12, 12, 2, K_FLAG);
    fillu(3, 16, 16, 2, K_SIGN);
    textu(5, 16, "FONTE", K_SIGNTXT);
    fillu(4, 18, 2, 8, K_SIGN);
    fillu(10, 18, 2, 8, K_SIGN);
    fillu(16, 18, 2, 8, K_SIGN);
    fillu(2, 26, 18, 1, K_SIGN);
    fillu(0, 36, 64, 4, K_ROAD);
    draw_bars();
    draw_baseline();
    for (i = 0; i < 9; i++)
        set_cell(i * 2, i, 1);
    draw_flag_at(weight_no);
    draw_car_at(round_timer);
    if (board_no[7] == 4)
        draw_wall();
    sb_shown = -1;
    draw_info_lines();
    panel_line(11, "M OK O/P A/Z", C_TXT);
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
        panel_line(0, "CIRCUITO OK!", C_ACC);
    else
        panel_line(0, "SEM CORRENTE!", C_ACC);
    panel_line(1, "OHMS LAW", C_TXT);
    panel_line(2, "LEI DE OHM", C_TXT);
    panel_line(3, "ACERTOS", C_TXT);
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
    sel_no = weight_no / 10;
    peeks_no = limit_no;
    cursor_x = weight_no / 20;
    cursor_y = hung_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)(weight_no / 20);
    inv_y[0] = (unsigned char)hung_no;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)(ore_no / 100);
    inv_y[1] = (unsigned char)(limit_no / 10);
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)matches_no;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)hung_no;
    inv_y[4] = (unsigned char)(weight_no / 20);
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)year_no;
    inv_y[5] = (unsigned char)(ore_no / 100);
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)(weight_no / 20);
    pat[7] = (unsigned char)hung_no;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)(ore_no / 100);
    pat[13] = (unsigned char)(limit_no / 10);
    pat[14] = (unsigned char)faltam;
    sel_x = cursor_x;
    sel_y = cursor_y;
    time_left = 3 - hung_no;
    board_no[0] = ore_no;
    board_no[1] = slot_no;
    board_no[2] = weight_no;
    board_no[3] = hung_no;
    board_no[4] = limit_no;
    board_no[5] = round_timer;
    board_no[9] = rate_no;
    board_no[10] = years_no;
}
static void setup_round(void)
{
    int i, imin, imax, rmin, rmax, code;
    pat[11]++;
    year_no++;
    for (i = 0; i < 36; i++)
        card_state[i] = 0;
    if (opt_speed == 0) {
        imin = 2; imax = 6; rmin = 20; rmax = 80;
    } else if (opt_speed == 2) {
        imin = 5; imax = 20; rmin = 40; rmax = 120;
    } else {
        imin = 3; imax = 12; rmin = 30; rmax = 150;
    }
    rate_no = imin + rnd(imax - imin + 1);
    years_no = rmin + rnd((rmax - rmin) / 10 + 1) * 10;
    board_no[11] = rnd(3);
    code = rate_no * 100 + years_no / 10
           + board_no[11] * 5000;
    if (code == board_no[6]) {
        years_no += 10;
        if (years_no > rmax) years_no = rmin;
        code = rate_no * 100 + years_no / 10
               + board_no[11] * 5000;
    }
    board_no[6] = code;
    ore_no = rate_no * years_no;
    if (board_no[11] == 0) {
        slot_no = ore_no;
        limit_no = opt_speed == 0 ? 50
                   : opt_speed == 2 ? 10 : 30;
    } else if (board_no[11] == 1) {
        slot_no = years_no;
        limit_no = opt_speed == 0 ? 20
                   : opt_speed == 2 ? 5 : 10;
    } else {
        slot_no = rate_no * 10;
        limit_no = opt_speed == 0 ? 20
                   : opt_speed == 2 ? 5 : 10;
    }
    weight_no = slot_no / 2;
    weight_no = weight_no / 10 * 10;
    if (weight_no < 10) weight_no = 10;
    hung_no = 0;
    round_timer = 0;
    board_no[7] = 0;
    board_no[8] = 0;
    phase_no = 1;
    view_left = 0;
    act_cool = 0;
    sb_shown = -1;
    sync_pat();
    if (board_no[11] == 0)
        set_msg("VOLTS?");
    else if (board_no[11] == 1)
        set_msg("OHMS?");
    else
        set_msg("AMPERES X10?");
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
    for (i = 0; i < 36; i++)
        board_no[i] = 0;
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
    view_left = 55;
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
static void win_round(const char *msg, int pts)
{
    matches_no++;
    done_no++;
    pat[15] = 1;
    last_result = 1;
    total_pts += pts;
    set_msg(msg);
    sfx_ok();
    /* passos simples: a forma
     * com && miscompilou na SG6
     * (metade nao dava vida) */
    best_no = 0;
    if (matches_no * 2 >= nsym_no) best_no = 1;
    if (pat[2]) best_no = 0;
    if (best_no) {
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
    } else if (p == 4) {
        /* nova chance na mesma
         * rodada: moeda volta */
        round_timer = 0;
        board_no[7] = 0;
        phase_no = 1;
        sync_pat();
        draw_field();
    } else {
        setup_round();
        draw_field();
    }
}
static void adjust_guess(int delta)
{
    int novo;
    novo = weight_no + delta;
    if (novo < 10) novo = 10;
    if (novo > 3000) novo = 3000;
    if (novo == weight_no) {
        pat[15] = 3;
        set_msg("LIMITE!");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    erase_flag_at(weight_no);
    weight_no = novo;
    draw_flag_at(weight_no);
    draw_car_at(round_timer);
    pat[15] = 4;
    sfx_flag();
    sync_pat();
    hud_dirty = 1;
}
static void confirm_guess(void)
{
    int err;
    hung_no++;
    turns_no++;
    err = weight_no - slot_no;
    if (err < 0) err = -err;
    if (err <= limit_no) {
        board_no[7] = 1;
        board_no[8] = weight_no;
    } else if (hung_no >= 3) {
        board_no[7] = 4;
        board_no[8] = slot_no;
    } else if (weight_no < slot_no) {
        board_no[7] = 2;
        board_no[8] = weight_no;
    } else {
        board_no[7] = 3;
        board_no[8] = weight_no;
    }
    pat[15] = 9;
    set_msg("CALCULANDO...");
    sfx_flag();
    phase_no = 3;
    move_cool = 0;
    sync_pat();
    hud_dirty = 1;
}
static void resolve_brake(void)
{
    int err, pts;
    char buf[24];
    err = weight_no - slot_no;
    if (err < 0) err = -err;
    if (board_no[7] == 1) {
        pts = 120 - err - (hung_no - 1) * 25;
        if (pts < 40) pts = 40;
        best_no = pts;
        win_round("CIRCUITO OK!", pts);
    } else if (board_no[7] == 4) {
        draw_wall();
        draw_car_at(round_timer);
        buf[0] = 0;
        pair(buf, "FECHOU! ERA ", slot_no);
        lose_life(buf, 8);
    } else if (board_no[7] == 2) {
        pat[15] = 10;
        set_msg("BAIXO DEMAIS!");
        sfx_bad();
        sync_pat();
        end_round_pending(4);
    } else {
        pat[15] = 11;
        set_msg("ALTO DEMAIS!");
        sfx_bad();
        sync_pat();
        end_round_pending(4);
    }
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, now_sb, step;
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
    } else if (phase_no == 3) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (move_cool > 0) {
            move_cool--;
        } else {
            move_cool = 1;
            step = (board_no[8] - round_timer) / 6;
            if (step == 0)
                step = board_no[8] > round_timer
                       ? 10 : -10;
            erase_car_at(round_timer);
            draw_flag_at(weight_no);
            round_timer += step;
            if ((step > 0 && round_timer >= board_no[8])
                || (step < 0
                    && round_timer <= board_no[8])) {
                round_timer = board_no[8];
                draw_car_at(round_timer);
                sync_pat();
                resolve_brake();
            } else {
                draw_car_at(round_timer);
                sync_pat();
            }
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                adjust_guess(-10);
                move_cool = 4;
            } else if (input & MOVE_RIGHT) {
                adjust_guess(10);
                move_cool = 4;
            } else if (input & MOVE_UP) {
                adjust_guess(100);
                move_cool = 4;
            } else if (input & MOVE_DOWN) {
                adjust_guess(-100);
                move_cool = 4;
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (phase_no == 1 && fire && !fire_prev
            && act_cool == 0)
            confirm_guess();
        fire_prev = fire;
    }
    now_sb = weight_no * 10 + hung_no;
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
    panel_line(0, "OHMS LAW", C_ACC);
    panel_line(1, "LEI DE OHM", C_TXT);
    panel_line(2, "V = I X R", C_ACC);
    panel_line(3, "ACHE O QUE FALTA", C_TXT);
    panel_line(4, "V R OU I", C_ACC);
    panel_line(5, "3 CHANCES", C_TXT);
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
    panel_line(1, "V = I X R", C_TXT);
    panel_line(2, "EX I5 R60", C_ACC);
    panel_line(3, "V300", C_TXT);
    panel_line(4, "R = V / I", C_ACC);
    panel_line(5, "I = V / R", C_TXT);
    panel_line(6, "O/P MUDA 10", C_ACC);
    panel_line(7, "A/Z MUDA 100", C_TXT);
    panel_line(8, "M CONFIRMA", C_ACC);
    panel_line(9, "I EM DECIMOS", C_TXT);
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
    round_no = 32501;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 4; cursor_y = 4;
    pcursor_x = 4; pcursor_y = 4;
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
