/*
 * GUESS THAT ANIMAL ZX81 -> CCE MC-1000
 * Troca declarada: Guess Who (tabuleiro
 * de rostos, 1979) nao tem edicao
 * ZX81/TS1000 confirmada; no computador
 * consta a versao DOS de 1999. Nao se
 * presume ZX81.
 * Substituto: Guess That Animal,
 * type-in para Sinclair ZX81/TS1000 de
 * 16K publicado na COMPUTE! (maio de
 * 1983, Ralph Kennedy; lista
 * Timex/Sinclair Computers): pense num
 * animal, o computador pergunta sim/nao
 * descendo uma arvore e, quando erra,
 * aprende o animal novo com uma
 * pergunta que o separa do palpite.
 * Slug guess-that-animal livre no
 * catalogo, no repo e na sequencia 128
 * (conferido antes de fixar e de novo
 * antes de escrever).
 * Recriacao original pelas regras
 * publicas, textos pt-BR proprios: sem
 * ROM, codigo, arte ou perguntas
 * copiados.
 * Adaptacoes declaradas: arvore inicial
 * de 2 animais (padrao) ou de 11;
 * aprender sim/nao; a arvore aprendida
 * vive na sessao (sem salvar em fita);
 * pontos e placar; ensino digitado no
 * teclado e por seletor de letras no
 * joystick.
 * Teclado S sim, N nao, T pausa; no
 * ensino, letras/espaco digitam, ] apaga
 * e ENTER confirma. Joystick 1 dir/fogo
 * sim, esq/baixo nao (Q e o baixo do
 * joystick 1, inerte no teclado); no
 * ensino esq/dir letra, fogo poe,
 * baixo apaga, cima confirma. Quem
 * comeca escolhe; nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 128, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem
 * encadear a da ROM, matriz AY reg7
 * reescrito a cada varredura, desenho
 * incremental (so linhas mudam).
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



/* ---------------- o jogo: GUESS THAT ANIMAL ------------- */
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

/* arvore de decisao (lida pelo smoke):
 * no pergunta desce yes/no; folha e o
 * palpite. Aprender transforma a folha
 * errada em pergunta com duas folhas. */
#define MAXN 63
char node_text[MAXN][32];
unsigned char node_yes[MAXN];
unsigned char node_no[MAXN];
unsigned char node_isq[MAXN];
int node_count, animal_count, cur_node;
int questions_no, learned_no, seed_opt, learn_opt;
int wins_no, losses_no, streak_no, best_streak;
int last_result, points_no, total_pts;
int entry_len, picker_no, teach_leaf;
char entry_buf[32];
char old_animal[20];
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[12][20];
static int lines_valid;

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

/* patinha: dedos e almofada em retangulos;
 * coordenadas CG6 128x48 (3 linhas), na
 * SG6 divididas p/ elementos de bloco */
static const unsigned char paw[8][4] = {
    {34, 4, 10, 13}, {52, 1, 10, 15},
    {70, 1, 10, 15}, {88, 4, 10, 13},
    {44, 21, 40, 20}, {52, 39, 24, 6},
    {38, 26, 8, 10}, {86, 26, 8, 10}
};

/* squashed: patinha em 2 linhas (titulo) */
static void draw_paw(int top_row, int squashed)
{
    int i, yy, hh;
    for (i = 0; i < 8; i++) {
        yy = paw[i][1];
        hh = paw[i][3];
        if (squashed) {
            yy = yy * 2 / 3;
            hh = hh * 2 / 3;
            if (hh < 2) hh = 2;
        }
#ifdef SG6
        rect_el(paw[i][0] / 2,
                top_row * 4 + yy / 4,
                paw[i][2] / 2,
                hh / 4 > 0 ? hh / 4 : 1,
                C_ACC);
#else
        rect(paw[i][0], top_row * 16 + yy,
             paw[i][2], hh, C_ACC);
#endif
    }
}

