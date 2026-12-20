/*
 * HAZARD (dados) ZX81 -> CCE MC-1000
 * Troca declarada: Euchre nao tem edicao
 * ZX81 confirmada (Sinclair Library so
 * lista Euchre 1985 ZX Spectrum 48K).
 * Substituto classico com edicao ZX81:
 * "Hazard", listagem para ZX-81 na
 * Sinclair Programs de maio/1983, p.9
 * (indice da edicao). Slug hazard nao
 * constava do catalogo nem do repo e
 * nao colide com uno/spades/canasta.
 * Regras classicas recriadas de
 * descricoes publicas, sem ROM, codigo
 * ou arte copiados: main 5-9; primeiro
 * lance nick (vence), out (perde) ou
 * chance; depois chance vence e main
 * perde; aposta paga 1 para 1.
 * Adaptacoes declaradas: voce e sempre
 * o caster contra a banca, saldo/meta/
 * aposta inicial no titulo, 3 derrotas
 * seguidas encerram (os dados passam),
 * sem apostas laterais.
 * Teclado O/P main, A/Z aposta, M rola,
 * T pausa; joystick 1 esq/dir main,
 * cima/baixo aposta, fogo rola (Q e o
 * baixo do joystick 1, nao usado no
 * teclado). Nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 122, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick, desenho incremental
 * (so HUD/main/dados mudam).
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

/* ---------------- o jogo: HAZARD ---------------- */
#if defined(SG6)
#define COL_DIE 1
#define COL_PIP 3
#define COL_SEL 3
#define COL_BOX 2
#elif defined(MONO)
#define COL_DIE 1
#define COL_PIP 0
#define COL_SEL 0
#define COL_BOX 1
#else
#define COL_DIE 1
#define COL_PIP 3
#define COL_SEL 3
#define COL_BOX 0
#endif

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

/* estado do Hazard (lido pelo smoke) */
int main_no, chance_no, die1_no, die2_no, sum_no;
int bet_no, meta_no, rolls_no, streak_no;
int last_result, last_main, last_sum, last_chance;
int nick_no, out_no, chance_set_no;
int chance_win_no, chance_lose_no;
static int anim_left, anim_d1, anim_d2;
static int fin_d1, fin_d2, move_clock;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[4][20];
static int lines_valid;

static const int saldo_tab[3] = {100, 200, 500};
static const int aposta_tab[3] = {5, 10, 25};
static const int meta_tab[3] = {300, 500, 1000};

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

static void sync_score(void)
{
    *(unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score) hi_score = score;
}

/* linha com cache: so redesenha se mudou */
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

static void draw_die(int x, int y, int v)
{
    /* x,y logicos 128x192; dado 44x44 */
    static const unsigned char px[9] =
        {0,1,2,0,1,2,0,1,2};
    static const unsigned char py[9] =
        {0,0,0,1,1,1,2,2,2};
    static const unsigned int pat[7] =
        {0, 0x10, 0x101, 0x111, 0x145, 0x155, 0x16D};
    int i;
#ifdef SG6
    /* SG6: cor por par de elementos;
     * face cheia e pips como furos */
    rect_el(x / 2, y / 4, 22, 11, COL_DIE);
    rect_el(x / 2, y / 4, 22, 1, 4);
    rect_el(x / 2, y / 4 + 10, 22, 1, 4);
    rect_el(x / 2, y / 4, 1, 11, 4);
    rect_el(x / 2 + 21, y / 4, 1, 11, 4);
    if (v < 1 || v > 6) return;
    for (i = 0; i < 9; i++)
        if (pat[v] & (1 << (8 - i)))
            rect_el(x / 2 + 3 + px[i] * 7,
                    y / 4 + 2 + py[i] * 3, 3, 2, 4);
    return;
#endif
    box_log(x, y, 44, 44, COL_DIE);
    box_log(x, y, 44, 3, COL_PIP);
    box_log(x, y + 41, 44, 3, COL_PIP);
    box_log(x, y, 3, 44, COL_PIP);
    box_log(x + 41, y, 3, 44, COL_PIP);
    if (v < 1 || v > 6) return;
    for (i = 0; i < 9; i++)
        if (pat[v] & (1 << (8 - i)))
            box_log(x + 7 + px[i] * 13,
                    y + 7 + py[i] * 13, 7, 7, COL_PIP);
}

