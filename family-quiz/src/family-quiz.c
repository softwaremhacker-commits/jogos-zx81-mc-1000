/*
 * FAMILY QUIZ (quiz em familia) ZX81
 * -> CCE MC-1000
 * Troca declarada: Trivial Pursuit nao
 * tem edicao ZX81 confirmada (Domark
 * 1986 e ZX Spectrum 48K; outras
 * plataformas sem ZX81 nas listas).
 * Substituto classico ZX81: "Family
 * Quiz 6", Sinclair Research, ZX81,
 * 1981 (Centre for Computing History;
 * coletanea de 4 quizzes). Slug
 * family-quiz livre no catalogo/repo e
 * sem colisao com risk/diplomacy/
 * jeopardy da sequencia 123.
 * Recriacao original: perguntas novas
 * em pt-BR sem acentos, sem ROM,
 * codigo, perguntas ou arte copiados.
 * Adaptacoes declaradas: tabuleiro em
 * anel de 36 casas, 6 categorias,
 * medalha ao acertar na casa-medalha
 * da categoria, acerto joga de novo,
 * erro passa a vez, vence com a meta
 * de medalhas (3/4/6); 1-4 jogadores
 * no mesmo teclado, rivais CPU
 * opcionais; sem pergunta final.
 * Teclado M rola, A-D responde, T
 * pausa; joystick 1 direcoes escolhem
 * a alternativa (cima A, dir B, baixo
 * C, esq D), fogo rola/confirma (Q e o
 * baixo do joystick 1, nao usado no
 * teclado). Nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 123, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem
 * encadear a da ROM, matriz AY reg7
 * reescrito a cada varredura, quem
 * comeca escolhe teclado/joystick,
 * desenho incremental (so casas, HUD
 * e pergunta mudam).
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
/* CG6: ceu azul, texto amarelo,
 * ameaca vermelha, gema verde */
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

static void poll_input(void)
{
    /* 16 teclas: 1<<i cabe no int de
     * 16 bits (17+ estouraria) */
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xF7, 0xEF, 0xFB, 0xFD, 0xFD, 0xFD, 0xFD, 0xFB};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x01,
         0x01, 0x01, 0x10, 0x02, 0x04, 0x08, 0x10, 0x08};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'B',
         'C', 'D', '2', 'I', 'Q', 'Y', '1', 'Z'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 16; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 16; i++)
        if ((cur & (1 << i)) && !(ev_prev & (1 << i))) {
            ev_char = chars[i];
            break;
        }
    ev_prev = cur;
}