/* quebra texto em duas linhas de ate 16
 * caracteres, no espaco se der */
static void wrap2(const char *s, char *l1, char *l2)
{
    int i, cut;
    if (slen(s) <= 16) {
        scopy(l1, s);
        l2[0] = 0;
        return;
    }
    cut = 16;
    for (i = 16; i > 6; i--)
        if (s[i] == ' ') { cut = i; break; }
    for (i = 0; i < cut; i++) l1[i] = s[i];
    l1[cut] = 0;
    if (s[cut] == ' ') cut++;
    scopy(l2, s + cut);
    if (slen(l2) > 16) l2[16] = 0;
}

/* sementes proprias: 2 animais (padrao
 * do genero) ou 11 com perguntas pt-BR */
static void set_node(int i, const char *t, int isq,
                     int yes, int no)
{
    scopy(node_text[i], t);
    node_isq[i] = (unsigned char)isq;
    node_yes[i] = (unsigned char)yes;
    node_no[i] = (unsigned char)no;
}

static void seed_tree(void)
{
    if (seed_opt == 0) {
        set_node(0, "ELE NADA?", 1, 1, 2);
        set_node(1, "PEIXE", 0, 0, 0);
        set_node(2, "PASSARO", 0, 0, 0);
        node_count = 3;
        animal_count = 2;
    } else {
        set_node(0, "VIVE NA AGUA?", 1, 1, 2);
        set_node(1, "E MAMIFERO?", 1, 3, 4);
        set_node(2, "ELE VOA?", 1, 5, 6);
        set_node(3, "BALEIA", 0, 0, 0);
        set_node(4, "TEM ESCAMAS?", 1, 7, 8);
        set_node(5, "E INSETO?", 1, 9, 10);
        set_node(6, "TEM 4 PATAS?", 1, 11, 12);
        set_node(7, "PEIXE", 0, 0, 0);
        set_node(8, "POLVO", 0, 0, 0);
        set_node(9, "BORBOLETA", 0, 0, 0);
        set_node(10, "AGUIA", 0, 0, 0);
        set_node(11, "ELE LATE?", 1, 13, 14);
        set_node(12, "TEM 2 PATAS?", 1, 15, 16);
        set_node(13, "CACHORRO", 0, 0, 0);
        set_node(14, "ELE MIA?", 1, 17, 18);
        set_node(15, "GALINHA", 0, 0, 0);
        set_node(16, "TEM 8 PATAS?", 1, 19, 20);
        set_node(17, "GATO", 0, 0, 0);
        set_node(18, "CAVALO", 0, 0, 0);
        set_node(19, "ARANHA", 0, 0, 0);
        set_node(20, "COBRA", 0, 0, 0);
        node_count = 21;
        animal_count = 11;
    }
    learned_no = 0;
}

