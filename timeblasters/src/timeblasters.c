/*
 * TIMEBLASTERS TS1000/ZX81 -> MC-1000
 * Troca declarada: Connect Four ja foi
 * convertido neste conjunto (CDS, 1982).
 * Substituto: Timeblasters, de Dan
 * Tandberg / Calliope Software, fita
 * TS1000/ZX81 de 1983 (lista Timex/
 * Sinclair Computers): nave sobe/desce
 * e atira em naves e estacoes; errar
 * tiro ou deixar inimigo passar acelera
 * o tempo, acertar o centro da estacao
 * desacelera; 5 naves, 6 niveis de
 * Novato a Mestre, +5 naves a cada
 * 100 abates.
 * Slug timeblasters livre no catalogo,
 * no repo e na sequencia 128.
 * Recriacao original pelas descricoes
 * publicas: sem ROM, codigo ou arte
 * copiados.
 * Adaptacoes declaradas: controles
 * A/Z/M (original E/F/7) e joystick 1;
 * opcao de naves 5/3/7 (padrao fiel 5);
 * tiro inimigo simples; placar e
 * recorde na sessao.
 * Teclado A sobe, Z desce, M atira,
 * T pausa; joystick 1 cima/baixo/fogo
 * (Q e o baixo do joystick 1, nao
 * usado no teclado). Nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 128, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem
 * encadear a da ROM, matriz AY reg7
 * reescrito a cada varredura, quem
 * comeca escolhe teclado/joystick,
 * desenho incremental (so entidades
 * que mudam sao redesenhadas).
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
/* CG6: espaco azul, texto amarelo,
 * detalhe vermelho, estacao verde */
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
    ld      (hl), 0xAA  /* espaco azul CG6 */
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
         0x7F, 0xFE, 0xFB, 0xFD, 0xFD, 0xFD, 0xFD, 0xFB};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x01,
         0x02, 0x04, 0x10, 0x02, 0x04, 0x08, 0x10, 0x08};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'B',
         'O', 'P', '2', 'I', 'Q', 'Y', '1', 'Z'};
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



/* ---------------- o jogo: TIMEBLASTERS ----------------
 * Grade logica 64x40 abaixo do placar
 * (2 linhas). CG6/RG6: celula 2x4 px;
 * SG6: 1 elemento. */
#if defined(SG6)
#define COL_STATION 0
#elif defined(MONO)
#define COL_STATION 0
#else
#define COL_STATION 0
#endif
#define COL_SHIP   C_TXT
#define COL_ENEMY  C_ACC
#define COL_BULLET C_TXT
#define COL_ESHOT  C_ACC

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
int diff_opt, vidas_opt, speed_opt;
int missed_no, passed_no, station_no, bullet_no;
int base_speed, spawn_no, invuln_no, cool_no;
static unsigned int rng_state;
static char msg_buf[20];
static char last_lines[12][20];
static int lines_valid;

/* entidades (lidas pelo smoke) */
int enemy_x[6], enemy_y[6], enemy_type[6];
int enemy_state[6], enemy_hp[6];
int bullet_x[3], bullet_y[3], bullet_state[3];
int eshot_x[3], eshot_y[3], eshot_state[3];

static const char *const skill_names[6] = {
    "NOVATO", "CADETE", "GUERREIRO",
    "CAPITAO", "ALMIRANTE", "MESTRE"
};
static const int ship_tab[3] = {5, 3, 7};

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

static void cell_rect(int lx, int ly, int w, int h,
                      unsigned char c)
{
    if (lx < 0) { w += lx; lx = 0; }
    if (ly < 0) { h += ly; ly = 0; }
    if (lx + w > 64) w = 64 - lx;
    if (ly + h > 40) h = 40 - ly;
    if (w <= 0 || h <= 0) return;
#ifdef SG6
    rect_el(lx, 8 + ly, w, h, c);
#else
    rect(lx * 2, 32 + ly * 4, w * 2, h * 4, c);
#endif
}

static int enemy_w(int i)
{
    return enemy_type[i] ? 8 : 6;
}

