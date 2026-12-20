/*
 * GOMOKU (cinco em linha) ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada: "Gomoku on the
 * ZX81", ZXzine n. 11 (jan/2025), de
 * Timothy Swenson (Timex/Sinclair
 * Computers): versao BASIC de tabuleiro
 * 10x10, opcao de sair primeiro ou
 * segundo, entrada por letra/numero e a
 * limitacao de nao reconhecer a vitoria;
 * o artigo cita ainda outra versao ZX81
 * de Jarislav Beram (2016). Editora/ano
 * comercial nao constam. Slug gomoku
 * nao constava do catalogo nem do repo.
 * Regras classicas recriadas de
 * descricoes publicas, sem ROM, codigo
 * ou arte copiados.
 * Adaptacoes declaradas: cursor nas
 * casas (em vez de letra/numero),
 * tabuleiro 10 (o do ZX81), 13 ou 15,
 * CPU em 3 niveis (facil joga perto ao
 * acaso sem bloquear de proposito;
 * medio/forte avaliam janelas de cinco
 * no ataque e na defesa), deteccao de
 * vitoria/empate com linha destacada
 * (o ZX81 citado nao detectava),
 * placar de vitorias e pontos.
 * Teclado O/P/A/Z move o cursor,
 * M/espaco/ENTER poe a pedra, T pausa;
 * joystick 1 direcoes movem e fogo poe
 * (Q e o baixo do joystick 1, nao
 * usado no teclado). Nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 121, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental
 * (so a casa do cursor/pedra muda).
 * CG6 $98, RG6 -DMONO $9E (desenho preto
 * sobre fundo branco), SG6 -DSG6 $60
 * (A/S global, placar em letras de
 * bloco, EMU1000 nao renderiza SG6).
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
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 */
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD, 0xFB};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04, 0x01};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q', 'B'};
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


/* ---------------- o jogo: GOMOKU ----------------
 * Cinco pedras em linha (horizontal,
 * vertical ou diagonal) vencem. Voce e
 * a pedra vermelha/preta, a CPU a azul/
 * branca. Tabuleiro 10/13/15, CPU em
 * 3 niveis, quem sai pode ser voce ou
 * a CPU (opcao 2 no titulo). */
#if defined(SG6)
#define COL_BOARD 0
#define COL_LINE  1
#define COL_P1    3
#define COL_CPU   2
#define COL_CUR   1
#define COL_WIN   1
#elif defined(MONO)
#define COL_BOARD 1
#define COL_LINE  0
#define COL_P1    0
#define COL_CPU   1
#define COL_CUR   0
#define COL_WIN   0
#else
#define COL_BOARD 0
#define COL_LINE  1
#define COL_P1    3
#define COL_CPU   2
#define COL_CUR   1
#define COL_WIN   1
#endif

#define MAXN 15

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
int board_n, wins_p1, wins_cpu, draws_no;
int moves_no, stones_p1, stones_cpu;
int last_x, last_y, cpu_timer, cursor_on;
int win_x[5], win_y[5];
static int move_clock, blink_clock;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;
static int hud_key_a, hud_key_b;

static const int board_tab[3] = {10, 13, 15};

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

static int cell_size(void)
{
#ifdef SG6
    return board_n == 10 ? 3 : 2;
#else
    if (board_n == 10) return 12;
    if (board_n == 13) return 9;
    return 8;
#endif
}

static int org_x(void)
{
#ifdef SG6
    return (64 - board_n * cell_size()) / 2;
#else
    return (128 - board_n * cell_size()) / 2;
#endif
}

static int org_y(void)
{
#ifdef SG6
    return 9 + (32 - board_n * cell_size()) / 2;
#else
    return 34 + (120 - board_n * cell_size()) / 2;
#endif
}

static int is_win_cell(int cx, int cy)
{
    int i;
    if (end_reason == 0) return 0;
    for (i = 0; i < 5; i++)
        if (win_x[i] == cx && win_y[i] == cy)
            return 1;
    return 0;
}

