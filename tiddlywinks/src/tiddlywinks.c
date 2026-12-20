/*
 * TIDDLYWINKS ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada: type-in de
 * Tim Grubb para o ZX81 de 1K, revista
 * Sinclair Programs, jan/fev 1983:
 * fichas numeradas de 1 a 3, escolhe-se
 * a ficha e a forca do salto para cair
 * no pote no meio da tela; o computador
 * conta as tentativas ate todas cairem
 * no pote. Slug tiddlywinks livre no
 * catalogo, no repo e na sequencia 130
 * (conferido antes de fixar e de novo
 * antes de escrever). Sem troca.
 * Recriacao original pelas regras
 * publicas, textos pt-BR proprios: sem
 * ROM, codigo ou arte copiados.
 * Adaptacoes declaradas: mira com
 * angulo (O/P) alem da forca (A/Z),
 * salto animado com sombra e rebote
 * nas bordas, opcoes de 3, 6 ou 9
 * fichas e vento opcional, pontos
 * (100 por ficha, -5 por salto, bonus
 * por terminar abaixo do par) e
 * relogio. Apos cada salto a selecao
 * avanca para a proxima ficha fora.
 * Teclado O/P mira, A/Z forca, M salta,
 * N troca ficha, 1-9 escolhe, T pausa,
 * R recomeca. Joystick 1 esquerda/
 * direita mira, cima/baixo forca, fogo
 * salta; Q e o baixo do joystick 1,
 * inerte no teclado. Quem comeca
 * escolhe; nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 130, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem
 * encadear a da ROM, matriz AY reg7
 * reescrito a cada varredura, desenho
 * incremental (so ficha/seta mudam).
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * placar em letras de bloco, EMU1000
 * nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos.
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
/* CG6: feltro verde, texto amarelo,
 * detalhe vermelho, carta amarela */
#define C_BG      0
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


/* ---------------- o jogo: KNIGHT'S TOUR ---------------- */
int game_state;

