/* SHEEPDOG TRIAL ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Sole nao tem edicao
 * ZX81/TS1000 confirmada nas
 * buscas: e o conto dos
 * Grimm, sem jogo ZX81
 * localizado com esse titulo.
 * Substituto: Sheepdog Trial,
 * de Guy Morgan (Mid-
 * Glamorgan), type-in ZX81 em
 * ZX Computing, abril/maio de
 * 1983, pp. 36-37. Descricao
 * da revista: reunir as
 * ovelhas com o cao pastor.
 * Slug sheepdog-trial livre
 * no catalogo, no repo e nas
 * sequencias (conferido antes
 * de fixar, com/sem hifen e a
 * fonte revista+edicao+
 * pagina; distinto de
 * Sheepdog e Sheep Roundup,
 * ja convertidos); pasta
 * renomeada de the-sole/.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada da
 * descricao publica,
 * adaptacoes declaradas: o
 * cao empurra 5 ovelhas, que
 * fogem dele, pelo portao do
 * curral (+100 cada); rebanho
 * completo vale 200 e bonus
 * do tempo (ate 50). Latido
 * (M/fogo, 3 cargas) empurra
 * ovelha perto e espanta o
 * lobo que caca no pasto
 * (+50); lobo que pega
 * ovelha ou tempo esgotado
 * custa uma de 3 vidas. Feno
 * vale 25 e recarrega o
 * latido; lama atrasa o cao.
 * Cota de 3 ou 5 provas,
 * bonus de 100 por vida e 10
 * por carga que sobrarem.
 * A nivel (ovelha, lobo e
 * tempo), B cota, ESPACO
 * pausa (R recomeca, T
 * titulo), H ajuda. Teclado
 * O/P/A/Z move o cao, M
 * late; Q inerte no teclado
 * (baixo do joystick 1).
 * Joystick 1 move, fogo late.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 220, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6,
 * RG6 -DMONO (preto sobre
 * branco), SG6 -DSG6 (A/S
 * global, placar em blocos,
 * EMU1000 nao renderiza
 * SG6). BSS<$4000.
 * Sem soma de comparacoes
 * booleanas.
 */
#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_FIELD   0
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
/* CG6: pasto verde, ovelhas
 * e textos amarelos, cao e
 * feno vermelhos, lobo e
 * lama azuis */
#define C_BG      0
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
#define C_BORDER  1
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
    ld      (hl), 0x00  /* pasto verde CG6 */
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
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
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
        /* joystick 1 na linha Y1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O esquerda, P direita, A sobe,
         * Z desce, M vira (seguradas). Q nao e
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

/* pat[0,1]=cao coluna/fileira
 * pat[2]=ovelhas no curral
 * pat[3]=ovelhas do rebanho (5)
 * pat[4]=baixo do joystick
 * pat[5]=graca no inicio
 * pat[6]=quadros do latido
 * pat[7]=cargas de latido
 * pat[8,9]=cao desenhado
 * pat[10]=fardos restantes
 * pat[11]=entidades (5+1 lobo)
 * pat[12]=vidas perdidas
 * pat[13]=cao na lama
 * pat[14]=quadros p/ ovelha
 * pat[15]=lobo no pasto
 * sel_on=latido visivel,
 *   sel_x=ovelhas recolhidas,
 *   sel_y=quadros p/ lobo surgir
 * inv 0..4 ovelhas (on 1 solta,
 *   2 no curral), inv 5 = lobo
 * grid 16x9: 0 pasto 30 cerca
 *   31 feno 32 lama 33 curral
 *   35 portao do curral
 * matches=provas, nsym=cota (3/5)
 * peeks=latidos, turns=passos
 * time_left=quadros do rebanho
 * phase 0 prepare 1 jogo 2 fim */
