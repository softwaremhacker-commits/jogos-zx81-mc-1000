/* SECURITY DEVICES ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Peacock and the Crane
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado com esse
 * titulo. Substituto:
 * Security Devices, type-in
 * ZX81 na secao ZX-81 de
 * Sinclair Programs, outubro
 * de 1983, p. 21 (autor nao
 * localizado por extenso na
 * digitalizacao consultada).
 * Candidatos conferidos e
 * descartados por ja
 * convertidos: Duck Shoot
 * (dez/1983, p. 27, outra
 * fonte ja convertida) e os
 * demais da secao ZX-81 de
 * set/out/dez 1983. O slug
 * security-devices estava
 * livre no catalogo, no repo
 * e em todas as sequencias
 * (conferido antes de fixar,
 * com/sem hifen e a fonte
 * revista+edicao+pagina). A
 * pasta reservada
 * the-peacock-and-the-crane/
 * foi renomeada para
 * security-devices/ apos
 * confirmar que o destino
 * nao existia.
 * Sem ROM/codigo/arte/
 * listagem copiados. O
 * original e utilitario em
 * codigo de maquina que
 * protege o software de
 * usuarios indesejados: so
 * roda apos sinal na entrada
 * EAR, com BREAK desativado
 * e tela aleatoria. Adaptacao
 * declarada: o utilitario
 * vira jogo - piratas descem
 * para as 4 portas do cofre
 * de discos; o guarda anda
 * nas fileiras 6-7 e dispara
 * o sinal que repele o
 * pirata da coluna; pirata
 * na porta rouba o disco e
 * custa vida; energia do
 * sinal recarrega, pirata
 * dourado a cada cinco vale
 * +50, na metade da cota os
 * piratas aceleram, tempo
 * esgotado custa vida.
 * Q inerte no teclado (e o
 * baixo do joystick 1).
 * Cota 12/20 piratas (B), A
 * nivel, ESPACO pausa
 * (R recomeca, T titulo),
 * H ajuda. Bonus de 100 por
 * vida e 2 por unidade de
 * tempo restante.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 240, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6
 * (circuito azul, portas e
 * piratas vermelhos, guarda
 * e sinal amarelos), RG6
 * -DMONO (preto sobre
 * branco), SG6 -DSG6
 * (placar em blocos, EMU1000
 * nao renderiza SG6).
 * BSS<$4000. Sem soma de
 * comparacoes booleanas.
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
#define C_SUIT    3
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    4
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    1
#define C_FRIGHT  3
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
#else
/* CG6: fundo azul, textos e
 * mostrador amarelos, caixa e
 * ponteiro das horas
 * vermelhos */
#define C_BG      2
#define C_FIELD   0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    3
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    0
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    1
#define C_FRIGHT  3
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
    ld      (hl), 0x00  /* fundo azul CG6 */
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
        /* teclado: O esquerda, P direita, A sobe,
         * Z cai, M confirma. Q nao e
         * usado no teclado: e o baixo do joystick */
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


/* pat[0]=piratas repelidos
 * pat[1]=energia do sinal
 * pat[2]=metade da cota
 *   (piratas aceleram)
 * pat[3]=cota (12/20)
 * pat[4]=baixo do joystick
 * pat[5]=ultimo acertou
 * pat[6]=direcao olhada
 * pat[7]=tempo inicial
 * pat[8]=piratas surgidos
 * pat[9]=dourado mascara
 *   (bit0 pirata1 bit1 pir2)
 * pat[10]=arena visivel
 * pat[11]=telas montadas
 * pat[12]=vidas perdidas
 * pat[13]=tempo limite
 * pat[14]=faltam p a cota
 * pat[15]=ultimo evento
 *   1 acerto 2 tempo 3 erro
 *   4 sinal 5 metade
 *   6 dourado 7 novo pirata
 *   8 roubo 9 vida
 * cursor_x=coluna do guarda
 * cursor_y=fileira 6 ou 7
 * inv[0]=guarda, inv[1] e
 *   inv[2]=piratas, inv[3]=
 *   sinal, inv[4]=cadeado,
 *   inv[5]=explosao
 * sel_on=arena visivel,
 * sel_x=repelidos,
 * sel_y=perdas
 * stun_no[0]=contador segundo
 * stun_no[1]=passo piratas
 * stun_no[2]=contador explosao
 * stun_no[3]=passo sinal
 * stun_no[4]=surgimento
 * stun_no[5]=pendente
 * grid 16x9: 0 circuito,
 * 3 ponto, 4 base, 5 porta,
 * 6 piso, 7 porta forcada
 * matches=repelidos, nsym=
 * cota, peeks=sinais,
 * turns=movimentos, done_no=
 * piratas surgidos,
 * time_left=tempo
 * phase 0 prepare 1 jogo
 * 2 fim */