/* ---------------- o jogo: TIDDLYWINKS ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int fichas_opt, vento_opt, fichas_no;
int selected_no, angle_idx, force_no;
int attempts_no, potted_no, wind_no;
int wins_no, losses_no, best_no;
int seconds_no, total_pts, points_no;
int diff_opt, vidas_opt, speed_opt;
int wink_x[9], wink_y[9], wink_in[9];
static char msg_buf[24];
static unsigned int rng_state;

#define POT_X 64
#define POT_Y 88
#define POT_R 11
#define TAB_X 10
#define TAB_Y 38
#define TAB_W 108
#define TAB_H 118

#if defined(SG6)
#define C_TABLE 2
#define C_BORDER2 1
#define C_POT 3
#define C_POTIN 4
#elif defined(MONO)
#define C_TABLE 1
#define C_BORDER2 0
#define C_POT 0
#define C_POTIN 1
#else
#define C_TABLE 2
#define C_BORDER2 1
#define C_POT 3
#define C_POTIN 0
#endif

static const int cos72[72] = {
100,100,98,97,94,91,87,82,77,71,64,57,50,42,34,26,17,9,0,-9,-17,-26,-34,-42,-50,-57,-64,-71,-77,-82,-87,-91,-94,-97,-98,-100,-100,-100,-98,-97,-94,-91,-87,-82,-77,-71,-64,-57,-50,-42,-34,-26,-17,-9,0,9,17,26,34,42,50,57,64,71,77,82,87,91,94,97,98,100};
static const int sin72[72] = {
0,9,17,26,34,42,50,57,64,71,77,82,87,91,94,97,98,100,100,100,98,97,94,91,87,82,77,71,64,57,50,42,34,26,17,9,0,-9,-17,-26,-34,-42,-50,-57,-64,-71,-77,-82,-87,-91,-94,-97,-98,-100,-100,-100,-98,-97,-94,-91,-87,-82,-77,-71,-64,-57,-50,-42,-34,-26,-17,-9};

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) {
        scat(buf, "-");
        num_to_str(num, -v);
    } else
        num_to_str(num, v);
    scat(buf, num);
}

static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    msg_id++;
}

static void sync_score(void)
{
    score = total_pts > 0 ? (unsigned int)total_pts : 0;
    *(unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score) hi_score = score;
}

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

/* retangulo em coordenadas logicas 128x192 */
static void fill_r(int x, int y, int w, int h,
                   unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = (w + 1) / 2;
    eh = (h + 3) / 4;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

static void dot_at(int x, int y, unsigned char c)
{
#ifdef SG6
    sg_plot_el(x / 2, y / 4, c);
#else
    rect(x, y, 2, 2, c);
#endif
}

/* disco visualmente redondo nas 3 versoes;
 * meias-larguras tabeladas (sem multiplicar
 * no laco: o voo redesenha varios discos) */
static const unsigned char disc_w[12][12] = {
{0,0,0,0,0,0,0,0,0,0,0,0},
{1,0,0,0,0,0,0,0,0,0,0,0},
{2,1,0,0,0,0,0,0,0,0,0,0},
{3,2,2,0,0,0,0,0,0,0,0,0},
{4,3,3,2,0,0,0,0,0,0,0,0},
{5,4,4,4,3,0,0,0,0,0,0,0},
{6,5,5,5,4,3,0,0,0,0,0,0},
{7,6,6,6,5,4,3,0,0,0,0,0},
{8,7,7,7,6,6,5,3,0,0,0,0},
{9,8,8,8,8,7,6,5,4,0,0,0},
{10,9,9,9,9,8,8,7,6,4,0,0},
{11,10,10,10,10,9,9,8,7,6,4,0}
};
static void disc(int cx, int cy, int r, unsigned char c)
{
    int dy, dx, ady;
#ifdef SG6
    int ncx, ncy, nr;
    ncx = cx / 2;
    ncy = cy / 4;
    nr = (r + 2) / 3;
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

static void erase_box(int cx, int cy, int r)
{
#ifdef SG6
    rect_el(cx / 2 - r / 3 - 1, cy / 4 - r / 3 - 1,
            2 * (r / 3) + 3, 2 * (r / 3) + 3,
            C_TABLE);
#else
    rect(cx - r - 1, cy - r - 1, 2 * r + 3, 2 * r + 3,
         C_TABLE);
#endif
}

static unsigned char wink_color(int i)
{
#if defined(SG6)
    if (i % 3 == 0) return 1;
    if (i % 3 == 1) return 3;
    return 0;
#elif defined(MONO)
    return (i & 1) ? 1 : 0;
#else
    if (i % 3 == 0) return 1;
    if (i % 3 == 1) return 3;
    return 0;
#endif
}

static unsigned char wink_num_color(int i)
{
#if defined(SG6)
    return (i % 3 == 0) ? 3 : 1;
#elif defined(MONO)
    return (i & 1) ? 0 : 1;
#else
    return (i % 3 == 0) ? 2 : 1;
#endif
}

static void small_text(int x, int y, const char *s,
                       unsigned char c)
{
#ifdef SG6
    mini_text(x / 2, y / 4, s, c);
#else
    draw_text_xy(x, y, s, c, 1);
#endif
}

static void draw_pot(void)
{
#ifdef SG6
    disc(POT_X, POT_Y, 14, C_POT);
    disc(POT_X, POT_Y, 11, C_POTIN);
#else
    disc(POT_X, POT_Y, POT_R, C_POT);
    disc(POT_X, POT_Y, POT_R - 3, C_POTIN);
#endif
}

static void draw_wink_at(int i, int x, int y)
{
    char num[2];
#ifdef SG6
    if (game_state == 0) {
        disc(x, y, 6, C_BORDER2);
        disc(x, y, 5, wink_color(i));
    } else {
        disc(x, y, 9, C_BORDER2);
        disc(x, y, 7, wink_color(i));
    }
#else
    disc(x, y, 6, C_BORDER2);
    disc(x, y, 5, wink_color(i));
#endif
    num[0] = (char)('1' + i);
    num[1] = 0;
#ifdef SG6
    mini_text(x / 2 - 1, y / 4 - 1, num,
              wink_num_color(i));
#else
    draw_text_xy(x - 1, y - 2, num,
                 wink_num_color(i), 1);
#endif
}

static void draw_winks(void)
{
    int i;
    for (i = 0; i < fichas_no; i++)
        if (!wink_in[i] && wink_x[i] >= 0)
            draw_wink_at(i, wink_x[i], wink_y[i]);
    for (i = 0; i < fichas_no; i++)
        if (wink_in[i])
            draw_wink_at(i, wink_x[i], wink_y[i]);
}

static void draw_arrow(unsigned char c)
{
    int k, x, y;
    if (game_state != 2) return;
    if (wink_in[selected_no]) return;
#ifdef SG6
    /* um ponto so: a cor SG6 e por celula
     * 2x3, varios pontos viram coluna */
    for (k = 3; k <= 3; k++) {
#else
    for (k = 1; k <= 4; k++) {
#endif
        x = wink_x[selected_no]
            + cos72[angle_idx] * k * 8 / 100;
        y = wink_y[selected_no]
            + sin72[angle_idx] * k * 8 / 100;
        dot_at(x, y, c);
    }
}

static void draw_table(void)
{
    fill_r(TAB_X - 2, TAB_Y - 2, TAB_W + 4, TAB_H + 4,
           C_BORDER2);
    fill_r(TAB_X, TAB_Y, TAB_W, TAB_H, C_TABLE);
    draw_pot();
    draw_winks();
    draw_arrow(C_ACC);
}

static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "POTE ", potted_no);
    pair(buf, "/", fichas_no);
    pair(buf, " PTS ", total_pts);
#ifdef SG6
    text_at(0, buf, C_TXT);
    text_at(4, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "TENT ", attempts_no);
    pair(buf, " F", force_no);
    if (vento_opt)
        pair(buf, " V", wind_no);
    text_at(42, buf, C_TXT);
    text_at(45, "OPAZ M N T R", C_TXT);
#else
    text_at(0, buf, C_TXT);
    text_at(16, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "TENT ", attempts_no);
    pair(buf, " F", force_no);
    if (vento_opt)
        pair(buf, " V", wind_no);
    text_at(160, buf, C_TXT);
    text_at(176, "OPAZ M N T R", C_TXT);
#endif
}

static void draw_timer(void)
{
    draw_hud();
}

static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "A FICHAS ", fichas_no);
    panel_line(6, buf, C_TXT);
    panel_line(7, vento_opt ? "B VENTO SIM"
                            : "B VENTO NAO", C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", best_no);
    pair(buf, " VENC ", wins_no);
    panel_line(8, buf, C_ACC);
}