/* desenha UMA casa (incremental): fundo,
 * grade, pedra, marca da ultima jogada
 * da CPU e moldura do cursor se ligada */
static void draw_cell(int cx, int cy)
{
    int v, cs, x, y;
    v = grid_cells[cy * MAXN + cx];
    cs = cell_size();
    x = org_x() + cx * cs;
    y = org_y() + cy * cs;
#ifdef SG6
    rect_el(x, y, cs, cs,
            is_win_cell(cx, cy) ? COL_WIN : COL_BOARD);
    if (v == 1)
        rect_el(x, y, cs, cs, COL_P1);
    else if (v == 2) {
        rect_el(x, y, cs, cs, COL_CPU);
        if (cs > 2)
            rect_el(x + 1, y + 1, 1, 1, COL_BOARD);
    }
    if (cx == last_x && cy == last_y && v == 2
        && cs > 2)
        rect_el(x + 1, y + 1, 1, 1, COL_CUR);
    if (cursor_on && cx == player_x
        && cy == player_y && game_state == 2) {
        rect_el(x, y, cs, 1, COL_CUR);
        rect_el(x, y + cs - 1, cs, 1, COL_CUR);
    }
#else
    box_log(x, y, cs, cs,
            is_win_cell(cx, cy) ? COL_WIN : COL_BOARD);
    /* grade: linhas esquerda e de cima */
    box_log(x, y, 1, cs, COL_LINE);
    box_log(x, y, cs, 1, COL_LINE);
    if (v != 0) {
        unsigned char c;
        c = v == 1 ? COL_P1 : COL_CPU;
#ifdef MONO
        if (v == 2) {
            /* branca de contorno preto */
            box_log(x + 1, y + 1, cs - 2, cs - 2, 0);
            box_log(x + 2, y + 2, cs - 4, cs - 4, 1);
        } else {
            box_log(x + 2, y + 1, cs - 4, cs - 2, c);
            box_log(x + 1, y + 2, cs - 2, cs - 4, c);
        }
#else
        box_log(x + 2, y + 1, cs - 4, cs - 2, c);
        box_log(x + 1, y + 2, cs - 2, cs - 4, c);
#endif
        if (cx == last_x && cy == last_y && v == 2)
            box_log(x + cs / 2, y + cs / 2, 1, 1,
                    COL_CUR);
    }
    if (cursor_on && cx == player_x
        && cy == player_y && game_state == 2) {
        box_log(x, y, cs, 1, COL_CUR);
        box_log(x, y + cs - 1, cs, 1, COL_CUR);
        box_log(x, y, 1, cs, COL_CUR);
        box_log(x + cs - 1, y, 1, cs, COL_CUR);
    }
#endif
}

static void draw_board_full(void)
{
    int cx, cy;
    clear_screen();
#ifdef SG6
    rect_el(org_x() - 1, org_y() - 1,
            board_n * cell_size() + 2,
            board_n * cell_size() + 2, COL_LINE);
#else
    box_log(org_x() - 2, org_y() - 2,
            board_n * cell_size() + 4,
            board_n * cell_size() + 4, COL_LINE);
#endif
    for (cy = 0; cy < board_n; cy++)
        for (cx = 0; cx < board_n; cx++)
            draw_cell(cx, cy);
    lines_valid = 0;
}

