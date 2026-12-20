/* OXYGEN ALERT ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Shepherd's Boy and the
 * Wolf nao tem edicao ZX81/
 * TS1000 confirmada nas
 * buscas: e a fabula de
 * Esopo, sem jogo ZX81
 * localizado com esse titulo.
 * Substituto: Oxygen Alert,
 * de Colin Hunniford, de
 * Berkhamsted, Hertfordshire,
 * type-in ZX81 16K em
 * Sinclair Programs, marco
 * de 1984, p. 60 (secao ZX-81;
 * descricao publica: voce e
 * um robo numa nave cargueira
 * interestelar; encontre e
 * tampe um vazamento no
 * casco e mate os aliens que
 * entraram escondidos antes
 * de ficar sem energia).
 * Slug oxygen-alert livre no
 * catalogo, no repo e nas
 * sequencias (conferido
 * antes de fixar, com/sem
 * hifen e a fonte revista+
 * edicao+pagina).
 * A pasta reservada
 * the-shepherds-boy-and-
 * the-wolf/ foi renomeada
 * para oxygen-alert/ apos
 * confirmar que o destino
 * nao existia.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo e da
 * descricao publica, com
 * adaptacoes declaradas: o
 * remendo pede pegar o kit e
 * acionar o botao ao lado do
 * vazamento; o robo mata com
 * pulso a ate 2 casas; dois
 * aliens rondam o porao e um
 * terceiro surge na metade
 * da cota, quando ficam mais
 * rapidos; energia drena e
 * alien morto repoe 10 e o
 * remendo repoe 15; a cada
 * cinco aliens um e dourado
 * e vale mais; cota 6/9
 * aliens mais o casco
 * tampado para vencer. Q
 * inerte no teclado (e o
 * baixo do joystick 1).
 * Cota 6/9 aliens (B), A
 * nivel, ESPACO pausa
 * (R recomeca, T titulo),
 * H ajuda. Bonus de 100 por
 * vida e 2 por unidade de
 * energia restante.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 237, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6
 * (fundo azul, robo e textos
 * amarelos, casco e aliens
 * vermelhos), RG6 -DMONO
 * (preto sobre branco), SG6
 * -DSG6 (placar em blocos,
 * EMU1000 nao renderiza SG6).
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

/* pat[0]=aliens mortos
 * pat[1]=carregando o kit
 * pat[2]=metade da cota
 *   (aliens mais rapidos)
 * pat[3]=cota (6/9)
 * pat[4]=baixo do joystick
 * pat[5]=vazamento tampado
 * pat[6]=direcao olhada
 *   0 dir 1 esq 2 cima 3 baixo
 * pat[7]=energia inicial
 * pat[8]=alien dourado
 * pat[9]=aliens surgidos
 *   mod 9
 * pat[10]=arena visivel
 * pat[11]=telas montadas
 * pat[12]=vidas perdidas
 * pat[13]=energia limite
 * pat[14]=faltam p a cota
 * pat[15]=ultimo evento
 *   1 alien morto 2 energia
 *   3 alien pegou 4 pulso
 *   5 metade 6 dourado
 *   7 surgiu alien
 *   8 pulso errou 9 vida
 *   10 kit pegado
 *   11 vazamento tampado
 * cursor=robo, inv[0] espelho
 * inv[1..3]=aliens,
 * inv[4]=kit de remendo,
 * inv[5]=pulso
 * sel_on=arena visivel,
 * sel_x=mortos, sel_y=perdas
 * stun_no[0]=contador segundo
 * stun_no[1]=contador aliens
 * stun_no[2]=contador pulso
 * stun_no[3]=recarga pulso
 * stun_no[4]=invencivel
 * stun_no[5]=contador alien 3
 * grid 16x9: 0 piso, 1 parede
 * do casco, 2 caixa, 3 vigia,
 * 4 vazamento, 5 remendo
 * matches=mortos, nsym=cota,
 * peeks=pulsos, turns=passos,
 * done_no=quedas
 * time_left=energia
 * phase 0 prepare 1 jogo 2 fim */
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
#elif defined(SG6)
#define C_SPACE  4
#define C_STAR   C_TXT
#define C_GOLD   C_TXT
#define C_SHIP   C_ACC
#define C_BOLT   C_TXT
#define C_MAN    C_ACC
#define C_HELM   C_TXT
#define C_SEA    0
#else
#define C_SPACE  C_BG
#define C_STAR   C_TXT
#define C_GOLD   C_TXT
#define C_SHIP   C_ACC
#define C_BOLT   C_TXT
#define C_MAN    C_ACC
#define C_HELM   C_TXT
#define C_SEA    0
#endif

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
static int solid_cell(int cx, int cy)
{
    int code;
    if (cx < 0 || cx > 15 || cy < 0 || cy > 8)
        return 1;
    code = cell_code(cx, cy);
    if (code == 1 || code == 2 || code == 4)
        return 1;
    if (code == 3 || code == 5)
        return 1;
    return 0;
}
static int alien_at(int cx, int cy)
{
    int i, on, ix, iy;
    for (i = 1; i <= 3; i++) {
        on = inv_on[i];
        ix = inv_x[i];
        iy = inv_y[i];
        if (on && ix == cx && iy == cy)
            return i;
    }
    return 0;
}