static void draw_hud(void)
{
    char buf[36], l1[20], l2[20];
    buf[0] = 0;
    pair(buf, "BICHOS ", animal_count);
    pair(buf, " PERG ", questions_no);
    draw_line_cached(0, 0, buf, C_TXT);
    draw_line_cached(1, 1, msg_buf, C_ACC);
    if (game_state == 6) {
        draw_line_cached(2, 2, "QUAL ERA O BICHO?",
                         C_TXT);
        draw_line_cached(3, 3, "DIGITE O NOME",
                         C_ACC);
    } else if (game_state == 7) {
        draw_line_cached(2, 2, "PERGUNTA QUE",
                         C_TXT);
        draw_line_cached(3, 3, "SEPARA OS DOIS",
                         C_ACC);
    } else if (game_state == 8) {
        wrap2(entry_buf, l1, l2);
        draw_line_cached(2, 2, l1, C_TXT);
        draw_line_cached(3, 3, l2, C_TXT);
    } else if (node_isq[cur_node]) {
        wrap2(node_text[cur_node], l1, l2);
        draw_line_cached(2, 2, l1, C_TXT);
        draw_line_cached(3, 3, l2, C_TXT);
    } else {
        draw_line_cached(2, 2, "SEU BICHO E", C_TXT);
        draw_line_cached(3, 3, node_text[cur_node],
                         C_ACC);
    }
    if (game_state == 6 || game_state == 7) {
        if (control_joystick_mode)
            draw_line_cached(4, 4, "ESQ/DIR FOGO POE",
                             C_TXT);
        else
            draw_line_cached(4, 4, "ENTER CONFIRMA",
                             C_TXT);
        wrap2(entry_buf, l1, l2);
        if (control_joystick_mode) {
            buf[0] = 0;
            scat(buf, l1);
            scat(buf, "<");
            if (picker_no < 26) {
                buf[slen(buf) + 1] = 0;
                buf[slen(buf)] =
                    (char)('A' + picker_no);
            } else
                scat(buf, "-");
            scat(buf, ">");
            draw_line_cached(5, 5, buf, C_ACC);
        } else {
            buf[0] = 0;
            scat(buf, l1);
            scat(buf, "-");
            draw_line_cached(5, 5, buf, C_ACC);
        }
        draw_line_cached(6, 6, l2, C_ACC);
    } else if (game_state == 8) {
        draw_line_cached(4, 4, "P/ SEU BICHO E",
                         C_TXT);
        draw_line_cached(5, 5, "SIM OU NAO?",
                         C_ACC);
        draw_line_cached(6, 6, old_animal, C_TXT);
    } else {
        if (control_joystick_mode)
            draw_line_cached(4, 4, "DIR SIM ESQ NAO",
                             C_TXT);
        else
            draw_line_cached(4, 4, "S SIM   N NAO",
                             C_TXT);
        draw_line_cached(5, 5, "", C_TXT);
        draw_line_cached(6, 6, "", C_TXT);
    }
    /* linhas 7-9: patinha (draw_table) */
    buf[0] = 0;
    pair(buf, "V", wins_no);
    pair(buf, " D", losses_no);
    pair(buf, " SOUBE ", learned_no);
    draw_line_cached(10, 10, buf, C_TXT);
    if (game_state == 2 && !control_joystick_mode)
        draw_line_cached(11, 11, "GUESS ANIMAL",
                         C_ACC);
    else if (game_state == 6 || game_state == 7)
        draw_line_cached(11, 11,
                         control_joystick_mode
                             ? "CIMA CONFIRMA"
                             : "] APAGA",
                         C_ACC);
    else
        draw_line_cached(11, 11, "GUESS ANIMAL",
                         C_ACC);
}

static void draw_table(void)
{
    clear_screen();
    lines_valid = 0;
    draw_hud();
    draw_paw(7, 0);
    lines_valid = 1;
}

static void hud_refresh(void)
{
    draw_hud();
    lines_valid = 1;
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A BICHOS ", animal_count);
    panel_line(6, buf, C_TXT);
    if (learn_opt)
        panel_line(7, "B APRENDER SIM", C_TXT);
    else
        panel_line(7, "B APRENDER NAO", C_TXT);
    panel_line(8, "2 ZERA ARVORE", C_TXT);
}

static void draw_title(void)
{
    clear_screen();
    panel_line(0, "GUESS THAT", C_ACC);
    panel_line(1, "ANIMAL", C_TXT);
    panel_line(2, "PENSE NUM BICHO", C_TXT);
    panel_line(3, "EU ADIVINHO", C_ACC);
    draw_paw(4, 1);
    draw_title_status();
    panel_line(9, "H AJUDA", C_ACC);
    panel_line(10, "M TECLADO", C_TXT);
    panel_line(11, "FOGO JOYSTICK", C_TXT);
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "PENSE NUM ANIMAL",
        "RESPONDA SIM/NAO",
        "DESCO A ARVORE",
        "ATE O PALPITE",
        "SE EU ERRAR",
        "ME ENSINE O BICHO",
        "E UMA PERGUNTA",
        "QUE SEPARE OS 2"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "S SIM N NAO", C_TXT);
    panel_line(11, "T PAUSA", C_ACC);
}