static void input_reset(void)
{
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


/* ---------------- o jogo: FAMILY QUIZ ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode, cur_player;
int timer_no, cross_no, exit_open;
int phase_no, kills_no, quota_no;
int cell_x, cell_y, treasure_got, clues_no;
int enemy_no, exit_x, exit_y, treasure_left, facing_no;
int guard_no, reveal_no, lamp_left;
int speed_no, dist_no, scroll_no;
int ball_dx, ball_dy;
int treasure_x[1], treasure_y[1];
unsigned char treasure_state[1];
int guard_x[12], guard_y[12];
unsigned char guard_state[12];
unsigned char guard_speed[12];
unsigned char maze_cells[8];
unsigned char defl_cells[8];
unsigned char cell_state[72];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int trapped_no, holes_no, digs_no, bonks_no;
int bottle_no, pfloor_no;
char cur_word[16];
int word_len, errors_no, max_errors;
int diff_opt, vidas_opt, speed_opt;
unsigned char grid_cells[225];

/* estado do Family Quiz (lido pelo smoke) */
int n_players, cpu_on, meta_no, die_no, cat_no;
int q_no, correct_no, sel_no, winner_no;
int turns_no, right_no, wrong_no, last_result;
int medal_no, pos_arr[4], pts_arr[4], medal_arr[4];
int q_used[6];
static int anim_left, steps_left, wait_left;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;

static const char *const cat_name[6] = {
    "GEOGRAFIA", "HISTORIA", "CIENCIA",
    "ESPORTE", "ARTE", "BRASIL"
};
#if defined(SG6)
static const unsigned char cat_col[6] = {3,1,0,2,3,1};
static const unsigned char pawn_col[4] = {1,3,0,2};
#elif defined(MONO)
static const unsigned char cat_col[6] = {1,0,1,0,1,0};
static const unsigned char pawn_col[4] = {0,0,0,0};
#else
static const unsigned char cat_col[6] = {3,1,0,3,1,0};
static const unsigned char pawn_col[4] = {1,3,0,2};
#endif

/* 48 perguntas novas: 6 categorias x 8.
 * Formato: pergunta (2 linhas com |),
 * 4 alternativas, indice da certa. */
static const char *const q_text[48] = {
 "CAPITAL DA|FRANCA?","MAIOR OCEANO|DO PLANETA?",
 "O AMAZONAS|DESAGUA NO?","CAPITAL DO|JAPAO?",
 "MAIOR DESERTO|QUENTE?","CAPITAL DA|AUSTRALIA?",
 "O EVEREST FICA|EM QUE CONTINENTE?","CAPITAL DO|CANADA?",
 "INDEPENDENCIA|DO BRASIL EM?","PRIMEIRO PRESI-|DENTE DO BRASIL?",
 "FIM DA SEGUNDA|GUERRA MUNDIAL?","O HOMEM PISOU|NA LUA EM?",
 "PROCLAMACAO DA|REPUBLICA EM?","DESCOBRIMENTO|DO BRASIL EM?",
 "O MURO DE BERLIM|CAIU EM?","ULTIMO IMPERADOR|DO BRASIL?",
 "SIMBOLO QUIMICO|DO OURO?","PLANETA|VERMELHO?",
 "H2O E A FORMULA|DE QUE?","MAIOR PLANETA|DO SISTEMA?",
 "FORCA QUE ATRAI|OS CORPOS?","GAS QUE|RESPIRAMOS?",
 "UNIDADE DE|FORCA?","QUAL DESTES E|MAMIFERO?",
 "TITULOS DO BRASIL|NA COPA DO MUNDO?","JOGADORES DE UM|TIME DE FUTEBOL?",
 "ANEIS NO SIMBOLO|OLIMPICO?","MARATONA TEM|QUANTOS KM?",
 "PAIS SEDE DA|COPA DE 2014?","JOGADORES DE UM|TIME DE BASQUETE?",
 "PECAS DE CADA|JOGADOR NO XADREZ?","JOGADORES DE UM|TIME DE VOLEI?",
 "PINTOU A|MONA LISA?","ESCREVEU DOM|CASMURRO?",
 "AUTOR DE|GUERNICA?","INSTRUMENTO DE|SEIS CORDAS?",
 "NOTAS NA ESCALA|MUSICAL?","ESCREVEU OS|LUSIADAS?",
 "PINTOU OS|GIRASSOIS?","DANCA CLASSICA|COM SAPATILHA?",
 "CAPITAL DO|BRASIL?","MAIOR ESTADO|DO BRASIL?",
 "MOEDA ATUAL|DO BRASIL?","APELIDO DO RIO|SAO FRANCISCO?",
 "SALVADOR E A|CAPITAL DE?","FESTA JUNINA|E EM QUE MES?",
 "MAIOR CIDADE|DO BRASIL?","COR DA FAIXA|DA BANDEIRA?"
};
static const char *const q_alt[48][4] = {
 {"PARIS","LIMA","ROMA","OSLO"},
 {"ATLANTICO","PACIFICO","INDICO","ARTICO"},
 {"PACIFICO","ATLANTICO","INDICO","MEDITERRANEO"},
 {"PEQUIM","SEUL","TOQUIO","BANGKOK"},
 {"SAARA","GOBI","ATACAMA","KALAHARI"},
 {"SIDNEY","PERTH","CAMBERRA","DARWIN"},
 {"AFRICA","ASIA","EUROPA","AMERICA"},
 {"TORONTO","OTTAWA","VANCOUVER","QUEBEC"},
 {"1822","1889","1500","1789"},
 {"GETULIO","DEODORO","JUSCELINO","FLORIANO"},
 {"1918","1939","1945","1950"},
 {"1959","1969","1979","1989"},
 {"1822","1889","1930","1964"},
 {"1492","1500","1532","1600"},
 {"1979","1989","1999","1961"},
 {"D PEDRO 1","D JOAO 6","D PEDRO 2","D MANUEL"},
 {"AG","AU","FE","PB"},
 {"VENUS","MARTE","JUPITER","SATURNO"},
 {"SAL","AGUA","ACIDO","OXIGENIO"},
 {"SATURNO","TERRA","JUPITER","NETUNO"},
 {"GRAVIDADE","ATRITO","MAGNETISMO","INERCIA"},
 {"NITROGENIO","OXIGENIO","HELIO","VAPOR"},
 {"WATT","JOULE","NEWTON","PASCAL"},
 {"TUBARAO","BALEIA","POLVO","PINGUIM"},
 {"3","4","5","6"},
 {"9","10","11","12"},
 {"4","5","6","7"},
 {"26","32","42","50"},
 {"ALEMANHA","BRASIL","FRANCA","ESPANHA"},
 {"5","6","7","11"},
 {"12","14","16","18"},
 {"5","6","7","8"},
 {"PICASSO","DA VINCI","VAN GOGH","MONET"},
 {"ALENCAR","MACHADO","AMADO","LOBATO"},
 {"DALI","MIRO","PICASSO","GOYA"},
 {"VIOLINO","VIOLAO","FLAUTA","PIANO"},
 {"5","6","7","8"},
 {"CAMOES","PESSOA","ECA","GIL VICENTE"},
 {"MONET","CEZANNE","VAN GOGH","RENOIR"},
 {"SAMBA","TANGO","BALE","FORRO"},
 {"RIO","BRASILIA","SALVADOR","RECIFE"},
 {"PARA","BAHIA","AMAZONAS","MINAS"},
 {"CRUZEIRO","REAL","DOLAR","PESO"},
 {"VELHO CHICO","RIO MAR","RIO AZUL","RIO GRANDE"},
 {"SERGIPE","BAHIA","ALAGOAS","CEARA"},
 {"MAIO","JUNHO","JULHO","AGOSTO"},
 {"RIO","SALVADOR","SAO PAULO","FORTALEZA"},
 {"VERDE","AMARELA","BRANCA","AZUL"}
};
static const unsigned char q_ok[48] = {
 0,1,1,2,0,2,1,1, 0,1,2,1,1,1,1,2,
 1,1,1,2,0,1,2,1, 2,2,1,2,1,0,2,1,
 1,1,2,1,2,0,2,2, 1,2,1,0,1,1,2,2
};

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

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

static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}

