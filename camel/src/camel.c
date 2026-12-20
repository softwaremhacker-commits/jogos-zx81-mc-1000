/*
 * CAMEL ZX81 -> MC-1000 (troca declarada)
 * Cogitado What's the Time, Mr Wolf?:
 * sem edicao ZX81/TS1000 confirmada
 * nas buscas (NVG/WOS, Sinclair
 * Library, Timex/Sinclair Computers,
 * zx81stuff) - e a brincadeira de
 * patio e um jogo de tabuleiro moderno.
 * Sea Wolf, Wolfpack e Wolfenstein 3D
 * ja convertidos sao outros jogos.
 * Substituto: Camel, ZX81 16K na
 * Sinclair Library (editora nao
 * registrada); o tema classico de fuga
 * pelo deserto consta em descricoes
 * publicas (More BASIC Computer
 * Games, 1979). Slug camel livre no
 * catalogo, no repo e na sequencia
 * 139 (conferido antes de fixar e de
 * novo antes de escrever).
 * Mecanica recriada das descricoes
 * publicas, adaptacoes declaradas:
 * fugir pelo deserto ate a meta em km
 * (150/200/250 no titulo) com os
 * perseguidores atras; a cada turno
 * escolher BEBER (cantil limitado),
 * ANDAR (5-12 km), CORRER (10-20 km,
 * cansa mais), DORMIR (recupera o
 * camelo) ou VEJA (estado, nao gasta
 * turno); sede e cansaco sobem e
 * matam se ignorados; oasis raro
 * restaura tudo; dificuldade no
 * titulo muda a velocidade da
 * perseguicao. O/P ou joystick
 * escolhe, M/fogo faz; A-E faz direto
 * no teclado; T pausa, R recomeca.
 * Q e o baixo do joystick 1, inerte
 * no teclado. Quem comeca escolhe o
 * controle; nao misture. Textos pt-BR
 * proprios, sem ROM/codigo/arte
 * copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 139, ZX 81. Modo de jogo,
 * IRQ propria, matriz AY reg7
 * reescrito, desenho incremental.
 * CG6 $98, RG6 -DMONO $9E (preto sobre
 * branco), SG6 -DSG6 $60 (A/S global,
 * placar em blocos, EMU1000 nao
 * renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes booleanas.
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



/* ---------------- o jogo: CAMEL ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_action;
int opt_goal, opt_diff;
int level_no, seconds_no, total_pts;
int dist_no, natives_no, gap_no;
int thirst_no, tired_no, drinks_no;
int turns_no, sel_no, oasis_no, storm_no;
int move_tick, result_tick, leg_frame;
static char msg_buf[24];
static unsigned int rng_state;

#if defined(SG6)
#define C_SKY 4
#define C_SAND 1
#define C_CAMEL 3
#define C_RIDER 1
#define C_HEAD 3
#define C_PURS 0
#define C_SUN 3
#define C_CACTUS 0
#define C_WATER 2
#elif defined(MONO)
#define C_SKY 1
#define C_SAND 1
#define C_CAMEL 0
#define C_RIDER 0
#define C_HEAD 0
#define C_PURS 0
#define C_SUN 0
#define C_CACTUS 0
#define C_WATER 0
#else
#define C_SKY 2
#define C_SAND 1
#define C_CAMEL 3
#define C_RIDER 0
#define C_HEAD 1
#define C_PURS 0
#define C_SUN 1
#define C_CACTUS 0
#define C_WATER 2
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
    if (eh < 1) eh = 1;
    if (ew < 1) ew = 1;
    if (x < 0) { ew += x / 2; x = 0; }
    if (ew < 1) return;
    rect_el(x / 2, y / 4, ew, eh, c);
#else
    if (x < 0) { w += x; x = 0; }
    if (w < 1) return;
    rect(x, y, w, h, c);
#endif
}
static const char *act_name(int i)
{
    if (i == 0) return "BEBER";
    if (i == 1) return "ANDAR";
    if (i == 2) return "CORRER";
    if (i == 3) return "DORMIR";
    return "VEJA";
}
static const char *act_hint(int i)
{
    if (i == 0) return "MATA A SEDE";
    if (i == 1) return "ANDA 5 A 12 KM";
    if (i == 2) return "10 A 20 KM CANSA";
    if (i == 3) return "CAMELO DESCANSA";
    return "VE O ESTADO";
}
static void draw_camel(int erase)
{
    unsigned char c, r;
    c = erase ? C_SKY : C_CAMEL;
    r = erase ? C_SKY : C_RIDER;
    /* corpo, corcova, pescoco, cabeca */
    fill_r(66, 112, 34, 14, c);
    fill_r(76, 104, 14, 10, c);
    fill_r(96, 96, 8, 20, c);
    fill_r(100, 90, 14, 8, c);
    fill_r(112, 94, 6, 4, c);
    /* cavaleiro */
    fill_r(78, 88, 8, 8, erase ? C_SKY : C_HEAD);
    fill_r(78, 96, 8, 12, r);
    /* pernas: dois quadros */
    if (leg_frame) {
        fill_r(68, 126, 5, 26, c);
        fill_r(80, 126, 5, 20, c);
        fill_r(88, 126, 5, 26, c);
        fill_r(96, 126, 5, 20, c);
    } else {
        fill_r(68, 126, 5, 20, c);
        fill_r(80, 126, 5, 26, c);
        fill_r(88, 126, 5, 20, c);
        fill_r(96, 126, 5, 26, c);
    }
}
static void draw_pursuer(int x)
{
    fill_r(x, 116, 7, 7, C_PURS);
    fill_r(x, 123, 7, 16, C_PURS);
    fill_r(x - 2, 139, 4, 13, C_PURS);
    fill_r(x + 5, 139, 4, 13, C_PURS);
}
static void draw_scene(void)
{
    int px, i;
    clear_screen();
    /* sol e dunas */
    fill_r(104, 38, 16, 16, C_SUN);
    fill_r(108, 34, 8, 24, C_SUN);
    for (i = 0; i < 4; i++) {
        fill_r(4 + i * 6, 148 - i * 3, 44 - i * 10, 3,
               C_SAND);
        fill_r(84 + i * 5, 148 - i * 3, 40 - i * 9, 3,
               C_SAND);
    }
    fill_r(0, 152, 128, 8, C_SAND);
    /* cacto */
    fill_r(121, 122, 4, 30, C_CACTUS);
    fill_r(116, 130, 5, 4, C_CACTUS);
    if (oasis_no) {
        /* palmeira e lago do oasis */
        fill_r(30, 96, 5, 56, C_CACTUS);
        fill_r(16, 90, 34, 6, C_CACTUS);
        fill_r(22, 84, 22, 6, C_CACTUS);
        fill_r(20, 148, 40, 6, C_WATER);
    }
    /* perseguidores: perto quando o
     * vao (gap) e pequeno */
    px = 58 - gap_no;
    if (px < 2) px = 2;
    if (gap_no < 56) {
        draw_pursuer(px);
        draw_pursuer(px - 14);
    }
    draw_camel(0);
}
static void draw_hud(void)
{
    char buf[24];
    int falta;
    falta = opt_goal - dist_no;
    if (falta < 0) falta = 0;
    buf[0] = 0;
    pair(buf, "KM", dist_no);
    pair(buf, " FALTA", falta);
    text_at(0, buf, C_TXT);
    text_at(
#ifdef SG6
        4
#else
        16
#endif
        , msg_buf, C_ACC);
    buf[0] = 0;
    scat(buf, "- ");
    scat(buf, act_name(sel_no));
    scat(buf, " -");
    text_at(
#ifdef SG6
        40
#else
        160
#endif
        , buf, C_TXT);
    buf[0] = 0;
    pair(buf, "AG", drinks_no);
    pair(buf, " SE", thirst_no);
    pair(buf, " CA", tired_no);
    pair(buf, " AT", gap_no);
    text_at(
#ifdef SG6
        44
#else
        176
#endif
        , buf, C_ACC);
}
static void redraw_play(void)
{
    draw_scene();
    draw_hud();
}

