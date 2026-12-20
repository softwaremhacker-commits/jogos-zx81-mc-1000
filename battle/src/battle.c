/*
 * BATTLE ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Baby Shark nao tem edicao
 * ZX81/TS1000 confirmada nas buscas
 * (NVG/WOS, Sinclair Library,
 * Timex/Sinclair Computers,
 * zx81stuff, INDEX TSLIB/NVG);
 * e cantiga infantil.
 * Substituto: Battle, de Chris
 * Callender, listagem em 70 Games
 * for the Timex/Sinclair 1000 and
 * 1500 (Tim Hartnell, Addison-
 * Wesley, 1983, p. 96), secao de
 * jogos de tabuleiro e simulacao.
 * Slug battle livre no catalogo,
 * no repo e na sequencia 150
 * (conferido antes de fixar e de
 * novo antes de escrever); pasta
 * renomeada de baby-shark/.
 * Regras da descricao publica do
 * livro: tabuleiro 9x8, mover na
 * diagonal, capturar pousando na
 * peca adversaria, sem saltos
 * multiplos, computador joga
 * primeiro, vence capturar 6
 * pecas do adversario; jogador
 * embaixo (O), computador no
 * topo (X). Adaptacoes
 * declaradas: 9 pecas por lado
 * nas casas escuras das duas
 * fileiras de cada ponta, cursor
 * com O/P/A/Z e M marca/move
 * (em vez de digitar coordenadas),
 * niveis de CPU e meta 4 ou 6 no
 * titulo, sem jogada possivel
 * perde, limite de 200 lances
 * decide pelas capturas.
 * Joystick 1 move e marca; Q e o
 * baixo do joystick 1, inerte no
 * teclado. Quem comeca escolhe;
 * nao misture. Textos pt-BR
 * proprios, sem ROM/codigo/arte
 * copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 150, ZX 81. Modo de
 * jogo, IRQ propria, matriz AY
 * reg7 reescrito, desenho
 * incremental. CG6 $98, RG6 -DMONO
 * $9E (preto sobre branco), SG6
 * -DSG6 $60 (A/S global, placar em
 * blocos, EMU1000 nao renderiza
 * SG6). BSS<$4000. Sem soma de
 * comparacoes booleanas.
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
#define C_PAREDE    2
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
#define C_PAREDE    0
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
#define C_PAREDE    2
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

/* ---------------- o jogo ----------------
 * Battle: tabuleiro 9x8, diagonal,
 * captura pousando no adversario,
 * sem saltos multiplos, CPU abre,
 * meta de capturas vence.
 * pat: 0 vazio, 1 jogador (O),
 * 2 computador (X).
 * matches_no = capturas do jogador,
 * peeks_no = capturas da CPU,
 * done_no = lances do jogador,
 * turns_no = lances totais,
 * lives_no = pecas do jogador,
 * nsym_no = pecas da CPU,
 * phase_no: 0 vez do jogador,
 * 1 CPU pensando (view_left). */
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
#define COLS 9
#define ROWS 8
#define CELLS 72
int pat[CELLS];
int mine[CELLS];
static char msg_buf[24];
static unsigned int rng_state;
static int msg_tick;
#if defined(SG6)
#define C_DARK 2
#define C_LIGHT 4
#define C_PL 1
#define C_CPU 3
#define C_CUR 0
#elif defined(MONO)
#define C_DARK 1
#define C_LIGHT 1
#define C_PL 0
#define C_CPU 0
#define C_CUR 0
#else
#define C_DARK 2
#define C_LIGHT 0
#define C_PL 1
#define C_CPU 3
#define C_CUR 3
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
{ scopy(msg_buf, s); msg_id++; msg_tick = 120; hud_dirty = 1; }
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
static int inside(int x, int y)
{
    if (x < 0) return 0;
    if (x >= COLS) return 0;
    if (y < 0) return 0;
    if (y >= ROWS) return 0;
    return 1;
}
/* cur: 0 nada, 1 cursor, 2 marcada */
static void draw_cell(int cx, int cy, int val, int cur)
{
    int dark = ((cx + cy) & 1) == 0;
#ifdef SG6
    int gx = 5 + cx * 6;
    int gy = 8 + cy * 4;
    rect_el(gx, gy, 6, 4, dark ? C_DARK : C_LIGHT);
    if (cur) {
        unsigned char bc = cur == 2 ? C_PL : C_CUR;
        rect_el(gx, gy, 6, 1, bc);
        rect_el(gx, gy + 3, 6, 1, bc);
        rect_el(gx, gy, 1, 4, bc);
        rect_el(gx + 5, gy, 1, 4, bc);
    }
    if (val == 1) {
        rect_el(gx + 2, gy + 1, 2, 1, C_PL);
        rect_el(gx + 1, gy + 2, 1, 1, C_PL);
        rect_el(gx + 4, gy + 2, 1, 1, C_PL);
    } else if (val == 2) {
        rect_el(gx + 1, gy + 1, 1, 1, C_CPU);
        rect_el(gx + 4, gy + 1, 1, 1, C_CPU);
        rect_el(gx + 2, gy + 2, 2, 1, C_CPU);
    }
#else
    int gx = 1 + cx * 14;
    int gy = 34 + cy * 14;
    rect(gx, gy, 14, 14, dark ? C_DARK : C_LIGHT);
#ifdef MONO
    if (dark) {
        /* casa escura: moldura preta
         * sobre o branco */
        rect(gx, gy, 14, 1, C_PL);
        rect(gx, gy + 13, 14, 1, C_PL);
        rect(gx, gy, 1, 14, C_PL);
        rect(gx + 13, gy, 1, 14, C_PL);
    }
#endif
    if (cur) {
        unsigned char bc = cur == 2 ? C_PL : C_CUR;
        int t = cur == 2 ? 2 : 1;
#ifdef MONO
        bc = C_PL;
#endif
        rect(gx, gy, 14, t, bc);
        rect(gx, gy + 14 - t, 14, t, bc);
        rect(gx, gy, t, 14, bc);
        rect(gx + 14 - t, gy, t, 14, bc);
    }
    if (val == 1) {
        /* O: anel */
        rect(gx + 4, gy + 2, 6, 2, C_PL);
        rect(gx + 4, gy + 10, 6, 2, C_PL);
        rect(gx + 2, gy + 4, 2, 6, C_PL);
        rect(gx + 10, gy + 4, 2, 6, C_PL);
    } else if (val == 2) {
        /* X: diagonais em degraus */
        int i;
        for (i = 0; i < 5; i++) {
            rect(gx + 2 + i * 2, gy + 2 + i * 2, 2, 2, C_CPU);
            rect(gx + 10 - i * 2, gy + 2 + i * 2, 2, 2, C_CPU);
        }
    }
#endif
}
static void draw_one(int cx, int cy)
{
    int cur = 0;
    if (sel_on) {
        if (cx == sel_x) {
            if (cy == sel_y) cur = 2;
        }
    }
    if (cx == cursor_x) {
        if (cy == cursor_y) {
            if (cur == 0) cur = 1;
        }
    }
    draw_cell(cx, cy, pat[cy * COLS + cx], cur);
}
static void draw_grid(void)
{
    int x, y;
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++)
            draw_one(x, y);
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "VOCE ", matches_no);
    pair(buf, "/", opt_lives);
    pair(buf, " CPU ", peeks_no);
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PECAS ", lives_no);
    pair(buf, " X ", nsym_no);
    pair(buf, " L", turns_no);
