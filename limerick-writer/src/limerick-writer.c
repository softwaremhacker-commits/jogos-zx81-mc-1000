/* LIMERICK WRITER ZX81 -> MC-1000.
 * Troca declarada: o cogitado
 * The Lion and the Mouse nao
 * tem edicao ZX81/TS1000
 * distinta confirmada nas
 * buscas: e fabula de Esopo,
 * sem jogo ZX81 localizado.
 * Substituto: Limerick Writer,
 * type-in ZX81 em Sinclair
 * User, agosto de 1982,
 * p. 38 (sumario da edicao:
 * type-ins para ZX81 salvo
 * indicacao contraria, entre
 * Shuttle p.37 e o fim da
 * secao; autor nao localizado
 * no sumario). Slug
 * limerick-writer livre no
 * catalogo, repo e todas as
 * sequencias, variantes com
 * e sem hifen conferidas.
 * Pasta reservada renomeada
 * apos confirmar destino
 * livre. Sem ROM/codigo/
 * arte/listagem copiados;
 * mecanica recriada do
 * titulo, adaptacoes: montar
 * limeriques em pt-BR sem
 * acentos, 5 versos AABBA;
 * cada verso mostra o comeco
 * e a rima pedida (-AO,
 * -INHA...) e 3 palavras;
 * O/P/A/Z escolhe, M/fogo
 * confirma a que rima.
 * Verso certo 50 pontos;
 * erro gasta tentativa e
 * 5 s e embaralha as opcoes.
 * Nivel (A): tempo 90/60/40 s
 * e tentativas 4/3/2.
 * Cota (B): 2/3 limeriques.
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Quem comeca escolhe o
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 310, ZX 81. Modo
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
 * row 0..11 nas telas de painel; no jogo, pos e o y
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
        /* teclado: O/P/A/Z escolhe
         * a palavra, M confirma.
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
/* Limerick Writer: 8
 * limeriques, 5 versos AABBA.
 * grid 20x10: 0 fundo
 * 1 estrela 2 marcador
 * 3 vela 4 pena 5 tinteiro
 * 6 mesa 7 folha 8 coluna
 * 9 lua 10 barra 11 folha
 * 12 castical 13 coluna
 * 14 brilho 15 ponto 16 ponto.
 * pat0=limeriques pat1=rodada
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=verso pat7=tentativas
 * pat8=faltam pat9=versos ok
 * pat10=cena pat11=rodadas
 * pat12=vidas perdidas
 * pat13=tentativas max
 * pat14=faltam
 * pat15=evento 1 limerique ok
 * 4 mover 5 metade 6 verso ok
 * 7 cota 8 sem tentativas
 * 9 palavra errada 11 tempo
 * inv0 verso/opcao certa
 * inv1 tentativas/tempo
 * inv2 tempo/vidas
 * inv3 faltam/cota ok
 * inv4 limerique/escolha
 * inv5 rodada/versos ok
 * matches=limeriques nsym=cota
 * ore=escolhas total
 * ore_price=vidas perdidas
 * weight=versos certos rodada
 * limit=3 opcoes
 * hung=quadros do segundo
 * slot=opcao escolhida 0..2
 * sel=tentativas restantes
 * round_timer=tentativas max
 * ncats=tempo limite s
 * budget=tempo limite s
 * board_no[0]=limerique 0..7
 * [1]=verso 0..4 [2]=opcao
 * certa [3..5]=pool das
 * opcoes (-1 = a certa)
 * [6]=erros da rodada
 * [7]=versos certos total
 * card_state[0]=versos ok */
unsigned char grid[200];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int ncats_no;
int board_no[64];
int card_state[64];
int budget_no;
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
    pair(buf, " T", time_left);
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
#if defined(SG6)
    if (code == 1) return 1;
    if (code == 2) return 1;
    if (code == 3) return 3;
    if (code == 4) return 1;
    if (code == 5) return 3;
    if (code == 6) return 0;
    if (code == 7) return 0;
    if (code == 8) return 3;
    if (code == 9) return 1;
    if (code == 10) return 3;
    if (code == 11) return 1;
    if (code == 12) return 3;
    if (code == 13) return 0;
    if (code == 14) return 1;
    if (code == 15) return 3;
    if (code == 16) return 1;
    return 4;