static int medal_count(int p)
{
    int i, n;
    n = 0;
    for (i = 0; i < 6; i++)
        if (medal_arr[p] & (1 << i)) n++;
    return n;
}

static void sync_score(void)
{
    score = (unsigned int)pts_arr[0];
    *(unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score) hi_score = score;
}

static void draw_line_cached(int slot, int row,
                             const char *s,
                             unsigned char c)
{
    int i, same;
    same = lines_valid;
    if (same) {
        for (i = 0; i < 20; i++) {
            if (last_lines[slot][i] != s[i]) {
                same = 0;
                break;
            }
            if (s[i] == 0) break;
        }
    }
    if (same) return;
    for (i = 0; i < 19 && s[i]; i++)
        last_lines[slot][i] = s[i];
    last_lines[slot][i] = 0;
    panel_line(row, s, c);
}

/* anel de 36 casas: 12 em cima, 6 a
 * direita, 12 embaixo, 6 a esquerda.
 * Casa logica 10x8 em x=4..124, y=16..80. */
static void cell_xy(int pos, int *x, int *y)
{
    if (pos < 12) {
        *x = 4 + pos * 10; *y = 16;
    } else if (pos < 18) {
        *x = 114; *y = 24 + (pos - 12) * 8;
    } else if (pos < 30) {
        *x = 114 - (pos - 18) * 10; *y = 72;
    } else {
        *x = 4; *y = 64 - (pos - 30) * 8;
    }
}