static void setup_game(void)
{
    games++;
    cur_node = 0;
    questions_no = 0;
    entry_len = 0;
    entry_buf[0] = 0;
    picker_no = 0;
    last_result = -1;
    points_no = 0;
    end_reason = 0;
    phase_no = 2;
    set_msg("PENSE NUM BICHO");
    game_state = 2;
    draw_table();
    sync_score();
}

static void finish_round(int cpu_won)
{
    char buf[36];
    if (cpu_won) {
        last_result = 2;
        end_reason = 2;
        points_no = 0;
        losses_no++;
        streak_no = 0;
        set_msg("ACERTEI!");
        sfx_fanfare();
    } else {
        last_result = 1;
        end_reason = 1;
        points_no = 10;
        total_pts += points_no;
        wins_no++;
        streak_no++;
        if (streak_no > best_streak)
            best_streak = streak_no;
        buf[0] = 0;
        scat(buf, "VOCE VENCEU +");
        pair(buf, "", points_no);
        set_msg(buf);
        sfx_boom();
    }
    game_state = 5;
    phase_no = 4;
    hud_refresh();
    sync_score();
}

/* resposta sim(1)/nao(0) na pergunta ou
 * no palpite */
static void answer(int yes)
{
    if (game_state == 8) {
        /* ensina: folha errada vira pergunta */
        int old_leaf, new_leaf;
        old_leaf = node_count;
        new_leaf = node_count + 1;
        set_node(old_leaf, old_animal, 0, 0, 0);
        /* entry_buf guarda a pergunta */
        set_node(new_leaf, cur_word, 0, 0, 0);
        node_text[teach_leaf][0] = 0;
        scopy(node_text[teach_leaf], entry_buf);
        node_isq[teach_leaf] = 1;
        if (yes) {
            node_yes[teach_leaf] =
                (unsigned char)new_leaf;
            node_no[teach_leaf] =
                (unsigned char)old_leaf;
        } else {
            node_yes[teach_leaf] =
                (unsigned char)old_leaf;
            node_no[teach_leaf] =
                (unsigned char)new_leaf;
        }
        node_count += 2;
        animal_count++;
        learned_no++;
        set_msg("APRENDI!");
        sfx_flag();
        finish_round(0);
        set_msg("APRENDI! +10");
        hud_refresh();
        return;
    }
    if (node_isq[cur_node]) {
        questions_no++;
        if (yes)
            cur_node = node_yes[cur_node];
        else
            cur_node = node_no[cur_node];
        set_msg(yes ? "SIM..." : "NAO...");
        sfx_ok();
        hud_refresh();
        return;
    }
    /* palpite */
    questions_no++;
    if (yes) {
        finish_round(1);
        return;
    }
    if (learn_opt && node_count + 2 <= MAXN) {
        teach_leaf = cur_node;
        scopy(old_animal, node_text[cur_node]);
        entry_len = 0;
        entry_buf[0] = 0;
        picker_no = 0;
        set_msg("ERREI! ME ENSINE");
        game_state = 6;
        phase_no = 6;
        sfx_bad();
        hud_refresh();
        return;
    }
    if (learn_opt)
        set_msg("MEMORIA CHEIA");
    finish_round(0);
}

static int entry_max(void)
{
    return game_state == 6 ? 14 : 28;
}

static void entry_add(char ch)
{
    if (entry_len >= entry_max())
        return;
    if (entry_len == 0 && ch == ' ')
        return;
    entry_buf[entry_len] = ch;
    entry_len++;
    entry_buf[entry_len] = 0;
    sfx_ok();
    hud_refresh();
}

static void entry_del(void)
{
    if (entry_len > 0) {
        entry_len--;
        entry_buf[entry_len] = 0;
        sfx_bad();
        hud_refresh();
    }
}