static void draw_dice(void)
{
    int a, b;
    a = anim_left > 0 ? anim_d1 : die1_no;
    b = anim_left > 0 ? anim_d2 : die2_no;
    draw_die(14, 72, a);
    draw_die(70, 72, b);
}

static void draw_main_row(void)
{
    int i, x;
    char buf[4];
    for (i = 0; i < 5; i++) {
        x = 14 + i * 21;
#ifdef SG6
        rect_el(x / 2, 9, 9, 5,
                (main_no == 5 + i) ? COL_SEL : 4);
        buf[0] = (char)('5' + i);
        buf[1] = 0;
        {
            /* numero 3x5 em elementos:
             * furo se selecionado */
            int r, col;
            unsigned int g = glyph_for(buf[0]);
            for (r = 0; r < 5; r++)
                for (col = 0; col < 3; col++)
                    if (((g >> (12 - r * 3)) & 7)
                        & (4 >> col))
                        sg_plot_el(x / 2 + 3 + col,
                                   9 + r,
                                   (main_no == 5 + i)
                                   ? 4 : C_TXT);
        }
#else
        box_log(x, 38, 18, 22,
                (main_no == 5 + i) ? COL_SEL : COL_BOX);
        buf[0] = (char)('5' + i);
        buf[1] = 0;
        draw_text_xy(x + 6, 44, buf,
                     (main_no == 5 + i) ? C_BG : C_TXT, 2);
#endif
    }
}

static void draw_hud(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "S ", (int)score);
    pair(buf, " META ", meta_no);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MAIN ", main_no);
    if (chance_no > 0)
        pair(buf, " CHANCE ", chance_no);
    else
        pair(buf, " APOSTA ", bet_no);
    draw_line_cached(1, 1, buf, C_ACC);
    draw_line_cached(2,
#ifdef SG6
                     10,
#else
                     10,
#endif
                     msg_buf, C_TXT);
    buf[0] = 0;
    pair(buf, "V ", hits_no);
    pair(buf, " D ", shots_no);
    pair(buf, " REC ", (int)hi_score);
    draw_line_cached(3, 11, buf, C_ACC);
}

static void draw_table(void)
{
    clear_screen();
    lines_valid = 0;
    draw_main_row();
    draw_dice();
    draw_hud();
    lines_valid = 1;
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A SALDO ", saldo_tab[diff_opt]);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "B APOSTA ", aposta_tab[vidas_opt]);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 META ", meta_tab[speed_opt]);
    panel_line(8, buf, C_TXT);
}

static void draw_title(void)
{
    clear_screen();
    panel_line(0, "HAZARD", C_ACC);
    panel_line(1, "DADOS DO MAIN", C_TXT);
    panel_line(2, "ESCOLHA 5 A 9", C_TXT);
    panel_line(3, "NICK VENCE", C_ACC);
    panel_line(4, "CHANCE OU MAIN", C_TXT);
    draw_title_status();
    panel_line(9, "H AJUDA", C_ACC);
    panel_line(10, "M TECLADO", C_TXT);
    panel_line(11, "FOGO JOYSTICK", C_TXT);
    die1_no = 6;
    die2_no = 1;
    anim_left = 0;
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "MAIN DE 5 A 9",
        "1 LANCE: MAIN NICK",
        "2 3 E 11 12 OUT",
        "11 12 DEPENDE MAIN",
        "SENAO VIRA CHANCE",
        "CHANCE VENCE DEPOIS",
        "MAIN DEPOIS PERDE",
        "3 DERROTAS ENCERRA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "O P A Z AJUSTA", C_TXT);
    panel_line(11, "M ROLA T PAUSA", C_ACC);
}