static void sync_score(void)
{
    int i;
    if (score > hi_score)
        hi_score = score;
    round_no = 12100 + moves_no;
    quota_no = 5;
    treasure_left = board_n * board_n - moves_no;
    treasure_got = stones_p1;
    enemy_no = stones_cpu;
    guard_no = wins_cpu;
    kills_no = wins_p1;
    lives = wins_p1;
    deaths = wins_cpu;
    hits_no = stones_p1;
    shots_no = stones_cpu;
    cell_x = player_x;
    cell_y = player_y;
    time_left = moves_no;
    timer_no = cpu_timer;
    phase_no = cur_player;
    bullet_no = stones_cpu;
    lamp_left = draws_no;
    holes_no = wins_cpu;
    speed_no = speed_opt;
    facing_no = diff_opt;
    dist_no = moves_no;
    errors_no = draws_no;
    spawn_no = stones_cpu;
    exit_open = end_reason;
    target_x = last_x;
    target_y = last_y;
    exit_x = last_x;
    exit_y = last_y;
    level_no = board_n;
    skill_mode = diff_opt;
    players_mode = vidas_opt;
    for (i = 0; i < 72; i++)
        cell_state[i] = grid_cells[i];
    treasure_x[0] = last_x;
    treasure_y[0] = last_y;
    treasure_state[0] =
        (unsigned char)(last_x >= 0 ? 1 : 0);
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void draw_line_cached(int idx, int row,
                             const char *s,
                             unsigned char c)
{
    int i, same;
    same = lines_valid;
    if (same) {
        for (i = 0; i < 20; i++) {
            if (last_lines[idx][i] != s[i]) {
                same = 0;
                break;
            }
            if (!s[i]) break;
        }
    }
    if (same) return;
    for (i = 0; i < 19 && s[i]; i++)
        last_lines[idx][i] = s[i];
    last_lines[idx][i] = 0;
    panel_line(row, s, c);
}

static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score * 131 + wins_p1 * 17
         + stones_p1;
    kb = wins_cpu * 1000 + msg_id * 10
         + moves_no * 100 + board_n * 10000
         + game_state + cur_player;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "VOCE ", wins_p1);
    pair(buf, " CPU ", wins_cpu);
    pair(buf, " E ", draws_no);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " JOG ", moves_no);
    draw_line_cached(1, 1, buf, C_ACC);
#ifdef SG6
    draw_line_cached(2, 11,
                     msg_buf[0] ? msg_buf : "CINCO EM LINHA",
                     C_TXT);
#else
    draw_line_cached(2, 10,
                     msg_buf[0] ? msg_buf : "CINCO EM LINHA",
                     C_TXT);
    draw_line_cached(3, 11, "M POE PEDRA", C_ACC);
#endif
    lines_valid = 1;
}

/* cinco em linha a partir da pedra em
 * (cx,cy) do jogador who; guarda a linha */
static int check_win(int cx, int cy, int who)
{
    static const int dxs[4] = {1, 0, 1, 1};
    static const int dys[4] = {0, 1, 1, -1};
    int d, s, n, x, y, i;
    for (d = 0; d < 4; d++) {
        n = 1;
        x = cx; y = cy;
        for (s = 0; s < 4; s++) {
            x += dxs[d]; y += dys[d];
            if (x < 0 || y < 0 || x >= board_n
                || y >= board_n)
                break;
            if (grid_cells[y * MAXN + x] != who)
                break;
            n++;
        }
        x = cx; y = cy;
        for (s = 0; s < 4; s++) {
            x -= dxs[d]; y -= dys[d];
            if (x < 0 || y < 0 || x >= board_n
                || y >= board_n)
                break;
            if (grid_cells[y * MAXN + x] != who)
                break;
            n++;
        }
        if (n >= 5) {
            /* acha o inicio da linha */
            x = cx; y = cy;
            for (;;) {
                int px, py;
                px = x - dxs[d];
                py = y - dys[d];
                if (px < 0 || py < 0
                    || px >= board_n
                    || py >= board_n)
                    break;
                if (grid_cells[py * MAXN + px]
                    != who)
                    break;
                x = px; y = py;
            }
            for (i = 0; i < 5; i++) {
                win_x[i] = x + dxs[d] * i;
                win_y[i] = y + dys[d] * i;
            }
            return 1;
        }
    }
    return 0;
}

/* valor de por pedra de who em (cx,cy):
 * soma das janelas de cinco que passam
 * pela casa, sem pedra do adversario.
 * (sem soma de booleanos: contagens em
 * passos simples, como pede a skill) */