unsigned char grid[144];
#ifdef MONO
#define C_SPACE  C_WIN
#define C_STAR   C_TXT
#define C_GOLD   C_TXT
#define C_SHIP   C_TXT
#define C_BOLT   C_TXT
#define C_MAN    C_TXT
#define C_HELM   C_TXT
#define C_SEA    C_TXT
#define C_SAND   C_WIN
#elif defined(SG6)
#define C_SPACE  4
#define C_STAR   C_TXT
#define C_GOLD   C_TXT
#define C_SHIP   C_ACC
#define C_BOLT   C_TXT
#define C_MAN    C_TXT
#define C_HELM   C_TXT
#define C_SEA    0
#define C_SAND   C_TXT
#else
#define C_SPACE  C_BG
#define C_STAR   C_TXT
#define C_GOLD   C_TXT
#define C_SHIP   C_ACC
#define C_BOLT   C_TXT
#define C_MAN    C_TXT
#define C_HELM   C_TXT
#define C_SEA    0
#define C_SAND   C_GOLD
#endif

static int bolt_cool, ebolt_cool, efire_cool;

static int cell_code(int cx, int cy)
{
    int v;
    v = grid[cy * 16 + cx];
    return v;
}
static void set_cell(int cx, int cy, int v)
{
    grid[cy * 16 + cx] = (unsigned char)v;
}
static void cell_rect(int cx, int cy, int dx, int dy,
                      int w, int h, unsigned char c)
{
#ifdef SG6
    fillr(GX(cx) + dx, GY(cy) + dy, w, h, c);
#else
    fillr(GX(cx) + dx * 2, GY(cy) + dy * 4,
          w * 2, h * 4, c);
#endif
}
static int door_col(int i)
{
    if (i == 0) return 2;
    if (i == 1) return 6;
    if (i == 2) return 10;
    return 14;
}
static void draw_cell(int cx, int cy)
{
    int code, on, ix, iy, gold;
    code = cell_code(cx, cy);
    fillr(GX(cx), GY(cy), GW, GH, C_SPACE);
    if (code == 3) {
        cell_rect(cx, cy, 1, 1, 1, 1, C_STAR);
        cell_rect(cx, cy, 2, 1, 2, 1, C_SEA);
    }
    if (code == 4) {
        fillr(GX(cx), GY(cy), GW, GH, C_SAND);
        cell_rect(cx, cy, 0, 0, 4, 1, C_SEA);
    }
    if (code == 5) {
        /* porta do cofre */
        fillr(GX(cx), GY(cy), GW, GH, C_SHIP);
        cell_rect(cx, cy, 1, 0, 2, 1, C_SAND);
        cell_rect(cx, cy, 1, 1, 2, 1, C_SPACE);
        cell_rect(cx, cy, 2, 2, 1, 1, C_SAND);
    }
    if (code == 6) {
        fillr(GX(cx), GY(cy), GW, GH, C_SEA);
        cell_rect(cx, cy, 1, 0, 2, 1, C_SAND);
    }
    if (code == 7) {
        /* porta forcada */
        fillr(GX(cx), GY(cy), GW, GH, C_SHIP);
        cell_rect(cx, cy, 0, 0, 1, 3, C_SPACE);
        cell_rect(cx, cy, 3, 0, 1, 3, C_SPACE);
        cell_rect(cx, cy, 1, 1, 2, 1, C_GOLD);
    }
    /* piratas */
    on = inv_on[1]; ix = inv_x[1]; iy = inv_y[1];
    if (on && cx == ix && cy == iy) {
        gold = pat[9] & 1;
        cell_rect(cx, cy, 1, 0, 2, 1,
                  gold ? C_GOLD : C_SHIP);
        cell_rect(cx, cy, 0, 1, 4, 1, C_SHIP);
        cell_rect(cx, cy, 1, 2, 1, 1, C_SEA);
        cell_rect(cx, cy, 3, 2, 1, 1, C_SEA);
    }
    on = inv_on[2]; ix = inv_x[2]; iy = inv_y[2];
    if (on && cx == ix && cy == iy) {
        gold = pat[9] & 2;
        cell_rect(cx, cy, 1, 0, 2, 1,
                  gold ? C_GOLD : C_SHIP);
        cell_rect(cx, cy, 0, 1, 4, 1, C_SHIP);
        cell_rect(cx, cy, 1, 2, 1, 1, C_SEA);
        cell_rect(cx, cy, 3, 2, 1, 1, C_SEA);
    }
    /* sinal */
    on = inv_on[3]; ix = inv_x[3]; iy = inv_y[3];
    if (on && cx == ix && cy == iy) {
        cell_rect(cx, cy, 1, 0, 2, 3, C_BOLT);
        cell_rect(cx, cy, 0, 1, 4, 1, C_SHIP);
    }
    /* explosao */
    on = inv_on[5]; ix = inv_x[5]; iy = inv_y[5];
    if (on && cx == ix && cy == iy) {
        cell_rect(cx, cy, 0, 1, 4, 1, C_GOLD);
        cell_rect(cx, cy, 1, 0, 2, 3, C_GOLD);
        cell_rect(cx, cy, 1, 1, 2, 1, C_SHIP);
    }
    /* guarda */
    on = inv_on[0]; ix = inv_x[0]; iy = inv_y[0];
    if (on && cx == ix && cy == iy) {
        cell_rect(cx, cy, 1, 0, 2, 1, C_HELM);
        cell_rect(cx, cy, 0, 1, 4, 1, C_MAN);
        cell_rect(cx, cy, 1, 2, 1, 1, C_SEA);
        cell_rect(cx, cy, 2, 2, 1, 1, C_SEA);
    }
}
static char hud_cache[3][20];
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
    int v;
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    v = pat[14];
    pair(buf, " F", v);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        text_at(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "V", lives_no);
    pair(buf, " T", time_left);
    v = pat[1];
    pair(buf, " E", v);
    pair(buf, " G", cursor_x);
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
static void draw_arena(void)
{
    int cx, cy;
    for (cy = 0; cy < 9; cy++)
        for (cx = 0; cx < 16; cx++)
            draw_cell(cx, cy);
#ifdef SG6
    fillr(0, 33, 64, 6, C_SPACE);
#else
    fillr(0, 140, 128, 52, C_SPACE);
    hud_force = 1;
    hud_dirty = 1;
#endif
    pat[10] = 1;
    sel_on = 1;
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
    panel_line(3, "SECURITY", C_TXT);
    panel_line(4, "DEVICES", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "PIRATAS ", matches_no);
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
static int round_seconds(void)
{
    if (opt_speed == 0) return 90;
    if (opt_speed == 2) return 60;
    return 75;
}
static int pirate_period(void)
{
    int p;
    if (opt_speed == 0) p = 42;
    else if (opt_speed == 2) p = 24;
    else p = 32;
    if (pat[2]) p -= 8;
    return p;
}
static void spawn_pirate(int idx)
{
    int col, gold;
    if (pat[11] <= 1 && done_no == 0)
        col = 6;
    else
        col = door_col(rnd(4));
    inv_on[idx] = 1;
    inv_x[idx] = (unsigned char)col;
    inv_y[idx] = 0;
    done_no++;
    pat[8] = (unsigned char)done_no;
    gold = (done_no % 5 == 0) ? 1 : 0;
    if (idx == 1) {
        if (gold) pat[9] |= 1; else pat[9] &= 2;
    } else {
        if (gold) pat[9] |= 2; else pat[9] &= 1;
    }
    pat[15] = 7;
    draw_cell(col, 0);
    hud_dirty = 1;
}
static void setup_screen(void)
{
    int cx, cy, i;
    for (cy = 0; cy < 9; cy++)
        for (cx = 0; cx < 16; cx++)
            set_cell(cx, cy, 0);
    set_cell(3, 1, 3);
    set_cell(7, 2, 3);
    set_cell(11, 1, 3);
    set_cell(13, 3, 3);
    set_cell(1, 4, 3);
    for (cx = 0; cx < 16; cx++)
        set_cell(cx, 7, 4);
    for (i = 0; i < 4; i++)
        set_cell(door_col(i), 7, 5);
    for (cx = 0; cx < 16; cx++)
        set_cell(cx, 8, (cx & 1) ? 6 : 4);
    pat[11]++;
    pat[13] = (unsigned char)round_seconds();
    pat[7] = pat[13];
    time_left = pat[13];
    pat[3] = (unsigned char)nsym_no;
    pat[14] = (unsigned char)(nsym_no - matches_no);
    if (pat[14] > 20) pat[14] = 0;
    cursor_x = 6;
    cursor_y = 7;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    for (i = 0; i < 6; i++) {
        inv_on[i] = 0;
        inv_x[i] = 0;
        inv_y[i] = 0;
        stun_no[i] = 0;
    }
    bolt_cool = 0;
    ebolt_cool = 0;
    efire_cool = 0;
    act_cool = 0;
    pat[1] = 10;
    inv_on[0] = 1;
    inv_x[0] = 6;
    inv_y[0] = 7;
    man_dir = -1;
    pat[10] = 1;
    sel_on = 1;
    spawn_pirate(1);
    stun_no[4] = 90;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 12 : 20;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    done_no = 0;
    lives_no = 3;
    total_pts = 0;
    setup_screen();
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 30;
    sync_score();
    game_state = 2;
    draw_field();
    set_msg("PROTEJA O COFRE!");
}
static void lose_round(const char *msg)
{
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    pat[5] = 0;
    sfx_bad();
    last_result = 0;
    phase_no = 2;
    view_left = 45;
    set_msg(msg);
    hud_dirty = 1;
}
static void repel_pirate(int idx)
{
    int gold, fx, fy;
    gold = 0;
    if (idx == 1 && (pat[9] & 1)) gold = 1;
    if (idx == 2 && (pat[9] & 2)) gold = 1;
    fx = inv_x[idx]; fy = inv_y[idx];
    inv_on[idx] = 0;
    inv_on[3] = 0;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)fx;
    inv_y[5] = (unsigned char)fy;
    stun_no[2] = 0;
    matches_no++;
    sel_x = matches_no;
    pat[0] = (unsigned char)matches_no;
    pat[14] = (unsigned char)(nsym_no - matches_no);
    if (pat[14] > 20) pat[14] = 0;
    pat[15] = 1;
    pat[5] = 1;
    total_pts += 25;
    if (gold) total_pts += 50;
    if (pat[1] < 10) pat[1]++;
    if (!pat[2] && matches_no * 2 >= nsym_no) {
        pat[2] = 1;
        pat[15] = 5;
    }
    draw_cell(fx, fy);
    sync_score();
    sfx_fanfare();
    last_result = 1;
    if (matches_no >= nsym_no) {
        total_pts += lives_no * 100;
        total_pts += time_left * 2;
        sync_score();
        phase_no = 2;
        view_left = 45;
        set_msg("COTA CUMPRIDA!");
    } else if (pat[15] == 5)
        set_msg("PIRATAS ACELERAM!");
    else if (gold) {
        pat[15] = 6;
        set_msg("PIRATA DOURADO!");
    } else
        set_msg("PIRATA REPELIDO!");
    if (stun_no[4] > 40) stun_no[4] = 40;
    hud_dirty = 1;
}
static void try_move(int dx, int dy, int dir)
{
    int nx, ny, ox, oy;
    if (act_cool > 0) return;
    pat[6] = (unsigned char)dir;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    move_cool = 4;
    if (nx < 0 || nx > 15 || ny < 6 || ny > 7)
        return;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    ox = cursor_x; oy = cursor_y;
    cursor_x = nx;
    cursor_y = ny;
    turns_no++;
    inv_x[0] = (unsigned char)nx;
    inv_y[0] = (unsigned char)ny;
    draw_cell(ox, oy);
    draw_cell(nx, ny);
    hud_dirty = 1;
}
static void fire_signal(void)
{
    int left;
    if (act_cool > 0) return;
    if (inv_on[3]) return;
    left = pat[1];
    if (left <= 0) {
        pat[15] = 3;
        set_msg("SEM ENERGIA!");
        return;
    }
    pat[1] = (unsigned char)(left - 1);
    peeks_no++;
    pat[15] = 4;
    inv_on[3] = 1;
    inv_x[3] = (unsigned char)cursor_x;
    inv_y[3] = (unsigned char)(cursor_y - 1);
    bolt_cool = 0;
    sfx_flag();
    set_msg("SINAL VAI!");
    draw_cell(inv_x[3], inv_y[3]);
    hud_dirty = 1;
}
static void signal_step(void)
{
    int ox, oy, ny, idx;
    if (!inv_on[3]) return;
    ox = inv_x[3];
    oy = inv_y[3];
    for (idx = 1; idx <= 2; idx++) {
        if (inv_on[idx] && inv_x[idx] == ox) {
            if (inv_y[idx] == oy || inv_y[idx] == oy - 1) {
                draw_cell(ox, oy);
                repel_pirate(idx);
                return;
            }
        }
    }
    ny = oy - 1;
    if (ny < 0) {
        inv_on[3] = 0;
        pat[15] = 3;
        pat[5] = 0;
        set_msg("SINAL PERDIDO!");
        draw_cell(ox, oy);
        hud_dirty = 1;
        return;
    }
    inv_y[3] = (unsigned char)ny;
    draw_cell(ox, oy);
    draw_cell(ox, ny);
}
static void pirates_step(void)
{
    int idx, ox, oy, ny;
    for (idx = 1; idx <= 2; idx++) {
        if (!inv_on[idx]) continue;
        ox = inv_x[idx];
        oy = inv_y[idx];
        ny = oy + 1;
        if (ny >= 7) {
            inv_on[idx] = 0;
            set_cell(ox, 7, 7);
            draw_cell(ox, oy);
            draw_cell(ox, 7);
            pat[15] = 8;
            lose_round("ROUBOU O DISCO!");
            return;
        }
        inv_y[idx] = (unsigned char)ny;
        draw_cell(ox, oy);
        draw_cell(ox, ny);
        if (inv_on[3] && inv_x[3] == ox
            && inv_y[3] == ny) {
            repel_pirate(idx);
            return;
        }
    }
}
static void clock_tick(void)
{
    if (time_left > 0) time_left--;
    if (pat[1] < 10 && (time_left & 1) == 0)
        pat[1]++;
    hud_dirty = 1;
    if (time_left <= 0) {
        pat[15] = 2;
        lose_round("TEMPO ESGOTADO!");
    }
}
static void play_frame(int input)
{
    int fire, on, fx, fy;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            draw_arena();
            set_msg("PROTEJA O COFRE!");
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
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
            setup_screen();
            phase_no = 0;
            view_left = 30;
            draw_arena();
            set_msg("PROTEJA O COFRE!");
            hud_dirty = 1;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT)
                try_move(-1, 0, 1);
            else if (input & MOVE_RIGHT)
                try_move(1, 0, 0);
            else if (input & MOVE_UP)
                try_move(0, -1, 2);
            else if (input & MOVE_DOWN)
                try_move(0, 1, 3);
        }
        stun_no[0]++;
        if (stun_no[0] >= 30) {
            stun_no[0] = 0;
            clock_tick();
        }
        if (phase_no == 1) {
            on = inv_on[5];
            if (on) {
                stun_no[2]++;
                if (stun_no[2] >= 20) {
                    stun_no[2] = 0;
                    fx = inv_x[5];
                    fy = inv_y[5];
                    inv_on[5] = 0;
                    draw_cell(fx, fy);
                }
            }
            if (stun_no[4] > 0) {
                stun_no[4]--;
                if (stun_no[4] == 0) {
                    if (!inv_on[1])
                        spawn_pirate(1);
                    else if (!inv_on[2])
                        spawn_pirate(2);
                    stun_no[4] = (unsigned char)
                        (pirate_period() * 3);
                }
            }
            stun_no[1]++;
            if (stun_no[1] >= pirate_period()) {
                stun_no[1] = 0;
                pirates_step();
            }
            bolt_cool++;
            if (bolt_cool >= 3) {
                bolt_cool = 0;
                signal_step();
            }
            if (phase_no == 1) {
                fire = (input & MOVE_FIRE) ? 1 : 0;
                if (fire && !fire_prev)
                    fire_signal();
                fire_prev = fire;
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
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B COTA ");
    scat(buf, opt_lives ? "12" : "20");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "SECURITY", C_ACC);
    panel_line(1, "DEVICES", C_ACC);
    panel_line(2, "PROTEJA O COFRE", C_TXT);
    panel_line(3, "PIRATAS NO COFRE", C_TXT);
    panel_line(4, "SINAL REPELE", C_ACC);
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
    panel_line(1, "O P GUARDA", C_TXT);
    panel_line(2, "A Z FILEIRA", C_ACC);
    panel_line(3, "M SINAL", C_TXT);
    panel_line(4, "PIRATA 25 PTS", C_TXT);
    panel_line(5, "DOURADO +50", C_ACC);
    panel_line(6, "PORTA ROUBA VIDA", C_TXT);
    panel_line(7, "ENERGIA VOLTA", C_ACC);
    panel_line(8, "METADE ACELERA", C_TXT);
    panel_line(9, "Q INERTE", C_TXT);
    panel_line(10, "NAO MISTURE CTRL", C_TXT);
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
    round_no = 24001;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 6; cursor_y = 7;
    pcursor_x = 6; pcursor_y = 7;
    lives_no = 3; nsym_no = 12;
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
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