static void setup_game(void)
{
    games++;
    score = (unsigned int)saldo_tab[diff_opt];
    meta_no = meta_tab[speed_opt];
    bet_no = aposta_tab[vidas_opt];
    main_no = 7;
    chance_no = 0;
    die1_no = 1;
    die2_no = 1;
    sum_no = 0;
    rolls_no = 0;
    hits_no = 0;
    shots_no = 0;
    streak_no = 0;
    last_result = 0;
    last_main = 0;
    last_sum = 0;
    last_chance = 0;
    nick_no = 0;
    out_no = 0;
    chance_set_no = 0;
    chance_win_no = 0;
    chance_lose_no = 0;
    end_reason = 0;
    phase_no = 0;
    anim_left = 0;
    rng_state = (unsigned int)(12345 + frame_no * 97
                               + games * 131);
    set_msg("O P MAIN M ROLA");
    game_state = 2;
    draw_table();
    sync_score();
}

/* 1 nick, 2 out, 0 chance (primeiro lance) */
static int classify_first(int mainv, int sum)
{
    if (sum == mainv) return 1;
    if (sum == 2 || sum == 3) return 2;
    if (sum == 11) {
        if (mainv == 7) return 1;
        return 2;
    }
    if (sum == 12) {
        if (mainv == 6 || mainv == 8) return 1;
        return 2;
    }
    return 0;
}

static void finish_round(int won)
{
    if (won) {
        score = score + (unsigned int)bet_no;
        hits_no++;
        streak_no = 0;
        sfx_fanfare();
    } else {
        if ((int)score >= bet_no)
            score = score - (unsigned int)bet_no;
        else
            score = 0;
        shots_no++;
        streak_no++;
        sfx_boom();
    }
    chance_no = 0;
    phase_no = 5;
    if (score == 0) {
        end_reason = 2;
        game_state = 5;
        set_msg("SEM SALDO!");
    } else if ((int)score >= meta_no) {
        end_reason = 1;
        game_state = 5;
        set_msg("META BATIDA!");
    } else if (streak_no >= 3) {
        end_reason = 3;
        game_state = 5;
        set_msg("DADOS PASSAM!");
    } else {
        if (bet_no > (int)score) bet_no = (int)score;
        set_msg(won ? "GANHOU! M OUTRA"
                    : "PERDEU! M OUTRA");
    }
    sync_score();
}

static void resolve_roll(void)
{
    int cls;
    die1_no = fin_d1;
    die2_no = fin_d2;
    sum_no = die1_no + die2_no;
    rolls_no++;
    last_main = main_no;
    last_sum = sum_no;
    last_chance = chance_no;
    draw_dice();
    if (chance_no == 0) {
        cls = classify_first(main_no, sum_no);
        if (cls == 1) {
            last_result = 1;
            nick_no++;
            finish_round(1);
        } else if (cls == 2) {
            last_result = 2;
            out_no++;
            finish_round(0);
        } else {
            last_result = 3;
            chance_no = sum_no;
            chance_set_no++;
            phase_no = 4;
            set_msg("CHANCE! M ROLA");
            sfx_flag();
        }
    } else if (sum_no == chance_no) {
        last_result = 4;
        chance_win_no++;
        finish_round(1);
    } else if (sum_no == main_no) {
        last_result = 5;
        chance_lose_no++;
        finish_round(0);
    } else {
        last_result = 6;
        phase_no = 4;
        set_msg("NADA. M ROLA");
        sfx_ok();
    }
    lines_valid = 0;
    draw_hud();
    lines_valid = 1;
    if (game_state == 5) {
        char buf[36];
        buf[0] = 0;
        pair(buf, "S ", (int)score);
        pair(buf, " REC ", (int)hi_score);
        panel_line(11, buf, C_ACC);
    }
}