static long eval_cell(int cx, int cy, int who)
{
    static const int dxs[4] = {1, 0, 1, 1};
    static const int dys[4] = {0, 1, 1, -1};
    static const int wtab[5] =
        {1, 12, 140, 1600, 20000};
    long total;
    int d, off, i, cnt, opp, x, y, v;
    total = 0;
    for (d = 0; d < 4; d++) {
        for (off = -4; off <= 0; off++) {
            cnt = 0;
            opp = 0;
            for (i = 0; i < 5; i++) {
                x = cx + dxs[d] * (off + i);
                y = cy + dys[d] * (off + i);
                if (x < 0 || y < 0
                    || x >= board_n
                    || y >= board_n) {
                    opp = 1;
                    break;
                }
                v = grid_cells[y * MAXN + x];
                if (v == who)
                    cnt++;
                else if (v != 0) {
                    opp = 1;
                    break;
                }
            }
            if (!opp)
                total += wtab[cnt];
        }
    }
    return total;
}

static int near_stone(int cx, int cy)
{
    int x, y;
    for (y = cy - 2; y <= cy + 2; y++)
        for (x = cx - 2; x <= cx + 2; x++) {
            if (x < 0 || y < 0 || x >= board_n
                || y >= board_n)
                continue;
            if (grid_cells[y * MAXN + x] != 0)
                return 1;
        }
    return 0;
}

/* escolhe a jogada da CPU em
 * target_x/target_y (last_x/last_y) */
static void cpu_choose(void)
{
    int cx, cy, bx, by, tries;
    long best, val, atk, def;
    bx = board_n / 2;
    by = board_n / 2;
    if (moves_no == 0) {
        last_x = bx;
        last_y = by;
        return;
    }
    if (diff_opt == 0) {
        /* facil: perto ao acaso, sem
         * bloquear de proposito */
        for (tries = 0; tries < 300; tries++) {
            cx = rng_next(board_n);
            cy = rng_next(board_n);
            if (grid_cells[cy * MAXN + cx] == 0
                && near_stone(cx, cy)) {
                last_x = cx;
                last_y = cy;
                return;
            }
        }
    }
    best = -1;
    for (cy = 0; cy < board_n; cy++)
        for (cx = 0; cx < board_n; cx++) {
            if (grid_cells[cy * MAXN + cx] != 0)
                continue;
            if (!near_stone(cx, cy))
                continue;
            atk = eval_cell(cx, cy, 2);
            def = eval_cell(cx, cy, 1);
            if (diff_opt == 1)
                val = atk + def - def / 8;
            else
                val = atk + atk / 4 + def;
            val += rng_next(7);
            if (val > best) {
                best = val;
                bx = cx;
                by = cy;
            }
        }
    last_x = bx;
    last_y = by;
}

static void setup_game(void)
{
    int i;
    games++;
    board_n = board_tab[vidas_opt];
    for (i = 0; i < 225; i++)
        grid_cells[i] = 0;
    moves_no = 0;
    stones_p1 = 0;
    stones_cpu = 0;
    end_reason = 0;
    last_x = -1;
    last_y = -1;
    player_x = board_n / 2;
    player_y = board_n / 2;
    cursor_on = 1;
    blink_clock = 0;
    move_clock = 0;
    rng_state = (unsigned int)(23456
                                + frame_no * 131
                                + games * 977);
    game_state = 2;
    if (speed_opt) {
        cur_player = 1;
        cpu_timer = 25;
        set_msg("CPU COMECA");
    } else {
        cur_player = 0;
        cpu_timer = 0;
        set_msg("SUA VEZ");
    }
    draw_board_full();
    draw_hud();
    sync_score();
}