#ifdef SG6
    text_at(3, buf, C_ACC);
    text_at(43, msg_buf, C_TXT);
#else
    text_at(16, buf, C_ACC);
    text_at(146, msg_buf, C_TXT);
    if (phase_no == 1)
        text_at(162, "CPU PENSA...", C_ACC);
    else if (sel_on)
        text_at(162, "M MOVE NA DIAGONAL", C_ACC);
    else
        text_at(162, "M MARCA SUA PECA O", C_ACC);
    text_at(176, "CAPTURE POUSANDO", C_TXT);
#endif
    hud_dirty = 0;
}
static void draw_field(void)
{
    clear_screen();
    draw_grid();
    draw_hud();
}
static void count_pieces(void)
{
    int i;
    lives_no = 0;
    nsym_no = 0;
    for (i = 0; i < CELLS; i++) {
        if (pat[i] == 1) lives_no++;
        if (pat[i] == 2) nsym_no++;
    }
}
/* lance legal de quem (1 ou 2):
 * diagonal de 1 casa, destino
 * vazio ou peca adversaria */
static int legal_move(int who, int fx, int fy, int tx, int ty)
{
    int dx, dy, v;
    if (!inside(fx, fy)) return 0;
    if (!inside(tx, ty)) return 0;
    if (pat[fy * COLS + fx] != who) return 0;
    dx = tx - fx;
    if (dx < 0) dx = -dx;
    dy = ty - fy;
    if (dy < 0) dy = -dy;
    if (dx != 1) return 0;
    if (dy != 1) return 0;
    v = pat[ty * COLS + tx];
    if (v == who) return 0;
    return 1;
}
static int has_any_move(int who)
{
    int x, y, dx, dy;
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++) {
            if (pat[y * COLS + x] != who) continue;
            for (dy = -1; dy <= 1; dy += 2)
                for (dx = -1; dx <= 1; dx += 2)
                    if (legal_move(who, x, y,
                                   x + dx, y + dy))
                        return 1;
        }
    return 0;
}
static void finish_game(int won, int reason)
{
    last_result = won;
    end_reason = reason;
    game_state = 5;
    clear_screen();
    panel_line(1, won ? "VOCE VENCEU!" : "CPU VENCEU",
               C_ACC);
    panel_line(3, reason == 1 ? "META DE CAPTURAS" :
               reason == 2 ? "SEM PECAS" :
               reason == 3 ? "SEM JOGADA" :
               "LIMITE DE LANCES", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "CAPTURAS ", matches_no);
        pair(buf, " X ", peeks_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "LANCES ", turns_no);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "PONTOS ", total_pts);
        panel_line(7, buf, C_ACC);
    }
    panel_line(9, "ENTER VOLTA", C_ACC);
    if (won) sfx_fanfare(); else sfx_boom();
}
/* depois de um lance: 1 se acabou */
static int check_end(int mover)
{
    count_pieces();
    total_pts = matches_no * 100 - peeks_no * 40;
    if (total_pts < 0) total_pts = 0;
    sync_score();
    if (matches_no >= opt_lives) {
        finish_game(1, 1); return 1;
    }
    if (peeks_no >= opt_lives) {
        finish_game(0, 1); return 1;
    }
    if (nsym_no == 0) { finish_game(1, 2); return 1; }
    if (lives_no == 0) { finish_game(0, 2); return 1; }
    if (turns_no >= 200) {
        finish_game(matches_no > peeks_no, 4);
        return 1;
    }
    if (mover == 1) {
        if (!has_any_move(2)) {
            finish_game(1, 3); return 1;
        }
    } else {
        if (!has_any_move(1)) {
            finish_game(0, 3); return 1;
        }
    }
    return 0;
}
static void apply_move(int who, int fx, int fy, int tx, int ty)
{
    int captured = pat[ty * COLS + tx] != 0;
    pat[fy * COLS + fx] = 0;
    pat[ty * COLS + tx] = who;
    turns_no++;
    if (captured) {
        if (who == 1) {
            matches_no++;
            set_msg("CAPTUROU!");
            sfx_flag();
        } else {
            peeks_no++;
            set_msg("CPU CAPTUROU!");
            sfx_boom();
        }
    } else {
        if (who == 1) set_msg("CPU PENSA...");
        else set_msg("SUA VEZ");
        sfx_ok();
    }
    draw_one(fx, fy);
    draw_one(tx, ty);
    hud_dirty = 1;
}
/* risco: destino ao alcance diagonal
 * de uma peca do jogador */