static void draw_cell(int pos)
{
    int x, y, p, cat;
    cat = pos % 6;
    cell_xy(pos, &x, &y);
    box_log(x, y, 10, 8, cat_col[cat]);
    if (pos % 6 == 0) {
        /* casa-medalha: miolo destacado */
#ifdef MONO
        box_log(x + 3, y + 2, 4, 4, 1);
#else
        box_log(x + 3, y + 2, 4, 4, C_BG);
#endif
    }
    for (p = 0; p < n_players; p++) {
        if (pos_arr[p] == pos) {
            int ox, oy;
            ox = (p & 1) ? 5 : 1;
            oy = (p & 2) ? 4 : 0;
#ifdef MONO
            box_log(x + ox, y + oy, 4, 4, 0);
            box_log(x + ox + 1, y + oy + 1, 2, 2, 1);
#else
            box_log(x + ox, y + oy, 4, 4,
                    pawn_col[p]);
            box_log(x + ox + 1, y + oy + 1, 2, 2,
                    C_BG);
#endif
        }
    }
}

/* texto no centro do anel sem apagar
 * as casas laterais */
static void center_text(int y, const char *s,
                        unsigned char c)
{
    int x;
#ifdef SG6
    rect_el(10, y >> 2, 44, 4, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 10) x = 10;
    mini_text(x, (y >> 2) + 1, s, c);
#else
    rect(16, y, 96, 16, C_BG);
    x = (128 - slen(s) * 8) / 2;
    if (x < 16) x = 16;
    draw_text_xy(x, y + 2, s, c, 2);
#endif
}

static char last_center[20];
static int last_center_med;
static void draw_center(void)
{
    char buf[20];
    int i, same;
    same = lines_valid;
    if (same && last_center_med
        != medal_count(cur_player) * 10 + cur_player)
        same = 0;
    if (same) {
        for (i = 0; i < 20; i++) {
            if (last_center[i] != msg_buf[i]) {
                same = 0;
                break;
            }
            if (msg_buf[i] == 0) break;
        }
    }
    if (same) return;
    for (i = 0; i < 19 && msg_buf[i]; i++)
        last_center[i] = msg_buf[i];
    last_center[i] = 0;
    last_center_med = medal_count(cur_player) * 10
                      + cur_player;
    buf[0] = 0;
    pair(buf, "J", cur_player + 1);
    pair(buf, " MED ", medal_count(cur_player));
    pair(buf, "/", meta_no);
    center_text(32, buf, C_TXT);
    center_text(48, msg_buf, C_ACC);
}

static void draw_board(void)
{
    int i;
#ifdef MONO
    box_log(3, 15, 122, 1, 0);
    box_log(3, 80, 122, 1, 0);
    box_log(3, 15, 1, 66, 0);
    box_log(124, 15, 1, 66, 0);
#endif
    for (i = 0; i < 36; i++)
        draw_cell(i);
    draw_center();
}

static void draw_hud(void)
{
    char buf[36];
    int p;
    buf[0] = 0;
    for (p = 0; p < n_players; p++) {
        if (p) scat(buf, " ");
        pair(buf, "J", p + 1);
        scat(buf, ":");
        pair(buf, "", pts_arr[p]);
    }
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    if (die_no > 0)
        pair(buf, "DADO ", die_no);
    else
        pair(buf, "VEZ J", cur_player + 1);
    scat(buf, " ");
    scat(buf, cat_name[cat_no]);
    draw_line_cached(1, 5, buf, C_ACC);
    draw_center();
}