static int enemy_h(int i)
{
    return enemy_type[i] ? 7 : 5;
}

static void draw_ship(int erase)
{
    unsigned char c;
    c = erase ? C_BG : COL_SHIP;
    cell_rect(player_x, player_y, 6, 5, C_BG);
    if (!erase) {
        cell_rect(player_x, player_y, 3, 1, c);
        cell_rect(player_x + 1, player_y + 1, 3, 1, c);
        cell_rect(player_x, player_y + 2, 6, 1, c);
        cell_rect(player_x + 1, player_y + 3, 3, 1, c);
        cell_rect(player_x, player_y + 4, 3, 1, c);
    }
}

static void draw_enemy(int i, int erase)
{
    int x, y;
    x = enemy_x[i]; y = enemy_y[i];
    cell_rect(x, y, enemy_w(i), enemy_h(i), C_BG);
    if (erase) return;
    if (enemy_type[i]) {
        /* estacao: anel verde, centro vermelho */
        cell_rect(x + 1, y, 6, 1, COL_STATION);
        cell_rect(x + 1, y + 6, 6, 1, COL_STATION);
        cell_rect(x, y + 1, 1, 5, COL_STATION);
        cell_rect(x + 7, y + 1, 1, 5, COL_STATION);
        cell_rect(x + 3, y + 3, 2, 1, COL_ENEMY);
        cell_rect(x + 2, y + 2, 1, 1, COL_STATION);
        cell_rect(x + 5, y + 2, 1, 1, COL_STATION);
        cell_rect(x + 2, y + 4, 1, 1, COL_STATION);
        cell_rect(x + 5, y + 4, 1, 1, COL_STATION);
        cell_rect(x + 3, y + 1, 2, 1, COL_STATION);
        cell_rect(x + 3, y + 5, 2, 1, COL_STATION);
    } else {
        cell_rect(x + 2, y, 4, 1, COL_ENEMY);
        cell_rect(x + 1, y + 1, 4, 1, COL_ENEMY);
        cell_rect(x, y + 2, 6, 1, COL_ENEMY);
        cell_rect(x + 1, y + 3, 4, 1, COL_ENEMY);
        cell_rect(x + 2, y + 4, 4, 1, COL_ENEMY);
    }
}

static void draw_bullet(int i, int erase)
{
    cell_rect(bullet_x[i], bullet_y[i], 2, 1,
              erase ? C_BG : COL_BULLET);
}

static void draw_eshot(int i, int erase)
{
    cell_rect(eshot_x[i], eshot_y[i], 2, 1,
              erase ? C_BG : COL_ESHOT);
}

static void draw_hud(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " NAVES ", lives);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TEMPO ", speed_no);
    pair(buf, " ABT ", kills_no);
    draw_line_cached(1, 1, buf, C_ACC);
}

static void draw_field(void)
{
    int i;
    clear_screen();
    lines_valid = 0;
    draw_hud();
    lines_valid = 1;
    /* bordas do campo */
    cell_rect(0, 0, 64, 1, C_ACC);
    cell_rect(0, 39, 64, 1, C_ACC);
    for (i = 0; i < 28; i++)
        cell_rect((i * i * 7 + i * 23) % 62 + 1,
                  (i * i * 3 + i * 11) % 36 + 2, 1, 1,
                  COL_STATION);
    draw_ship(0);
    for (i = 0; i < 6; i++)
        if (enemy_state[i]) draw_enemy(i, 0);
    for (i = 0; i < 3; i++) {
        if (bullet_state[i]) draw_bullet(i, 0);
        if (eshot_state[i]) draw_eshot(i, 0);
    }
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "A ", diff_opt + 1);
    scat(buf, " ");
    scat(buf, skill_names[diff_opt]);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "B NAVES ", ship_tab[vidas_opt]);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "RECORDE ", (int)hi_score);
    panel_line(8, buf, C_ACC);
}

