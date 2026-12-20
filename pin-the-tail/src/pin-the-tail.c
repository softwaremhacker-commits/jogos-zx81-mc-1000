/*
 * PIN THE TAIL ZX81 -> MC-1000
 * Confirmado sem troca: "Pinning the
 * Tail on the Donkey" abre The ZX81
 * Pocket Book (Trevor Toms, Phipps
 * Associates, 1981), programa de 1K:
 * em FAST a tela apaga ao apertar a
 * tecla, o jogador adivinha por quanto
 * tempo segurar e, ao soltar, o rabo
 * se estica ate o burro; tocar pontua,
 * passar machuca o burro e vale o
 * minimo de tentativas. Slug
 * pin-the-tail livre no catalogo, no
 * repo e na sequencia 133 (conferido
 * antes de fixar e de novo antes de
 * escrever). Recriacao original pelas
 * regras publicas, textos pt-BR
 * proprios: sem ROM/codigo/arte
 * copiados.
 * Adaptacoes: burro mostrado por 2,5 s
 * para memorizar, depois tela cega
 * enquanto segura M (ou fogo); soltar
 * prega o rabo; pontos pela distancia
 * ao alvo, passar do corpo machuca;
 * 3/5/7 rodadas e 3 velocidades no
 * titulo. Teclado M segura/solta, T
 * pausa, R recomeca; joystick 1 so o
 * fogo segura/solta; Q e o baixo do
 * joystick 1, inerte no teclado. Quem
 * comeca escolhe; nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 133, ZX 81. Modo de jogo,
 * IRQ propria, matriz AY reg7
 * reescrito, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * placar em blocos, EMU1000 nao
 * renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
 */

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  2
#define C_WALL    2
#define C_FRIGHT  0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     1
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    0
#define C_FRIGHT  0
#else
/* CG6: ceu azul, texto amarelo,
 * detalhe vermelho, balao verde */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    3
#define C_SKIN    3
#define C_BEAM    3
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_WALL    2
#define C_FRIGHT  2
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