static void draw_alt(int i)
{
    char buf[20];
    buf[0] = (char)('A' + i);
    buf[1] = ' ';
    buf[2] = 0;
    scat(buf, q_alt[q_no][i]);
    panel_line(8 + i, buf,
               i == sel_no ? C_ACC : C_TXT);
}

static void draw_question(void)
{
    char l1[20], l2[20], buf[20];
    const char *t;
    int i, j;
    t = q_text[q_no];
    i = 0;
    while (t[i] && t[i] != '|' && i < 19) {
        l1[i] = t[i]; i++;
    }
    l1[i] = 0;
    j = 0;
    if (t[i] == '|') {
        i++;
        while (t[i] && j < 19) {
            l2[j] = t[i]; i++; j++;
        }
    }
    l2[j] = 0;
    panel_line(6, l1, C_TXT);
    panel_line(7, l2, C_TXT);
    for (i = 0; i < 4; i++)
        draw_alt(i);
}

static void clear_question(void)
{
    int i;
    for (i = 6; i < 12; i++)
        panel_line(i, "", C_TXT);
}

static void draw_table(void)
{
    clear_screen();
    lines_valid = 0;
    draw_board();
    draw_hud();
    if (phase_no == 3 || phase_no == 4)
        draw_question();
    else
        clear_question();
    lines_valid = 1;
}

static const int meta_tab[3] = {3, 4, 6};

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A JOGADORES ", diff_opt + 1);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "B CPU ");
    scat(buf, vidas_opt ? "SIM" : "NAO");
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 MEDALHAS ", meta_tab[speed_opt]);
    panel_line(8, buf, C_TXT);
}

static void draw_title(void)
{
    clear_screen();
    panel_line(0, "FAMILY QUIZ", C_ACC);
    panel_line(1, "QUIZ EM FAMILIA", C_TXT);
    panel_line(2, "ROLE O DADO", C_TXT);
    panel_line(3, "RESPONDA E", C_ACC);
    panel_line(4, "COLETE MEDALHAS", C_TXT);
    draw_title_status();
    panel_line(9, "H AJUDA", C_ACC);
    panel_line(10, "M TECLADO", C_TXT);
    panel_line(11, "FOGO JOYSTICK", C_TXT);
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "ROLE O DADO E",
        "ANDE NO ANEL",
        "A CASA DA A",
        "CATEGORIA",
        "ACERTO JOGA",
        "DE NOVO",
        "MEDALHA NA CASA",
        "DE 6 EM 6"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "M ROLA A-D RESP", C_TXT);
    panel_line(11, "T PAUSA", C_ACC);
}

static int is_cpu_turn(void)
{
    if (!cpu_on) return 0;
    return cur_player > 0;
}

static void setup_game(void)
{
    int i;
    games++;
    n_players = diff_opt + 1;
    cpu_on = vidas_opt;
    if (cpu_on && n_players < 2) n_players = 2;
    meta_no = meta_tab[speed_opt];
    cur_player = 0;
    die_no = 0;
    cat_no = 0;
    q_no = 0;
    correct_no = 0;
    sel_no = 0;
    winner_no = -1;
    turns_no = 0;
    right_no = 0;
    wrong_no = 0;
    last_result = 0;
    medal_no = 0;
    end_reason = 0;
    phase_no = 0;
    anim_left = 0;
    steps_left = 0;
    wait_left = 0;
    for (i = 0; i < 4; i++) {
        pos_arr[i] = 0;
        pts_arr[i] = 0;
        medal_arr[i] = 0;
    }
    for (i = 0; i < 6; i++)
        q_used[i] = rng_next(8);
    rng_state = (unsigned int)(23456 + frame_no * 97
                               + games * 131);
    set_msg("ROLE O DADO");
    game_state = 2;
    draw_table();
    sync_score();
}