static void start_roll(void)
{
    fin_d1 = rng_next(6) + 1;
    fin_d2 = rng_next(6) + 1;
    anim_d1 = die1_no;
    anim_d2 = die2_no;
    anim_left = 12;
    phase_no = 3;
    set_msg("ROLANDO...");
    lines_valid = 0;
    draw_hud();
    lines_valid = 1;
    sfx_ok();
}

static void play_frame(int input)
{
    int fire;
    if (phase_no == 3) {
        anim_left--;
        anim_d1 = rng_next(6) + 1;
        anim_d2 = rng_next(6) + 1;
        draw_dice();
        if (anim_left <= 0)
            resolve_roll();
        return;
    }
    fire = 0;
    if (control_joystick_mode) {
        if (ev_char == '9') fire = 1;
    } else {
        if (ev_char == 'M' || ev_char == '\\'
            || ev_char == '[') fire = 1;
    }
    if (phase_no == 5) {
        if (fire) {
            phase_no = 0;
            set_msg("O P MAIN M ROLA");
            lines_valid = 0;
            draw_main_row();
            draw_hud();
            lines_valid = 1;
        }
        return;
    }
    /* ajustes por borda de tecla/direcao:
     * um toque, um passo (sem repeticao) */
    if (phase_no == 0) {
        int dir = 0;
        if (control_joystick_mode) {
            if (ev_char == 'Y') dir = 1;
            else if (ev_char == '1') dir = 2;
            else if (ev_char == 'I') dir = 3;
            else if (ev_char == 'Q') dir = 4;
        } else {
            if (ev_char == 'O') dir = 1;
            else if (ev_char == 'P') dir = 2;
            else if (ev_char == 'A') dir = 3;
            else if (ev_char == 'Z') dir = 4;
        }
        if (dir == 1) {
            main_no--;
            if (main_no < 5) main_no = 9;
            draw_main_row();
            lines_valid = 0; draw_hud(); lines_valid = 1;
            sfx_ok();
        } else if (dir == 2) {
            main_no++;
            if (main_no > 9) main_no = 5;
            draw_main_row();
            lines_valid = 0; draw_hud(); lines_valid = 1;
            sfx_ok();
        } else if (dir == 3) {
            bet_no += aposta_tab[vidas_opt];
            if (bet_no > (int)score) bet_no = (int)score;
            lines_valid = 0; draw_hud(); lines_valid = 1;
            sfx_ok();
        } else if (dir == 4) {
            bet_no -= aposta_tab[vidas_opt];
            if (bet_no < aposta_tab[vidas_opt])
                bet_no = aposta_tab[vidas_opt];
            lines_valid = 0; draw_hud(); lines_valid = 1;
            sfx_ok();
        }
    }
    if (fire) {
        if (phase_no == 0 || phase_no == 4)
            start_roll();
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
    round_no = 12201;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 0;
    players_mode = 0;
    cur_player = 0;
    level_no = 7;
    diff_opt = 1;
    vidas_opt = 1;
    speed_opt = 1;
    score = 0;
    hits_no = 0;
    shots_no = 0;
    main_no = 7;
    chance_no = 0;
    die1_no = 6;
    die2_no = 1;
    sum_no = 7;
    bet_no = 10;
    meta_no = 500;
    rolls_no = 0;
    streak_no = 0;
    last_result = 0;
    end_reason = 0;
    phase_no = 0;
    anim_left = 0;
    move_clock = 0;
    rng_state = 34567;
    player_x = 2;
    player_y = 0;
    for (i = 0; i < 225; i++)
        grid_cells[i] = 0;
    scopy(cur_word, "HAZARD");
    word_len = 6;
    set_msg("DADOS DO MAIN");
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
                draw_title_status();
            } else if (ev_char == 'B') {
                vidas_opt++;
                if (vidas_opt > 2) vidas_opt = 0;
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
