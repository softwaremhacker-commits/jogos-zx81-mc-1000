/*
 * SKI RUN ZX81 -> MC-1000 (troca declarada)
 * Cogitado Blind Man's Buff (cabra-cega): sem
 * edicao ZX81/TS1000 confirmada nas buscas
 * (NVG/WOS, Sinclair Library, Timex/Sinclair
 * Computers, zx81stuff) -- so a brincadeira
 * tradicional e jogos modernos homonimos.
 * Substituto: Ski Run, de The ZX81 Pocket Book
 * (Trevor Toms, Phipps Associates, 1981, p.14,
 * 16K; Sinclair Library; resenha no
 * Timex/Sinclair Computers). Descricao publica:
 * slalom de inverno, guiar o esquiador morro
 * abaixo desviando dos postes; duas pistas
 * escolhidas ao acaso; batidas contadas ate a
 * linha de chegada. Slug ski-run livre no
 * catalogo, no repo e na sequencia 136
 * (conferido antes de fixar e de novo antes
 * de escrever).
 * Recriacao original pelas regras publicas,
 * textos pt-BR proprios: sem ROM/codigo/arte
 * copiados. Adaptacoes declaradas: pista
 * escolhida no titulo (1 larga, 2 estreita,
 * ou sorteada), comprimento e velocidade
 * opcionais, A/Z (I/Q no joystick) acelera e
 * freia, batida derruba e atrasa, pontos por
 * porta limpa e bonus de tempo na chegada.
 * Teclado O/P desvia, A acelera, Z freia,
 * T pausa, R recomeca; joystick 1 idem com
 * Y/1 e I/Q; Q e o baixo do joystick 1,
 * inerte no teclado. Quem comeca escolhe;
 * nao misture teclado e joystick.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 136, ZX 81. Modo de jogo,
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




/* ---------------- o jogo: SKI RUN ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int course_opt, len_opt, speed_opt;
int course_no, gates_total, gates_done;
int hits_no, clean_no, skier_x, scroll_no;
int speed_no, seconds_no, finished_no;
int total_pts, points_no, stumble_no;
int spawned_no, spawn_tick, move_tick;
int bonus_no, end_reason;
static char msg_buf[24];
static unsigned int rng_state;

#if defined(MONO)
#define C_SNOW 1
#define C_POST 0
#define C_SKIER 0
#define C_TREE 0
#define C_FINISH 0
#else
#define C_SNOW 1
#define C_POST 3
#define C_SKIER 2
#define C_TREE 0
#define C_FINISH 3
#endif

#define SKIER_ROW 20
#define TOP_ROW 4
#define BOT_ROW 23

/* grade logica 32x24 celulas (a do ZX81);
 * CG6/RG6 celula 4x8, SG6 celula 2x2 el. */
