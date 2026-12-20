/*
 * MINIPEDE ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Cock a Doodle Doo nao tem
 * edicao ZX81/TS1000 confirmada
 * nas buscas (NVG/WOS, Sinclair
 * Library, Timex/Sinclair
 * Computers, zx81stuff, INDEX
 * TSLIB/NVG); e cantiga infantil.
 * Substituto: MiniPede, listagem
 * ZX81 em Sinclair Programs,
 * maio de 1983, p. 13 (indice da
 * revista). Slug minipede livre
 * no catalogo, no repo e na
 * sequencia 158 (conferido antes
 * de fixar e de novo antes de
 * escrever); pasta renomeada de
 * cock-a-doodle-doo/.
 * Mecanica recriada do titulo e
 * do genero centopeia, sem
 * ROM/codigo/arte copiados.
 * Adaptacoes declaradas: a
 * centopeia desce entre
 * cogumelos, segmento atingido
 * vira cogumelo, aranha vale 50,
 * vidas, niveis A, modos B 3
 * ONDAS e TEMPO (90 s), H ajuda,
 * T pausa, R recomeca; teclado
 * O/P move, A/Z sobe/desce na
 * faixa de baixo, M atira;
 * joystick 1 move e fogo atira;
 * Q e o baixo do joystick 1,
 * inerte no teclado. Quem comeca
 * escolhe; nao misture. Textos
 * pt-BR proprios, sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 158, ZX 81. Modo de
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
#define C_PAREDE    0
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
 * detalhe vermelho, solo verde */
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
#define C_PAREDE    0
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

/* ---------------- o jogo ---------------- */
/* pat[0]=nave x pat[1]=nave y
 * pat[2]=chama pat[3]=flash
 * pat[4]=freio pat[5]=vento+1
 * pat[6]=combo pousos pat[7]=fuel
 * pat[8..11]=desenho anterior
 * pat[12]=plataforma x
 * pat[13]=fisica espera
 * pat[14]=resultado pouso
 * pat[15]=vento espera.
 * sel_x=nave x sel_y=nave y
 * cursor_x=vy cursor_y=vx
 * sel_on=velocidade exibida.
 * phase 0 prepara 1 voo
 * 2 intervalo. opt_speed nivel
 * opt_lives 1 ONDAS 0 TEMPO. */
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
unsigned char pat[16];
static char msg_buf[24];
static unsigned int rng_state;
static int msg_tick;
static int peek_left;
static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{ scopy(msg_buf, s); msg_id++; msg_tick = 150; hud_dirty = 1; }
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
static void box(int lx, int ly, int w, int h,
                unsigned char c)
{
#ifdef SG6
    rect_el(lx, 8 + ly, w, h, c);
#else
    rect(lx * 2, 36 + ly * 3, w * 2, h * 3, c);
#endif
}
/* ---- MiniPede: campo 32x16 celulas ---- */
static unsigned char mush[512];
static unsigned char seg_x[16], seg_y[16], seg_on[16];
static signed char seg_d[16];
static int seg_n, seg_alive;
static int bul_on, bul_x, bul_y, pbul_x, pbul_y;
static int spi_on, spi_x, spi_y, spi_d, spi_wait;
static int ppx, ppy, pspi_x, pspi_y;

