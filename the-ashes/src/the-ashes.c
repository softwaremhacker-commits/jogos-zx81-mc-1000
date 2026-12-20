/* THE ASHES ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Boar and the Ass nao
 * tem edicao ZX81/TS1000
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: The Ashes,
 * listagem ZX81 de Tim
 * Hartnell em Getting
 * Acquainted With Your ZX81
 * (Creative Computing Press,
 * 1982; copyright UK 1981),
 * p. 51 (sumario do livro):
 * a serie de cricket entre
 * Inglaterra e Australia
 * pela urna das cinzas.
 * Slug the-ashes livre no
 * catalogo, repo e todas as
 * sequencias (variantes
 * ashes conferidas). Pasta
 * reservada the-boar-and-
 * the-ass/ renomeada apos
 * confirmar destino livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo e da
 * descricao publica, com
 * adaptacoes declaradas:
 * rebater em tempo real a
 * bola lancada, linha e
 * efeito por nivel, tiro
 * normal/alto/defesa, bola
 * larga vale 1, queda custa
 * vida, cota de 60 ou 100
 * corridas, metade da cota
 * da vida extra, bonus 300
 * da cota e 100 por vida.
 * Nivel A, cota B, H ajuda,
 * 3 vidas. Q inerte no
 * teclado (baixo do joystick
 * 1). ESPACO pausa
 * (ENTER/R/T). Quem comeca
 * escolhe controle, sem
 * misturar. pt-BR sem
 * acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 299, ZX 81. Modo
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
/* CG6: campo verde, pitch e
 * Inglaterra amarelos,
 * Australia e bola vermelhos */
#define C_BG      0
#define C_FIELD   0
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
    ld      (hl), 0x00  /* fundo verde CG6 */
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
        /* teclado: O/P move o bate,
         * A alto, Z defesa, M rebate.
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
/* The Ashes: rebater contra
 * a Australia ate a cota de
 * 60 ou 100 corridas e erguer
 * a urna. O lancador corre e
 * solta a bola numa linha
 * (marcador no pitch); O/P
 * move o rebatedor, A tiro
 * alto, Z defesa, M/fogo
 * rebate. Qualidade do tiro
 * pela distancia do bate a
 * linha e pelo instante do
 * golpe (ideal perto do fim
 * do percurso): perfeito e
 * limite de 4 (6 no tiro
 * alto), bom 2-3, razoavel 1,
 * fraco defende sem corrida,
 * borda e pega atras, tiro
 * alto mal dado e pego no
 * campo, bola no toco sem
 * toque derruba o wicket.
 * Bola larga deixada vale 1
 * corrida e nao conta no
 * over de 6 bolas. Queda
 * custa vida (3 vidas);
 * metade da cota da vida
 * extra; cota da bonus 300
 * + 100 por vida. Nivel muda
 * velocidade, corrida do
 * lancador e efeito lateral
 * da bola (facil sem efeito).
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * grid 20x10: 0 campo,
 * 1 pitch, 2 corda, 3 defesa,
 * 4 lancador, 5 rebatedor,
 * 6 bate, 7 bola, 8 toco,
 * 9 queda, 11 bandeira do
 * progresso, 12 urna,
 * 13 linha do crease,
 * 14 marcador da linha,
 * 15 pega (X), 16 torcida,
 * 18 guarda do wicket,
 * 20 barra de corridas.
 * pat0=corridas pat1=over
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=bate x pat7=bola x
 * pat8=faltam pat9=bolas
 * pat10=cena pat11=partidas
 * pat12=quedas pat13=veloc.
 * pat14=faltam
 * pat15=evento 1 over 2 pega
 * 3 defesa 4 larga 5 metade
 * 6 limite 7 cota 8 bowled
 * 9 corridas
 * inv0 bate/bola linha
 * inv1 bola x/posicao
 * inv2 vidas/corridas
 * inv3 faltam/cota ok
 * inv4 corridas/bolas
 * inv5 nivel/tiro
 * matches=corridas nsym=cota
 * hung=bolas year=over
 * ore=limites ore_price=quedas
 * limit=velocidade base
 * slot0 bola x slot1 bate x
 * slot2 posicao slot3 tiro
 * slot4 corridas slot5 larga
 * slot6 bolas slot7 veloc.
 * slot8 cota
 * stock0 corridas stock1 bolas
 * stock2 ultima corrida
 */