static int in_danger(int tx, int ty)
{
    int dx, dy, x, y;
    for (dy = -1; dy <= 1; dy += 2)
        for (dx = -1; dx <= 1; dx += 2) {
            x = tx + dx;
            y = ty + dy;
            if (inside(x, y)) {
                if (pat[y * COLS + x] == 1)
                    return 1;
            }
        }
    return 0;
}
static void cpu_move(void)
{
    int x, y, dx, dy, tx, ty;
    int best = -10000, bx = -1, by = -1, btx = 0, bty = 0;
    int cand = 0, pick, seen = 0;
    if (opt_speed == 0) {
        /* facil: lance legal sorteado */
        for (y = 0; y < ROWS; y++)
            for (x = 0; x < COLS; x++) {
                if (pat[y * COLS + x] != 2) continue;
                for (dy = -1; dy <= 1; dy += 2)
                    for (dx = -1; dx <= 1; dx += 2)
                        if (legal_move(2, x, y,
                                       x + dx, y + dy))
                            cand++;
            }
        if (cand == 0) return;
        pick = rnd(cand);
        for (y = 0; y < ROWS; y++)
            for (x = 0; x < COLS; x++) {
                if (pat[y * COLS + x] != 2) continue;
                for (dy = -1; dy <= 1; dy += 2)
                    for (dx = -1; dx <= 1; dx += 2)
                        if (legal_move(2, x, y,
                                       x + dx, y + dy)) {
                            if (seen == pick) {
                                apply_move(2, x, y,
                                           x + dx, y + dy);
                                return;
                            }
                            seen++;
                        }
            }
        return;
    }
    /* normal/forte: captura vale muito,
     * avancar vale pouco, cair ao alcance
     * do jogador custa (forte: o dobro) */
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++) {
            if (pat[y * COLS + x] != 2) continue;
            for (dy = -1; dy <= 1; dy += 2)
                for (dx = -1; dx <= 1; dx += 2) {
                    int sc;
                    tx = x + dx;
                    ty = y + dy;
                    if (!legal_move(2, x, y, tx, ty))
                        continue;
                    sc = ty * 4 + rnd(7);
                    if (tx >= 3) {
                        if (tx <= 5) sc += 3;
                    }
                    if (pat[ty * COLS + tx] == 1)
                        sc += 100;
                    else if (in_danger(tx, ty))
                        sc -= opt_speed == 2 ? 60 : 25;
                    if (sc > best) {
                        best = sc;
                        bx = x; by = y;
                        btx = tx; bty = ty;
                    }
                }
        }
    if (bx >= 0)
        apply_move(2, bx, by, btx, bty);
}
static void setup_game(void)
{
    int x, y;
    games++;
    total_pts = 0;
    done_no = 0;
    matches_no = 0;
    peeks_no = 0;
    turns_no = 0;
    level_no = 1;
    seconds_no = 0;
    last_result = 0;
    end_reason = 0;
    time_left = 0;
    for (y = 0; y < ROWS; y++)
        for (x = 0; x < COLS; x++) {
            int v = 0;
            if (((x + y) & 1) == 0) {
                if (y < 2) v = 2;
                if (y >= ROWS - 2) v = 1;
            }
            pat[y * COLS + x] = v;
        }
    count_pieces();
    cursor_x = 4; cursor_y = ROWS - 1;
    pcursor_x = 4; pcursor_y = ROWS - 1;
    sel_on = 0; sel_x = 0; sel_y = 0;
    fire_prev = 1;
    /* computador joga primeiro */
    phase_no = 1;
    view_left = 25;
    sync_score();
    game_state = 2;
    set_msg("CPU COMECA");
    draw_field();
}
static void press_fire(void)
{
    int fx, fy;
    if (phase_no != 0) return;
    if (!sel_on) {
        if (pat[cursor_y * COLS + cursor_x] != 1) {
            set_msg("MARQUE SUA PECA O");
            sfx_bad();
            hud_dirty = 1;
            return;
        }
        sel_on = 1;
        sel_x = cursor_x;
        sel_y = cursor_y;
        sfx_ok();
        draw_one(cursor_x, cursor_y);
        hud_dirty = 1;
        return;
    }
    if (cursor_x == sel_x) {
        if (cursor_y == sel_y) {
            sel_on = 0;
            draw_one(cursor_x, cursor_y);
            hud_dirty = 1;
            return;
        }
    }
    if (pat[cursor_y * COLS + cursor_x] == 1) {
        fx = sel_x; fy = sel_y;
        sel_x = cursor_x;
        sel_y = cursor_y;
        draw_one(fx, fy);
        draw_one(cursor_x, cursor_y);
        hud_dirty = 1;
        return;
    }
    if (!legal_move(1, sel_x, sel_y, cursor_x, cursor_y)) {
        set_msg("SO DIAGONAL DE 1");
        sfx_bad();
        hud_dirty = 1;
        return;
    }
    fx = sel_x; fy = sel_y;
    sel_on = 0;
    done_no++;
    apply_move(1, fx, fy, cursor_x, cursor_y);
    draw_one(fx, fy);
    draw_one(cursor_x, cursor_y);
    if (check_end(1)) return;
    phase_no = 1;
    view_left = 25;
    hud_dirty = 1;
}
static void move_cursor(int dx, int dy)
{
    int nx = cursor_x + dx;
    int ny = cursor_y + dy;
    if (nx < 0) nx = 0;
    if (nx >= COLS) nx = COLS - 1;
    if (ny < 0) ny = 0;
    if (ny >= ROWS) ny = ROWS - 1;
    if (nx == cursor_x) {
        if (ny == cursor_y) return;
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    cursor_x = nx;
    cursor_y = ny;
    draw_one(pcursor_x, pcursor_y);
    draw_one(cursor_x, cursor_y);
}
static void play_frame(int input)
{
    int fire = (input & MOVE_FIRE) != 0;
    if (msg_tick > 0) {
        msg_tick--;
        if (msg_tick == 0) hud_dirty = 1;
    }
    if (phase_no == 1) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            cpu_move();
            phase_no = 0;
            hud_dirty = 1;
            if (check_end(2)) return;
            draw_grid();
        }
    }
    if (move_cool > 0) move_cool--;
    if (move_cool == 0) {
        if (input & MOVE_LEFT) {
            move_cursor(-1, 0); move_cool = 5;
        } else if (input & MOVE_RIGHT) {
            move_cursor(1, 0); move_cool = 5;
        } else if (input & MOVE_UP) {
            move_cursor(0, -1); move_cool = 5;
        } else if (input & MOVE_DOWN) {
            move_cursor(0, 1); move_cool = 5;
        }
    }
    if (act_cool > 0) act_cool--;
    if (act_cool == 0) {
        if (!control_joystick_mode) {
            if (ev_char == 'M') {
                press_fire(); act_cool = 20;
            }
        } else {
            if (ev_char == '9') {
                press_fire(); act_cool = 20;
            }
        }
    }
    fire_prev = fire;
    if (hud_dirty && game_state == 2) draw_hud();
}
static const char *speed_name(void)
{
    if (opt_speed == 0) return "FACIL";
    if (opt_speed == 2) return "FORTE";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A NIVEL ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; pair(buf, "B META ", opt_lives);
    scat(buf, " CAPT");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    int i;
    clear_screen();
    panel_line(0, "BATTLE", C_ACC);
    panel_line(1, "TABULEIRO 9X8", C_TXT);
    panel_line(2, "MOVA NA DIAGONAL", C_TXT);
    panel_line(3, "CAPTURE POUSANDO", C_TXT);
#ifndef SG6
    for (i = 0; i < 9; i++) {
        int gx = 1 + i * 14;
        rect(gx, 64, 14, 14,
             (i & 1) ? C_LIGHT : C_DARK);
    }
    rect(5, 67, 6, 2, C_PL);
    rect(5, 73, 6, 2, C_PL);
    rect(3, 69, 2, 4, C_PL);
    rect(11, 69, 2, 4, C_PL);
    rect(115, 67, 2, 2, C_CPU);
    rect(121, 67, 2, 2, C_CPU);
    rect(118, 70, 2, 2, C_CPU);
    rect(115, 73, 2, 2, C_CPU);
    rect(121, 73, 2, 2, C_CPU);
#endif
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
    panel_line(0, "AJUDA", C_ACC);
    panel_line(1, "VOCE E O O", C_TXT);
    panel_line(2, "CPU E O X", C_TXT);
    panel_line(3, "CPU JOGA PRIMEIRO", C_ACC);
    panel_line(4, "M MARCA SUA PECA", C_TXT);
    panel_line(5, "M NA DIAGONAL MOVE", C_TXT);
    panel_line(6, "POUSAR NO X CAPTURA", C_TXT);
    panel_line(7, "SEM SALTO DUPLO", C_ACC);
    panel_line(8, "O P A Z MOVE", C_TXT);
    panel_line(9, "JOY MOVE E MARCA", C_TXT);
    panel_line(10, "T PAUSA R VOLTA", C_TXT);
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
    round_no = 15001;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 6;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 4; cursor_y = 7;
    pcursor_x = 4; pcursor_y = 7;
    lives_no = 9; nsym_no = 9;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("CPU COMECA");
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
                opt_lives = opt_lives == 6 ? 4 : 6;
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