#elif defined(MONO)
    if (code == 0) return 1;
    return 0;
#else
    if (code == 1) return 1;
    if (code == 2) return 1;
    if (code == 3) return 3;
    if (code == 4) return 1;
    if (code == 5) return 3;
    if (code == 6) return 0;
    if (code == 7) return 0;
    if (code == 8) return 3;
    if (code == 9) return 1;
    if (code == 10) return 3;
    if (code == 11) return 1;
    if (code == 12) return 3;
    if (code == 13) return 0;
    if (code == 14) return 1;
    if (code == 15) return 3;
    if (code == 16) return 1;
    return 2;
#endif
}
static void draw_cell(int col, int row)
{
    int code, x, y, gi;
    gi = row * 20;
    gi = gi + col;
    code = grid[gi];
#ifdef SG6
    x = 2 + col * 3;
    y = 12 + row * 2;
    fillr(x, y, 3, 2, C_BG);
    if (code == 1) {
        fillr(x, y, 3, 1, cell_color(code));
    } else if (code == 2) {
        /* marcador */
        fillr(x + 1, y, 1, 2, cell_color(code));
        fillr(x, y, 3, 1, cell_color(code));
    } else if (code == 3) {
        /* vela */
        fillr(x + 2, y, 1, 1, cell_color(code));
        fillr(x, y + 1, 3, 1, cell_color(code));
    } else if (code == 4) {
        /* pena */
        fillr(x + 1, y, 1, 1, cell_color(code));
        fillr(x, y + 1, 3, 1, cell_color(code));
    } else if (code == 5) {
        /* tinteiro */
        fillr(x, y, 3, 2, cell_color(code));
        fillr(x + 1, y, 1, 1, C_BG);
    } else if (code == 6) {
        fillr(x, y + 1, 3, 1, cell_color(code));
    } else if (code == 7) {
        fillr(x, y, 3, 2, cell_color(code));
    } else if (code == 8 || code == 13) {
        fillr(x + 1, y, 1, 2, cell_color(code));
    } else if (code == 9) {
        fillr(x, y, 2, 2, cell_color(code));
    } else if (code == 10) {
        /* barra de versos */
        fillr(x, y, 3, 2, cell_color(code));
    } else if (code == 11) {
        /* folha */
        fillr(x, y, 3, 2, cell_color(code));
    } else if (code == 16) {
        /* pino na folha */
        fillr(x, y, 3, 2, cell_color(code));
        fillr(x + 1, y, 1, 2, 3);
    } else if (code == 12) {
        fillr(x + 1, y, 1, 1, cell_color(code));
        fillr(x, y + 1, 3, 1, cell_color(code));
    } else if (code == 14) {
        fillr(x + 1, y, 1, 1, cell_color(code));
        fillr(x, y + 1, 3, 1, cell_color(code));
    } else if (code == 15) {
        /* ponto */
        fillr(x + 1, y, 1, 2, cell_color(code));
    }
#else
    x = 4 + col * 6;
    y = 48 + row * 10;
    fillr(x, y, 6, 10, C_BG);
    if (code == 1) {
        /* estrela */
        fillr(x, y + 4, 6, 3, cell_color(code));
        fillr(x + 1, y + 2, 4, 2, cell_color(code));
    } else if (code == 2) {
        /* marcador */
        fillr(x + 2, y, 2, 10, cell_color(code));
        fillr(x, y + 4, 6, 2, cell_color(code));
    } else if (code == 3) {
        /* vela */
        fillr(x + 4, y, 2, 3, cell_color(code));
        fillr(x, y + 3, 6, 6, cell_color(code));
        fillr(x + 1, y + 4, 2, 2, C_BG);
    } else if (code == 4) {
        /* pena */
        fillr(x + 1, y + 1, 4, 3, cell_color(code));
        fillr(x, y + 4, 6, 4, cell_color(code));
        fillr(x + 2, y + 2, 2, 2, C_BG);
    } else if (code == 5) {
        /* tinteiro */
        fillr(x, y + 2, 6, 7, cell_color(code));
        fillr(x + 2, y + 3, 2, 2, C_BG);
    } else if (code == 6) {
        fillr(x, y + 6, 6, 4, cell_color(code));
    } else if (code == 7) {
        /* folha */
        fillr(x, y + 2, 6, 5, cell_color(code));
        fillr(x + 1, y, 4, 2, cell_color(code));
    } else if (code == 8) {
        fillr(x + 2, y, 2, 10, cell_color(code));
    } else if (code == 9) {
        /* lua */
        fillr(x + 1, y + 1, 4, 7, cell_color(code));
        fillr(x, y + 3, 6, 3, cell_color(code));
    } else if (code == 10) {
        /* barra de versos */
        fillr(x, y + 3, 6, 4, cell_color(code));
    } else if (code == 11) {
        /* folha */
        fillr(x, y, 6, 10, cell_color(code));
    } else if (code == 16) {
        /* pino na folha */
        fillr(x, y, 6, 10, cell_color(code));
#ifdef MONO
        fillr(x + 2, y + 3, 2, 4, C_BG);
#else
        fillr(x + 2, y + 3, 2, 4, 3);
#endif
    } else if (code == 12) {
        /* castical */
        fillr(x + 2, y, 2, 2, cell_color(code));
        fillr(x, y + 2, 6, 2, cell_color(code));
        fillr(x + 1, y + 4, 4, 6, cell_color(code));
        fillr(x + 2, y + 6, 2, 4, C_BG);
    } else if (code == 13) {
        fillr(x + 2, y, 2, 10, cell_color(code));
    } else if (code == 14) {
        /* brilho */
        fillr(x + 2, y + 1, 2, 8, cell_color(code));
        fillr(x, y + 4, 6, 2, cell_color(code));
    } else if (code == 15) {
        /* ponto */
        fillr(x + 2, y + 3, 2, 4, cell_color(code));
    }
#endif
}
/* familias de rima:
 * 0 -AO 1 -INHA 2 -EU 3 -OR
 * 4 -ADA 5 -ECO 6 -ATO 7 -ELA
 * 8 -INO 9 -UZ 10 -AR 11 -ETA */
