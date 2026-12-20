/* LOSE YOUR SHIRT ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Trumpeter Taken
 * Prisoner nao tem edicao
 * ZX81/TS1000 confirmada nas
 * buscas: e fabula de Esopo,
 * sem jogo ZX81 localizado.
 * Substituto: Lose Your
 * Shirt!, de Steven Weston,
 * type-in ZX81 16K em
 * Sinclair Programs,
 * fevereiro de 1985, p. 56.
 * Corpo da edicao conferido:
 * versao computadorizada do
 * poquer, 5 cartas para o
 * jogador e 5 para o
 * computador, aposta apos ver
 * as cartas, troca de cartas
 * e regras usuais (pares,
 * sequencia, flush); nao e
 * Spectrum. Slug
 * lose-your-shirt livre no
 * catalogo, repo e todas
 * sequencias (com/sem hifen,
 * titulo, autor e fonte
 * conferidos; poker da
 * sequencia 21 e outro jogo,
 * de outra fonte). Pasta
 * reservada the-trumpeter-
 * taken-prisoner/ renomeada
 * apos confirmar destino
 * livre. Sem ROM/codigo/
 * arte/listagem copiados;
 * mecanica recriada da
 * descricao, com adaptacoes
 * declaradas: banca $100,
 * ante $5, apostas fechadas
 * 0/5/10/20/40 antes e
 * depois da troca de ate 3
 * cartas, CPU paga/corre/
 * aumenta conforme mao e
 * nivel, cota 6/10 maos
 * vencidas (B), 3 vidas
 * (banca zerada custa vida),
 * metade da cota da vida
 * extra, bonus 300 da cota
 * e 100 por vida.
 * Q inerte no teclado (baixo
 * do joystick 1). A nivel,
 * ESPACO pausa (ENTER/R/T),
 * H ajuda. Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 274, ZX 81. Modo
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
/* CG6: feltro verde,
 * cartas amarelas */
#define C_BG      0
#define C_FIELD   0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     0
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    2
#define C_PACK    2
#define C_SKIN    1
#define C_BEAM    1
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  1
#define C_PAREDE    0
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
    ld      (hl), 0x00  /* feltro verde CG6 */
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
        /* teclado: O/P recua/avanca,
         * A/Z sobe/desce, M atira.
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
/* Lose Your Shirt: poquer de
 * 5 cartas contra o
 * computador. Banca $100,
 * ante $5 por mao, aposta
 * antes e depois da troca
 * (0/5/10/20/40, O/P escolhe,
 * M/fogo confirma), troca de
 * ate 3 cartas (O/P cursor,
 * M marca, Z/baixo confirma;
 * no joystick, baixo), CPU
 * paga, corre ou aumenta
 * conforme a mao e o nivel,
 * showdown revela as cartas.
 * Vencer a mao soma o pote a
 * banca e pontos; cota 6/10
 * maos vencidas (B), 3 vidas
 * (banca zerada custa vida e
 * repoe $50), metade da cota
 * da vida extra, bonus 300
 * da cota e 100 por vida.
 * cursor_x = carta 0..4,
 * cursor_y = aposta 0..4,
 * grid[200] = cena 20x10
 * (0 vazio, 1..52 carta+1,
 * 53 verso, 54 cursor,
 * 55 troca, 56 ficha).
 * pat0=vencidas pat1=mao
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=cursor pat7=aposta
 * pat8=faltam pat9=fase
 * pat10=cena pat11=maos
 * pat12=vidas perdidas
 * pat13=categoria CPU
 * pat14=faltam pat15=evento
 * 1 venceu 5 metade 7 cota
 * 8 perdeu a mao
 * inv0 cursor inv1 aposta
 * inv2 banca/5, vidas
 * inv3 faltam/cota ok
 * inv4 cat jogador/CPU
 * inv5 pote/5, trocas
 * matches=vencidas
 * nsym=cota peeks=trocas mao
 * turns=apostas ore_price=
 * maos perdidas money=banca
 * mines=pote people=mao */
unsigned char grid[200];
static unsigned char prev_grid[200];
int money_no, people_no, mines_no, ore_no;
int prod_no, sat_no, ore_price, mine_price;
int food_spent, year_no;
static int ammo_no, ammo_total;
static unsigned char deck[52];
static unsigned char phand[5], chand[5];
static unsigned char pdisc[5];
static int deck_pos, pot_no, cpu_bank;
static int bet_idx, reveal_no, pending_no;
static int ptie[5], ctie[5];
static unsigned char shown_p[5], shown_c[5];
static int shown_cur, shown_bet, shown_phase;
static const int bet_tab[5] = {0, 5, 10, 20, 40};
static const char rank_ch[14] = "23456789TJQKA";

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
    w = money_no;
    if (w < 0) w = 0;
    if (w > 200) w = 200;
