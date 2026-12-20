/*
 * WAR WEB ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Diddle Diddle Dumpling nao tem
 * edicao ZX81/TS1000 confirmada
 * nas buscas (NVG/WOS, Sinclair
 * Library, Timex/Sinclair
 * Computers, zx81stuff); e
 * cantiga infantil. Substituto:
 * War Web (Pooter Games, 1986),
 * na lista de jogos do ZX81 e
 * citado como jogo ZX81 de tela
 * mista. Slug war-web livre no
 * catalogo, no repo e na
 * sequencia 145 (conferido antes
 * de fixar e de novo antes de
 * escrever). Sem descricao
 * publica detalhada das regras;
 * mecanica recriada do titulo,
 * adaptacoes declaradas: voce e
 * o guardiao da teia e defende o
 * nucleo no centro; invasores
 * rastejam das bordas rumo ao
 * nucleo; atire neles (+10,
 * dourado +50); invasor que
 * alcanca o nucleo tira vida.
 * A cada 8 abatidos sobe o
 * nivel; 30 abatidos vencem;
 * 3 ou 5 vidas. Opcoes no
 * titulo: velocidade e vidas.
 * O/P/A/Z move, M atira na
 * direcao do ultimo movimento;
 * joystick 1 move e o fogo
 * atira; Q e o baixo do
 * joystick 1, inerte no
 * teclado. Quem comeca escolhe;
 * nao misture. Textos pt-BR
 * proprios, sem ROM/codigo/arte
 * copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 145, ZX 81. Modo de
 * jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho
 * incremental. CG6 $98, RG6
 * -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S
 * global, placar em blocos,
 * EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de
 * comparacoes booleanas.
 */
#define MOVE_FIRE  16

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
    ld      (hl), 0x00  /* grama verde CG6 */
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

/* ---------------- o jogo: WAR WEB ---------------
 * Campo logico 128x192. HUD y=0..31, teia
 * y=32..191, nucleo no centro (60,104).
 * Invasores vem das bordas rumo ao nucleo. */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_speed, opt_lives;