static void ask_question(void)
{
    /* casa-medalha (de 6 em 6) pergunta
     * da categoria dela: pos/6; nas
     * outras, a categoria gira pos%6 */
    if (pos_arr[cur_player] % 6 == 0)
        cat_no = pos_arr[cur_player] / 6;
    else
        cat_no = pos_arr[cur_player] % 6;
    q_no = cat_no * 8 + q_used[cat_no];
    q_used[cat_no]++;
    if (q_used[cat_no] > 7) q_used[cat_no] = 0;
    correct_no = q_ok[q_no];
    sel_no = 0;
    phase_no = 3;
    wait_left = 30;   /* tempo da CPU pensar */
    set_msg("RESPONDA");
    lines_valid = 0;
    draw_hud();
    draw_question();
    lines_valid = 1;
}

static void next_turn(void)
{
    cur_player++;
    if (cur_player >= n_players) cur_player = 0;
    die_no = 0;
    phase_no = 0;
    wait_left = 30;
    set_msg(is_cpu_turn() ? "VEZ DA CPU"
                          : "ROLE O DADO");
    lines_valid = 0;
    draw_hud();
    clear_question();
    lines_valid = 1;
}

static void answer(int choice)
{
    int pos;
    sel_no = choice;
    phase_no = 4;
    wait_left = 25;
    pos = pos_arr[cur_player];
    if (choice == correct_no) {
        right_no++;
        last_result = 1;
        pts_arr[cur_player] += 100;
        medal_no = 0;
        if (pos % 6 == 0) {
            if (!(medal_arr[cur_player]
                  & (1 << cat_no))) {
                medal_arr[cur_player] |= (1 << cat_no);
                medal_no = 1;
                pts_arr[cur_player] += 200;
            }
        }
        if (medal_count(cur_player) >= meta_no) {
            winner_no = cur_player;
            end_reason = 1;
            game_state = 5;
            set_msg("VENCEU!");
            sfx_fanfare();
        } else {
            set_msg(medal_no ? "MEDALHA!"
                             : "CERTO!");
            sfx_fanfare();
        }
    } else {
        wrong_no++;
        last_result = 2;
        medal_no = 0;
        set_msg("ERRADO!");
        sfx_boom();
    }
    lines_valid = 0;
    draw_hud();
    draw_alt(choice);
    lines_valid = 1;
    sync_score();
}

static void start_roll(void)
{
    die_no = rng_next(6) + 1;
    anim_left = 10;
    phase_no = 1;
    turns_no++;
    set_msg("ROLANDO...");
    lines_valid = 0;
    draw_hud();
    lines_valid = 1;
    sfx_ok();
}