static void finish_game(int reason)
{
    char buf[24];
    end_reason = reason;
    game_state = 5;
    if (reason == 1)
        total_pts = dist_no + drinks_no * 50
                  + gap_no * 5;
    else
        total_pts = dist_no;
    sync_score();
    clear_screen();
    if (reason == 1) {
        panel_line(1, "VOCE ESCAPOU", C_ACC);
        panel_line(3, "CHEGOU LA", C_TXT);
    } else if (reason == 2) {
        panel_line(1, "PEGARAM VOCE", C_ACC);
        panel_line(3, "PEGARAM VOCE", C_TXT);
    } else if (reason == 3) {
        panel_line(1, "MORREU DE SEDE", C_ACC);
        panel_line(3, "BEBA MAIS", C_TXT);
    } else {
        panel_line(1, "CAMELO CAIU", C_ACC);
        panel_line(3, "DESCANSE MAIS", C_TXT);
    }
    buf[0] = 0; pair(buf, "KM ", dist_no);
    pair(buf, " META ", opt_goal);
    panel_line(5, buf, C_TXT);
    buf[0] = 0; pair(buf, "TURNOS ", turns_no);
    pair(buf, " SEG ", seconds_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0; pair(buf, "PONTOS ", total_pts);
    panel_line(7, buf, C_ACC);
    panel_line(9, "ENTER TITULO", C_TXT);
    if (reason == 1)
        sfx_fanfare();
    else
        sfx_boom();
}
static void setup_game(void)
{
    games++;
    seconds_no = 0; total_pts = 0;
    dist_no = 0; natives_no = -30;
    gap_no = 30;
    thirst_no = 0; tired_no = 0;
    drinks_no = 3; turns_no = 0;
    sel_no = 1; oasis_no = 0; storm_no = 0;
    level_no = opt_diff + 1;
    end_reason = 0; last_action = -1;
    game_state = 2;
    sync_score();
    set_msg("FUJA DO DESERTO");
    redraw_play();
    phase_no = 4; /* espera soltar o fogo */
}
/* um turno: acao ja escolhida */
static void do_action(int act)
{
    int adv, nspd, ev;
    last_action = act;
    oasis_no = 0;
    if (act == 4) {
        /* VEJA nao gasta turno */
        set_msg(act_hint(sel_no));
        phase_no = 3;
        result_tick = 25;
        redraw_play();
        return;
    }
    turns_no++;
    adv = 0;
    if (act == 0) {
        if (drinks_no > 0) {
            drinks_no--;
            thirst_no = 0;
            set_msg("AGUA FRESCA");
            sfx_ok();
        } else {
            set_msg("CANTIL VAZIO");
            sfx_bad();
        }
    } else if (act == 1) {
        adv = 5 + rnd(8);
        thirst_no++;
        tired_no++;
        set_msg("ANDANDO...");
        sfx_flag();
    } else if (act == 2) {
        adv = 10 + rnd(11);
        thirst_no++;
        tired_no += 1 + rnd(3);
        set_msg("CORRENDO");
        sfx_flag();
    } else {
        tired_no = 0;
        set_msg("NOITE TRANQUILA");
        sfx_ok();
    }
    dist_no += adv;
    /* perseguidores avancam */
    nspd = 3 + opt_diff * 2 + rnd(4 + opt_diff);
    natives_no += nspd;
    gap_no = dist_no - natives_no;
    /* eventos apos andar/correr */
    if (adv > 0) {
        ev = rnd(20);
        if (ev == 0) {
            oasis_no = 1;
            thirst_no = 0;
            tired_no = 0;
            drinks_no = 3;
            set_msg("OASIS! TUDO NOVO");
            sfx_fanfare();
        } else if (ev == 1) {
            storm_no++;
            thirst_no++;
            set_msg("TEMPESTADE AREIA");
            sfx_bad();
        }
    }
    total_pts = dist_no;
    sync_score();
    phase_no = 3;
    result_tick = 45;
    redraw_play();
    /* avisos e fim de jogo */
    if (dist_no >= opt_goal) {
        finish_game(1);
        return;
    }
    if (gap_no <= 0) {
        finish_game(2);
        return;
    }
    if (thirst_no >= 7) {
        finish_game(3);
        return;
    }
    if (tired_no >= 8) {
        finish_game(4);
        return;
    }
    if (thirst_no >= 4 && act != 0)
        set_msg("SEDE! BEBA LOGO");
    else if (tired_no >= 5 && act != 3)
        set_msg("CAMELO CANSADO");
    else if (gap_no <= 8)
        set_msg("ELES ESTAO PERTO");
    draw_hud();
}
static void play_frame(int input)
{
    if (phase_no == 4) {
        if (!(input & MOVE_FIRE)) phase_no = 0;
        return;
    }
    if (phase_no == 3) {
        result_tick--;
        if (result_tick <= 0)
            phase_no = 4;
        return;
    }
    move_tick++;
    if (move_tick >= 6) {
        move_tick = 0;
        if (input & MOVE_LEFT) {
            sel_no--;
            if (sel_no < 0) sel_no = 4;
            set_msg(act_hint(sel_no));
            draw_hud();
            sfx_ok();
        }
        if (input & MOVE_RIGHT) {
            sel_no++;
            if (sel_no > 4) sel_no = 0;
            set_msg(act_hint(sel_no));
            draw_hud();
            sfx_ok();
        }
    }
    if (input & MOVE_FIRE)
        do_action(sel_no);
}
static const char *diff_name(void)
{
    if (opt_diff == 0) return "FACIL";
    if (opt_diff == 2) return "DIFICIL";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; pair(buf, "A META ", opt_goal);
    scat(buf, " KM");
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B NIVEL ");
    scat(buf, diff_name());
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "CAMEL", C_ACC);
    panel_line(1, "FUGA NO DESERTO", C_TXT);
    panel_line(2, "BEBA ANDE CORRA", C_TXT);
    panel_line(3, "DURMA E ESCAPE", C_ACC);
    panel_line(4, "SEDE CANSA MATA", C_TXT);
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
    panel_line(2, "O P ESCOLHE ACAO", C_TXT);
    panel_line(3, "M FAZ A ACAO", C_TXT);
    panel_line(4, "A-E FAZ DIRETO", C_TXT);
    panel_line(5, "JOY ESCOLHE FAZ", C_ACC);
    panel_line(6, "AG SE CA AT = PE", C_TXT);
    panel_line(7, "OASIS RESTAURA", C_TXT);
    panel_line(8, "T PAUSA R VOLTA", C_TXT);
    panel_line(10, "ENTER VOLTA", C_ACC);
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
    int frame_div, leg_div;
    round_no = 13904;
    games = 0; hi_score = 0; frame_no = 0;
    opt_goal = 200; opt_diff = 1;
    score = 0; total_pts = 0;
    level_no = 2; seconds_no = 0;
    dist_no = 0; natives_no = -30; gap_no = 30;
    thirst_no = 0; tired_no = 0; drinks_no = 3;
    turns_no = 0; sel_no = 1; oasis_no = 0;
    storm_no = 0; leg_frame = 0;
    end_reason = 0; phase_no = 0;
    frame_div = 0; leg_div = 0;
    last_action = -1;
    rng_state = 0xACE1U;
    set_msg("CAMEL");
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
            if (game_state == 2)
                seconds_no++;
        }
        /* pernas do camelo alternam:
         * redesenho so das pernas */
        leg_div++;
        if (leg_div >= 18) {
            leg_div = 0;
            if (game_state == 2) {
                draw_camel(1);
                leg_frame = leg_frame ? 0 : 1;
                draw_camel(0);
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                if (opt_goal == 150) opt_goal = 200;
                else if (opt_goal == 200)
                    opt_goal = 250;
                else opt_goal = 150;
                draw_title_status();
            } else if (ev_char == 'B') {
                opt_diff++;
                if (opt_diff > 2) opt_diff = 0;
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
                } else if (phase_no == 0
                           && ev_char >= 'A'
                           && ev_char <= 'E') {
                    sel_no = ev_char - 'A';
                    do_action(sel_no);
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