unsigned char grid[200];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int ex, row_y;
static int bomb_on, bomb_x, bomb_y;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_state, spar_x, spar_timer, spar_target;
int stock_no[3];
int slot_item[9];
static int q_entry, q_pic, q_correct, q_off;
static int q_step, q_cat;
static int opt_dirty;
static int bat_x, ball_x, ball_pos, ball_speed;
static int shot_v, swung, swing_left, shifted;
static int swing_dir, windup_max, last_runs;
static int fly_x, fly_y, fly_dx, fly_dy;
static int anim_state, anim_timer;
static int rounds_left, rounds_max;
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
static void panel_pair(int row, const char *label,
                       int v, unsigned char c)
{
    char buf[20];
    buf[0] = 0;
    pair(buf, label, v);
    panel_line(row, buf, c);
}
static void msg_pair(const char *label, int v)
{
    char buf[20];
    buf[0] = 0;
    pair(buf, label, v);
    set_msg(buf);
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
static unsigned char cell_color(int code)
{
#ifdef MONO
    if (code == 0) return 1;
    return 0;
#else
    static const unsigned char tab[21] = {
#ifdef SG6
        0,1,3,3,3,1,1,3,1,3,2,
        3,1,1,3,3,2,2,3,1,1
#else
        0,1,3,3,3,1,1,3,1,3,2,
        3,1,1,3,3,2,2,3,1,1
#endif
    };
    unsigned char v;
    v = tab[code];
    return v;
#endif
}
static void draw_cell(int col, int row)
{
    int code, x, y, idx;
    unsigned char cc;
    idx = row * 20;
    idx += col;
    code = grid[idx];
    cc = cell_color(code);
#ifdef SG6
    x = 2 + col * 3;
    y = 11 + row;
    fillr(x, y, 3, 1, C_BG);
    if (code != 0) {
        fillr(x, y, 3, 1, cc);
    }
#else
    x = 4 + col * 6;
    y = 48 + row * 8;
    fillr(x, y, 6, 8, C_BG);
    if (code == 1) {
        /* pitch */
        fillr(x, y, 6, 8, cc);
    } else if (code == 2) {
        /* corda do limite */
        fillr(x, y + 3, 6, 2, cc);
        fillr(x + 2, y + 1, 2, 6, cc);
    } else if (code == 3 || code == 4 ||
               code == 18) {
        /* jogador: cabeca, corpo, pernas */
        fillr(x + 2, y, 2, 2, C_TXT);
        fillr(x + 1, y + 2, 4, 3, cc);
        fillr(x + 1, y + 5, 2, 3, cc);
        fillr(x + 4, y + 5, 1, 3, cc);
        if (code == 4)
            fillr(x + 5, y + 1, 1, 3, cc);
        if (code == 18) {
            fillr(x, y + 4, 1, 2, C_TXT);
            fillr(x + 5, y + 4, 1, 2, C_TXT);
        }
    } else if (code == 5) {
        /* rebatedor com capacete */
        fillr(x + 1, y, 4, 2, cc);
        fillr(x + 2, y + 2, 2, 1, C_TXT);
        fillr(x + 1, y + 3, 4, 3, cc);
        fillr(x + 1, y + 6, 2, 2, C_TXT);
        fillr(x + 4, y + 6, 1, 2, C_TXT);
    } else if (code == 6) {
        /* bate */
        fillr(x + 2, y, 2, 8, cc);
        fillr(x + 1, y + 4, 4, 4, cc);
    } else if (code == 7) {
        /* bola */
        fillr(x + 2, y + 2, 3, 4, cc);
        fillr(x + 1, y + 3, 5, 2, cc);
    } else if (code == 8) {
        /* toco: tres estacas */
        fillr(x, y + 1, 1, 7, cc);
        fillr(x + 2, y + 1, 1, 7, cc);
        fillr(x + 4, y + 1, 1, 7, cc);
        fillr(x, y, 6, 1, C_ACC);
    } else if (code == 9) {
        fillr(x, y, 6, 8, cc);
        fillr(x + 2, y + 2, 2, 4, C_TXT);
    } else if (code == 11) {
        /* bandeira */
        fillr(x + 1, y, 1, 8, C_TXT);
        fillr(x + 2, y, 4, 3, cc);
    } else if (code == 12) {
        /* urna */
        fillr(x + 2, y, 2, 1, cc);
        fillr(x + 1, y + 1, 4, 4, cc);
        fillr(x + 2, y + 5, 2, 2, cc);
        fillr(x + 1, y + 7, 4, 1, cc);
    } else if (code == 13) {
        fillr(x, y + 3, 6, 2, cc);
    } else if (code == 14) {
        /* marcador da linha */
        fillr(x + 2, y, 2, 8, cc);
        fillr(x, y + 2, 6, 2, cc);
    } else if (code == 15) {
        /* X da pega */
        fillr(x, y + 1, 2, 2, cc);
        fillr(x + 4, y + 1, 2, 2, cc);
        fillr(x + 2, y + 3, 2, 2, cc);
        fillr(x, y + 5, 2, 2, cc);
        fillr(x + 4, y + 5, 2, 2, cc);
    } else if (code == 16) {
        /* torcida */
        fillr(x + 1, y + 1, 2, 2, cc);
        fillr(x + 4, y + 3, 2, 2, C_TXT);
        fillr(x + 1, y + 5, 2, 2, C_ACC);
    } else if (code == 20) {
        fillr(x, y + 2, 6, 4, cc);
    } else if (code != 0) {
        fillr(x, y, 6, 8, cc);
    }
#endif
}
static void set_cell(int col, int row, int code)
{
    int idx;
    idx = row * 20;
    idx += col;
    grid[idx] = (unsigned char)code;
}
static void build_grid(void)
{
    int i, c, r, bars, brow;
    static const unsigned char fx[8] = {
        3, 16, 2, 17, 4, 15, 6, 13
    };
    static const unsigned char fy[8] = {
        2, 2, 5, 5, 7, 7, 1, 1
    };
    for (i = 0; i < 200; i++) grid[i] = 0;
    /* torcida e bandeiras do progresso */
    for (c = 0; c < 20; c++)
        set_cell(c, 0, 16);
    bars = 0;
    if (nsym_no > 0)
        bars = matches_no * 20 / nsym_no;
    if (bars > 20) bars = 20;
    for (c = 0; c < bars; c++)
        set_cell(c, 0, 11);
    /* corda lateral e de fundo */
    for (r = 1; r < 9; r++) {
        set_cell(0, r, 2);
        set_cell(19, r, 2);
    }
    for (c = 0; c < 20; c++)
        set_cell(c, 9, 2);
    /* pitch e creases */
    for (r = 1; r < 9; r++) {
        set_cell(9, r, 1);
        set_cell(10, r, 1);
    }
    for (c = 8; c < 12; c++) {
        set_cell(c, 2, 13);
        set_cell(c, 8, 13);
    }
    /* defesa australiana */
    for (i = 0; i < 8; i++) {
        c = fx[i];
        r = fy[i];
        set_cell(c, r, 3);
    }
    /* urnas nos cantos do campo */
    set_cell(1, 1, 12);
    set_cell(18, 1, 12);
    /* lancador (corre no windup) */
    r = 1;
    if (anim_state == 0)
        r = 1 + ((frame_no >> 3) & 1);
    set_cell(10, r, 4);
    /* marcador da linha da bola */
    if (phase_no == 1 && anim_state == 0)
        set_cell(ball_x, 3, 14);
    /* bola em viagem */
    if (phase_no == 1 && anim_state == 1) {
        brow = 2 + ball_pos * 6 / 100;
        if (brow > 8) brow = 8;
        set_cell(ball_x, brow, 7);
    }
    /* bola voando apos o tiro */
    if (phase_no == 4 && fly_x >= 0 &&
        fly_x < 20 && fly_y >= 0 && fly_y < 10)
        set_cell(fly_x, fly_y, 7);
    /* rebatedor e bate */
    set_cell(bat_x, 8, 5);
    if (swing_left > 0) {
        if (bat_x + 1 < 20)
            set_cell(bat_x + 1, 7, 6);
    } else if (bat_x + 1 < 20) {
        set_cell(bat_x + 1, 8, 6);
    }
    /* toco e guarda */
    set_cell(9, 9, 8);
    set_cell(10, 9, 8);
    set_cell(12, 9, 18);
    if (boom_left > 0) {
        set_cell(boom_x, boom_y, 9);
        set_cell(10, 9, 9);
    }
}
static const char *shot_name(void)
{
    if (shot_v == 1) return "ALTO";
    if (shot_v == 2) return "DEFESA";
    return "NORMAL";
}
static void draw_options(void)
{
    int i, col, row;
    char buf[16];
    const char *t;
#ifdef SG6
    rect_el(0, 22, 64, 5, C_BG);
    rect_el(0, 28, 64, 5, C_BG);
#else
    rect(0, 130, 128, 14, C_BG);
    rect(0, 144, 128, 14, C_BG);
#endif
    for (i = 0; i < 4; i++) {
        col = i % 2;
        row = i / 2;
        buf[0] = 0;
        if (i == 0) {
            scat(buf, "CORR ");
            pair(buf, "", matches_no);
        } else if (i == 1) {
            scat(buf, "QUEDA ");
            pair(buf, "", ore_price);
        } else if (i == 2) {
            scat(buf, "OVER ");
            pair(buf, "", year_no);
        } else {
            t = shot_name();
            scat(buf, t);
        }
#ifdef SG6
        draw_text_xy(1 + col * 32, 22 + row * 6, buf,
                     i == 3 ? C_ACC : C_TXT, 1);
#else
        draw_text_xy(2 + col * 64, 132 + row * 14,
                     buf, i == 3 ? C_ACC : C_TXT, 2);
#endif
    }
    opt_dirty = 0;
}
static int sb_shown;
static int info_key(void)
{
    return matches_no + hung_no * 1000
        + shot_v * 100000 + opt_speed * 1000000
        + bomb_on * 10000000 + year_no * 100;
}
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "OVER");
    pair(buf, "", year_no);
    pair(buf, " BOLA", (hung_no % 6) + 1);
    scat(buf, "/6");
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    if (bomb_on) {
        scat(buf, "BOLA LARGA");
    } else if (ball_x == 9 || ball_x == 10) {
        scat(buf, "NO TOCO!");
    } else {
        scat(buf, "ALVO");
        pair(buf, "", nsym_no);
        pair(buf, " FALTAM", nsym_no - matches_no);
    }
    panel_line(2, buf, C_ACC);
    sb_shown = info_key();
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
    key = info_key();
    if (sb_shown != key) {
        draw_info_lines();
        opt_dirty = 1;
    }
    if (opt_dirty)
        draw_options();
}
static void draw_arena(void)
{
    int i, col, row;
#ifdef SG6
    fillr(0, 21, 64, 1, C_TXT);
#else
    fillr(2, 46, 124, 2, C_TXT);
    fillr(2, 128, 124, 2, C_TXT);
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
    draw_options();
#ifdef SG6
    text_at(38, "O/P MOVE M BATE", C_TXT);
#else
    panel_line(11, "O/P MOVE M BATE", C_TXT);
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
static void draw_credit(int row);
static void finish_game(int won)
{
    last_result = won;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "URNA E SUA!", C_ACC);
    else
        panel_line(1, "SEM WICKETS!", C_ACC);
    panel_line(2, "THE ASHES", C_TXT);
    {
        char buf[24];
        buf[0] = 0; scat(buf, "CORR ");
        pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
        panel_pair(5, "BOLAS ", hung_no, C_TXT);
        panel_pair(6, "PLACAR ", total_pts, C_TXT);
        panel_pair(7, "RECORD ", (int)hi_score,
                   C_ACC);
    }
    panel_line(8, "ENTER VOLTA", C_ACC);
    draw_credit(9);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void sync_pat(void)
{
    int faltam, i;
    q_entry = ball_x;
    q_pic = bat_x;
    q_cat = last_runs;
    q_step = anim_state;
    round_timer = ball_pos;
    cursor_x = bat_x;
    cursor_y = ball_x;
    slot_no = bat_x;
    bomb_x = ball_x;
    bomb_y = ball_pos;
    row_y = year_no;
    stock_no[0] = matches_no;
    stock_no[1] = hung_no;
    stock_no[2] = last_runs;
    for (i = 0; i < 6; i++) inv_on[i] = 1;
    inv_x[0] = (unsigned char)bat_x;
    inv_y[0] = (unsigned char)ball_x;
    inv_x[1] = (unsigned char)ball_x;
    inv_y[1] = (unsigned char)ball_pos;
    inv_x[2] = (unsigned char)lives_no;
    inv_y[2] = (unsigned char)matches_no;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_x[4] = (unsigned char)matches_no;
    inv_y[4] = (unsigned char)hung_no;
    inv_x[5] = (unsigned char)opt_speed;
    inv_y[5] = (unsigned char)shot_v;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)bat_x;
    pat[7] = (unsigned char)ball_x;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)hung_no;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
    slot_item[0] = ball_x;
    slot_item[1] = bat_x;
    slot_item[2] = ball_pos;
    slot_item[3] = shot_v;
    slot_item[4] = matches_no;
    slot_item[5] = bomb_on;
    slot_item[6] = hung_no;
    slot_item[7] = ball_speed;
    slot_item[8] = nsym_no;
}
static void new_ball(void)
{
    ball_x = 7 + rnd(6);
    if (rnd(8) == 0)
        ball_x = rnd(2) ? 6 : 13;
    ball_pos = 0;
    ball_speed = limit_no + rnd(2);
    swing_dir = 0;
    if (opt_speed == 1)
        swing_dir = rnd(3) - 1;
    else if (opt_speed == 2) {
        swing_dir = rnd(3) - 1;
        if (swing_dir == 0) swing_dir = 1;
    }
    shifted = 0;
    shot_v = 0;
    swung = 0;
    swing_left = 0;
    anim_state = 0;
    anim_timer = windup_max;
    fly_x = -1;
    fly_y = -1;
    bomb_on = (ball_x <= 6 || ball_x >= 13)
        ? 1 : 0;
    sync_pat();
    opt_dirty = 1;
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    pat[11] = (unsigned char)games;
    nsym_no = opt_lives ? 60 : 100;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    lives_no = 3;
    total_pts = 0;
    year_no = 1;
    hung_no = 0;
    q_off = 0;
    ex = 0;
    last_runs = 0;
    bat_x = 9;
    boom_left = 0;
    act_cool = 0;
    sb_shown = -1;
    if (opt_speed == 0) {
        limit_no = 3;
        windup_max = 42;
    } else if (opt_speed == 2) {
        limit_no = 5;
        windup_max = 28;
    } else {
        limit_no = 4;
        windup_max = 34;
    }
    rounds_max = windup_max;
    rounds_left = windup_max;
    new_ball();
    set_msg("REBATA!");
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 20;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 4;
    view_left = 32;
    act_cool = 20;
    sync_pat();
    hud_dirty = 1;
}
/* kind: 0 corridas, 1 pega,
 * 2 bowled, 3 larga, 4 defesa */