#ifdef SG6
    fillr(0, 4, 64, 1, C_BG);
    w = w * 64 / 200;
    if (w > 0) fillr(0, 4, w, 1, C_ACC);
#else
    fillr(0, 24, 128, 3, C_BG);
    w = w * 128 / 200;
    if (w > 0) fillr(0, 24, w, 3, C_ACC);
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
    pair(buf, " ", money_no);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "MAO", year_no);
    pair(buf, " POTE", pot_no);
    pair(buf, " A", bet_tab[bet_idx]);
    if (hud_force || !hud_same(buf, hud_cache[1])) {
        panel_line(2, buf, C_ACC);
        scopy(hud_cache[1], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    draw_bar();
    hud_force = 0;
    hud_dirty = 0;
}
/* avalia mao: categoria 0..8 e
 * desempate em tie[5] (passos
 * simples p/ o sccz80) */
static int eval_hand(unsigned char *h, int *tie)
{
    int cnt[13];
    int i, r, pairs, trips, quads, flush, straight, top;
    int used[13], pos, best, bc;
    for (r = 0; r < 13; r++) { cnt[r] = 0; used[r] = 0; }
    for (i = 0; i < 5; i++) {
        r = h[i];
        r = r % 13;
        cnt[r]++;
    }
    flush = 1;
    for (i = 1; i < 5; i++) {
        int s0, si;
        s0 = h[0]; s0 = s0 / 13;
        si = h[i]; si = si / 13;
        if (si != s0) flush = 0;
    }
    straight = 0; top = 0;
    for (r = 0; r <= 8; r++) {
        if (cnt[r] && cnt[r + 1] && cnt[r + 2]
            && cnt[r + 3] && cnt[r + 4]) {
            straight = 1; top = r + 4;
        }
    }
    if (cnt[12] && cnt[0] && cnt[1] && cnt[2] && cnt[3]) {
        straight = 1; top = 3;
    }
    pairs = 0; trips = 0; quads = 0;
    for (r = 0; r < 13; r++) {
        if (cnt[r] == 2) pairs++;
        if (cnt[r] == 3) trips++;
        if (cnt[r] == 4) quads++;
    }
    /* desempate: grupos maiores
     * primeiro, depois valor */
    pos = 0;
    while (pos < 5) {
        best = -1; bc = -1;
        for (r = 12; r >= 0; r--) {
            if (!used[r] && cnt[r] > bc) {
                bc = cnt[r]; best = r;
            }
        }
        used[best] = 1;
        for (i = 0; i < bc && pos < 5; i++)
            tie[pos++] = best;
    }
    if (straight && flush) { tie[0] = top; return 8; }
    if (quads) return 7;
    if (trips && pairs) return 6;
    if (flush) return 5;
    if (straight) { tie[0] = top; return 4; }
    if (trips) return 3;
    if (pairs == 2) return 2;
    if (pairs == 1) return 1;
    return 0;
}
static const char *cat_name(int c)
{
    if (c == 8) return "STRAIGHT FLUSH";
    if (c == 7) return "QUADRA";
    if (c == 6) return "FULL HOUSE";
    if (c == 5) return "FLUSH";
    if (c == 4) return "SEQUENCIA";
    if (c == 3) return "TRINCA";
    if (c == 2) return "DOIS PARES";
    if (c == 1) return "PAR";
    return "CARTA ALTA";
}
static int cmp_hands(void)
{
    int i;
    if (prod_no != sat_no)
        return prod_no > sat_no ? 1 : -1;
    for (i = 0; i < 5; i++) {
        if (ptie[i] != ctie[i])
            return ptie[i] > ctie[i] ? 1 : -1;
    }
    return 0;
}
static void build_grid(void)
{
    int i, col;
    for (i = 0; i < 200; i++) grid[i] = 0;
    for (i = 0; i < 5; i++) {
        col = 1 + i * 4;
        grid[20 + col] = reveal_no
            ? (unsigned char)(chand[i] + 1) : 53;
        grid[120 + col] = (unsigned char)(phand[i] + 1);
        if (pdisc[i]) grid[100 + col] = 55;
        if (phase_no == 2 && cursor_x == i)
            grid[160 + col] = 54;
    }
    if (phase_no == 1 || phase_no == 3) {
        for (i = 0; i < bet_idx; i++)
            grid[80 + 8 + i] = 56;
    }
}
static void draw_card(int i, int who, int code)
{
    /* who 0=CPU 1=jogador;
     * code 0..51 carta, 53 verso */
    int x, y, rank, suit;
    unsigned char ink;
    char s[2];
#ifdef SG6
    x = 4 + i * 12;
    y = who ? 28 : 13;
    fillr(x, y, 10, 9, C_BG);
    if (code == 53) {
        fillr(x + 1, y + 1, 8, 7, 2);
        fillr(x + 3, y + 3, 4, 3, 3);
        return;
    }
    fillr(x, y, 10, 9, 1);
    rank = code % 13;
    suit = code / 13;
    ink = (suit == 1 || suit == 2) ? 3 : 2;
    s[0] = rank_ch[rank]; s[1] = 0;
    mini_text(x + 1, y + 1, s, ink);
    fillr(x + 6, y + 5, 3, 3, ink);
    if (who && pdisc[i])
        mini_text(x + 3, y - 4, "X", 3);
    if (who && phase_no == 2 && cursor_x == i)
        fillr(x, y + 9, 10, 1, 3);
#else
    x = 7 + i * 24;
    y = who ? 104 : 50;
    fillr(x, y, 20, 30, C_BG);
    if (code == 53) {
        fillr(x + 2, y + 2, 16, 26, C_SUIT);
        fillr(x + 6, y + 9, 8, 12, C_ACC);
        return;
    }
    fillr(x, y, 20, 30, C_WIN);
    fillr(x, y, 20, 2, C_TXT);
    fillr(x, y + 28, 20, 2, C_TXT);
    fillr(x, y, 2, 30, C_TXT);
    fillr(x + 18, y, 2, 30, C_TXT);
    rank = code % 13;
    suit = code / 13;
#ifdef MONO
    ink = 0;
#else
    ink = (suit == 1 || suit == 2) ? 3 : 2;
#endif
    s[0] = rank_ch[rank]; s[1] = 0;
    draw_text_xy(x + 3, y + 4, s, ink, 2);
    /* naipe: bloco com recorte */
    fillr(x + 6, y + 18, 8, 8, ink);
    fillr(x + 9, y + 20, 2, 4, C_WIN);
    if (suit == 0 || suit == 3)
        fillr(x + 6, y + 18, 8, 2, C_WIN);
    if (who && pdisc[i])
        draw_text_xy(x + 6, y - 12, "X", C_ACC, 2);
    if (who && phase_no == 2 && cursor_x == i)
        fillr(x, y + 31, 20, 3, C_ACC);
#endif
}
static void draw_entities(void)
{
    int i, code;
    build_grid();
    for (i = 0; i < 5; i++) {
        code = reveal_no ? chand[i] : 53;
        if (shown_c[i] != (unsigned char)code
            || shown_phase != phase_no) {
            draw_card(i, 0, code);
            shown_c[i] = (unsigned char)code;
        }
        code = phand[i];
        if (shown_p[i] != (unsigned char)code
            || shown_cur != cursor_x
            || shown_phase != phase_no
            || shown_bet != bet_idx) {
            draw_card(i, 1, code);
            shown_p[i] = (unsigned char)code;
        }
    }
    shown_cur = cursor_x;
    shown_bet = bet_idx;
    shown_phase = phase_no;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
}
static void draw_arena(void)
{
    int i;
    for (i = 0; i < 5; i++) {
        shown_p[i] = 255;
        shown_c[i] = 255;
    }
    shown_cur = -1; shown_bet = -1; shown_phase = -1;
    draw_entities();
    panel_line(11, "O/P M Z TROCA", C_TXT);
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
        panel_line(1, "BANCA CHEIA!", C_ACC);
    else
        panel_line(1, "PERDEU CAMISA", C_ACC);
    panel_line(2, "LOSE YOUR SHIRT", C_TXT);
    panel_line(3, "MAOS VENCIDAS", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
        buf[0] = 0; pair(buf, "BANCA ", money_no);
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
    int faltam, i, nd;
    nd = 0;
    for (i = 0; i < 5; i++)
        if (pdisc[i]) nd++;
    peeks_no = nd;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)bet_idx;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)bet_tab[bet_idx];
    inv_y[1] = (unsigned char)phase_no;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)(money_no / 5);
    inv_y[2] = (unsigned char)lives_no;
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)prod_no;
    inv_y[4] = (unsigned char)sat_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)cursor_x;
    pat[7] = (unsigned char)bet_tab[bet_idx];
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)phase_no;
    pat[13] = (unsigned char)sat_no;
    pat[14] = (unsigned char)faltam;
    people_no = year_no;
    prod_no = prod_no;
    sat_no = sat_no;
    mine_price = cpu_bank;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)(pot_no / 5);
    inv_y[5] = (unsigned char)nd;
    sel_x = matches_no;
    sel_y = phase_no;
    ammo_no = money_no / 5;
    if (ammo_no < 0) ammo_no = 0;
    if (ammo_no > 40) ammo_no = 40;
    time_left = ammo_no * 30;
    cursor_y = bet_idx;
    ore_no = bet_idx;
}
static void shuffle_deal(void)
{
    int i, j, t;
    for (i = 0; i < 52; i++) deck[i] = (unsigned char)i;
    for (i = 51; i > 0; i--) {
        j = rnd(i + 1);
        t = deck[i]; deck[i] = deck[j];
        deck[j] = (unsigned char)t;
    }
    deck_pos = 0;
    for (i = 0; i < 5; i++) {
        phand[i] = deck[deck_pos++];
        chand[i] = deck[deck_pos++];
        pdisc[i] = 0;
    }
}
static void setup_round(void)
{
    pat[11]++;
    year_no++;
    if (cpu_bank < 50) cpu_bank = 100;
    money_no -= 5;
    cpu_bank -= 5;
    pot_no = 10;
    mines_no = pot_no;
    bet_idx = 1;
    cursor_x = 0;
    reveal_no = 0;
    shuffle_deal();
    prod_no = eval_hand(phand, ptie);
    sat_no = eval_hand(chand, ctie);
    ammo_total = 40;
    act_cool = 0;
    phase_no = 0;
    view_left = 30;
    sync_pat();
    set_msg("CARTAS NA MESA");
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
    matches_no = 0;
    done_no = 0;
    ore_price = 0;
    food_spent = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    money_no = 100;
    cpu_bank = 100;
    cursor_x = 0;
    cursor_y = 1;
    pcursor_x = 0;
    pcursor_y = 1;
    setup_round();
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_pending(int code)
{
    pending_no = code;
    phase_no = 9;
    view_left = 70;
    act_cool = 20;
    sync_pat();
    hud_dirty = 1;
}
static void apply_pending(void)
{
    int p;
    p = pending_no;
    pending_no = 0;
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
static void win_hand(const char *msg)
{
    matches_no++;
    done_no++;
    money_no += pot_no;
    total_pts += pot_no + prod_no * 10;
    pat[15] = 1;
    last_result = 1;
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
        end_pending(3);
    } else {
        end_pending(1);
    }
}
static void lose_hand(const char *msg)
{
    ore_price++;
    pat[15] = 8;
    last_result = 0;
    cpu_bank += pot_no;
    set_msg(msg);
    sfx_bad();
    if (money_no < 5) {
        lives_no--;
        pat[12]++;
        food_spent++;
        if (lives_no <= 0) {
            sync_pat();
            end_pending(2);
            return;
        }
        money_no = 50;
        set_msg("BANCA ZERO V-1");
    }
    sync_pat();
    end_pending(1);
}
static void showdown(void)
{
    int c;
    reveal_no = 1;
    prod_no = eval_hand(phand, ptie);
    sat_no = eval_hand(chand, ctie);
    shown_phase = -1;
    draw_entities();
    c = cmp_hands();
    if (c > 0) {
        win_hand(cat_name(prod_no));
    } else if (c < 0) {
        lose_hand(cat_name(sat_no));
    } else {
        money_no += pot_no / 2;
        set_msg("EMPATE DIVIDE");
        sfx_flag();
        sync_pat();
        end_pending(1);
    }
    hud_dirty = 1;
}
/* CPU paga a aposta? forca da
 * mao + nivel + blefe raro */
static int cpu_calls(int bet)
{
    int strength, limit;
    sat_no = eval_hand(chand, ctie);
    strength = sat_no * 20 + ctie[0];
    limit = 10 + opt_speed * 15;
    if (bet == 0) return 1;
    if (strength >= bet) return 1;
    if (bet <= limit && strength >= 8) return 1;
    if (opt_speed == 2 && rnd(6) == 0) return 1;
    return 0;
}
static void cpu_discard(void)
{
    int cnt[13], i, r, nd;
    for (r = 0; r < 13; r++) cnt[r] = 0;
    for (i = 0; i < 5; i++) {
        r = chand[i]; r = r % 13;
        cnt[r]++;
    }
    nd = 0;
    for (i = 0; i < 5 && nd < 3; i++) {
        r = chand[i]; r = r % 13;
        if (cnt[r] == 1 && r < 9 && sat_no < 4) {
            chand[i] = deck[deck_pos++];
            nd++;
        }
    }
    sat_no = eval_hand(chand, ctie);
}
static void confirm_bet(void)
{
    int bet;
    bet = bet_tab[bet_idx];
    if (bet > money_no) bet = money_no;
    turns_no++;
    if (bet > 0 && !cpu_calls(bet)) {
        reveal_no = 1;
        shown_phase = -1;
        draw_entities();
        win_hand("CPU CORREU!");
        return;
    }
    money_no -= bet;
    cpu_bank -= bet;
    pot_no += bet * 2;
    mines_no = pot_no;
    sfx_flag();
    if (phase_no == 1) {
        phase_no = 2;
        cursor_x = 0;
        set_msg("TROQUE 3 Z OK");
    } else {
        /* CPU aumenta com mao forte */
        if (sat_no >= 2 && cpu_bank >= 10
            && money_no >= 10 && opt_speed > 0) {
            cpu_bank -= 10;
            money_no -= 10;
            pot_no += 20;
            mines_no = pot_no;
            set_msg("CPU +10!");
            sfx_bad();
        }
        showdown();
        return;
    }
    sync_pat();
    hud_dirty = 1;
}
static void confirm_discard(void)
{
    int i, nd;
    nd = 0;
    for (i = 0; i < 5; i++) {
        if (pdisc[i]) {
            phand[i] = deck[deck_pos++];
            pdisc[i] = 0;
            nd++;
        }
    }
    food_spent += nd;
    cpu_discard();
    prod_no = eval_hand(phand, ptie);
    phase_no = 3;
    bet_idx = 1;
    shown_phase = -1;
    set_msg("APOSTA FINAL!");
    sfx_flag();
    sync_pat();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, i, nd;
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
            set_msg("SUA APOSTA!");
            sync_pat();
            hud_dirty = 1;
        }
    } else if (phase_no == 9) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (phase_no == 2) {
                if (input & MOVE_LEFT) {
                    if (cursor_x > 0) cursor_x--;
                    move_cool = 4;
                } else if (input & MOVE_RIGHT) {
                    if (cursor_x < 4) cursor_x++;
                    move_cool = 4;
                }
            } else {
                if (input & MOVE_LEFT) {
                    if (bet_idx > 0) bet_idx--;
                    move_cool = 4;
                } else if (input & MOVE_RIGHT) {
                    if (bet_idx < 4) bet_idx++;
                    move_cool = 4;
                }
            }
            if (move_cool) {
                sync_pat();
                hud_dirty = 1;
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev && act_cool == 0) {
            act_cool = 6;
            if (phase_no == 2) {
                nd = 0;
                for (i = 0; i < 5; i++)
                    if (pdisc[i]) nd++;
                if (pdisc[cursor_x]) {
                    pdisc[cursor_x] = 0;
                    sfx_flag();
                } else if (nd < 3) {
                    pdisc[cursor_x] = 1;
                    sfx_ok();
                } else {
                    sfx_bad();
                }
                shown_phase = -1;
                sync_pat();
                hud_dirty = 1;
            } else {
                confirm_bet();
                if (phase_no == 9) {
                    draw_entities();
                    if (hud_dirty) draw_hud();
                    return;
                }
            }
        }
        fire_prev = fire;
        if (phase_no == 2 && (input & MOVE_DOWN)
            && act_cool == 0) {
            act_cool = 6;
            confirm_discard();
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
    scat(buf, opt_lives ? "6" : "10");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "LOSE YOUR", C_ACC);
    panel_line(1, "SHIRT POQUER", C_TXT);
    panel_line(2, "BANCA100 ANTE5", C_ACC);
    panel_line(3, "O/P APOSTA M", C_TXT);
    panel_line(4, "TROCA 3 Z OK", C_ACC);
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
    panel_line(1, "APOSTE 0 A 40", C_TXT);
    panel_line(2, "CPU PAGA OU CORRE", C_ACC);
    panel_line(3, "TROCA 3 CARTAS", C_TXT);
    panel_line(4, "APOSTA E SHOW", C_ACC);
    panel_line(5, "PAR SEQUENCIA", C_TXT);
    panel_line(6, "FLUSH FULL QUADRA", C_ACC);
    panel_line(7, "BANCA ZERO V-1", C_TXT);
    panel_line(8, "METADE VIDA +1", C_ACC);
    panel_line(9, "CPU ESPERTA", C_TXT);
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
    round_no = 27401;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 0; cursor_y = 1;
    pcursor_x = 0; pcursor_y = 1;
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