static int mush_at(int cx, int row)
{
    if (cx < 0 || cx > 31 || row < 0 || row > 15)
        return 0;
    return mush[row * 32 + cx];
}
static void draw_mush(int cx, int row)
{
    int v = mush_at(cx, row);
    box(cx * 2, row * 2, 2, 2, C_BG);
    if (v == 2) {
        box(cx * 2, row * 2, 2, 1, C_PAREDE);
        box(cx * 2, row * 2 + 1, 1, 1, C_PAREDE);
#ifndef SG6
        box(cx * 2 + 1, row * 2, 1, 1, C_DOT);
#endif
    } else if (v == 1) {
        box(cx * 2, row * 2 + 1, 2, 1, C_PAREDE);
    }
}
static void draw_seg(int i, int erase)
{
    if (erase) {
        box(seg_x[i] * 2, seg_y[i] * 2, 2, 2, C_BG);
        return;
    }
    box(seg_x[i] * 2, seg_y[i] * 2, 2, 2, C_ACC);
#ifndef SG6
    box(seg_x[i] * 2, seg_y[i] * 2, 1, 1, C_TXT);
    if (i == 0)
        box(seg_x[i] * 2 + 1, seg_y[i] * 2 + 1, 1, 1, C_TXT);
#endif
}
static void draw_player(int erase)
{
    int x = erase ? ppx : pat[0];
    int y = erase ? ppy : pat[1];
    if (erase) {
        box(x * 2, y * 2, 2, 2, C_BG);
        return;
    }
    box(x * 2, y * 2 + 1, 2, 1, C_TXT);
#ifdef SG6
    box(x * 2, y * 2, 2, 1, C_TXT);
#else
    box(x * 2, y * 2, 1, 1, C_ACC);
    box(x * 2 + 1, y * 2, 1, 1, C_TXT);
#endif
}
static void draw_bullet(int erase)
{
    int x = erase ? pbul_x : bul_x;
    int y = erase ? pbul_y : bul_y;
    box(x * 2, y, 1, 2, erase ? C_BG : C_TXT);
}
static void draw_spider(int erase)
{
    int x = erase ? pspi_x : spi_x;
    int y = erase ? pspi_y : spi_y;
    if (erase) {
        box(x * 2, y * 2, 2, 2, C_BG);
        if (mush_at(x, y)) draw_mush(x, y);
        return;
    }
    box(x * 2, y * 2, 2, 1, C_ACC);
#ifdef SG6
    box(x * 2, y * 2 + 1, 2, 1, C_ACC);
#else
    box(x * 2, y * 2 + 1, 1, 1, C_TXT);
    box(x * 2 + 1, y * 2 + 1, 1, 1, C_ACC);
#endif
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " V", lives_no);
    pair(buf, " C", seg_alive);
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    if (opt_lives) {
        scat(buf, "ONDA");
        pair(buf, " ", matches_no + 1);
        scat(buf, "/3");
    } else {
        scat(buf, "T");
        pair(buf, "", time_left / 30);
        pair(buf, " ONDA", matches_no + 1);
    }
    text_at(
#ifdef SG6
        4,
#else
        16,
#endif
        buf, C_ACC);
#ifdef SG6
    text_at(41, msg_buf, C_TXT);
    text_at(45, "OP MOVE M ATIRA", C_ACC);
#else
    text_at(160, msg_buf, C_TXT);
    text_at(176, "OP MOVE M ATIRA", C_ACC);