static signed char row_kind[24]; /* 0 nada 1 porta 2 chegada */
static signed char row_gx[24];
static signed char row_gap[24];
static int gate_x_cur;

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
static void cell_fill(int cx, int cy, unsigned char c)
{
#ifdef SG6
    rect_el(cx * 2, cy * 2, 2, 2, c);
#else
    rect(cx * 4, cy * 8, 4, 8, c);
#endif
}
static void draw_tree_cell(int cx, int cy)
{
    cell_fill(cx, cy, C_SNOW);
    fill_r(cx * 4 + 1, cy * 8, 2, 3, C_TREE);
    fill_r(cx * 4, cy * 8 + 3, 4, 3, C_TREE);
    fill_r(cx * 4 + 1, cy * 8 + 6, 2, 2, C_POST);
}
static void draw_post_cell(int cx, int cy)
{
    cell_fill(cx, cy, C_SNOW);
    fill_r(cx * 4 + 1, cy * 8, 2, 8, C_POST);
    fill_r(cx * 4 + 3, cy * 8, 1, 3, C_POST);
}
static void draw_row(int cy)
{
    int cx;
    if (row_kind[cy] == 1) {
        draw_post_cell(row_gx[cy], cy);
        draw_post_cell(row_gx[cy] + row_gap[cy], cy);
    } else if (row_kind[cy] == 2) {
        for (cx = 1; cx < 31; cx++)
            cell_fill(cx, cy,
                (cx & 1) ? C_FINISH : C_SNOW);
    }
}
static void erase_row(int cy)
{
    if (row_kind[cy] == 1) {
        cell_fill(row_gx[cy], cy, C_SNOW);
        cell_fill(row_gx[cy] + row_gap[cy], cy, C_SNOW);
    } else if (row_kind[cy] == 2) {
        int cx;
        for (cx = 1; cx < 31; cx++)
            cell_fill(cx, cy, C_SNOW);
    }
}
static void draw_borders(void)
{
    int cy;
    for (cy = TOP_ROW; cy <= BOT_ROW; cy++) {
        if (((cy + scroll_no) % 3) == 0) {
            draw_tree_cell(0, cy);
            draw_tree_cell(31, cy);
        } else {
            cell_fill(0, cy, C_SNOW);
            cell_fill(31, cy, C_SNOW);
        }
    }
}
static void draw_skier(void)
{
    int x, y;
    x = skier_x * 4; y = SKIER_ROW * 8;
    cell_fill(skier_x, SKIER_ROW, C_SNOW);
    if (stumble_no > 0) {
        /* caido na neve */
        fill_r(x, y + 5, 4, 2, C_SKIER);
        fill_r(x + 1, y + 3, 2, 2, C_POST);
        return;
    }
    fill_r(x + 1, y, 2, 2, C_POST);      /* gorro */
    fill_r(x + 1, y + 2, 2, 3, C_SKIER); /* tronco */
    fill_r(x, y + 3, 1, 2, C_SKIER);     /* bracos */
    fill_r(x + 3, y + 3, 1, 2, C_SKIER);
    fill_r(x, y + 6, 4, 1, C_POST);      /* esquis */
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "P", course_no);
    pair(buf, " PORTA ", gates_done);
    pair(buf, "/", gates_total);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "T", seconds_no);
    pair(buf, " QUEDA", hits_no);
    pair(buf, " PTS", total_pts);
    panel_line(1, buf, C_ACC);
}

static const char *const len_names[3] =
    {"30", "50", "80"};
static const int len_vals[3] = {30, 50, 80};
static const char *const spd_names[3] =
    {"LENTA", "NORMAL", "RAPIDA"};