static void draw_title_status(void);
static void draw_title(void)
{
    int i;
    clear_screen();
    panel_line(0, "GOMOKU", C_ACC);
    panel_line(1, "CINCO EM LINHA", C_TXT);
    /* tabuleirinho com pedras */
#ifdef SG6
    rect_el(20, 9, 24, 14, COL_BOARD);
    for (i = 0; i < 5; i++)
        rect_el(22 + i * 4, 19 - i * 2, 3, 3,
                COL_P1);
    for (i = 0; i < 4; i++)
        rect_el(22 + i * 4, 10 + i * 2, 3, 3,
                COL_CPU);
#else
    box_log(24, 40, 80, 56, COL_BOARD);
    for (i = 0; i < 9; i++)
        box_log(24 + i * 10, 40, 1, 56, COL_LINE);
    for (i = 0; i < 7; i++)
        box_log(24, 40 + i * 9, 80, 1, COL_LINE);
    for (i = 0; i < 5; i++) {
        box_log(28 + i * 10, 82 - i * 9, 7, 7,
                COL_P1);
        if (i < 4) {
#ifdef MONO
            box_log(28 + i * 10, 44 + i * 9, 7, 7, 0);
            box_log(29 + i * 10, 45 + i * 9, 5, 5, 1);
#else
            box_log(28 + i * 10, 44 + i * 9, 7, 7,
                    COL_CPU);
#endif
        }
    }
#endif
    panel_line(6, "M JOGA  H AJUDA", C_TXT);
    panel_line(11, "MARCELO C SILVA", C_TXT);
    lines_valid = 0;
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    static const char *const lvl[3] = {
        "FACIL", "MEDIO", "FORTE"
    };
    buf[0] = 0;
    pair(buf, "A CPU ", diff_opt + 1);
    scat(buf, " ");
    scat(buf, lvl[diff_opt]);
    draw_line_cached(0, 7, buf, C_ACC);
    lines_valid = 1;
    buf[0] = 0;
    pair(buf, "B TABULEIRO ", board_tab[vidas_opt]);
    panel_line(8, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "2 SAI ");
    scat(buf, speed_opt ? "CPU" : "VOCE");
    panel_line(9, buf, C_ACC);
    panel_line(10, "CINCO VENCE!", C_TXT);
}

static void draw_help(void)
{
    static const char *const ls[7] = {
        "CINCO EM LINHA",
        "VENCE A PARTIDA",
        "CURSOR O P A Z",
        "M POE A PEDRA",
        "CPU JOGA DEPOIS",
        "T PAUSA",
        "JOY FOGO POE"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 7, 2);
    panel_line(10, "M TITULO", C_TXT);
}

static void draw_game_over(void)
{
    char buf[36];
    /* mantem o tabuleiro e a linha
     * vencedora; so troca as faixas */
    lines_valid = 0;
    if (end_reason == 1)
        set_msg("VOCE VENCEU!");
    else if (end_reason == 2)
        set_msg("CPU VENCEU!");
    else
        set_msg("EMPATE!");
    buf[0] = 0;
    pair(buf, "VOCE ", wins_p1);
    pair(buf, " CPU ", wins_cpu);
    pair(buf, " E ", draws_no);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(1, buf, C_ACC);
    draw_line_cached(2,
#ifdef SG6
                     11,
#else
                     10,
#endif
                     msg_buf, C_TXT);
#ifndef SG6
    panel_line(11, "M TITULO", C_ACC);
#endif
    lines_valid = 1;
}

static void finish_game(int reason)
{
    int i;
    end_reason = reason;
    game_state = 5;
    if (reason == 1) {
        wins_p1++;
        score = score + 100
            + (unsigned int)(board_n * board_n
                             - moves_no);
        sfx_fanfare();
    } else if (reason == 2) {
        wins_cpu++;
        sfx_boom();
    } else {
        draws_no++;
        score = score + 25;
        sfx_flag();
    }
    cursor_on = 0;
    draw_cell(player_x, player_y);
    if (reason != 3)
        for (i = 0; i < 5; i++)
            draw_cell(win_x[i], win_y[i]);
    draw_game_over();
    sync_score();
}

/* poe pedra de who em (cx,cy); devolve
 * 1 se a partida acabou */
static int place_stone(int cx, int cy, int who)
{
    grid_cells[cy * MAXN + cx] =
        (unsigned char)who;
    moves_no++;
    if (who == 1)
        stones_p1++;
    else
        stones_cpu++;
    draw_cell(cx, cy);
    if (check_win(cx, cy, who)) {
        finish_game(who);
        return 1;
    }
    if (moves_no >= board_n * board_n) {
        finish_game(3);
        return 1;
    }
    return 0;
}