static const char *hint_for(int fam)
{
    if (fam == 0) return "-AO";
    if (fam == 1) return "-INHA";
    if (fam == 2) return "-EU";
    if (fam == 3) return "-OR";
    if (fam == 4) return "-ADA";
    if (fam == 5) return "-ECO";
    if (fam == 6) return "-ATO";
    if (fam == 7) return "-ELA";
    if (fam == 8) return "-INO";
    if (fam == 9) return "-UZ";
    if (fam == 10) return "-AR";
    return "-ETA";
}
static const char *verse_pre[40] = {
    "UM GATO NO", "CANTAVA AO", "VIU A", "PULOU NA",
    "DORMIU NO",
    "O PATO E O", "ACHOU UM", "ABRIU A", "VIU UMA",
    "FUGIU COM O",
    "UM VELHO", "VOOU ATE O", "CANTOU COM", "TOCOU O",
    "GANHOU UM",
    "SAIU NA", "RIU PELA", "VIU UM", "FICOU TODO",
    "DEU UMA",
    "O", "SEGUIU O", "VIU UMA", "FEZ UMA", "CANTOU UM",
    "REMOU NO", "OLHOU O", "ERA UM", "VIU UM",
    "COMECOU A",
    "NA", "BRILHAVA A", "VIU UM", "CHUPOU UM",
    "GUARDOU NA",
    "O", "DEU UMA", "VIU UM", "CALCOU O", "TOCOU O"
};
static const char *verse_word[40] = {
    "BALAO", "VIOLAO", "GALINHA", "CASINHA", "CORACAO",
    "GATO", "SAPATO", "JANELA", "PANELA", "PATO",
    "CHAPEU", "MUSEU", "AMOR", "TAMBOR", "TROFEU",
    "JORNADA", "ESTRADA", "BONECO", "SECO", "RISADA",
    "MENINO", "DESTINO", "LUZ", "CRUZ", "HINO",
    "MAR", "LUAR", "POETA", "COMETA", "CANTAR",
    "JANELA", "VELA", "BALAO", "LIMAO", "PANELA",
    "CANTOR", "FLOR", "GATO", "SAPATO", "TAMBOR"
};
static const unsigned char verse_fam[40] = {
    0,0,1,1,0, 6,6,7,7,6, 2,2,3,3,2, 4,4,5,5,4,
    8,8,9,9,8, 10,10,11,11,10, 7,7,0,0,7, 3,3,6,6,3
};
static const char *pool_word[39] = {
    "BALAO","VIOLAO","CORACAO","LIMAO","BOTAO",
    "GALINHA","BOLINHA","CASINHA","FLORINHA",
    "CHAPEU","MUSEU","TROFEU",
    "AMOR","FLOR","TAMBOR","CANTOR",
    "JORNADA","ESTRADA","RISADA",
    "BONECO","SECO","ECO",
    "GATO","PATO","SAPATO",
    "JANELA","PANELA","VELA",
    "MENINO","HINO","DESTINO",
    "LUZ","CRUZ",
    "MAR","LUAR","CANTAR",
    "POETA","COMETA","GAVETA"
};
static const unsigned char pool_fam[39] = {
    0,0,0,0,0, 1,1,1,1, 2,2,2, 3,3,3,3, 4,4,4,
    5,5,5, 6,6,6, 7,7,7, 8,8,8, 9,9, 10,10,10,
    11,11,11
};
static const char *opt_word[3];
static void set_cell(int col, int row, unsigned char code)
{
    int gi;
    gi = row * 20;
    gi = gi + col;
    grid[gi] = code;
}
static void build_grid(void)
{
    int i, col;
    for (i = 0; i < 200; i++) grid[i] = 0;
    set_cell(1, 0, 9);
    set_cell(6, 0, 1); set_cell(12, 0, 14);
    set_cell(17, 0, 1); set_cell(9, 1, 14);
    /* folha do limerique */
    for (col = 8; col < 12; col++) {
        set_cell(col, 1, 11);
        set_cell(col, 2, 11);
        set_cell(col, 3, 11);
    }
    set_cell(9, 2, 16); set_cell(10, 3, 16);
    /* velas dos versos certos */
    for (i = 0; i < 5; i++) {
        col = 2 + i * 4;
        if (i < weight_no) set_cell(col, 1, 14);
        set_cell(col, 2, 12);
    }
    /* pena e tinteiro */
    set_cell(15, 2, 4); set_cell(16, 3, 5);
    set_cell(3, 3, 7); set_cell(3, 4, 8);
    set_cell(17, 4, 13);
#ifndef SG6
    for (col = 0; col < 20; col++)
        set_cell(col, 9, 6);
#endif
}
static int sb_shown;
static int grid_dirty;
static int info_hash(void)
{
    int h;
    h = board_no[0] * 1000 + board_no[1] * 100;
    h = h + slot_no * 10 + board_no[2];
    h = h + sel_no * 3 + phase_no;
    return h;
}
static void draw_options(void)
{
    int i, y;
    char buf[16];
    for (i = 0; i < 3; i++) {
        buf[0] = 0;
        if (i == slot_no) scat(buf, "> ");
        else scat(buf, "  ");
        scat(buf, opt_word[i]);
#ifdef SG6
        y = 22 + i * 4;
        fillr(0, y, 64, 3, C_BG);
        mini_text(8, y, buf, i == slot_no ? C_ACC : C_TXT);
#else
        y = 92 + i * 16;
        fillr(0, y - 2, 128, 14, C_BG);
        draw_text_xy(16, y, buf,
                     i == slot_no ? C_ACC : C_TXT, 2);
#endif
    }
}
static void draw_info_lines(void)
{
    char buf[24];
    int idx, fam;
    const char *txt;
    idx = board_no[0] * 5 + board_no[1];
    fam = verse_fam[idx];
    buf[0] = 0;
    txt = verse_pre[idx];
    scat(buf, txt);
    scat(buf, " ....");
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "V", board_no[1] + 1);
    scat(buf, " ");
    txt = hint_for(fam);
    {
        int pos, k;
        pos = slen(buf);
        k = 0;
        while (txt[k]) {
            buf[pos] = txt[k];
            pos++;
            k++;
        }
        buf[pos] = 0;
    }
    panel_line(2, buf, C_ACC);
    draw_options();
    sb_shown = info_hash();
}
static void draw_entities(void)
{
    int i, col, row;
    if (!grid_dirty) {
        if (info_hash() != sb_shown)
            draw_info_lines();
        return;
    }
    grid_dirty = 0;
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
    if (info_hash() != sb_shown)
        draw_info_lines();
    else
        draw_options();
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
    sb_shown = -1;
    grid_dirty = 0;
    draw_info_lines();
    panel_line(11, "O/P M ESCOLHE", C_TXT);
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
        panel_line(0, "LIMERIQUE PRONTO!", C_ACC);
    else
        panel_line(0, "FALTOU RIMA", C_ACC);
    panel_line(1, "LIMERICK WRITER", C_TXT);
    panel_line(2, "LIMERIQUES", C_TXT);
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
    cursor_x = slot_no;
    cursor_y = board_no[1];
    sel_x = slot_no;
    sel_y = sel_no;
    peeks_no = weight_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)board_no[1];
    inv_y[0] = (unsigned char)board_no[2];
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)sel_no;
    inv_y[1] = (unsigned char)time_left;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)time_left;
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)board_no[0];
    inv_y[4] = (unsigned char)slot_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)year_no;
    inv_y[5] = (unsigned char)weight_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)board_no[1];
    pat[7] = (unsigned char)sel_no;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)weight_no;
    pat[13] = (unsigned char)round_timer;
    pat[14] = (unsigned char)faltam;
}
static void new_verse(void)
{
    int idx, fam, i, p, guard, other;
    const char *w;
    idx = board_no[0] * 5 + board_no[1];
    fam = verse_fam[idx];
    board_no[2] = rnd(3);
    other = -1;
    for (i = 0; i < 3; i++) {
        if (i == board_no[2]) {
            w = verse_word[idx];
            opt_word[i] = w;
            board_no[3 + i] = -1;
        } else {
            p = 0;
            guard = 0;
            while (guard < 80) {
                guard++;
                p = rnd(39);
                if (pool_fam[p] != fam && p != other)
                    break;
            }
            other = p;
            w = pool_word[p];
            opt_word[i] = w;
            board_no[3 + i] = p;
        }
    }
    slot_no = 0;
    grid_dirty = 1;
    sb_shown = -1;
    sync_pat();
    hud_dirty = 1;
}
static void setup_round(void)
{
    int i, lim;
    pat[11]++;
    year_no++;
    if (opt_speed == 0) {
        budget_no = 90;
        round_timer = 4;
    } else if (opt_speed == 2) {
        budget_no = 40;
        round_timer = 2;
    } else {
        budget_no = 60;
        round_timer = 3;
    }
    ncats_no = budget_no;
    limit_no = 3;
    lim = board_no[10];
    for (i = 0; i < 64; i++) {
        board_no[i] = 0;
        card_state[i] = 0;
    }
    board_no[10] = lim;
    lim = rnd(8);
    if (year_no > 1 && lim == board_no[10])
        lim = lim + 1;
    if (lim > 7) lim = 0;
    board_no[10] = lim;
    board_no[0] = lim;
    board_no[1] = 0;
    weight_no = 0;
    sel_no = round_timer;
    hung_no = 0;
    time_left = budget_no;
    phase_no = 4;
    view_left = 0;
    act_cool = 4;
    new_verse();
    set_msg("ESCOLHA A RIMA!");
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
    pcursor_x = 1;
    pcursor_y = 0;
    setup_round();
    last_result = 0;
    fire_prev = 1; move_cool = 0;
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
    total_pts += 300;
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
        draw_field();
    }
}
static void move_sel(int delta)
{
    slot_no = slot_no + delta;
    if (slot_no < 0) slot_no = 2;
    if (slot_no > 2) slot_no = 0;
    pat[15] = 4;
    sfx_flag();
    sync_pat();
    hud_dirty = 1;
}
static void do_pick(void)
{
    ore_no++;
    turns_no++;
    if (slot_no == board_no[2]) {
        weight_no++;
        board_no[7]++;
        card_state[0]++;
        total_pts += 50;
        pat[15] = 6;
        sfx_ok();
        sync_score();
        if (weight_no >= 5) {
            total_pts += time_left * 2;
            sync_score();
            grid_dirty = 1;
            win_round("LIMERIQUE PRONTO!");
            return;
        }
        board_no[1]++;
        set_msg("RIMA CERTA!");
        new_verse();
        return;
    }
    sel_no--;
    board_no[6]++;
    pat[15] = 9;
    sfx_bad();
    time_left -= 5;
    if (time_left < 0) time_left = 0;
    set_msg("NAO RIMA!");
    sync_pat();
    hud_dirty = 1;
    if (sel_no <= 0) {
        lose_life("SEM TENTATIVAS!", 8);
        return;
    }
    if (time_left <= 0) {
        lose_life("TEMPO ESGOTADO!", 11);
        return;
    }
    new_verse();
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    fire = (input & MOVE_FIRE) ? 1 : 0;
    if (phase_no == 2) {
        fire_prev = fire;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else if (phase_no == 4) {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                move_sel(-1);
                move_cool = 3;
            } else if (input & MOVE_RIGHT) {
                move_sel(1);
                move_cool = 3;
            } else if (input & MOVE_UP) {
                move_sel(-1);
                move_cool = 3;
            } else if (input & MOVE_DOWN) {
                move_sel(1);
                move_cool = 3;
            }
        }
        if (fire && !fire_prev)
            do_pick();
        fire_prev = fire;
        if (phase_no == 4) {
            hung_no++;
            if (hung_no >= 30) {
                hung_no = 0;
                time_left--;
                sync_pat();
                hud_dirty = 1;
                if (time_left <= 0)
                    lose_life("TEMPO ESGOTADO!", 11);
            }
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
    panel_line(0, "LIMERICK WRITER", C_ACC);
    panel_line(1, "MONTE O POEMA", C_TXT);
    panel_line(2, "5 VERSOS AABBA", C_ACC);
    panel_line(3, "ESCOLHA A", C_TXT);
    panel_line(4, "PALAVRA QUE", C_ACC);
    panel_line(5, "RIMA", C_TXT);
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
    panel_line(1, "CADA VERSO PEDE", C_TXT);
    panel_line(2, "UMA RIMA:", C_ACC);
    panel_line(3, "VERSOS 1 2 5", C_TXT);
    panel_line(4, "RIMAM JUNTOS", C_ACC);
    panel_line(5, "3 E 4 TAMBEM", C_TXT);
    panel_line(6, "O/P ESCOLHE", C_ACC);
    panel_line(7, "M CONFIRMA", C_TXT);
    panel_line(8, "ERRO GASTA", C_ACC);
    panel_line(9, "TENTATIVA E 5S", C_TXT);
    panel_line(10, "COMPLETE O POEMA", C_ACC);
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
    round_no = 31001;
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