static void draw_title(void)
{
    static const char *const ls[] = {
        "TIDDLYWINKS", "JOGO DAS FICHAS",
        "JOGUE TODAS",
        "NO POTE CENTRAL", ""
    };
    int save_state;
    clear_screen();
    panel_lines(ls, 5, 0);
    panel_line(5, "", C_TXT);
    /* pote e tres fichas de enfeite */
    save_state = game_state;
    game_state = 0;
    disc(64, 84, 10, C_POT);
    disc(64, 84, 7, C_POTIN);
    draw_wink_at(0, 34, 84);
    draw_wink_at(1, 94, 84);
    draw_wink_at(2, 64, 84);
    game_state = save_state;
    panel_line(9, "H AJUDA", C_TXT);
    panel_line(10, "M TECLADO", C_TXT);
    panel_line(11, "FOGO JOYSTICK", C_TXT);
    draw_title_status();
}

static void draw_help(void)
{
    static const char *const ls[] = {
        "COMO JOGAR", "ESCOLHA A FICHA",
        "MIRA COM O E P",
        "FORCA COM A E Z",
        "M SALTA A FICHA", "",
        "N TROCA FICHA",
        "1 A 9 ESCOLHE",
        "CAIR NO POTE",
        "VALE 100 PONTOS",
        "CADA SALTO -5",
        "T PAUSA R REFAZ"
    };
    clear_screen();
    panel_lines(ls, 12, 0);
}

static void place_winks(void)
{
    static const int sx[9] = {
        34, 64, 94, 26, 50, 78, 102, 38, 90
    };
    static const int sy[9] = {
        140, 146, 140, 124, 132, 132, 124, 146, 146
    };
    int i;
    for (i = 0; i < 9; i++) {
        wink_x[i] = sx[i];
        wink_y[i] = sy[i];
        wink_in[i] = 0;
    }
    if (fichas_no == 3) {
        wink_x[0] = 34; wink_y[0] = 140;
        wink_x[1] = 64; wink_y[1] = 146;
        wink_x[2] = 94; wink_y[2] = 140;
    }
}