static void entry_confirm(void)
{
    int min_len;
    min_len = game_state == 6 ? 2 : 3;
    if (entry_len < min_len) {
        set_msg("CURTO DEMAIS");
        sfx_bad();
        hud_refresh();
        return;
    }
    if (game_state == 6) {
        scopy(cur_word, entry_buf);
        word_len = entry_len;
        entry_len = 0;
        entry_buf[0] = 0;
        picker_no = 0;
        set_msg("AGORA A PERGUNTA");
        game_state = 7;
        phase_no = 7;
    } else {
        /* entry_buf fica com a pergunta */
        set_msg("QUASE LA");
        game_state = 8;
        phase_no = 8;
    }
    sfx_flag();
    hud_refresh();
}

static void teach_frame(void)
{
    if (control_joystick_mode) {
        if (ev_char == 'Y') {
            picker_no--;
            if (picker_no < 0) picker_no = 26;
            sfx_ok();
            hud_refresh();
        } else if (ev_char == '1') {
            picker_no++;
            if (picker_no > 26) picker_no = 0;
            sfx_ok();
            hud_refresh();
        } else if (ev_char == '9') {
            entry_add(picker_no < 26
                          ? (char)('A' + picker_no)
                          : ' ');
        } else if (ev_char == 'Q')
            entry_del();
        else if (ev_char == 'I')
            entry_confirm();
        return;
    }
    if (ev_char == '[')
        entry_confirm();
    else if (ev_char == ']')
        entry_del();
    else if (ev_char == '\\')
        entry_add(' ');
    else if (ev_char >= 'A' && ev_char <= 'Z')
        entry_add(ev_char);
}

static void play_frame(int input)
{
    (void)input;
    if (game_state == 6 || game_state == 7) {
        teach_frame();
        sync_score();
        return;
    }
    if (control_joystick_mode) {
        if (ev_char == '1' || ev_char == '9')
            answer(1);
        else if (ev_char == 'Y' || ev_char == 'Q')
            answer(0);
    } else {
        if (ev_char == 'S')
            answer(1);
        else if (ev_char == 'N')
            answer(0);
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
    round_no = 12804;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 0;
    players_mode = 0;
    cur_player = 0;
    level_no = 2;
    seed_opt = 0;    /* arvore de 2 bichos */
    learn_opt = 1;   /* aprender sim */
    diff_opt = 0;
    vidas_opt = 1;
    speed_opt = 0;
    score = 0;
    hits_no = 0;
    shots_no = 0;
    cur_node = 0;
    questions_no = 0;
    learned_no = 0;
    wins_no = 0;
    losses_no = 0;
    streak_no = 0;
    best_streak = 0;
    last_result = -1;
    points_no = 0;
    total_pts = 0;
    entry_len = 0;
    entry_buf[0] = 0;
    picker_no = 0;
    teach_leaf = 0;
    old_animal[0] = 0;
    end_reason = 0;
    phase_no = 2;
    rng_state = 34567;
    player_x = 0;
    player_y = 0;
    scopy(cur_word, "GUESS ANIMAL");
    word_len = 12;
    seed_tree();
    set_msg("GUESS ANIMAL");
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
                seed_opt++;
                if (seed_opt > 1) seed_opt = 0;
                diff_opt = seed_opt;
                seed_tree();
                draw_title_status();
            } else if (ev_char == 'B') {
                learn_opt = learn_opt ? 0 : 1;
                vidas_opt = learn_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                seed_tree();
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
        } else if (game_state == 2
                   || game_state == 6
                   || game_state == 7
                   || game_state == 8) {
            if (ev_char == 'T' && game_state == 2
                && !control_joystick_mode) {
                game_state = 3;
                panel_line(4, "PAUSA", C_ACC);
                panel_line(5, "ENTER VOLTA", C_TXT);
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