/* sub-retangulo da casa: dx,dy,w,h
 * numa grade 4x3 dentro da casa */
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

static void draw_cell(int cx, int cy)
{
    int code, on, ix, iy, i;
    code = cell_code(cx, cy);
    fillr(GX(cx), GY(cy), GW, GH, C_SPACE);
    if (code == 1 || code == 3 || code == 5) {
        fillr(GX(cx), GY(cy), GW, GH, C_SHIP);
        if (code == 3)
            cell_rect(cx, cy, 1, 1, 2, 1, C_STAR);
        if (code == 5) {
            cell_rect(cx, cy, 0, 1, 4, 1, C_HELM);
            cell_rect(cx, cy, 1, 0, 1, 3, C_HELM);
        }
    }
    if (code == 2) {
        cell_rect(cx, cy, 0, 0, 4, 3, C_SHIP);
        cell_rect(cx, cy, 1, 1, 2, 1, C_SPACE);
    }
    if (code == 4) {
        fillr(GX(cx), GY(cy), GW, GH, C_SHIP);
        cell_rect(cx, cy, 1, 0, 2, 1, C_SPACE);
        cell_rect(cx, cy, 0, 1, 1, 1, C_STAR);
        cell_rect(cx, cy, 2, 1, 1, 1, C_STAR);
        cell_rect(cx, cy, 1, 2, 2, 1, C_STAR);
    }
    if (code == 0)
        cell_rect(cx, cy, 1, 1, 1, 1, C_SEA);
    /* kit de remendo */
    on = inv_on[4];
    ix = inv_x[4];
    iy = inv_y[4];
    if (on && cx == ix && cy == iy) {
        cell_rect(cx, cy, 0, 1, 4, 2, C_GOLD);
        cell_rect(cx, cy, 1, 0, 2, 1, C_GOLD);
        cell_rect(cx, cy, 1, 2, 1, 1, C_SPACE);
    }
    /* aliens infiltrados */
    for (i = 1; i <= 3; i++) {
        on = inv_on[i];
        ix = inv_x[i];
        iy = inv_y[i];
        if (on && cx == ix && cy == iy) {
            if (pat[8] && i == 1) {
                cell_rect(cx, cy, 1, 0, 2, 1, C_GOLD);
                cell_rect(cx, cy, 0, 1, 4, 1, C_GOLD);
                cell_rect(cx, cy, 1, 2, 2, 1, C_GOLD);
            } else {
                cell_rect(cx, cy, 1, 0, 2, 1, C_MAN);
                cell_rect(cx, cy, 0, 1, 1, 1, C_MAN);
                cell_rect(cx, cy, 3, 1, 1, 1, C_MAN);
                cell_rect(cx, cy, 1, 2, 1, 1, C_MAN);
                cell_rect(cx, cy, 3, 2, 1, 1, C_MAN);
            }
        }
    }
    /* pulso do robo */
    on = inv_on[5];
    ix = inv_x[5];
    iy = inv_y[5];
    if (on && cx == ix && cy == iy) {
        cell_rect(cx, cy, 0, 1, 4, 1, C_BOLT);
        cell_rect(cx, cy, 1, 0, 1, 3, C_BOLT);
    }
    /* robo */
    if (cx == cursor_x && cy == cursor_y) {
        cell_rect(cx, cy, 1, 0, 2, 1, C_HELM);
        cell_rect(cx, cy, 0, 1, 4, 1, C_HELM);
        cell_rect(cx, cy, 1, 2, 1, 1, C_HELM);
        cell_rect(cx, cy, 3, 2, 1, 1, C_HELM);
        if (pat[1])
            cell_rect(cx, cy, 2, 2, 1, 1, C_GOLD);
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
    v = pat[5];
    pair(buf, " L", v);
    v = pat[1];
    pair(buf, " C", v);
    v = pat[8];
    pair(buf, " O", v);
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
    panel_line(3, "OXYGEN ALERT", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "ALIENS ", matches_no);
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
static int alien_period(void)
{
    int d;
    if (opt_speed == 0) d = 42;
    else if (opt_speed == 2) d = 22;
    else d = 32;
    if (pat[2]) d -= 7;
    if (d < 12) d = 12;
    return d;
}
static void spawn_alien(int slot)
{
    int x, y, tries, dx, dy;
    x = 13;
    y = 4;
    for (tries = 0; tries < 40; tries++) {
        x = 1 + rnd(14);
        y = 1 + rnd(7);
        if (solid_cell(x, y))
            continue;
        if (alien_at(x, y))
            continue;
        dx = x - cursor_x;
        if (dx < 0) dx = -dx;
        dy = y - cursor_y;
        if (dy < 0) dy = -dy;
        if (dx + dy < 5)
            continue;
        break;
    }
    inv_on[slot] = 1;
    inv_x[slot] = (unsigned char)x;
    inv_y[slot] = (unsigned char)y;
    pat[9] = (unsigned char)((pat[9] + 1) % 9);
    pat[15] = 7;
    pat[8] = (pat[9] == 4 && slot == 1) ? 1 : pat[8];
    draw_cell(x, y);
}
static void setup_screen(void)
{
    int cx, cy, i;
    for (cy = 0; cy < 9; cy++)
        for (cx = 0; cx < 16; cx++) {
            if (cx == 0 || cx == 15 || cy == 0 || cy == 8)
                set_cell(cx, cy, 1);
            else
                set_cell(cx, cy, 0);
        }
    set_cell(4, 0, 3);
    set_cell(11, 0, 3);
    set_cell(13, 0, 4);
    if (pat[5])
        set_cell(13, 0, 5);
    set_cell(4, 2, 2);
    set_cell(4, 3, 2);
    set_cell(8, 2, 2);
    set_cell(11, 4, 2);
    set_cell(11, 5, 2);
    set_cell(6, 6, 2);
    set_cell(9, 6, 2);
    pat[11]++;
    pat[13] = (unsigned char)round_seconds();
    pat[7] = pat[13];
    time_left = pat[13];
    pat[3] = (unsigned char)nsym_no;
    pat[14] = (unsigned char)(nsym_no - matches_no);
    if (pat[14] > 20) pat[14] = 0;
    pat[1] = 0;
    pat[8] = 0;
    cursor_x = 1;
    cursor_y = 4;
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    for (i = 0; i < 6; i++) {
        inv_on[i] = 0;
        inv_x[i] = 0;
        inv_y[i] = 0;
        stun_no[i] = 0;
    }
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    inv_on[1] = 1;
    inv_x[1] = 13;
    inv_y[1] = 6;
    inv_on[2] = 1;
    inv_x[2] = 8;
    inv_y[2] = 1;
    if (pat[2]) {
        inv_on[3] = 1;
        inv_x[3] = 14;
        inv_y[3] = 2;
    }
    if (!pat[5]) {
        inv_on[4] = 1;
        inv_x[4] = 2;
        inv_y[4] = 7;
    }
    pat[9] = 0;
    pat[10] = 1;
    sel_on = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 6 : 9;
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
    set_msg("TAMPE O CASCO!");
}
static void check_win(void)
{
    if (matches_no >= nsym_no && pat[5]) {
        phase_no = 2;
        view_left = 45;
        set_msg("NAVE SALVA!");
    }
}
static void win_round(void)
{
    matches_no++;
    sel_x = matches_no;
    pat[0] = (unsigned char)matches_no;
    pat[14] = (unsigned char)(nsym_no - matches_no);
    if (pat[14] > 20) pat[14] = 0;
    pat[15] = 1;
    total_pts += 100;
    time_left += 10;
    if (time_left > 99) time_left = 99;
    if (!pat[2] && matches_no * 2 >= nsym_no) {
        pat[2] = 1;
        pat[15] = 5;
        if (!inv_on[3])
            spawn_alien(3);
    }
    if (matches_no >= nsym_no && pat[5]) {
        total_pts += lives_no * 100;
        total_pts += time_left * 2;
    }
    sync_score();
    sfx_fanfare();
    last_result = 1;
    check_win();
    if (phase_no != 2) {
        if (matches_no >= nsym_no)
            set_msg("TAMPE O CASCO!");
        else if (pat[15] == 5)
            set_msg("ALERTA MAXIMO!");
        else
            set_msg("ALIEN MORTO!");
    }
    hud_dirty = 1;
}
static void lose_round(const char *msg)
{
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    pat[15] = 9;
    sfx_bad();
    last_result = 0;
    phase_no = 2;
    view_left = 45;
    set_msg(msg);
    hud_dirty = 1;
}
static void try_move(int dx, int dy, int dir)
{
    int nx, ny, slot;
    pat[6] = (unsigned char)dir;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    move_cool = 4;
    if (solid_cell(nx, ny))
        return;
    slot = alien_at(nx, ny);
    if (slot) {
        pat[15] = 3;
        done_no++;
        lose_round("ALIEN PEGOU!");
        return;
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    cursor_x = nx;
    cursor_y = ny;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    turns_no++;
    draw_cell(pcursor_x, pcursor_y);
    if (inv_on[4] && cursor_x == inv_x[4]
        && cursor_y == inv_y[4]) {
        inv_on[4] = 0;
        pat[1] = 1;
        pat[15] = 10;
        sfx_flag();
        set_msg("KIT PEGADO!");
        hud_dirty = 1;
    }
    draw_cell(cursor_x, cursor_y);
}
static void fire_bolt(void)
{
    int i, on, ix, iy, dx, dy, best, bestd, golden;
    if (stun_no[3] > 0) return;
    stun_no[3] = 10;
    peeks_no++;
    pat[15] = 4;
    /* remendo: kit na mao e
     * vazamento ao lado */
    if (pat[1] && !pat[5]) {
        dx = cursor_x - 13;
        if (dx < 0) dx = -dx;
        dy = cursor_y - 0;
        if (dx + dy == 1) {
            pat[1] = 0;
            pat[5] = 1;
            pat[15] = 11;
            set_cell(13, 0, 5);
            total_pts += 150;
            time_left += 15;
            if (time_left > 99) time_left = 99;
            inv_on[5] = 1;
            inv_x[5] = 13;
            inv_y[5] = 1;
            stun_no[2] = 0;
            draw_cell(13, 0);
            draw_cell(13, 1);
            draw_cell(cursor_x, cursor_y);
            sfx_fanfare();
            sync_score();
            check_win();
            if (phase_no != 2) {
                if (matches_no >= nsym_no) {
                    total_pts += lives_no * 100;
                    total_pts += time_left * 2;
                    sync_score();
                    phase_no = 2;
                    view_left = 45;
                    set_msg("NAVE SALVA!");
                } else
                    set_msg("CASCO TAMPADO!");
            }
            hud_dirty = 1;
            return;
        }
    }
    /* pulso: alien mais perto
     * a ate 2 casas */
    best = 0;
    bestd = 99;
    for (i = 1; i <= 3; i++) {
        on = inv_on[i];
        ix = inv_x[i];
        iy = inv_y[i];
        if (!on) continue;
        dx = ix - cursor_x;
        if (dx < 0) dx = -dx;
        dy = iy - cursor_y;
        if (dy < 0) dy = -dy;
        if (dx > dy) dy = dx;
        if (dy <= 2 && dy < bestd) {
            bestd = dy;
            best = i;
        }
    }
    if (best) {
        golden = (pat[8] && best == 1) ? 1 : 0;
        inv_on[5] = 1;
        inv_x[5] = inv_x[best];
        inv_y[5] = inv_y[best];
        stun_no[2] = 0;
        ix = inv_x[best];
        iy = inv_y[best];
        inv_on[best] = 0;
        if (golden) {
            pat[8] = 0;
            total_pts += 50;
        }
        sfx_ok();
        win_round();
        if (golden && phase_no != 2
            && matches_no < nsym_no) {
            pat[15] = 6;
            set_msg("ALIEN DOURADO!");
        }
        if (phase_no != 2)
            spawn_alien(best);
        draw_cell(ix, iy);
        draw_cell(cursor_x, cursor_y);
    } else {
        inv_on[5] = 1;
        inv_x[5] = (unsigned char)cursor_x;
        inv_y[5] = (unsigned char)cursor_y;
        stun_no[2] = 0;
        pat[15] = 8;
        sfx_bad();
        set_msg("PULSO ERROU!");
        draw_cell(cursor_x, cursor_y);
    }
    hud_dirty = 1;
}
static void bolt_step(void)
{
    int on, bx, by;
    on = inv_on[5];
    if (!on) return;
    bx = inv_x[5];
    by = inv_y[5];
    inv_on[5] = 0;
    draw_cell(bx, by);
    draw_cell(cursor_x, cursor_y);
}
static void alien_step_one(int slot)
{
    int ax, ay, nx, ny, dir, tries;
    if (!inv_on[slot]) return;
    ax = inv_x[slot];
    ay = inv_y[slot];
    nx = ax;
    ny = ay;
    for (tries = 0; tries < 4; tries++) {
        dir = rnd(4);
        nx = ax;
        ny = ay;
        if (dir == 0) nx = ax + 1;
        if (dir == 1) nx = ax - 1;
        if (dir == 2) ny = ay - 1;
        if (dir == 3) ny = ay + 1;
        if (solid_cell(nx, ny))
            continue;
        if (alien_at(nx, ny))
            continue;
        break;
    }
    if (solid_cell(nx, ny))
        return;
    if (alien_at(nx, ny))
        return;
    inv_x[slot] = (unsigned char)nx;
    inv_y[slot] = (unsigned char)ny;
    draw_cell(ax, ay);
    draw_cell(nx, ny);
    if (nx == cursor_x && ny == cursor_y) {
        pat[15] = 3;
        done_no++;
        lose_round("ALIEN PEGOU!");
    }
}
static void aliens_step(void)
{
    alien_step_one(1);
    if (phase_no != 1) return;
    alien_step_one(2);
    if (phase_no != 1) return;
    alien_step_one(3);
}
static void clock_tick(void)
{
    if (time_left > 0) time_left--;
    hud_dirty = 1;
    if (time_left <= 0) {
        pat[15] = 2;
        lose_round("SEM ENERGIA!");
    }
}
static void play_frame(int input)
{
    int fire;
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
            set_msg("TAMPE O CASCO!");
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            if (matches_no >= nsym_no && pat[5]) {
                finish_game(1);
                return;
            }
            if (lives_no <= 0) {
                finish_game(0);
                return;
            }
            if (last_result == 0) {
                setup_screen();
            }
            phase_no = 0;
            view_left = 30;
            draw_arena();
            set_msg("TAMPE O CASCO!");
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
        if (phase_no == 1) {
            if (stun_no[3] > 0) stun_no[3]--;
            if (stun_no[4] > 0) stun_no[4]--;
            stun_no[0]++;
            if (stun_no[0] >= 30) {
                stun_no[0] = 0;
                clock_tick();
            }
        }
        if (phase_no == 1) {
            stun_no[2]++;
            if (stun_no[2] >= 6) {
                stun_no[2] = 0;
                bolt_step();
            }
        }
        if (phase_no == 1) {
            stun_no[1]++;
            if (stun_no[1] >= alien_period()) {
                stun_no[1] = 0;
                aliens_step();
                hud_dirty = 1;
            }
            fire = (input & MOVE_FIRE) ? 1 : 0;
            if (fire && !fire_prev)
                fire_bolt();
            fire_prev = fire;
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
    scat(buf, opt_lives ? "6" : "9");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "OXYGEN ALERT", C_ACC);
    panel_line(1, "ROBO NA NAVE", C_TXT);
    panel_line(2, "TAMPE O CASCO", C_TXT);
    panel_line(3, "MATE OS ALIENS", C_TXT);
    panel_line(4, "ENERGIA ACABA", C_ACC);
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
    panel_line(1, "O P A Z MOVE", C_TXT);
    panel_line(2, "M PULSO REMENDO", C_ACC);
    panel_line(3, "PEGUE O KIT", C_TXT);
    panel_line(4, "ALIEN VALE 100", C_TXT);
    panel_line(5, "DOURADO +50", C_ACC);
    panel_line(6, "ALIEN CUSTA VIDA", C_TXT);
    panel_line(7, "SEM ENERGIA PERDE", C_ACC);
    panel_line(8, "REMENDO VALE 150", C_TXT);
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
    round_no = 23704;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 1; cursor_y = 4;
    pcursor_x = 1; pcursor_y = 4;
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
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