static void roll_wind(void)
{
    wind_no = vento_opt ? rnd(13) - 6 : 0;
}

static void setup_game(void)
{
    place_winks();
    selected_no = 0;
    angle_idx = 54;      /* para cima */
    force_no = 10;
    attempts_no = 0;
    potted_no = 0;
    seconds_no = 0;
    total_pts = 0;
    points_no = 0;
    roll_wind();
    games++;
    game_state = 2;
    phase_no = 2;
    set_msg("MIRA E SALTA");
    clear_screen();
    draw_table();
    draw_hud();
    sync_score();
}

static void update_points(void)
{
    total_pts = potted_no * 100 - attempts_no * 5;
    if (total_pts < 0) total_pts = 0;
    sync_score();
}

static void finish_game(void)
{
    int par, bonus;
    game_state = 5;
    phase_no = 5;
    last_result = 1;
    wins_no++;
    par = fichas_no * 4;
    bonus = 0;
    if (attempts_no < par)
        bonus = (par - attempts_no) * 20;
    points_no = bonus;
    total_pts += bonus;
    if (best_no == 0 || attempts_no < best_no)
        best_no = attempts_no;
    set_msg("TODAS NO POTE");
    sfx_fanfare();
    sync_score();
    draw_table();
    draw_hud();
#ifdef SG6
    text_at(45, "M VOLTA", C_ACC);
#else
    text_at(176, "M VOLTA", C_ACC);
#endif
}

static void select_next(void)
{
    int k, i;
    for (k = 1; k <= fichas_no; k++) {
        i = selected_no + k;
        if (i >= fichas_no) i -= fichas_no;
        if (!wink_in[i]) {
            selected_no = i;
            return;
        }
    }
}

static void aim_changed(void)
{
    draw_pot();
    draw_winks();
    draw_arrow(C_ACC);
    draw_hud();
}

static void turn_angle(int d)
{
    draw_arrow(C_TABLE);
    angle_idx += d;
    if (angle_idx < 0) angle_idx += 72;
    if (angle_idx >= 72) angle_idx -= 72;
    aim_changed();
    sfx_flag();
}

static void change_force(int d)
{
    force_no += d;
    if (force_no < 1) force_no = 1;
    if (force_no > 24) force_no = 24;
    draw_hud();
    sfx_flag();
}

static void cycle_wink(void)
{
    draw_arrow(C_TABLE);
    select_next();
    aim_changed();
    sfx_ok();
}

static void pick_wink(int i)
{
    if (i < 0 || i >= fichas_no) return;
    if (wink_in[i]) {
        set_msg("JA ESTA NO POTE");
        draw_hud();
        sfx_bad();
        return;
    }
    draw_arrow(C_TABLE);
    selected_no = i;
    aim_changed();
    sfx_ok();
}