static const int dir_x[4] = {1, -1, 0, 0};
static const int dir_y[4] = {0, 0, 1, -1};
unsigned char grid[144];
static int cell_at(int cx, int cy)
{
    if (cx < 0 || cx > 15 || cy < 0 || cy > 8)
        return 30;
    return grid[cy * 16 + cx];
}
static int dist2(int ax, int ay, int bx, int by)
{
    int d;
    d = ax - bx;
    if (d < 0) d = -d;
    if (ay > by) d += ay - by;
    else d += by - ay;
    return d;
}
static void draw_dog(int cx, int cy)
{
    int x, y;
    x = GX(cx); y = GY(cy);
#ifdef SG6
    fillr(x, y + 1, 3, 1, C_TRAP);
    fillr(x + 3, y, 1, 1, C_TRAP);
    fillr(x, y, 1, 1, C_TXT);
    if (sel_on) fillr(x + 1, y + 2, 2, 1, C_TXT);
#else
    /* cao pastor: corpo, cabeca, rabo */
    fillr(x + 1, y + 4, 5, 4, C_TRAP);
    fillr(x + 6, y + 3, 2, 3, C_TRAP);
    fillr(x, y + 2, 2, 2, C_TXT);
    fillr(x + 2, y + 8, 1, 3, C_TRAP);
    fillr(x + 5, y + 8, 1, 3, C_TRAP);
    fillr(x + 3, y + 5, 2, 2, C_TXT);
    if (sel_on) {
        fillr(x, y, 8, 1, C_TXT);
        fillr(x, y + 11, 8, 1, C_TXT);
    }
#endif
}
static void draw_sheep(int cx, int cy, int penned)
{
    int x, y;
    x = GX(cx); y = GY(cy);
#ifdef SG6
    fillr(x, y + 1, 3, 1, C_TXT);
    fillr(x + 1, y, 2, 1, C_TXT);
    fillr(x + 3, y + 1, 1, 1, C_TRAP);
    if (penned) fillr(x + 1, y + 2, 1, 1, C_TRAP);
#else
    /* ovelha: la, cabeca, pernas */
    fillr(x + 1, y + 3, 5, 5, C_TXT);
    fillr(x + 2, y + 2, 3, 1, C_TXT);
    fillr(x + 6, y + 4, 2, 3, C_TRAP);
    fillr(x + 2, y + 8, 1, 3, C_TRAP);
    fillr(x + 5, y + 8, 1, 3, C_TRAP);
    if (penned)
        fillr(x + 3, y + 5, 1, 1, C_TRAP);
#endif
}
static void draw_wolf(int cx, int cy)
{
    int x, y;
    x = GX(cx); y = GY(cy);
#ifdef SG6
    fillr(x, y + 1, 4, 1, C_FOG);
    fillr(x + 3, y, 1, 1, C_FOG);
    fillr(x, y + 2, 1, 1, C_FOG);
    fillr(x + 2, y + 2, 1, 1, C_TRAP);
#else
    /* lobo: corpo azul, orelhas, olho */
    fillr(x, y + 4, 6, 4, C_FOG);
    fillr(x + 6, y + 3, 2, 3, C_FOG);
    fillr(x + 6, y + 1, 1, 2, C_FOG);
    fillr(x, y + 2, 2, 2, C_FOG);
    fillr(x + 1, y + 8, 1, 3, C_FOG);
    fillr(x + 5, y + 8, 1, 3, C_FOG);
    fillr(x + 7, y + 4, 1, 1, C_TRAP);
#endif
}
static void draw_lane(int cy)
{
    int x, y, cx, v, i;
    y = GY(cy);
    if (cy == 9) {
        fillr(0, y, GX(16), GH, C_BORDER);
        return;
    }
    fillr(0, y, GX(16), GH, C_FIELD);
    /* tufos de grama fixos */
#ifndef SG6
    if ((cy & 1) == 0)
        fillr(GX((cy * 5) & 15) + 3, y + 5, 2, 1, C_TXT);
#endif
    for (cx = 0; cx < 16; cx++) {
        x = GX(cx);
        v = grid[cy * 16 + cx];
        if (v == 30) {
#ifdef SG6
            fillr(x, y, 4, 1, C_PAREDE);
            fillr(x + 1, y + 1, 1, 2, C_PAREDE);
            fillr(x + 3, y + 1, 1, 2, C_PAREDE);
#else
            /* cerca: trilhos e postes */
            fillr(x, y + 3, 8, 2, C_PAREDE);
            fillr(x, y + 8, 8, 2, C_PAREDE);
            fillr(x + 1, y + 1, 2, 10, C_PAREDE);
            fillr(x + 5, y + 1, 2, 10, C_PAREDE);
#endif
        } else if (v == 31) {
#ifdef SG6
            fillr(x + 1, y, 2, 1, C_ACC);
            fillr(x, y + 1, 4, 1, C_ACC);
            fillr(x + 1, y + 2, 2, 1, C_ACC);
#else
            /* fardo de feno */
            fillr(x + 1, y + 3, 6, 6, C_ACC);
            fillr(x + 3, y + 3, 1, 6, C_TXT);
            fillr(x + 1, y + 5, 6, 1, C_TXT);
#endif
        } else if (v == 32) {
#ifdef SG6
            fillr(x, y + 1, 4, 2, C_FOG);
#else
            /* lama */
            fillr(x + 1, y + 4, 6, 5, C_FOG);
            fillr(x + 2, y + 3, 4, 1, C_FOG);
            fillr(x + 3, y + 6, 2, 1, C_TXT);
#endif
        } else if (v == 33) {
#ifdef SG6
            /* curral: so o campo verde */
#else
            /* curral: palha no chao */
            fillr(x + 1, y + 9, 6, 1, C_TXT);
            fillr(x + 3, y + 3, 1, 1, C_TXT);
#endif
        } else if (v == 35) {
#ifdef SG6
            fillr(x, y, 1, 1, C_PAREDE);
            fillr(x, y + 2, 1, 1, C_PAREDE);
            fillr(x + 2, y + 1, 2, 1, C_TXT);
#else
            /* portao aberto: seta */
            fillr(x, y, 2, 3, C_PAREDE);
            fillr(x, y + 9, 2, 3, C_PAREDE);
            fillr(x + 2, y + 5, 3, 2, C_TXT);
            fillr(x + 5, y + 4, 2, 4, C_TXT);
#endif
        }
    }
    if (phase_no != 2) {
        for (i = 0; i < 5; i++)
            if (inv_on[i] && inv_y[i] == cy)
                draw_sheep(inv_x[i], cy,
                           inv_on[i] == 2);
        if (pat[15] && inv_y[5] == cy)
            draw_wolf(inv_x[5], cy);
        if (pat[1] == cy)
            draw_dog(pat[0], cy);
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
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " T", time_left / 30);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        text_at(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "V", lives_no);
    pair(buf, " LAT", pat[7]);
    pair(buf, " OVEL", pat[2]);
    pair(buf, "/", pat[3]);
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
static void draw_field(void)
{
    int j;
    clear_screen();
    for (j = 0; j < 10; j++)
        draw_lane(j);
    pat[8] = pat[0]; pat[9] = pat[1];
    hud_force = 1;
    draw_hud();
}
static void draw_arena(void)
{
    int j;
    for (j = 0; j < 9; j++)
        draw_lane(j);
    pat[8] = pat[0]; pat[9] = pat[1];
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
        panel_line(1, "CAMPEAO!", C_ACC);
    else
        panel_line(1, "FIM DA PROVA", C_ACC);
    panel_line(3, "SHEEPDOG TRIAL", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "PROVAS ", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "OVELHAS ", sel_x);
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
static int sheep_period(void)
{
    if (opt_speed == 0) return 22;
    if (opt_speed == 2) return 13;
    return 17;
}
static int wolf_period(void)
{
    if (opt_speed == 0) return 52;
    if (opt_speed == 2) return 34;
    return 43;
}
static int round_time(void)
{
    if (opt_speed == 0) return 2400;
    if (opt_speed == 2) return 1650;
    return 2025;
}
static int free_cell(int cx, int cy)
{
    if (cx < 1 || cx > 10 || cy < 0 || cy > 8)
        return 0;
    if (cx == 1 && cy == 4) return 0;
    if (cy == 4 && cx <= 2) return 0;
    if (cx == 1 && cy >= 3 && cy <= 5) return 0;
    if (grid[cy * 16 + cx] != 0) return 0;
    return 1;
}
static void place(int v, int n)
{
    int cx, cy, placed, guard;
    placed = 0; guard = 0;
    while (placed < n && guard < 500) {
        guard++;
        cx = 1 + rnd(10); cy = rnd(9);
        if (free_cell(cx, cy)) {
            grid[cy * 16 + cx] = (unsigned char)v;
            placed++;
        }
    }
}
static void setup_screen(void)
{
    int i, cx, cy, guard, ok;
    for (i = 0; i < 144; i++) grid[i] = 0;
    for (cy = 0; cy < 9; cy++) {
        grid[cy * 16 + 12] = 30;
        for (cx = 13; cx < 16; cx++)
            grid[cy * 16 + cx] = 33;
    }
    for (cy = 3; cy < 6; cy++)
        grid[cy * 16 + 12] = 35;
    pat[0] = 1; pat[1] = 4; pat[13] = 0;
    cursor_x = 1; cursor_y = 4;
    pcursor_x = 1; pcursor_y = 4;
    place(30, 4);
    place(31, 3);
    place(32, 3);
    pat[3] = 5;
    pat[10] = 3;
    pat[11] = 6;
    for (i = 0; i < 5; i++) {
        guard = 0;
        cx = 5; cy = i;
        while (guard < 500) {
            int j;
            guard++;
            cx = 3 + rnd(7); cy = rnd(9);
            ok = 1;
            if (grid[cy * 16 + cx] != 0) ok = 0;
            for (j = 0; j < i; j++)
                if (inv_x[j] == cx && inv_y[j] == cy)
                    ok = 0;
            if (ok) break;
        }
        inv_x[i] = (unsigned char)cx;
        inv_y[i] = (unsigned char)cy;
        inv_on[i] = 1;
        stun_no[i] = (unsigned char)(i * 3);
    }
    inv_on[5] = 0;
    inv_x[5] = 0; inv_y[5] = 0;
    stun_no[5] = 0;
    pat[2] = 0;
    pat[15] = 0;
    pat[6] = 0;
    sel_on = 0;
    if (opt_speed == 0) sel_y = 450;
    else if (opt_speed == 2) sel_y = 330;
    else sel_y = 390;
    pat[5] = 45;
    time_left = round_time();
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    sel_x = 0;
    nsym_no = opt_lives ? 3 : 5;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    lives_no = 3;
    total_pts = 0;
    pat[7] = 3;
    setup_screen();
    pat[7] = 3;
    done_no = 0;
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 30;
    sync_score();
    game_state = 2;
    draw_field();
    set_msg("PREPARE!");
}
static void win_check(void)
{
    if (matches_no < nsym_no) return;
    if (phase_no != 1) return;
    total_pts += lives_no * 100;
    total_pts += pat[7] * 10;
    sync_score();
    last_result = 1;
    phase_no = 2;
    view_left = 60;
    set_msg("CAMPEAO!");
    hud_dirty = 1;
}
static void lose_life(const char *msg)
{
    int charges;
    if (phase_no != 1) return;
    lives_no--;
    pat[12]++;
    sfx_bad();
    if (lives_no <= 0) {
        last_result = 0;
        phase_no = 2;
        view_left = 60;
        draw_arena();
    } else {
        charges = pat[7];
        setup_screen();
        pat[7] = (unsigned char)charges;
        phase_no = 0;
        view_left = 30;
        draw_arena();
    }
    set_msg(msg);
    hud_dirty = 1;
}
static void flock_done(void)
{
    int bonus, charges;
    total_pts += 200;
    bonus = time_left / 30;
    if (bonus > 50) bonus = 50;
    total_pts += bonus;
    matches_no++;
    done_no = matches_no;
    sync_score();
    sfx_flag();
    if (matches_no >= nsym_no) {
        set_msg("REBANHO OK!");
        draw_arena();
        hud_dirty = 1;
        win_check();
        return;
    }
    charges = pat[7];
    setup_screen();
    pat[7] = (unsigned char)charges;
    phase_no = 0;
    view_left = 30;
    set_msg("REBANHO OK!");
    draw_arena();
    hud_dirty = 1;
}
static int occupied(int cx, int cy, int except)
{
    int i;
    if (pat[0] == cx && pat[1] == cy) return 1;
    for (i = 0; i < 5; i++)
        if (i != except && inv_on[i] == 1
            && inv_x[i] == cx && inv_y[i] == cy)
            return 1;
    if (except != 5 && pat[15]
        && inv_x[5] == cx && inv_y[5] == cy)
        return 1;
    return 0;
}
static void sheep_pen_check(int i)
{
    if (inv_on[i] != 1) return;
    if (inv_x[i] < 13) return;
    inv_on[i] = 2;
    pat[2]++;
    sel_x++;
    total_pts += 100;
    sync_score();
    sfx_flag();
    set_msg("OVELHA +100");
    hud_dirty = 1;
    if (pat[2] >= pat[3])
        flock_done();
}
static int sheep_score(int cx, int cy)
{
    int d, s;
    d = dist2(cx, cy, pat[0], pat[1]);
    s = d * 4 + cx * 2;
    if (cy > 4) s -= cy - 4;
    else s -= 4 - cy;
    return s;
}
static void sheep_flee(int i)
{
    int k, nx, ny, v, s, best, bx, by, old_y;
    if (inv_on[i] != 1) return;
    if (phase_no != 1) return;
    best = sheep_score(inv_x[i], inv_y[i]);
    bx = inv_x[i]; by = inv_y[i];
    for (k = 0; k < 4; k++) {
        nx = inv_x[i] + dir_x[k];
        ny = inv_y[i] + dir_y[k];
        if (nx < 0 || nx > 15 || ny < 0 || ny > 8)
            continue;
        v = cell_at(nx, ny);
        if (v == 30 || v == 31 || v == 32)
            continue;
        if (occupied(nx, ny, i)) continue;
        s = sheep_score(nx, ny);
        if (s > best) {
            best = s; bx = nx; by = ny;
        }
    }
    if (bx == inv_x[i] && by == inv_y[i]) return;
    old_y = inv_y[i];
    inv_x[i] = (unsigned char)bx;
    inv_y[i] = (unsigned char)by;
    draw_lane(old_y);
    if (by != old_y) draw_lane(by);
    sheep_pen_check(i);
}
static void sheep_step(void)
{
    int i, d, k, nx, ny, v, old_y;
    if (phase_no != 1) return;
    for (i = 0; i < 5; i++) {
        if (inv_on[i] != 1) continue;
        stun_no[i]++;
        if (stun_no[i] < sheep_period()) continue;
        stun_no[i] = 0;
        d = dist2(inv_x[i], inv_y[i], pat[0], pat[1]);
        if (d <= 2) {
            sheep_flee(i);
        } else if (rnd(3) == 0) {
            /* pastando: passo ao acaso,
             * sem sair do pasto */
            k = rnd(4);
            nx = inv_x[i] + dir_x[k];
            ny = inv_y[i] + dir_y[k];
            if (nx < 0 || nx > 11 || ny < 0 || ny > 8)
                continue;
            v = cell_at(nx, ny);
            if (v != 0) continue;
            if (occupied(nx, ny, i)) continue;
            old_y = inv_y[i];
            inv_x[i] = (unsigned char)nx;
            inv_y[i] = (unsigned char)ny;
            draw_lane(old_y);
            if (ny != old_y) draw_lane(ny);
        }
        if (phase_no != 1) return;
    }
}
static void wolf_step(void)
{
    int i, k, nx, ny, v, d, best, bx, by, old_y;
    int tx, ty;
    if (phase_no != 1) return;
    if (!pat[15]) {
        if (sel_y > 0) sel_y--;
        if (sel_y == 0) {
            inv_x[5] = 0;
            inv_y[5] = (unsigned char)rnd(9);
            if (occupied(0, inv_y[5], 5))
                inv_y[5] = (unsigned char)
                    ((inv_y[5] + 3) % 9);
            inv_on[5] = 1;
            pat[15] = 1;
            stun_no[5] = 0;
            sfx_boom();
            set_msg("LOBO NO PASTO!");
            draw_lane(inv_y[5]);
            hud_dirty = 1;
        }
        return;
    }
    stun_no[5]++;
    if (stun_no[5] < wolf_period()) return;
    stun_no[5] = 0;
    tx = -1; ty = -1; best = 99;
    for (i = 0; i < 5; i++) {
        if (inv_on[i] != 1) continue;
        d = dist2(inv_x[5], inv_y[5],
                  inv_x[i], inv_y[i]);
        if (d < best) {
            best = d; tx = inv_x[i]; ty = inv_y[i];
        }
    }
    if (tx < 0) return;
    bx = inv_x[5]; by = inv_y[5];
    for (k = 0; k < 4; k++) {
        nx = inv_x[5] + dir_x[k];
        ny = inv_y[5] + dir_y[k];
        if (nx < 0 || nx > 11 || ny < 0 || ny > 8)
            continue;
        v = cell_at(nx, ny);
        if (v == 30 || v == 32) continue;
        if (pat[0] == nx && pat[1] == ny) continue;
        d = dist2(nx, ny, tx, ty);
        if (d < best) {
            best = d; bx = nx; by = ny;
        }
    }
    old_y = inv_y[5];
    inv_x[5] = (unsigned char)bx;
    inv_y[5] = (unsigned char)by;
    draw_lane(old_y);
    if (by != old_y) draw_lane(by);
    if (pat[5] > 0) return;
    for (i = 0; i < 5; i++) {
        if (inv_on[i] == 1
            && inv_x[i] == bx && inv_y[i] == by) {
            lose_life("LOBO PEGOU UMA!");
            return;
        }
    }
}
static void bark(void)
{
    int i, d, scared;
    if (act_cool > 0) return;
    act_cool = 20;
    peeks_no++;
    if (pat[7] <= 0) {
        sfx_bad();
        set_msg("SEM FOLGO!");
        hud_dirty = 1;
        return;
    }
    pat[7]--;
    pat[6] = 15;
    sel_on = 1;
    sfx_flag();
    scared = 0;
    if (pat[15]) {
        d = dist2(pat[0], pat[1], inv_x[5], inv_y[5]);
        if (d <= 5) {
            draw_lane(inv_y[5]);
            inv_on[5] = 0;
            pat[15] = 0;
            sel_y = 900;
            total_pts += 50;
            sync_score();
            scared = 1;
            set_msg("LOBO FORA +50");
            draw_lane(inv_y[5]);
        }
    }
    for (i = 0; i < 5; i++) {
        if (phase_no != 1) return;
        if (inv_on[i] != 1) continue;
        d = dist2(pat[0], pat[1], inv_x[i], inv_y[i]);
        if (d <= 3) sheep_flee(i);
    }
    if (!scared && phase_no == 1)
        set_msg("AU! AU!");
    draw_lane(pat[1]);
    hud_dirty = 1;
}
static void dog_move(int dx, int dy)
{
    int nx, ny, v, i, old_y;
    if (phase_no != 1) return;
    nx = pat[0] + dx;
    ny = pat[1] + dy;
    if (nx < 0 || nx > 15 || ny < 0 || ny > 8)
        return;
    v = cell_at(nx, ny);
    if (v == 30) return;
    if (pat[15] && inv_x[5] == nx && inv_y[5] == ny)
        return;
    for (i = 0; i < 5; i++) {
        if (inv_on[i] == 1 && inv_x[i] == nx
            && inv_y[i] == ny) {
            sheep_flee(i);
            if (phase_no != 1) return;
            if (inv_x[i] == nx && inv_y[i] == ny)
                return;
        }
    }
    old_y = pat[1];
    pat[0] = (unsigned char)nx;
    pat[1] = (unsigned char)ny;
    cursor_x = nx; cursor_y = ny;
    turns_no++;
    pat[13] = (v == 32) ? 1 : 0;
    if (v == 31) {
        grid[ny * 16 + nx] = 0;
        pat[10]--;
        if (pat[7] < 5) pat[7]++;
        total_pts += 25;
        sync_score();
        sfx_ok();
        set_msg("FENO +25 LATIDO");
    }
    draw_lane(old_y);
    if (ny != old_y) draw_lane(ny);
    pat[8] = pat[0]; pat[9] = pat[1];
    hud_dirty = 1;
    /* ovelha encostada foge do cao */
    for (i = 0; i < 5; i++) {
        if (phase_no != 1) return;
        if (inv_on[i] != 1) continue;
        if (dist2(pat[0], pat[1],
                  inv_x[i], inv_y[i]) <= 1)
            sheep_flee(i);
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
            set_msg("AO CURRAL!");
            draw_lane(pat[1]);
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            finish_game(last_result);
            return;
        }
    } else {
        if (pat[5] > 0) pat[5]--;
        if (pat[6] > 0) {
            pat[6]--;
            if (pat[6] == 0 && sel_on) {
                sel_on = 0;
                draw_lane(pat[1]);
            }
        }
        if (act_cool > 0) act_cool--;
        if (time_left > 0) {
            time_left--;
            if (time_left % 30 == 0) hud_dirty = 1;
            if (time_left == 0) {
                lose_life("TEMPO ESGOTADO");
                if (msg_tick > 0) msg_tick--;
                if (hud_dirty) draw_hud();
                return;
            }
        }
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_UP) {
                dog_move(0, -1);
                move_cool = pat[13] ? 12 : 4;
            } else if (input & MOVE_DOWN) {
                dog_move(0, 1);
                move_cool = pat[13] ? 12 : 4;
            } else if (input & MOVE_LEFT) {
                dog_move(-1, 0);
                move_cool = pat[13] ? 12 : 4;
            } else if (input & MOVE_RIGHT) {
                dog_move(1, 0);
                move_cool = pat[13] ? 12 : 4;
            }
            if (phase_no != 1) {
                if (msg_tick > 0) msg_tick--;
                if (hud_dirty) draw_hud();
                return;
            }
        }
        sheep_step();
        if (phase_no != 1) {
            if (msg_tick > 0) msg_tick--;
            if (hud_dirty) draw_hud();
            return;
        }
        wolf_step();
        if (phase_no != 1) {
            if (msg_tick > 0) msg_tick--;
            if (hud_dirty) draw_hud();
            return;
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev)
            bark();
        fire_prev = fire;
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
    scat(buf, opt_lives ? "3" : "5");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "SHEEPDOG", C_ACC);
    panel_line(1, "TRIAL", C_ACC);
    panel_line(2, "LEVE AS OVELHAS", C_TXT);
    panel_line(3, "PARA O CURRAL", C_TXT);
    panel_line(4, "ESPANTE O LOBO", C_TXT);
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
    panel_line(1, "OPAZ MOVE O CAO", C_TXT);
    panel_line(2, "OVELHA FOGE!", C_ACC);
    panel_line(3, "RUMO AO PORTAO", C_TXT);
    panel_line(4, "OVELHA NO CURRAL", C_TXT);
    panel_line(5, "VALE 100 PONTOS", C_ACC);
    panel_line(6, "M LATE E EMPURRA", C_TXT);
    panel_line(7, "LATIDO ESPANTA", C_TXT);
    panel_line(8, "FENO VALE 25", C_ACC);
    panel_line(9, "RECARREGA LATIDO", C_TXT);
    panel_line(10, "LAMA ATRASA", C_TXT);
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
    round_no = 22001;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 1; cursor_y = 4;
    pcursor_x = 1; pcursor_y = 4;
    lives_no = 3; nsym_no = 3;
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