static void draw_title(void)
{
    clear_screen();
    panel_line(0, "TIMEBLASTERS", C_ACC);
    panel_line(1, "CONTRA O TEMPO", C_TXT);
    panel_line(2, "ERROU ACELERA", C_TXT);
    panel_line(3, "CENTRO FREIA", C_ACC);
    panel_line(4, "+5 NAVES/100", C_TXT);
    draw_title_status();
    panel_line(9, "H AJUDA", C_ACC);
    panel_line(10, "M TECLADO", C_TXT);
    panel_line(11, "FOGO JOYSTICK", C_TXT);
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "A SOBE Z DESCE",
        "M ATIRA",
        "TIRO ERRADO",
        "ACELERA O TEMPO",
        "QUEM PASSA",
        "TAMBEM ACELERA",
        "CENTRO ESTACAO",
        "DESACELERA"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "6 NIVEIS", C_TXT);
    panel_line(11, "T PAUSA", C_ACC);
}

static void setup_game(void)
{
    int i;
    games++;
    skill_mode = diff_opt;
    base_speed = 80 + diff_opt * 25;
    speed_no = base_speed;
    lives = ship_tab[vidas_opt];
    score = 0;
    kills_no = 0;
    shots_no = 0;
    hits_no = 0;
    missed_no = 0;
    passed_no = 0;
    station_no = 0;
    deaths = 0;
    end_reason = 0;
    player_x = 3;
    player_y = 17;
    target_x = 60;
    target_y = 19;
    spawn_no = 0;
    timer_no = 45;
    invuln_no = 0;
    cool_no = 0;
    enemy_no = 0;
    bullet_no = 0;
    rng_state = (unsigned int)(23456 + frame_no * 97
                               + games * 131);
    for (i = 0; i < 6; i++) {
        enemy_state[i] = 0;
        enemy_x[i] = 60; enemy_y[i] = 0;
        enemy_type[i] = 0; enemy_hp[i] = 1;
    }
    for (i = 0; i < 3; i++) {
        bullet_state[i] = 0;
        bullet_x[i] = 0; bullet_y[i] = 0;
        eshot_state[i] = 0;
        eshot_x[i] = 0; eshot_y[i] = 0;
    }
    phase_no = 2;
    set_msg("TIMEBLASTERS");
    game_state = 2;
    draw_field();
    sync_score();
}

static void speed_up(int n)
{
    speed_no += n;
    if (speed_no > 450) speed_no = 450;
}

static void speed_down(int n)
{
    speed_no -= n;
    if (speed_no < 60) speed_no = 60;
}

static void kill_enemy(int i, int center)
{
    draw_enemy(i, 1);
    enemy_state[i] = 0;
    kills_no++;
    hits_no++;
    if (enemy_type[i]) {
        score += 50;
        if (center) {
            score += 50;
            station_no++;
            speed_down(25);
            sfx_fanfare();
        } else
            sfx_flag();
    } else {
        score += 10;
        sfx_ok();
    }
    if (kills_no % 100 == 0) {
        lives += 5;
        speed_down(20);
    }
    sync_score();
}

static void lose_ship(void)
{
    int i;
    deaths++;
    lives--;
    sfx_boom();
    for (i = 0; i < 3; i++) {
        if (eshot_state[i]) draw_eshot(i, 1);
        eshot_state[i] = 0;
    }
    if (lives <= 0) {
        lives = 0;
        end_reason = 1;
        game_state = 5;
        phase_no = 4;
        clear_screen();
        lines_valid = 0;
        panel_line(0, "FIM DE JOGO", C_ACC);
        panel_line(2, "TIMEBLASTERS", C_TXT);
        {
            char buf[36];
            buf[0] = 0;
            pair(buf, "PTS ", (int)score);
            panel_line(4, buf, C_TXT);
            buf[0] = 0;
            pair(buf, "ABATES ", kills_no);
            panel_line(5, buf, C_ACC);
            buf[0] = 0;
            pair(buf, "RECORDE ", (int)hi_score);
            panel_line(6, buf, C_TXT);
        }
        panel_line(9, "M VOLTA", C_ACC);
        panel_line(10, "FOGO VOLTA", C_TXT);
    } else {
        invuln_no = 90;
        player_y = 17;
        draw_field();
    }
    sync_score();
}