static const unsigned int font[45] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38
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
                        rect(x + col * scale, y + r * scale,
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
/* letras de bloco 3x3 (placar/painel SG6) */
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
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de erajada:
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

int held_p, held_o, held_a, held_s, held_k, held_l;
int held_z, held_m;

static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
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
         * Z desce, M corre (seguradas). Q nao e
         * usado no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
        if (y1 & 0x01) { held_a = 1; input |= MOVE_UP; }
        if (scan_line(0xFB) & 0x08) { held_z = 1; input |= MOVE_DOWN; }
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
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
 * principal desliga (rebote e tijolo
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

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}



/* ---------------- o jogo: PIN THE TAIL ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int rodadas_opt, rodadas_no, veloc_opt;
int round_cur, target_x, target_y;
int tail_len, tail_x, hold_frames;
int attempts_no, hits_no, misses_no, overs_no;
int wins_no, best_no, seconds_no, timer_no;
int total_pts, points_no, error_no, arm_no;
static char msg_buf[24];
static unsigned int rng_state;

#if defined(SG6)
#define C_SKY 4
#define C_GROUND 2
#define C_DONKEY 0
#define C_DARK 3
#define C_EYE2 1
#elif defined(MONO)
#define C_SKY 1
#define C_GROUND 0
#define C_DONKEY 0
#define C_DARK 0
#define C_EYE2 1
#else
#define C_SKY 2
#define C_GROUND 0
#define C_DONKEY 1
#define C_DARK 3
#define C_EYE2 2
#endif

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{ scopy(msg_buf, s); msg_id++; }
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
static void fill_r(int x, int y, int w, int h,
                   unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = (w + 1) / 2; eh = (h + 3) / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}
static const unsigned char disc_w[12][12] = {
{0,0,0,0,0,0,0,0,0,0,0,0},{1,0,0,0,0,0,0,0,0,0,0,0},
{2,1,0,0,0,0,0,0,0,0,0,0},{3,2,2,0,0,0,0,0,0,0,0,0},
{4,3,3,2,0,0,0,0,0,0,0,0},{5,4,4,4,3,0,0,0,0,0,0,0},
{6,5,5,5,4,3,0,0,0,0,0,0},{7,6,6,6,5,4,3,0,0,0,0,0},
{8,7,7,7,6,6,5,3,0,0,0,0},{9,8,8,8,8,7,6,5,4,0,0,0},
{10,9,9,9,9,8,8,7,6,4,0,0},{11,10,10,10,10,9,9,8,7,6,4,0}
};
static void disc(int cx, int cy, int r, unsigned char c)
{
    int dy, dx, ady;
#ifdef SG6
    int ncx, ncy, nr;
    ncx = cx / 2; ncy = cy / 4; nr = (r + 2) / 3;
    if (nr > 1) nr--;
    for (dy = -nr; dy <= nr; dy++) {
        ady = dy < 0 ? -dy : dy;
        dx = disc_w[nr][ady];
        rect_el(ncx - dx, ncy + dy, 2 * dx + 1, 1, c);
    }
#else
    for (dy = -r; dy <= r; dy++) {
        ady = dy < 0 ? -dy : dy;
        dx = disc_w[r][ady];
        rect(cx - dx, cy + dy, 2 * dx + 1, 1, c);
    }
#endif
}

/* burro de perfil olhando p/ a direita;
 * alvo do rabo na garupa (target_x,y) */
static void draw_donkey(void)
{
    int x = target_x, y = target_y;
    /* pernas */
    fill_r(x + 4, y + 16, 5, 26, C_DONKEY);
    fill_r(x + 12, y + 16, 5, 26, C_DONKEY);
    fill_r(x + 26, y + 16, 5, 26, C_DONKEY);
    fill_r(x + 34, y + 16, 5, 26, C_DONKEY);
    fill_r(x + 4, y + 40, 6, 3, C_DARK);
    fill_r(x + 26, y + 40, 6, 3, C_DARK);
    /* corpo */
    fill_r(x, y - 6, 42, 26, C_DONKEY);
    disc(x + 3, y + 7, 11, C_DONKEY);
    disc(x + 38, y + 7, 11, C_DONKEY);
    /* manta */
    fill_r(x + 14, y - 8, 16, 12, C_DARK);
    /* pescoco e cabeca */
    fill_r(x + 36, y - 20, 10, 22, C_DONKEY);
    fill_r(x + 38, y - 28, 16, 12, C_DONKEY);
    fill_r(x + 50, y - 22, 8, 8, C_DONKEY);
    /* orelhas longas */
    fill_r(x + 38, y - 44, 4, 18, C_DONKEY);
    fill_r(x + 45, y - 42, 4, 16, C_DONKEY);
    fill_r(x + 39, y - 42, 2, 12, C_DARK);
    /* olho, narina, crina */
    fill_r(x + 46, y - 24, 3, 3, C_EYE2);
    fill_r(x + 54, y - 18, 2, 2, C_EYE2);
    fill_r(x + 34, y - 26, 4, 24, C_DARK);
    /* alvo na garupa */
    disc(x, y, 4, C_DARK);
    disc(x, y, 2, C_TXT);
}
static void draw_tail(void)
{
    int i;
    /* corda do poste ate a ponta */
    for (i = 8; i < tail_x; i += 2)
        fill_r(i, target_y - 1, 2, 2, C_DARK);
    /* tufo na ponta, pendurado */
    fill_r(tail_x - 2, target_y - 3, 5, 5, C_DARK);
    fill_r(tail_x - 1, target_y + 2, 3, 9, C_DARK);
    disc(tail_x, target_y + 13, 4, C_DARK);
}
static void draw_ground(void)
{
    fill_r(0, 140, 128, 4, C_GROUND);
    fill_r(0, 144, 128, 16, C_GROUND);
    /* poste de partida do rabo */
    fill_r(4, target_y - 12, 4, 52, C_DARK);
    disc(6, target_y, 4, C_DARK);
}
static void draw_scene(int show_donkey, int show_tail)
{
    clear_screen();
    draw_ground();
    if (show_donkey) draw_donkey();
    if (show_tail) draw_tail();
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "ROD ", round_cur);
    pair(buf, "/", rodadas_no);
    pair(buf, " PTS ", total_pts);
#ifdef SG6
    text_at(0, buf, C_TXT);
    text_at(4, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ACERT ", hits_no);
    pair(buf, " T ", seconds_no);
    text_at(43, buf, C_TXT);
#else
    text_at(0, buf, C_TXT);
    text_at(16, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "ACERT ", hits_no);
    pair(buf, " T ", seconds_no);
    text_at(160, buf, C_TXT);
    text_at(176, "SEGURE E SOLTE", C_TXT);
#endif
}
static const char *veloc_name(void)
{
    if (veloc_opt == 0) return "LENTA";
    if (veloc_opt == 2) return "RAPIDA";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "A RODADAS ", rodadas_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "B VELOC ");
    scat(buf, veloc_name());
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", best_no);
    pair(buf, " VENC ", wins_no);
    panel_line(8, buf, C_ACC);
}
static void draw_title(void)
{
    target_x = 58; target_y = 92;
    tail_x = 58; tail_len = 50;
    clear_screen();
    /* burro mini do titulo (linhas 2-5) */
    fill_r(0, 88, 128, 4, C_GROUND);
    fill_r(4, 56, 4, 32, C_DARK);
    fill_r(8, 67, 50, 2, C_DARK);
    fill_r(62, 76, 4, 12, C_DONKEY);
    fill_r(84, 76, 4, 12, C_DONKEY);
    fill_r(58, 60, 36, 18, C_DONKEY);
    disc(60, 69, 8, C_DONKEY);
    disc(92, 69, 8, C_DONKEY);
    fill_r(70, 58, 12, 8, C_DARK);
    fill_r(90, 46, 8, 16, C_DONKEY);
    fill_r(92, 40, 12, 9, C_DONKEY);
    fill_r(102, 44, 6, 6, C_DONKEY);
    fill_r(92, 34, 3, 8, C_DONKEY);
    fill_r(97, 34, 3, 8, C_DONKEY);
    fill_r(98, 43, 2, 2, C_EYE2);
    disc(58, 68, 4, C_DARK);
    disc(58, 68, 2, C_TXT);
    panel_line(0, "PIN THE TAIL", C_ACC);
    panel_line(1, "PREGUE O RABO", C_TXT);
    draw_title_status();
    panel_line(9, "H AJUDA", C_TXT);
    panel_line(10, "M OU ENTER JOGA", C_ACC);
    panel_line(11, "MARCELO SILVA", C_TXT);
}
static void draw_help(void)
{
    static const char *const ls[] = {
        "COMO JOGAR","O BURRO APARECE",
        "MEMORIZE GARUPA","DEPOIS TELA CEGA",
        "SEGURE M OU O FOGO","O RABO SE ESTICA",
        "SOLTE NA HORA","PERTO DO ALVO",
        "VALE MUITO PONTO","PASSAR MACHUCA",
        "O BURRO AI AI","M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void new_round(void)
{
    target_x = 54 + rnd(27);       /* 54..80 */
    target_y = 86 + rnd(3) * 6;    /* 86,92,98 */
    tail_len = 0; tail_x = 8;
    hold_frames = 0; error_no = 0; points_no = 0;
    phase_no = 0; timer_no = 75; arm_no = 0;
    set_msg("MEMORIZE GARUPA");
    draw_scene(1, 0);
    fill_r(14, 36, 75, 4, C_ACC);
    draw_hud();
}
static void setup_game(void)
{
    games++;
    round_cur = 1;
    attempts_no = 0; hits_no = 0;
    misses_no = 0; overs_no = 0;
    seconds_no = 0; total_pts = 0; points_no = 0;
    last_result = 0; end_reason = 0;
    sync_score();
    game_state = 2;
    new_round();
}
static void finish_game(void)
{
    int won = 0;
    if (hits_no * 2 >= rodadas_no) won = 1;
    last_result = won;
    end_reason = won ? 1 : 2;
    if (won) wins_no++;
    if (total_pts > best_no) best_no = total_pts;
    set_msg(won ? "RABO PREGADO" : "BURRO SEM RABO");
    sync_score();
    game_state = 5;
    draw_scene(1, 1);
    panel_line(4, won ? "RABO PREGADO"
                      : "BURRO SEM RABO", C_ACC);
    {
        char buf[24];
        buf[0] = 0;
        pair(buf, "ACERT ", hits_no);
        pair(buf, "/", rodadas_no);
        pair(buf, " PTS ", total_pts);
        panel_line(5, buf, C_TXT);
    }
    panel_line(8, "M VOLTA", C_TXT);
}
static void pin_tail(void)
{
    int ad;
    char buf[24];
    attempts_no++;
    tail_x = 8 + tail_len;
    if (tail_x > 124) tail_x = 124;
    error_no = tail_x - target_x;
    ad = error_no < 0 ? -error_no : error_no;
    if (ad <= 3) {
        points_no = 100; hits_no++;
        scopy(buf, "NA MOSCA +100");
        sfx_fanfare();
    } else if (ad <= 8) {
        points_no = 70; hits_no++;
        scopy(buf, "PREGADO +70");
        sfx_ok();
    } else if (ad <= 16) {
        points_no = 40; misses_no++;
        scopy(buf, "QUASE LA +40");
        sfx_flag();
    } else if (error_no > 16) {
        points_no = 10; overs_no++; misses_no++;
        scopy(buf, "AI MACHUCOU +10");
        sfx_boom();
    } else {
        points_no = 0; misses_no++;
        scopy(buf, "CURTO DEMAIS +0");
        sfx_bad();
    }
    total_pts += points_no;
    set_msg(buf);
    sync_score();
    phase_no = 3; timer_no = 90;
    draw_scene(1, 1);
    draw_hud();
}
static int fire_held(void)
{
    if (control_joystick_mode) return input_fire_joy;
    return held_m;
}
/* avanco do rabo por quadro conforme
 * a velocidade: lenta 1/2, normal 1,
 * rapida 3/2 (quadros de ~30 fps) */
static void grow_tail(void)
{
    hold_frames++;
    if (veloc_opt == 0) {
        if ((hold_frames & 1) == 0) tail_len++;
    } else if (veloc_opt == 2) {
        tail_len++;
        if ((hold_frames & 1) == 0) tail_len++;
    } else {
        tail_len++;
    }
    if (8 + tail_len >= 124) pin_tail();
}
static void play_frame(void)
{
    if (phase_no == 0) {
        timer_no--;
        /* barra do tempo de memorizar */
        if ((timer_no % 5) == 0)
            fill_r(14 + timer_no, 36, 5, 4, C_SKY);
        if (timer_no <= 0) {
            phase_no = 1; arm_no = 0;
            set_msg(control_joystick_mode
                    ? "SEGURE O FOGO"
                    : "SEGURE M E SOLTE");
            draw_scene(0, 0);   /* tela cega */
            draw_hud();
        }
    } else if (phase_no == 1) {
        if (!fire_held()) {
            arm_no = 1;
        } else if (arm_no) {
            phase_no = 2; hold_frames = 0;
            tail_len = 0;
            set_msg("SOLTE NA HORA");
            draw_hud();
        }
    } else if (phase_no == 2) {
        if (fire_held()) {
            grow_tail();
        } else {
            pin_tail();
        }
    } else if (phase_no == 3) {
        timer_no--;
        if (timer_no <= 0) {
            if (round_cur >= rodadas_no) {
                finish_game();
            } else {
                round_cur++;
                new_round();
            }
        }
    }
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
    round_no = 13304;
    games = 0; hi_score = 0; frame_no = 0;
    rodadas_opt = 1; rodadas_no = 5; veloc_opt = 1;
    score = 0; total_pts = 0; points_no = 0;
    attempts_no = 0; hits_no = 0; misses_no = 0;
    overs_no = 0; wins_no = 0; best_no = 0;
    round_cur = 1; target_x = 58; target_y = 92;
    tail_len = 50; tail_x = 58; hold_frames = 0;
    error_no = 0; timer_no = 0; arm_no = 0;
    seconds_no = 0; last_result = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("PIN THE TAIL");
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
            if (game_state == 2) {
                seconds_no++;
                if (phase_no != 2) draw_hud();
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                rodadas_opt++;
                if (rodadas_opt > 2) rodadas_opt = 0;
                rodadas_no = rodadas_opt * 2 + 3;
                draw_title_status();
            } else if (ev_char == 'B') {
                veloc_opt++;
                if (veloc_opt > 2) veloc_opt = 0;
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
            if (ev_char == '[' || ev_char == 'M'
                || ev_char == '9') {
                game_state = 2;
                if (phase_no == 1 || phase_no == 2)
                    draw_scene(0, 0);
                else
                    draw_scene(1, phase_no == 3);
                draw_hud();
            } else if (ev_char == 'T') {
                draw_title(); game_state = 0;
            }
        } else if (game_state == 2) {
            if (!control_joystick_mode) {
                if (ev_char == 'R'
                    && phase_no != 2) {
                    setup_game();
                } else if (ev_char == 'T'
                           && phase_no != 2) {
                    game_state = 3;
                    panel_line(4, "PAUSA", C_ACC);
                    panel_line(5, "ENTER VOLTA",
                               C_TXT);
                }
                /* Q inerte no teclado */
            }
            if (game_state == 2) play_frame();
            (void)input;
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