#endif
    hud_dirty = 0;
}
static void draw_field(void)
{
    int cx, row, i;
    clear_screen();
    for (row = 0; row < 16; row++)
        for (cx = 0; cx < 32; cx++)
            if (mush_at(cx, row)) draw_mush(cx, row);
    for (i = 0; i < seg_n; i++)
        if (seg_on[i]) draw_seg(i, 0);
    if (spi_on) draw_spider(0);
    if (bul_on) draw_bullet(0);
    draw_player(0);
    ppx = pat[0]; ppy = pat[1];
    pbul_x = bul_x; pbul_y = bul_y;
    pspi_x = spi_x; pspi_y = spi_y;
    draw_hud();
}
static void finish_game(int won)
{
    last_result = won;
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    clear_screen();
    if (won)
        panel_line(1, "CENTIPEIA MORTA!", C_ACC);
    else
        panel_line(1, "SEM DEFESA", C_ACC);
    panel_line(3, "MINIPEDE", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "ONDAS ", matches_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "SEGMENTOS ", peeks_no);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "PONTOS ", total_pts);
        panel_line(7, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(8, buf, C_ACC);
    }
    panel_line(10, "ENTER VOLTA", C_ACC);
    panel_line(11, "MARCELO COELHO SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void start_wave(void)
{
    int i;
    seg_n = 10 + matches_no * 2;
    if (seg_n > 16) seg_n = 16;
    seg_alive = seg_n;
    for (i = 0; i < 16; i++) {
        seg_on[i] = i < seg_n ? 1 : 0;
        seg_x[i] = (unsigned char)(20 - i);
        seg_y[i] = 1;
        seg_d[i] = 1;
    }
    pat[0] = 16; pat[1] = 14;
    pat[2] = 0; pat[3] = 0; pat[4] = 0;
    pat[5] = (unsigned char)(matches_no + 1);
    pat[7] = (unsigned char)seg_alive;
    pat[13] = 0; pat[14] = 0; pat[15] = 0;
    bul_on = 0; spi_on = 0; spi_wait = 500;
    sel_x = pat[0]; sel_y = pat[1];
    phase_no = 0;
    view_left = 60;
    act_cool = 0; move_cool = 0;
    set_msg("ATIRE NA CENTIPEIA");
    draw_field();
}
static void setup_game(void)
{
    int i, cx, row;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    for (i = 0; i < 512; i++) mush[i] = 0;
    for (i = 0; i < 30; i++) {
        cx = rnd(32);
        row = 2 + rnd(11);
        mush[row * 32 + cx] = 2;
    }
    matches_no = 0; done_no = 0; peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    time_left = opt_lives ? 0 : 2700;
    total_pts = 0; lives_no = 3; sel_on = 0;
    cursor_x = 0; cursor_y = 0;
    last_result = 0; end_reason = 0;
    nsym_no = 3;
    fire_prev = 1; peek_left = 0;
    level_no = opt_speed;
    sync_score();
    game_state = 2;
    start_wave();
}
static void wave_end(int ok, const char *msg)
{
    pat[14] = ok ? 1 : 2;
    phase_no = 2;
    view_left = 90;
    set_msg(msg);
    hud_dirty = 1;
}
static void died(const char *msg)
{
    done_no++;
    pat[6] = 0;
    pat[3] = 12;
    lives_no--;
    sfx_boom();
    wave_end(0, msg);
}
static void next_wave(void)
{
    if (opt_lives && matches_no >= 3) {
        finish_game(1); return;
    }
    if (lives_no <= 0) { finish_game(0); return; }
    if (!opt_lives && time_left <= 0) {
        finish_game(matches_no >= 2 ? 1 : 0);
        return;
    }
    start_wave();
}
static void seg_step(void)
{
    int i, nx;
    for (i = 0; i < seg_n; i++) {
        if (!seg_on[i]) continue;
        draw_seg(i, 1);
        nx = seg_x[i] + seg_d[i];
        if (nx < 0 || nx > 31 || mush_at(nx, seg_y[i])) {
            seg_d[i] = (signed char)-seg_d[i];
            if (seg_y[i] < 15) seg_y[i]++;
        } else {
            seg_x[i] = (unsigned char)nx;
        }
        draw_seg(i, 0);
        if (seg_x[i] == pat[0] && seg_y[i] == pat[1]) {
            died("A CENTIPEIA PEGOU!");
            return;
        }
    }
}
static void bullet_step(void)
{
    int i, row;
    if (!bul_on) return;
    draw_bullet(1);
    bul_y -= 1;
    if (bul_y < 2) { bul_on = 0; pat[2] = 0; return; }
    row = bul_y / 2;
    for (i = 0; i < seg_n; i++) {
        if (seg_on[i] && seg_x[i] == bul_x
            && seg_y[i] == row) {
            seg_on[i] = 0;
            seg_alive--;
            pat[7] = (unsigned char)seg_alive;
            peeks_no++;
            pat[6]++;
            total_pts += 10;
            if (pat[6] >= 4) total_pts += 5;
            mush[row * 32 + bul_x] = 2;
            draw_mush(bul_x, row);
            bul_on = 0; pat[2] = 0;
            sync_score();
            sfx_ok();
            hud_dirty = 1;
            if (seg_alive <= 0) {
                matches_no++;
                total_pts += 50;
                sync_score();
                sfx_fanfare();
                wave_end(1, "ONDA LIMPA!");
            }
            return;
        }
    }
    if (spi_on && spi_x == bul_x && spi_y == row) {
        spi_on = 0; pat[15] = 0;
        draw_spider(1);
        total_pts += 50;
        bul_on = 0; pat[2] = 0;
        sync_score();
        sfx_flag();
        set_msg("ARANHA +50");
        return;
    }
    if (mush_at(bul_x, row)) {
        mush[row * 32 + bul_x]--;
        draw_mush(bul_x, row);
        total_pts += 1;
        bul_on = 0; pat[2] = 0;
        sync_score();
        sfx_flag();
        hud_dirty = 1;
        return;
    }
    draw_bullet(0);
    pbul_x = bul_x; pbul_y = bul_y;
}
static void spider_step(void)
{
    if (!spi_on) {
        if (spi_wait > 0) spi_wait--;
        else {
            spi_on = 1; pat[15] = 1;
            spi_d = rnd(2) ? 1 : -1;
            spi_x = spi_d > 0 ? 0 : 31;
            spi_y = 11 + rnd(4);
            draw_spider(0);
            pspi_x = spi_x; pspi_y = spi_y;
            set_msg("ARANHA!");
        }
        return;
    }
    if (frame_no % 3 != 0) return;
    draw_spider(1);
    spi_x += spi_d;
    if (rnd(3) == 0) {
        spi_y += rnd(2) ? 1 : -1;
        if (spi_y < 10) spi_y = 10;
        if (spi_y > 15) spi_y = 15;
    }
    if (spi_x < 0 || spi_x > 31) {
        spi_on = 0; pat[15] = 0;
        spi_wait = 600;
        return;
    }
    draw_spider(0);
    pspi_x = spi_x; pspi_y = spi_y;
    if (spi_x == pat[0] && spi_y == pat[1])
        died("A ARANHA PEGOU!");
}
static void play_frame(int input)
{
    int fire, down, up, step;
    fire = 0; down = 0; up = 0;
    if (input & MOVE_FIRE) fire = 1;
    if (input & MOVE_DOWN) down = 1;
    if (input & MOVE_UP) up = 1;
    pat[4] = down ? 1 : 0;
    if (phase_no == 0) {
        fire_prev = fire;
        if (view_left > 0) view_left--;
        else {
            phase_no = 1;
            set_msg("FOGO!");
        }
        if (hud_dirty) draw_hud();
        return;
    }
    if (phase_no == 2) {
        fire_prev = fire;
        if (pat[3] > 0) pat[3]--;
        if (view_left > 0) view_left--;
        else next_wave();
        if (hud_dirty) draw_hud();
        return;
    }
    if (!opt_lives) {
        if (time_left > 0) {
            time_left--;
            if (time_left % 30 == 0) hud_dirty = 1;
            if (time_left == 0) {
                wave_end(matches_no >= 2,
                         "TEMPO ESGOTADO");
                if (hud_dirty) draw_hud();
                return;
            }
        }
    }
    move_cool++;
    if (move_cool >= 2) {
        move_cool = 0;
        if (input & MOVE_LEFT) {
            if (pat[0] > 0) pat[0]--;
        } else if (input & MOVE_RIGHT) {
            if (pat[0] < 31) pat[0]++;
        }
        if (up) {
            if (pat[1] > 13) pat[1]--;
        } else if (down) {
            if (pat[1] < 15) pat[1]++;
        }
        if (pat[0] != ppx || pat[1] != ppy) {
            draw_player(1);
            if (mush_at(ppx, ppy)) draw_mush(ppx, ppy);
            draw_player(0);
            ppx = pat[0]; ppy = pat[1];
            sel_x = pat[0]; sel_y = pat[1];
        }
    }
    {
        int i;
        for (i = 0; i < seg_n; i++)
            if (seg_on[i] && seg_x[i] == pat[0]
                && seg_y[i] == pat[1]) {
                died("A CENTIPEIA PEGOU!");
                if (hud_dirty) draw_hud();
                return;
            }
        if (spi_on && spi_x == pat[0]
            && spi_y == pat[1]) {
            died("A ARANHA PEGOU!");
            if (hud_dirty) draw_hud();
            return;
        }
    }
    if (act_cool > 0) act_cool--;
    if (fire && !bul_on && act_cool == 0) {
        bul_on = 1; pat[2] = 1;
        bul_x = pat[0];
        bul_y = pat[1] * 2 - 1;
        pbul_x = bul_x; pbul_y = bul_y;
        draw_bullet(0);
        turns_no++;
        act_cool = 4;
        sfx_flag();
    }
    fire_prev = fire;
    bullet_step();
    if (phase_no != 1) {
        if (hud_dirty) draw_hud();
        return;
    }
    step = 7 - opt_speed * 2 - matches_no;
    if (step < 2) step = 2;
    pat[13]++;
    if (pat[13] >= step) {
        pat[13] = 0;
        seg_step();
    }
    if (phase_no == 1) spider_step();
    if (hud_dirty) draw_hud();
}
static const char *speed_name(void)
{
    if (opt_speed == 0) return "FACIL";
    if (opt_speed == 2) return "DIFICIL";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A NIVEL ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B MODO ");
    scat(buf, opt_lives ? "3 ONDAS" : "TEMPO");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "MINIPEDE", C_ACC);
    panel_line(1, "MATE A CENTIPEIA", C_TXT);
    panel_line(2, "OP MOVE M ATIRA", C_TXT);
    panel_line(3, "A Z SOBE DESCE", C_TXT);
    panel_line(4, "SEGMENTO VIRA", C_TXT);
    panel_line(5, "H AJUDA", C_TXT);
    draw_title_status();
    panel_line(8, "ENTER JOGA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
}
static void draw_help(void)
{
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_line(1, "O P MOVE A NAVE", C_TXT);
    panel_line(2, "M ATIRA PARA CIMA", C_TXT);
    panel_line(3, "A Z SOBE DESCE", C_ACC);
    panel_line(4, "ATINGIDO VIRA", C_TXT);
    panel_line(5, "COGUMELO NOVO", C_TXT);
    panel_line(6, "ARANHA VALE 50", C_TXT);
    panel_line(7, "NAO DEIXE DESCER", C_ACC);
    panel_line(8, "JOY MOVE+FOGO", C_TXT);
    panel_line(9, "BAIXO DESCE", C_TXT);
    panel_line(10, "T PAUSA R REFAZ", C_TXT);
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
    round_no = 15801;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 0;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("PREPARE-SE");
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
                opt_lives = opt_lives ? 0 : 1;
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