static void play_frame(int input)
{
    int dx, dy, ox, oy;
    /* vez da CPU: espera um pouco para a
     * pedra do jogador ser vista */
    if (cur_player == 1) {
        if (cpu_timer > 0) {
            cpu_timer--;
            draw_hud();
            sync_score();
            return;
        }
        cpu_choose();
        ox = last_x;
        oy = last_y;
        sfx_flag();
        if (!place_stone(ox, oy, 2)) {
            cur_player = 0;
            set_msg("SUA VEZ");
            draw_cell(player_x, player_y);
        }
        draw_hud();
        sync_score();
        return;
    }
    /* por pedra: borda da tecla/fogo */
    if (control_joystick_mode) {
        if (ev_char == '9') {
            if (grid_cells[player_y * MAXN
                           + player_x] != 0) {
                sfx_bad();
                set_msg("CASA OCUPADA");
            } else {
                sfx_ok();
                if (!place_stone(player_x,
                                 player_y, 1)) {
                    cur_player = 1;
                    cpu_timer = 18;
                    set_msg("CPU PENSA");
                }
            }
            draw_hud();
            sync_score();
            return;
        }
    } else {
        if (ev_char == 'M' || ev_char == '\\'
            || ev_char == '[') {
            if (grid_cells[player_y * MAXN
                           + player_x] != 0) {
                sfx_bad();
                set_msg("CASA OCUPADA");
            } else {
                sfx_ok();
                if (!place_stone(player_x,
                                 player_y, 1)) {
                    cur_player = 1;
                    cpu_timer = 18;
                    set_msg("CPU PENSA");
                }
            }
            draw_hud();
            sync_score();
            return;
        }
    }
    /* cursor: direcao segurada repete */
    dx = 0;
    dy = 0;
    if (input & MOVE_LEFT) dx = -1;
    else if (input & MOVE_RIGHT) dx = 1;
    else if (input & MOVE_UP) dy = -1;
    else if (input & MOVE_DOWN) dy = 1;
    if (dx != 0 || dy != 0) {
        if (move_clock == 0) {
            ox = player_x;
            oy = player_y;
            player_x += dx;
            player_y += dy;
            if (player_x < 0) player_x = 0;
            if (player_y < 0) player_y = 0;
            if (player_x >= board_n)
                player_x = board_n - 1;
            if (player_y >= board_n)
                player_y = board_n - 1;
            if (ox != player_x || oy != player_y) {
                cursor_on = 1;
                blink_clock = 0;
                draw_cell(ox, oy);
                draw_cell(player_x, player_y);
            }
            move_clock = 6;
        } else
            move_clock--;
    } else
        move_clock = 0;
    /* pisca a moldura do cursor */
    blink_clock++;
    if (blink_clock >= 16) {
        blink_clock = 0;
        cursor_on = cursor_on ? 0 : 1;
        draw_cell(player_x, player_y);
    }
    draw_hud();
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
    round_no = 12101;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 0;
    players_mode = 0;
    cur_player = 0;
    level_no = 10;
    board_n = 10;
    diff_opt = 0;
    vidas_opt = 0;
    speed_opt = 0;
    score = 0;
    wins_p1 = 0;
    wins_cpu = 0;
    draws_no = 0;
    moves_no = 0;
    stones_p1 = 0;
    stones_cpu = 0;
    end_reason = 0;
    last_x = -1;
    last_y = -1;
    cursor_on = 1;
    cpu_timer = 0;
    rng_state = 34567;
    player_x = 5;
    player_y = 5;
    for (i = 0; i < 225; i++)
        grid_cells[i] = 0;
    scopy(cur_word, "GOMOKU");
    word_len = 6;
    set_msg("CINCO EM LINHA");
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
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == 'B') {
                vidas_opt++;
                if (vidas_opt > 2) vidas_opt = 0;
                players_mode = vidas_opt;
                board_n = board_tab[vidas_opt];
                level_no = board_n;
                lines_valid = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                speed_opt = speed_opt ? 0 : 1;
                lines_valid = 0;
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
                draw_board_full();
                draw_hud();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T'
                && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
                panel_line(6, "ENTER VOLTA",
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