static void flip_wink(void)
{
    static const int arc[11] = {
        0, 6, 11, 14, 16, 17, 16, 14, 11, 6, 0
    };
    int i, dist, tx, ty, sx, sy, k, x, y, px, py;
    int dx, dy;
    i = selected_no;
    if (wink_in[i]) return;
    attempts_no++;
    dist = force_no * 4;
    sx = wink_x[i];
    sy = wink_y[i];
    tx = sx + cos72[angle_idx] * dist / 100 + wind_no;
    ty = sy + sin72[angle_idx] * dist / 100;
    /* rebate nas bordas da mesa */
    if (tx < TAB_X + 7) tx = 2 * (TAB_X + 7) - tx;
    if (tx > TAB_X + TAB_W - 7)
        tx = 2 * (TAB_X + TAB_W - 7) - tx;
    if (ty < TAB_Y + 7) ty = 2 * (TAB_Y + 7) - ty;
    if (ty > TAB_Y + TAB_H - 7)
        ty = 2 * (TAB_Y + TAB_H - 7) - ty;
    if (tx < TAB_X + 7) tx = TAB_X + 7;
    if (tx > TAB_X + TAB_W - 7) tx = TAB_X + TAB_W - 7;
    if (ty < TAB_Y + 7) ty = TAB_Y + 7;
    if (ty > TAB_Y + TAB_H - 7) ty = TAB_Y + TAB_H - 7;
    draw_arrow(C_TABLE);
    wink_x[i] = -100;   /* some da mesa no voo */
    px = sx;
    py = sy;
    sfx_flag();
    for (k = 1; k <= 10; k++) {
        x = sx + (tx - sx) * k / 10;
        y = sy + (ty - sy) * k / 10;
        erase_box(px, py, 7);
        erase_box(px, py + arc[k - 1], 4);
        draw_pot();
        draw_winks();
        disc(x, y, 3, C_BORDER2);   /* sombra */
        draw_wink_at(i, x, y - arc[k]);
        px = x;
        py = y - arc[k];
        /* espera curta sem frame_wait: no
         * voo o relogio de ticks nao anda
         * com o laco principal parado */
        for (dx = 0; dx < 1200; dx++)
            ;
    }
    erase_box(px, py, 7);
    erase_box(tx, ty, 4);
    dx = tx - POT_X;
    dy = ty - POT_Y;
    if (dx * dx + dy * dy <= 100) {
        wink_in[i] = 1;
        wink_x[i] = POT_X + (i % 3 - 1) * 4;
        wink_y[i] = POT_Y + (i / 3 - 1) * 4;
        potted_no++;
        set_msg("NO POTE");
        sfx_ok();
    } else {
        wink_x[i] = tx;
        wink_y[i] = ty;
        set_msg("QUASE LA");
        sfx_bad();
    }
    update_points();
    roll_wind();
    if (potted_no >= fichas_no) {
        finish_game();
        return;
    }
    select_next();
    draw_table();
    draw_hud();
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
    round_no = 13004;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    fichas_opt = 0;
    fichas_no = 3;
    vento_opt = 0;
    diff_opt = 0;
    vidas_opt = 0;
    speed_opt = 0;
    score = 0;
    total_pts = 0;
    points_no = 0;
    attempts_no = 0;
    potted_no = 0;
    wins_no = 0;
    losses_no = 0;
    best_no = 0;
    selected_no = 0;
    angle_idx = 54;
    force_no = 10;
    wind_no = 0;
    seconds_no = 0;
    last_result = 0;
    end_reason = 0;
    phase_no = 0;
    frame_div = 0;
    rng_state = 0xACE1U;
    place_winks();
    set_msg("TIDDLYWINKS");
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
    ticks = 0;
    next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    sync_score();
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        (void)input;
        frame_no++;
        rng_state += (unsigned int)frame_no;
        frame_div++;
        if (frame_div >= 30) {
            frame_div = 0;
            if (game_state == 2)
                seconds_no++;
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                fichas_opt++;
                if (fichas_opt > 2) fichas_opt = 0;
                if (fichas_opt == 0) fichas_no = 3;
                if (fichas_opt == 1) fichas_no = 6;
                if (fichas_opt == 2) fichas_no = 9;
                diff_opt = fichas_opt;
                draw_title_status();
            } else if (ev_char == 'B') {
                vento_opt = vento_opt ? 0 : 1;
                vidas_opt = vento_opt;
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
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[' || ev_char == 'M'
                || ev_char == '9') {
                game_state = 2;
                clear_screen();
                draw_table();
                draw_hud();
            } else if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if (ev_char == 'Y')
                    turn_angle(-1);
                else if (ev_char == '1')
                    turn_angle(1);
                else if (ev_char == 'I')
                    change_force(1);
                else if (ev_char == 'Q')
                    change_force(-1);
                else if (ev_char == '9')
                    flip_wink();
            } else {
                if (ev_char == 'O')
                    turn_angle(-1);
                else if (ev_char == 'P')
                    turn_angle(1);
                else if (ev_char == 'A')
                    change_force(1);
                else if (ev_char == 'Z')
                    change_force(-1);
                else if (ev_char == 'M'
                         || ev_char == '[')
                    flip_wink();
                else if (ev_char == 'N')
                    cycle_wink();
                else if (ev_char >= '1'
                         && ev_char <= '9')
                    pick_wink(ev_char - '1');
                else if (ev_char == 'R')
                    setup_game();
                else if (ev_char == 'T') {
                    game_state = 3;
                    panel_line(4, "PAUSA", C_ACC);
                    panel_line(5, "ENTER VOLTA",
                               C_TXT);
                }
                /* Q inerte no teclado: e o
                 * baixo do joystick 1 */
            }
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0)
                ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