static void settle_ball(int kind, int runs)
{
    int pts, hurt;
    pts = 0;
    hurt = 0;
    last_runs = runs;
    q_correct = runs > 0 ? 1 : 0;
    if (kind == 3) {
        runs = 1;
        last_runs = 1;
        pts = 10;
        pat[15] = 4;
        set_msg("LARGA +1");
        sfx_ok();
    } else {
        hung_no++;
        if (kind == 1) {
            hurt = 1;
            pat[15] = 2;
            set_msg("PEGO! QUEDA");
            sfx_bad();
            fly_x = bat_x;
            fly_y = 7;
            fly_dx = 0;
            fly_dy = -1;
        } else if (kind == 2) {
            hurt = 1;
            pat[15] = 8;
            set_msg("BOWLED! QUEDA");
            sfx_boom();
            boom_x = 9;
            boom_y = 9;
            boom_left = 32;
            fly_x = -1;
            fly_y = -1;
        } else if (kind == 4) {
            pat[15] = 3;
            set_msg("DEFESA!");
            sfx_ok();
            fly_x = bat_x;
            fly_y = 7;
            fly_dx = bat_x <= 9 ? -1 : 1;
            fly_dy = 0;
        } else if (runs >= 4) {
            ore_no++;
            ex++;
            pts = runs * 10 + 20;
            if (runs >= 6) pts += 10;
            pat[15] = 6;
            if (runs >= 6)
                msg_pair("SEIS! +", pts);
            else
                msg_pair("QUATRO! +", pts);
            sfx_fanfare();
            fly_x = bat_x;
            fly_y = 7;
            fly_dx = bat_x <= 9 ? -1 : 1;
            fly_dy = -1;
        } else if (runs > 0) {
            ex = 0;
            pts = runs * 10;
            pat[15] = 9;
            msg_pair("CORRIDAS +", pts);
            sfx_ok();
            fly_x = bat_x;
            fly_y = 7;
            fly_dx = bat_x <= 9 ? -1 : 1;
            fly_dy = -1;
        } else {
            ex = 0;
            pat[15] = 3;
            set_msg("SEM CORRIDA");
            sfx_bad();
            fly_x = bat_x;
            fly_y = 7;
            fly_dx = bat_x <= 9 ? -1 : 1;
            fly_dy = 0;
        }
    }
    matches_no += runs;
    total_pts += pts;
    year_no = hung_no / 6 + 1;
    if (hurt) {
        lives_no--;
        ore_price++;
        pat[12]++;
        q_off++;
    }
    if (matches_no * 2 >= nsym_no && !pat[2] &&
        matches_no < nsym_no) {
        pat[2] = 1;
        if (lives_no < 9) lives_no++;
        if (!hurt) {
            pat[15] = 5;
            set_msg("METADE VIDA+1");
        }
    }
    sync_score();
    sync_pat();
    opt_dirty = 1;
    hud_dirty = 1;
    if (matches_no >= nsym_no) {
        if (!pat[2]) pat[2] = 1;
        total_pts += 300;
        pat[15] = 7;
        sync_score();
        sfx_fanfare();
        set_msg("COTA CUMPRIDA!");
        sync_pat();
        end_pending(3);
    } else if (lives_no <= 0) {
        sync_pat();
        end_pending(2);
    } else {
        if (kind != 3 && hung_no % 6 == 0 &&
            hung_no > 0 && !hurt && runs == 0)
            pat[15] = 1;
        sync_pat();
        end_pending(4);
    }
    opt_dirty = 1;
    hud_dirty = 1;
}
static void swing_bat(void)
{
    int dx, terr, q, runs;
    swung = 1;
    swing_left = 8;
    if (ball_pos < 55) {
        set_msg("CEDO DEMAIS!");
        sfx_bad();
        sync_pat();
        hud_dirty = 1;
        return;
    }
    dx = bat_x - ball_x;
    if (dx < 0) dx = -dx;
    terr = ball_pos - 87;
    if (terr < 0) terr = -terr;
    q = 100 - dx * 22 - terr * 2;
    if (shot_v == 2) q += 25;
    if (shot_v == 1) q -= 5;
    if (q < 36 && dx > 1) {
        /* nao tocou: a bola segue */
        set_msg("NAO TOCOU!");
        sfx_bad();
        sync_pat();
        hud_dirty = 1;
        return;
    }
    if (shot_v == 2) {
        if (q >= 52)
            settle_ball(0, rnd(2));
        else
            settle_ball(4, 0);
        return;
    }
    if (q >= 88) {
        runs = shot_v == 1 ? 6 : 4;
        settle_ball(0, runs);
    } else if (shot_v == 1 && q < 80) {
        settle_ball(1, 0);
    } else if (q >= 72) {
        settle_ball(0, 2 + rnd(2));
    } else if (q >= 52) {
        settle_ball(0, 1);
    } else if (q >= 36) {
        settle_ball(4, 0);
    } else {
        settle_ball(1, 0);
    }
}
static void move_bat(int dx)
{
    bat_x += dx;
    if (bat_x < 7) bat_x = 7;
    if (bat_x > 12) bat_x = 12;
    ay_tone(0, 150 + bat_x * 8, 6);
    sfx_left = 2;
    sync_pat();
    hud_dirty = 1;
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
        new_ball();
        phase_no = 1;
        hud_dirty = 1;
    }
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (boom_left > 0) boom_left--;
    if (swing_left > 0) swing_left--;
    fire = (input & MOVE_FIRE) ? 1 : 0;
    if (phase_no == 0) {
        fire_prev = fire;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
            sync_pat();
        }
    } else if (phase_no == 4) {
        fire_prev = fire;
        if ((frame_no & 3) == 0 && fly_x >= 0) {
            fly_x += fly_dx;
            fly_y += fly_dy;
            if (fly_y < 0) fly_y = 0;
        }
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            draw_entities();
            if (hud_dirty) draw_hud();
            return;
        }
    } else if (phase_no == 1) {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                move_cool = 5;
                move_bat(-1);
            } else if (input & MOVE_RIGHT) {
                move_cool = 5;
                move_bat(1);
            }
        }
        if (input & MOVE_UP) {
            if (shot_v != 1) {
                shot_v = 1;
                opt_dirty = 1;
                sync_pat();
            }
        } else if (input & MOVE_DOWN) {
            if (shot_v != 2) {
                shot_v = 2;
                opt_dirty = 1;
                sync_pat();
            }
        }
        if (fire && !fire_prev &&
            anim_state == 1 && !swung) {
            swing_bat();
        }
        fire_prev = fire;
        if (phase_no == 1) {
            if (anim_state == 0) {
                if (anim_timer > 0) anim_timer--;
                rounds_left = anim_timer;
                if (anim_timer == 0) {
                    anim_state = 1;
                    ball_pos = 0;
                    sfx_flag();
                    sync_pat();
                }
            } else {
                ball_pos += ball_speed;
                if (!shifted && ball_pos >= 50) {
                    shifted = 1;
                    ball_x += swing_dir;
                    if (ball_x < 6) ball_x = 6;
                    if (ball_x > 13) ball_x = 13;
                    bomb_on = (ball_x <= 6 ||
                               ball_x >= 13)
                        ? 1 : 0;
                }
                sync_pat();
                if (ball_pos >= 100) {
                    if (!swung && bomb_on) {
                        settle_ball(3, 0);
                    } else if (ball_x == 9 ||
                               ball_x == 10) {
                        settle_ball(2, 0);
                    } else {
                        settle_ball(4, 0);
                    }
                }
            }
        }
    }
    draw_entities();
    if (msg_tick > 0) msg_tick--;
    if (hud_dirty) draw_hud();
}
static const char *speed_name(void)
{
    static const char *names[3] = {
        "FACIL", "NORMAL", "DIFICIL"
    };
    const char *t;
    t = names[opt_speed];
    return t;
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A NIVEL ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B COTA ");
    scat(buf, opt_lives ? "60" : "100");
    scat(buf, " CORR");
    panel_line(7, buf, C_TXT);
}
static const char *credit_lines[3] = {
    "PREPARADO POR", "MARCELO COELHO", "SILVA"
};
static void draw_credit(int row)
{
    int i;
    const char *t;
    for (i = 0; i < 3; i++) {
        t = credit_lines[i];
        panel_line(row + i, t, C_TXT);
    }
}
static void draw_title(void)
{
    static const char *lines[6] = {
        "THE ASHES", "ING X AUS",
        "A URNA EM JOGO",
        "REBATA A BOLA",
        "ATE A COTA",
        "O/P MOVE M BATE"
    };
    int i;
    const char *t;
    hud_force = 1;
    clear_screen();
    for (i = 0; i < 6; i++) {
        t = lines[i];
        panel_line(i, t, i % 2 ? C_TXT : C_ACC);
    }
    draw_title_status();
    panel_line(8, "ENTER JOGA", C_ACC);
    draw_credit(9);
}
static void draw_help(void)
{
    static const char *lines[12] = {
        "AJUDA", "O/P MOVE BATE",
        "M REBATE",
        "A TIRO ALTO", "Z DEFESA",
        "MARCA A LINHA",
        "PERFEITO 4 OU 6",
        "BORDA E PEGA",
        "LARGA VALE 1",
        "QUEDA CUSTA VIDA",
        "METADE VIDA+1",
        "ENTER VOLTA"
    };
    int i;
    const char *t;
    hud_force = 1;
    clear_screen();
    for (i = 0; i < 12; i++) {
        t = lines[i];
        panel_line(i, t, i % 2 ? C_TXT : C_ACC);
    }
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
    round_no = 29901;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 0; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 9; cursor_y = 9;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 60;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("REBATA!");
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