int level_no, seconds_no, total_pts;
int ship_x, ship_y, pship_x, pship_y;
int gate_y, gates_no, lives_no;
int passed_no, crashed_no, dash_no, dash_left;
static char msg_buf[24];
static unsigned int rng_state;
#define MAXGATE 5
static int gt_y[MAXGATE], gt_py[MAXGATE];
static int gt_gap[MAXGATE], gt_on[MAXGATE];
static int gt_gold[MAXGATE], gt_done[MAXGATE];
static int gt_px[MAXGATE];
static int spawn_tick, msg_tick, fire_prev;
static int invuln_tick;
static int face_x, face_y;
static int bolt_x, bolt_y, bolt_dx, bolt_dy;
static int pbolt_x, pbolt_y;
#if defined(SG6)
#define C_SKY    4
#define C_BAR    3
#define C_SHIP   1
#define C_GOLD   3
#define C_STAR   2
#define C_CORE   3
#elif defined(MONO)
#define C_SKY    1
#define C_BAR    0
#define C_SHIP   0
#define C_GOLD   0
#define C_STAR   0
#define C_CORE   0
#else
#define C_SKY    0
#define C_BAR    2
#define C_SHIP   1
#define C_GOLD   3
#define C_STAR   1
#define C_CORE   3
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
{ scopy(msg_buf, s); msg_id++; msg_tick = 60; }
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
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
    if (w <= 0 || h <= 0) return;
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
static void draw_web(void)
{
    int i, d;
    /* raios da teia a partir do nucleo */
    for (d = 12; d < 62; d += 6) {
        fill_r(63, 108 - d, 2, 3, C_STAR);
        fill_r(63, 108 + d, 2, 3, C_STAR);
        fill_r(64 - d, 108, 3, 2, C_STAR);
        fill_r(64 + d, 108, 3, 2, C_STAR);
        fill_r(64 - d * 3 / 4, 108 - d * 3 / 4, 3, 2, C_STAR);
        fill_r(64 + d * 3 / 4, 108 - d * 3 / 4, 3, 2, C_STAR);
        fill_r(64 - d * 3 / 4, 108 + d * 3 / 4, 3, 2, C_STAR);
        fill_r(64 + d * 3 / 4, 108 + d * 3 / 4, 3, 2, C_STAR);
    }
    /* aneis da teia */
    for (i = 0; i < 3; i++) {
        int r = 20 + i * 18;
        fill_r(64 - r, 108 - r, 2 * r, 2, C_STAR);
        fill_r(64 - r, 108 + r, 2 * r, 2, C_STAR);
        fill_r(64 - r, 108 - r, 2, 2 * r, C_STAR);
        fill_r(64 + r, 108 - r, 2, 2 * r, C_STAR);
    }
    /* nucleo */
    fill_r(58, 102, 12, 12, C_CORE);
    fill_r(61, 105, 6, 6, C_SKY);
    fill_r(63, 107, 2, 2, C_CORE);
}
static void draw_gate_at(int i, int px, int py)
{
    if (gt_gold[i]) {
        fill_r(px + 2, py, 6, 10, C_GOLD);
        fill_r(px, py + 3, 10, 4, C_GOLD);
        fill_r(px + 4, py + 4, 2, 2, C_SKY);
    } else {
        fill_r(px, py + 2, 10, 6, C_BAR);
        fill_r(px + 2, py, 6, 10, C_BAR);
        fill_r(px + 3, py + 3, 4, 4, C_SKY);
        fill_r(px + 4, py + 4, 2, 2, C_GOLD);
    }
}
static void erase_gate_at(int i, int px, int py)
{
    (void)i;
    fill_r(px - 1, py - 1, 12, 12, C_SKY);
}
static void draw_ship_at(int px, int py)
{
    fill_r(px + 3, py, 8, 3, C_SHIP);
    fill_r(px, py + 3, 14, 5, C_SHIP);
    fill_r(px + 3, py + 8, 8, 3, C_SHIP);
    fill_r(px + 5, py + 3, 4, 5, C_SKY);
    fill_r(px + 6, py + 4, 2, 3, C_CORE);
}
static void erase_ship_at(int px, int py)
{
    fill_r(px - 1, py - 1, 16, 13, C_SKY);
}
static void draw_bolt_at(int px, int py)
{
    fill_r(px, py, 3, 3, C_GOLD);
}
static void erase_bolt_at(int px, int py)
{
    fill_r(px - 1, py - 1, 5, 5, C_SKY);
}
static void draw_field(void)
{
    int i;
    clear_screen();
    fill_r(0, 32, 128, 160, C_SKY);
    draw_web();
    for (i = 0; i < MAXGATE; i++)
        if (gt_on[i]) {
            draw_gate_at(i, gt_gap[i], gt_y[i]);
            gt_px[i] = gt_gap[i];
            gt_py[i] = gt_y[i];
        }
    if (dash_left > 0) {
        draw_bolt_at(bolt_x, bolt_y);
        pbolt_x = bolt_x; pbolt_y = bolt_y;
    }
    draw_ship_at(ship_x, ship_y);
    pship_x = ship_x; pship_y = ship_y;
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0; pair(buf, "PTS ", total_pts);
    pair(buf, " VID ", lives_no);
    text_at(0, buf, C_TXT);
    if (msg_tick > 0) {
#ifdef SG6
        text_at(4, msg_buf, C_ACC);
#else
        text_at(16, msg_buf, C_ACC);
#endif
        return;
    }
    buf[0] = 0; pair(buf, "ABATIDOS ", passed_no);
    pair(buf, " NV ", level_no);
#ifdef SG6
    text_at(4, buf, C_ACC);
#else
    text_at(16, buf, C_ACC);
#endif
}
static void setup_level(void)
{
    int i;
    for (i = 0; i < MAXGATE; i++) gt_on[i] = 0;
    gates_no = 0; gate_y = 0;
    ship_x = 57; ship_y = 164;
    face_x = 0; face_y = -1;
    dash_left = 0; dash_no = 0;
    spawn_tick = 10; invuln_tick = 0;
    draw_field();
    draw_hud();
}
static void setup_game(void)
{
    games++;
    total_pts = 0; level_no = 1;
    lives_no = opt_lives;
    seconds_no = 0; passed_no = 0; crashed_no = 0;
    dash_no = 0; dash_left = 0;
    last_result = 0; end_reason = 0; phase_no = 0;
    set_msg("DEFENDA NUCLEO");
    fire_prev = 1;
    sync_score();
    game_state = 2;
    setup_level();
}
static void finish_game(int won)
{
    char buf[24];
    end_reason = won ? 1 : 2;
    last_result = total_pts;
    game_state = 5;
    clear_screen();
    panel_line(1, won ? "TEIA SALVA" : "NUCLEO CAIU", C_ACC);
    buf[0] = 0; pair(buf, "PONTOS ", total_pts);
    panel_line(3, buf, C_TXT);
    buf[0] = 0; pair(buf, "ABATIDOS ", passed_no);
    panel_line(4, buf, C_TXT);
    buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
    panel_line(5, buf, C_TXT);
    panel_line(7, "ENTER VOLTA", C_ACC);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void spawn_gate(void)
{
    int i, r, edge;
    for (i = 0; i < MAXGATE; i++) {
        if (!gt_on[i]) {
            gt_on[i] = 1;
            gt_done[i] = 0;
            edge = rnd(4);
            if (edge == 0) { gt_gap[i] = rnd(116); gt_y[i] = 34; }
            else if (edge == 1) { gt_gap[i] = rnd(116); gt_y[i] = 180; }
            else if (edge == 2) { gt_gap[i] = 2; gt_y[i] = 40 + rnd(140); }
            else { gt_gap[i] = 116; gt_y[i] = 40 + rnd(140); }
            gt_px[i] = gt_gap[i];
            gt_py[i] = gt_y[i];
            r = rnd(10);
            gt_gold[i] = r >= 8 ? 1 : 0;
            gates_no++;
            draw_gate_at(i, gt_gap[i], gt_y[i]);
            gate_y = gt_y[i];
            return;
        }
    }
}
static void gate_passed(int i)
{
    int pts;
    passed_no++;
    pts = gt_gold[i] ? 50 : 10;
    total_pts += pts;
    if (gt_gold[i]) {
        set_msg("DOURADO ABATIDO");
        sfx_flag();
    } else {
        set_msg("INVASOR ABATIDO");
        sfx_ok();
    }
    sync_score();
    if (passed_no >= 30) { finish_game(1); return; }
    if (passed_no % 8 == 0) {
        level_no++;
        set_msg("NIVEL SUBIU");
    }
    draw_hud();
}
static void gate_crashed(int i)
{
    (void)i;
    crashed_no++;
    lives_no--;
    invuln_tick = 60;
    sfx_bad();
    if (lives_no <= 0) { finish_game(0); return; }
    set_msg("NUCLEO ATINGIDO");
    draw_hud();
}
static int sign_of(int v)
{
    if (v > 0) return 1;
    if (v < 0) return -1;
    return 0;
}
static void play_frame(int input)
{
    int fire, i, step, nx, ny, sp;
    fire = (input & MOVE_FIRE) != 0;
    if (dash_no > 0) dash_no--;
    if (fire && !fire_prev && dash_no == 0
        && dash_left == 0) {
        bolt_x = ship_x + 6;
        bolt_y = ship_y + 4;
        bolt_dx = face_x * 6;
        bolt_dy = face_y * 6;
        if (bolt_dx == 0 && bolt_dy == 0) bolt_dy = -6;
        dash_left = 40;
        dash_no = 45;
        pbolt_x = bolt_x; pbolt_y = bolt_y;
        draw_bolt_at(bolt_x, bolt_y);
        sfx_flag();
    }
    fire_prev = fire;
    if (invuln_tick > 0) invuln_tick--;
    if (msg_tick > 0) {
        msg_tick--;
        if (msg_tick == 0) draw_hud();
    }
    step = 3;
    nx = ship_x; ny = ship_y;
    if (input & MOVE_LEFT) { nx -= step; face_x = -1; face_y = 0; }
    if (input & MOVE_RIGHT) { nx += step; face_x = 1; face_y = 0; }
    if (input & MOVE_UP) { ny -= step; face_x = 0; face_y = -1; }
    if (input & MOVE_DOWN) { ny += step; face_x = 0; face_y = 1; }
    if (nx < 2) nx = 2;
    if (nx > 112) nx = 112;
    if (ny < 36) ny = 36;
    if (ny > 176) ny = 176;
    if (nx != ship_x || ny != ship_y) {
        erase_ship_at(pship_x, pship_y);
        ship_x = nx; ship_y = ny;
        draw_web();
        draw_ship_at(ship_x, ship_y);
        pship_x = ship_x; pship_y = ship_y;
    }
    spawn_tick--;
    if (spawn_tick <= 0) {
        if (gates_no < MAXGATE) spawn_gate();
        spawn_tick = 52 - opt_speed * 8 - level_no * 3;
        if (spawn_tick < 24) spawn_tick = 24;
    }
    /* tiro anda e pode abater invasor */
    if (dash_left > 0) {
        dash_left--;
        erase_bolt_at(pbolt_x, pbolt_y);
        bolt_x += bolt_dx;
        bolt_y += bolt_dy;
        if (bolt_x < 0 || bolt_x > 125
            || bolt_y < 32 || bolt_y > 189
            || dash_left == 0) {
            dash_left = 0;
            draw_web();
        } else {
            draw_bolt_at(bolt_x, bolt_y);
            pbolt_x = bolt_x; pbolt_y = bolt_y;
            for (i = 0; i < MAXGATE; i++) {
                if (!gt_on[i]) continue;
                if (bolt_x + 3 > gt_gap[i]
                    && bolt_x < gt_gap[i] + 10
                    && bolt_y + 3 > gt_y[i]
                    && bolt_y < gt_y[i] + 10) {
                    erase_gate_at(i, gt_gap[i], gt_y[i]);
                    erase_bolt_at(bolt_x, bolt_y);
                    gt_on[i] = 0; gates_no--;
                    dash_left = 0;
                    draw_web();
                    gate_passed(i);
                    if (game_state != 2) return;
                    break;
                }
            }
        }
    }
    sp = 1;
    for (i = 0; i < MAXGATE; i++) {
        int cx, cy;
        if (!gt_on[i]) continue;
        if ((frame_no + i * 2) % (opt_speed == 2 ? 2 : 3) != 0)
            continue;
        gt_px[i] = gt_gap[i];
        gt_py[i] = gt_y[i];
        cx = gt_gap[i] + 5;
        cy = gt_y[i] + 5;
        gt_gap[i] += sign_of(64 - cx) * sp;
        gt_y[i] += sign_of(108 - cy) * sp;
        erase_gate_at(i, gt_px[i], gt_py[i]);
        gate_y = gt_y[i];
        if (cx > 52 && cx < 76 && cy > 96 && cy < 120) {
            gt_on[i] = 0; gates_no--;
            draw_web();
            if (invuln_tick == 0) {
                gate_crashed(i);
                if (game_state != 2) return;
            }
            continue;
        }
        draw_gate_at(i, gt_gap[i], gt_y[i]);
    }
    draw_ship_at(ship_x, ship_y);
}
static const char *speed_name(void)
{
    if (opt_speed == 0) return "LENTA";
    if (opt_speed == 2) return "RAPIDA";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A VELOC ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; pair(buf, "B VIDAS ", opt_lives);
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "WAR WEB", C_ACC);
    panel_line(1, "DEFENDA NUCLEO", C_TXT);
    panel_line(2, "DA TEIA DE GUERRA", C_TXT);
    panel_line(3, "ATIRE INVASORES", C_ACC);
    panel_line(4, "DOURADO VALE 50", C_TXT);
    panel_line(5, "H AJUDA", C_TXT);
    draw_title_status();
    panel_line(8, "ENTER/FOGO JOGA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
}
static void draw_help(void)
{
    clear_screen();
    panel_line(1, "AJUDA", C_ACC);
    panel_line(2, "O P A Z MOVE", C_TXT);
    panel_line(3, "M ATIRA DIRECAO", C_TXT);
    panel_line(4, "DO ULTIMO PASSO", C_ACC);
    panel_line(5, "JOY TAMBEM MOVE", C_TXT);
    panel_line(6, "ABATA 30 INVASOR", C_TXT);
    panel_line(7, "NUCLEO TIRA VIDA", C_TXT);
    panel_line(8, "T PAUSA R VOLTA", C_TXT);
    panel_line(10, "ENTER VOLTA", C_ACC);
}
static void redraw_play(void)
{
    draw_field();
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
    round_no = 14501;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 3;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    ship_x = 57; ship_y = 164;
    pship_x = ship_x; pship_y = ship_y;
    
    gate_y = 0; gates_no = 0;
    lives_no = 3;
    passed_no = 0; crashed_no = 0;
    dash_no = 0; dash_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("WAR WEB");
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
                opt_lives = opt_lives == 3 ? 5 : 3;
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
                redraw_play();
            } else if (ev_char == 'T') {
                draw_title(); game_state = 0;
            }
        } else if (game_state == 2) {
            if (!control_joystick_mode) {
                if (ev_char == 'R') {
                    setup_game();
                } else if (ev_char == 'T') {
                    game_state = 3;
                    panel_line(4, "PAUSA", C_ACC);
                    panel_line(5, "ENTER VOLTA",
                               C_TXT);
                }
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