static void play_frame(int input)
{
    int fire, choice;
    (void)input;
    if (phase_no == 1) {
        anim_left--;
        if (anim_left <= 0) {
            steps_left = die_no;
            phase_no = 2;
            wait_left = 6;
            set_msg("ANDANDO...");
            lines_valid = 0; draw_hud(); lines_valid = 1;
        }
        return;
    }
    if (phase_no == 2) {
        if (wait_left > 0) {
            wait_left--;
            return;
        }
        {
            int old;
            old = pos_arr[cur_player];
            pos_arr[cur_player]++;
            if (pos_arr[cur_player] > 35)
                pos_arr[cur_player] = 0;
            draw_cell(old);
            draw_cell(pos_arr[cur_player]);
            sfx_ok();
        }
        steps_left--;
        wait_left = 6;
        if (steps_left <= 0)
            ask_question();
        return;
    }
    if (phase_no == 4) {
        if (wait_left > 0) {
            wait_left--;
            return;
        }
        if (game_state == 5) return;
        if (last_result == 1) {
            phase_no = 0;
            die_no = 0;
            set_msg(is_cpu_turn() ? "VEZ DA CPU"
                                  : "ROLE O DADO");
            lines_valid = 0;
            draw_hud();
            clear_question();
            lines_valid = 1;
        } else
            next_turn();
        return;
    }
    if (is_cpu_turn()) {
        if (phase_no == 0) {
            if (wait_left > 0) {
                wait_left--;
                return;
            }
            start_roll();
        } else if (phase_no == 3) {
            if (wait_left > 0) {
                wait_left--;
                return;
            }
            if (rng_next(100) < 55)
                answer(correct_no);
            else {
                choice = rng_next(4);
                if (choice == correct_no)
                    choice = (choice + 1) % 4;
                answer(choice);
            }
        }
        return;
    }
    fire = 0;
    if (control_joystick_mode) {
        if (ev_char == '9') fire = 1;
    } else {
        if (ev_char == 'M' || ev_char == '\\'
            || ev_char == '[') fire = 1;
    }
    if (phase_no == 0) {
        if (fire) start_roll();
    } else if (phase_no == 3) {
        if (control_joystick_mode) {
            choice = -1;
            if (ev_char == 'I') choice = 0;
            else if (ev_char == '1') choice = 1;
            else if (ev_char == 'Q') choice = 2;
            else if (ev_char == 'Y') choice = 3;
            if (choice >= 0 && choice != sel_no) {
                int old_sel;
                old_sel = sel_no;
                sel_no = choice;
                draw_alt(old_sel);
                draw_alt(sel_no);
                sfx_ok();
            }
            if (fire) answer(sel_no);
        } else {
            choice = -1;
            if (ev_char == 'A') choice = 0;
            else if (ev_char == 'B') choice = 1;
            else if (ev_char == 'C') choice = 2;
            else if (ev_char == 'D') choice = 3;
            if (choice >= 0) answer(choice);
        }
    }
    sync_score();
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
    int i;
    round_no = 12301;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 0;
    players_mode = 0;
    cur_player = 0;
    level_no = 6;
    diff_opt = 1;    /* 2 jogadores */
    vidas_opt = 1;   /* CPU sim */
    speed_opt = 2;   /* 6 medalhas */
    score = 0;
    hits_no = 0;
    shots_no = 0;
    n_players = 2;
    cpu_on = 1;
    meta_no = 6;
    die_no = 0;
    cat_no = 0;
    q_no = 0;
    correct_no = 0;
    sel_no = 0;
    winner_no = -1;
    turns_no = 0;
    right_no = 0;
    wrong_no = 0;
    last_result = 0;
    medal_no = 0;
    end_reason = 0;
    phase_no = 0;
    anim_left = 0;
    steps_left = 0;
    wait_left = 0;
    rng_state = 34567;
    player_x = 2;
    player_y = 0;
    for (i = 0; i < 4; i++) {
        pos_arr[i] = 0;
        pts_arr[i] = 0;
        medal_arr[i] = 0;
    }
    for (i = 0; i < 225; i++)
        grid_cells[i] = 0;
    scopy(cur_word, "FAMILY");
    word_len = 6;
    set_msg("QUIZ EM FAMILIA");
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
    lines_valid = 0;
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                diff_opt++;
                if (diff_opt > 3) diff_opt = 0;
                skill_mode = diff_opt;
                draw_title_status();
            } else if (ev_char == 'B') {
                vidas_opt = vidas_opt ? 0 : 1;
                players_mode = vidas_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                speed_opt++;
                if (speed_opt > 2) speed_opt = 0;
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
                || ev_char == '\\'
                || ev_char == '[') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                draw_table();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T'
                && !control_joystick_mode) {
                game_state = 3;
                center_text(32, "PAUSA", C_ACC);
                center_text(48, "ENTER VOLTA",
                            C_TXT);
            } else
                play_frame(input);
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