static void spawn_enemy(void)
{
    int i;
    for (i = 0; i < 6; i++) {
        if (!enemy_state[i]) {
            spawn_no++;
            enemy_state[i] = 1;
            enemy_type[i] =
                (spawn_no % 4 == 0) ? 1 : 0;
            enemy_x[i] = 64 - enemy_w(i);
            enemy_y[i] = 2 + rng_next(30);
            if (enemy_type[i]) {
                enemy_hp[i] = 3;
                if (enemy_y[i] > 31) enemy_y[i] = 31;
            } else
                enemy_hp[i] = 1;
            draw_enemy(i, 0);
            return;
        }
    }
}

static void fire_bullet(void)
{
    int i;
    if (cool_no > 0) return;
    for (i = 0; i < 3; i++) {
        if (!bullet_state[i]) {
            bullet_state[i] = 1;
            bullet_x[i] = player_x + 6;
            bullet_y[i] = player_y + 2;
            shots_no++;
            cool_no = 9;
            draw_bullet(i, 0);
            sfx_flag();
            return;
        }
    }
}

static void fire_eshot(int e)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (!eshot_state[i]) {
            eshot_state[i] = 1;
            eshot_x[i] = enemy_x[e] - 2;
            eshot_y[i] = enemy_y[e] + 2;
            draw_eshot(i, 0);
            return;
        }
    }
}