static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "A PISTA:");
    if (course_opt == 0) scat(buf, "SORTEIO");
    else pair(buf, "", course_opt);
    panel_line(5, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "B PORTAS: ");
    scat(buf, len_names[len_opt]);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    scat(buf, "C VELOC:");
    scat(buf, spd_names[speed_opt]);
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    int i;
    clear_screen();
    /* faixa de neve com postes e esquiador */
    fill_r(0, 64, 128, 16, C_SNOW);
    for (i = 0; i < 6; i++)
        draw_tree_cell(i * 6, 8);
    draw_post_cell(10, 8);
    draw_post_cell(17, 8);
    draw_post_cell(24, 8);
    skier_x = 14; stumble_no = 0;
    fill_r(57, 64, 2, 2, C_POST);
    fill_r(57, 66, 2, 3, C_SKIER);
    fill_r(56, 69, 4, 1, C_POST);
    panel_line(0, "SKI RUN", C_ACC);
    panel_line(1, "SLALOM ZX81", C_TXT);
    panel_line(2, "DESVIE POSTES", C_TXT);
    panel_line(3, "ATE A CHEGADA", C_ACC);
    draw_title_status();
    panel_line(8, "H AJUDA", C_TXT);
    panel_line(9, "M OU ENTER JOGA", C_ACC);
    panel_line(10, "PREPARADO POR", C_TXT);
    panel_line(11, "MARCELO COELHO", C_ACC);
}
static void draw_help(void)
{
    static const char *const ls[] = {
        "SKI RUN - AJUDA",
        "DESCA A PISTA E",
        "PASSE ENTRE OS",
        "DOIS POSTES DA",
        "PORTA. BATER",
        "DERRUBA E ATRASA.",
        "O/P DESVIA",
        "A ACELERA Z FREIA",
        "PAUSA T REFAZ R",
        "M VOLTA",
        "PREPARADO POR",
        "MARCELO COELHO"
    };
    clear_screen();
    panel_lines(ls, 12, 0);
}
static void setup_game(void)
{
    int cy;
    games++;
    if (course_opt == 0)
        course_no = 1 + rnd(2);
    else
        course_no = course_opt;
    gates_total = len_vals[len_opt];
    gates_done = 0; hits_no = 0; clean_no = 0;
    spawned_no = 0; spawn_tick = 0;
    scroll_no = 0; seconds_no = 0;
    total_pts = 0; points_no = 0; bonus_no = 0;
    stumble_no = 0; finished_no = 0;
    end_reason = 0; move_tick = 0;
    skier_x = 16;
    gate_x_cur = 12;
    speed_no = speed_opt;
    for (cy = 0; cy < 24; cy++) {
        row_kind[cy] = 0;
        row_gx[cy] = 0;
        row_gap[cy] = 0;
    }
    clear_screen();
    /* campo de neve */
#ifdef SG6
    rect_el(0, TOP_ROW * 2, 64, 44, C_SNOW);
#else
    rect(0, TOP_ROW * 8, 128, 176, C_SNOW);
#endif
    draw_borders();
    draw_skier();
    draw_hud();
    set_msg("SKI RUN");
    sync_score();
    game_state = 2;
}
static void finish_game(void)
{
    char buf[24];
    finished_no = 1;
    end_reason = 1;
    bonus_no = gates_total * 2 - seconds_no;
    if (bonus_no < 0) bonus_no = 0;
    bonus_no *= 5;
    total_pts += bonus_no;
    points_no = bonus_no;
    sync_score();
    set_msg("CHEGADA");
    clear_screen();
    panel_line(1, "CHEGADA!", C_ACC);
    buf[0] = 0; pair(buf, "PISTA ", course_no);
    panel_line(3, buf, C_TXT);
    buf[0] = 0; pair(buf, "PORTAS LIMPAS ", clean_no);
    panel_line(4, buf, C_ACC);
    buf[0] = 0; pair(buf, "QUEDAS ", hits_no);
    panel_line(5, buf, C_TXT);
    buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
    scat(buf, " S");
    panel_line(6, buf, C_ACC);
    buf[0] = 0; pair(buf, "BONUS ", bonus_no);
    panel_line(7, buf, C_TXT);
    buf[0] = 0; pair(buf, "PONTOS ", total_pts);
    panel_line(8, buf, C_ACC);
    buf[0] = 0; pair(buf, "RECORDE ", (int)hi_score);
    panel_line(9, buf, C_TXT);
    panel_line(11, "M VOLTA TITULO", C_ACC);
    game_state = 5;
}
static void spawn_top(void)
{
    int gap;
    row_kind[TOP_ROW] = 0;
    spawn_tick++;
    if (spawn_tick < 4) return;
    spawn_tick = 0;
    if (spawned_no >= gates_total) {
        if (spawned_no == gates_total) {
            row_kind[TOP_ROW] = 2;
            spawned_no++;
            draw_row(TOP_ROW);
        }
        return;
    }
    gap = course_no == 1 ? 7 : 5;
    gate_x_cur += rnd(5) - 2;
    if (gate_x_cur < 2) gate_x_cur = 2;
    if (gate_x_cur > 29 - gap) gate_x_cur = 29 - gap;
    row_kind[TOP_ROW] = 1;
    row_gx[TOP_ROW] = (signed char)gate_x_cur;
    row_gap[TOP_ROW] = (signed char)gap;
    spawned_no++;
    draw_row(TOP_ROW);
}
static void scroll_step(void)
{
    int cy;
    scroll_no++;
    /* apaga linhas antigas, desce tudo */
    for (cy = TOP_ROW; cy <= BOT_ROW; cy++)
        erase_row(cy);
    for (cy = BOT_ROW; cy > TOP_ROW; cy--) {
        row_kind[cy] = row_kind[cy - 1];
        row_gx[cy] = row_gx[cy - 1];
        row_gap[cy] = row_gap[cy - 1];
    }
    row_kind[TOP_ROW] = 0;
    spawn_top();
    for (cy = TOP_ROW + 1; cy <= BOT_ROW; cy++)
        draw_row(cy);
    draw_borders();
    /* porta na linha do esquiador: julga */
    if (row_kind[SKIER_ROW] == 1) {
        gates_done++;
        if (skier_x <= row_gx[SKIER_ROW]
            || skier_x >= row_gx[SKIER_ROW]
                          + row_gap[SKIER_ROW]) {
            hits_no++;
            stumble_no = 20;
            points_no = 0;
            sfx_bad();
            set_msg("BATEU NO POSTE");
        } else {
            clean_no++;
            points_no = 10;
            total_pts += 10;
            sfx_ok();
            set_msg("PORTA LIMPA");
        }
        sync_score();
        draw_hud();
    } else if (row_kind[SKIER_ROW] == 2) {
        finish_game();
        return;
    }
    draw_skier();
}