static void play_frame(int input)
{
    int i, j, steps, acc;
    static int move_acc;
    static int ship_acc;
    if (cool_no > 0) cool_no--;
    if (invuln_no > 0) invuln_no--;

    /* nave: sobe/desce segurando */
    ship_acc++;
    if (ship_acc >= 2) {
        ship_acc = 0;
        if (input & MOVE_UP) {
            if (player_y > 1) {
                draw_ship(1);
                player_y--;
                draw_ship(0);
            }
        } else if (input & MOVE_DOWN) {
            if (player_y < 34) {
                draw_ship(1);
                player_y++;
                draw_ship(0);
            }
        }
    }
    if (input & MOVE_FIRE) fire_bullet();
    /* pisca durante a invulnerabilidade */
    if (invuln_no > 0 && (frame_no & 7) == 0) {
        if (frame_no & 8) draw_ship(1);
        else draw_ship(0);
    }
    if (invuln_no == 1) draw_ship(0);

    /* nascimento de inimigos */
    timer_no--;
    if (timer_no <= 0) {
        spawn_enemy();
        timer_no = 95 - skill_mode * 9;
        if (timer_no < 40) timer_no = 40;
    }

    /* inimigos avancam conforme o tempo */
    move_acc += speed_no;
    steps = 0;
    while (move_acc >= 300) {
        move_acc -= 300;
        steps++;
    }
    if (steps > 3) steps = 3;
    enemy_no = 0;
    target_x = 64; target_y = player_y + 1;
    for (i = 0; i < 6; i++) {
        if (!enemy_state[i]) continue;
        enemy_no++;
        if (enemy_x[i] < target_x) {
            target_x = enemy_x[i];
            target_y = enemy_y[i]
                + enemy_h(i) / 2;
        }
        if (steps > 0) {
            draw_enemy(i, 1);
            enemy_x[i] -= steps;
            if (enemy_x[i] + enemy_w(i) < 1) {
                enemy_state[i] = 0;
                passed_no++;
                speed_up(10);
                sfx_bad();
                continue;
            }
            draw_enemy(i, 0);
        }
        /* tiro inimigo ocasional */
        if (!enemy_type[i] && enemy_x[i] > 20
            && rng_next(650 - skill_mode * 70) == 0)
            fire_eshot(i);
        /* colisao com a nave */
        if (invuln_no == 0
            && enemy_x[i] < player_x + 6
            && enemy_x[i] + enemy_w(i) > player_x
            && enemy_y[i] < player_y + 5
            && enemy_y[i] + enemy_h(i) > player_y) {
            draw_enemy(i, 1);
            enemy_state[i] = 0;
            lose_ship();
            if (game_state != 2) return;
        }
    }

    /* tiros da nave */
    bullet_no = 0;
    for (i = 0; i < 3; i++) {
        if (!bullet_state[i]) continue;
        bullet_no++;
        draw_bullet(i, 1);
        bullet_x[i] += 2;
        if (bullet_x[i] > 62) {
            bullet_state[i] = 0;
            missed_no++;
            speed_up(6);
            sfx_bad();
            continue;
        }
        draw_bullet(i, 0);
        for (j = 0; j < 6; j++) {
            int hit;
            if (!enemy_state[j]) continue;
            hit = 0;
            if (bullet_y[i] >= enemy_y[j]
                && bullet_y[i]
                   < enemy_y[j] + enemy_h(j)
                && bullet_x[i] + 2 > enemy_x[j]
                && bullet_x[i]
                   < enemy_x[j] + enemy_w(j))
                hit = 1;
            if (!hit) continue;
            if (enemy_type[j]
                && bullet_y[i] == enemy_y[j] + 3) {
                /* rumo ao centro: so acerta
                 * ao chegar a coluna central */
                if (bullet_x[i] + 2
                    < enemy_x[j] + 4)
                    continue;
                draw_bullet(i, 1);
                bullet_state[i] = 0;
                kill_enemy(j, 1);
                break;
            }
            draw_bullet(i, 1);
            bullet_state[i] = 0;
            enemy_hp[j]--;
            if (enemy_hp[j] <= 0)
                kill_enemy(j, 0);
            else {
                hits_no++;
                sfx_ok();
                draw_enemy(j, 0);
            }
            break;
        }
    }

    /* tiros inimigos */
    for (i = 0; i < 3; i++) {
        if (!eshot_state[i]) continue;
        draw_eshot(i, 1);
        eshot_x[i] -= 2;
        if (eshot_x[i] < 0) {
            eshot_state[i] = 0;
            continue;
        }
        draw_eshot(i, 0);
        if (invuln_no == 0
            && eshot_x[i] < player_x + 6
            && eshot_x[i] + 2 > player_x
            && eshot_y[i] >= player_y
            && eshot_y[i] < player_y + 5) {
            eshot_state[i] = 0;
            lose_ship();
            if (game_state != 2) return;
        }
    }
    draw_hud();
    sync_score();
    (void)acc;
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
    round_no = 12804;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 0;
    players_mode = 0;
    cur_player = 0;
    level_no = 1;
    diff_opt = 0;    /* nivel 1 Novato */
    vidas_opt = 0;   /* 5 naves */
    speed_opt = 0;
    score = 0;
    lives = 5;
    kills_no = 0;
    shots_no = 0;
    hits_no = 0;
    missed_no = 0;
    passed_no = 0;
    station_no = 0;
    speed_no = 80;
    base_speed = 80;
    player_x = 3;
    player_y = 17;
    target_x = 60;
    target_y = 19;
    enemy_no = 0;
    bullet_no = 0;
    deaths = 0;
    end_reason = 0;
    phase_no = 2;
    rng_state = 34567;
    for (i = 0; i < 6; i++) {
        enemy_state[i] = 0;
        enemy_x[i] = 60; enemy_y[i] = 0;
        enemy_type[i] = 0; enemy_hp[i] = 1;
    }
    for (i = 0; i < 3; i++) {
        bullet_state[i] = 0;
        eshot_state[i] = 0;
    }
    set_msg("TIMEBLASTERS");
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
                if (diff_opt > 5) diff_opt = 0;
                skill_mode = diff_opt;
                draw_title_status();
            } else if (ev_char == 'B') {
                vidas_opt++;
                if (vidas_opt > 2) vidas_opt = 0;
                players_mode = vidas_opt;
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
                draw_field();
            } else if (ev_char == 'T') {
                lines_valid = 0;
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 2) {
            if (ev_char == 'T'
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