static int scroll_wait;
static void play_frame(int input)
{
    int base, interval, move;
    base = 9 - speed_opt * 2;      /* 9/7/5 quadros */
    interval = base;
    if (input & MOVE_UP) interval -= 2;    /* tuck */
    if (input & MOVE_DOWN) interval += 3;  /* freio */
    if (stumble_no > 0) interval += 6;
    if (interval < 3) interval = 3;
    speed_no = interval;
    move = 0;
    if (input & MOVE_LEFT) move = -1;
    if (input & MOVE_RIGHT) move = 1;
    move_tick++;
    if (move != 0 && stumble_no == 0
        && move_tick >= 2) {
        move_tick = 0;
        cell_fill(skier_x, SKIER_ROW, C_SNOW);
        /* redesenha poste se estava sob ele */
        if (row_kind[SKIER_ROW] == 1) {
            if (skier_x == row_gx[SKIER_ROW]
                || skier_x == row_gx[SKIER_ROW]
                              + row_gap[SKIER_ROW])
                draw_post_cell(skier_x, SKIER_ROW);
        }
        skier_x += move;
        if (skier_x < 1) skier_x = 1;
        if (skier_x > 30) skier_x = 30;
        draw_skier();
    }
    if (move == 0) move_tick = 2;
    if (stumble_no > 0) {
        stumble_no--;
        if (stumble_no == 0) draw_skier();
    }
    scroll_wait++;
    if (scroll_wait >= interval) {
        scroll_wait = 0;
        scroll_step();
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
    round_no = 13604;
    games = 0; hi_score = 0; frame_no = 0;
    course_opt = 0; len_opt = 1; speed_opt = 1;
    course_no = 1; gates_total = 50; gates_done = 0;
    hits_no = 0; clean_no = 0; skier_x = 16;
    scroll_no = 0; speed_no = 7; seconds_no = 0;
    finished_no = 0; total_pts = 0; points_no = 0;
    stumble_no = 0; spawned_no = 0; bonus_no = 0;
    end_reason = 0; frame_div = 0; scroll_wait = 0;
    score = 0;
    rng_state = 0xACE1U;
    set_msg("SKI RUN");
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
                draw_hud();
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                course_opt++;
                if (course_opt > 2) course_opt = 0;
                draw_title_status();
            } else if (ev_char == 'B') {
                len_opt++;
                if (len_opt > 2) len_opt = 0;
                draw_title_status();
            } else if (ev_char == 'C') {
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
                || ev_char == 'S'
                || ev_char == '\\'
                || ev_char == '[') {
                draw_title(); game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[' || ev_char == 'M'
                || ev_char == '9') {
                game_state = 2;
                /* redesenha o campo */
#ifdef SG6
                rect_el(0, TOP_ROW * 2, 64, 44, C_SNOW);
#else
                rect(0, TOP_ROW * 8, 128, 176, C_SNOW);
#endif
                draw_borders();
                {
                    int cy;
                    for (cy = TOP_ROW; cy <= BOT_ROW; cy++)
                        draw_row(cy);
                }
                draw_skier();
                draw_hud();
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
