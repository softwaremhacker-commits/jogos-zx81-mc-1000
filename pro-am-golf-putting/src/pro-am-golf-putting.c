/*
 * PRO-AM GOLF PUTTING ZX81 -> MC-1000
 * Troca declarada: o cogitado Aiken
 * Drum nao tem edicao ZX81/TS1000
 * confirmada nas buscas (NVG/WOS,
 * Sinclair Library, Timex/Sinclair
 * Computers, zx81stuff); e cantiga
 * infantil escocesa. Substituto:
 * Pro-Am Golf Putting, de The ZX81
 * Pocket Book (Trevor Toms, Phipps
 * Associates, 1981, p. 34); tee e
 * buraco sorteados no green, tacada
 * por direcao (relogio) e forca.
 * Slug pro-am-golf-putting livre no
 * catalogo, no repo e na sequencia
 * 158 (conferido antes de fixar e
 * de novo antes de escrever); pasta
 * renomeada de aiken-drum/.
 * Mecanica recriada de descricoes
 * publicas, sem ROM/codigo/arte
 * copiados. Adaptacoes declaradas:
 * mira de 12 direcoes girada com
 * O/P (joystick esq/dir), forca
 * A/Z (joystick cima/baixo, Q e o
 * baixo do joystick 1, inerte no
 * teclado), M ou fogo bate; areia
 * freia, agua custa 1 tacada e
 * volta, arvore para a bola; A
 * nivel, B 9 ou 18 buracos, H
 * ajuda, T pausa, R recomeca. Quem
 * comeca escolhe o controle; nao
 * misture. Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 158, ZX 81. Modo de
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
#define C_BG 4
#define C_TXT 1
#define C_ACC 3
#define C_SAND 1
#define C_WATER 2
#define C_TREE 3
#define C_BALL 1
#elif defined(MONO)
#define C_BG 1
#define C_TXT 0
#define C_ACC 0
#define C_SAND 0
#define C_WATER 0
#define C_TREE 0
#define C_BALL 0
#else
/* CG6: verde, amarelo, azul, vermelho */
#define C_BG 0
#define C_TXT 1
#define C_ACC 3
#define C_SAND 1
#define C_WATER 2
#define C_TREE 3
#define C_BALL 1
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
    ld      (hl), 0x00  /* verde CG6 */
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
    ld      (hl), 0x00  /* preto SG6 */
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
 * opt_lives 1 POUSOS 0 TEMPO. */

/* ---------------- o jogo ----------------
 * pat[0,1]=bola pat[2,3]=buraco
 * pat[4]=direcao 0..11 pat[5]=forca
 * pat[6,7]=areia pat[8,9]=agua
 * pat[10,11]=arvore 1 pat[12,13]=bola ant.
 * pat[14]=par pat[15]=tacadas no buraco
 * phase 0 mira 1 rola 2 intervalo.
 * opt_speed nivel, opt_lives 1=9
 * buracos 0=18. cursor_x=vx cursor_y=vy. */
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
static int bx16, by16, sp_no, cur_dx, cur_dy;
static int prev_bx, prev_by, start_bx, start_by;
static int tree_x[3], tree_y[3];
static const signed char dir_x[12] =
    {0,8,14,16,14,8,0,-8,-14,-16,-14,-8};
static const signed char dir_y[12] =
    {-16,-14,-8,0,8,14,16,14,8,0,-8,-14};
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
static int iabs(int v) { return v < 0 ? -v : v; }
static void draw_obstacles(void)
{
    int i;
    box(pat[6], pat[7], 10, 5, C_SAND);
    box(pat[8], pat[9], 10, 5, C_WATER);
#ifdef MONO
    /* areia vazada, agua listrada */
    box(pat[6] + 1, pat[7] + 1, 8, 3, C_BG);
    box(pat[8], pat[9] + 1, 10, 1, C_BG);
    box(pat[8], pat[9] + 3, 10, 1, C_BG);
#endif
    for (i = 0; i < 3; i++) {
        box(tree_x[i], tree_y[i], 3, 2, C_TREE);
        box(tree_x[i] + 1, tree_y[i] + 2, 1, 2, C_TREE);
    }
    /* buraco e bandeira */
    box(pat[2] - 1, pat[3], 3, 1, C_WATER);
    box(pat[2], pat[3] - 5, 1, 5, C_TXT);
    box(pat[2] + 1, pat[3] - 5, 3, 2, C_ACC);
}
static void draw_ball(void)
{
    box(pat[0] - 1, pat[1] - 1, 2, 2, C_ACC);
    prev_bx = pat[0]; prev_by = pat[1];
    pat[12] = pat[0]; pat[13] = pat[1];
    sel_x = pat[0]; sel_y = pat[1];
}
static void erase_ball(void)
{
    box(prev_bx - 1, prev_by - 1, 2, 2, C_BG);
    draw_obstacles();
}
static void aim_dot(int k, unsigned char c)
{
    int x, y;
    x = pat[0] + dir_x[pat[4]] * k / 16;
    y = pat[1] + dir_y[pat[4]] * k / 16;
    if (x < 1 || x > 62 || y < 1 || y > 30) return;
    box(x, y, 1, 1, c);
}
static void draw_aim(unsigned char c)
{
    int k, lim;
    lim = 4 + pat[5] / 2;
    for (k = 3; k <= lim; k += 2)
        aim_dot(k, c);
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "B", matches_no + 1);
    scat(buf, "/"); pair(buf, "", nsym_no);
    pair(buf, " TAC", pat[15]);
    pair(buf, " PAR", pat[14]);
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "PTS ", total_pts);
    pair(buf, " FORCA ", pat[5]);
    text_at(
#ifdef SG6
        4,
#else
        16,
#endif
        buf, C_ACC);
#ifdef SG6
    text_at(41, msg_buf, C_TXT);
    text_at(45, "OP MIRA M BATE", C_ACC);
#else
    text_at(160, msg_buf, C_TXT);
    text_at(176, "OP MIRA M BATE", C_ACC);
#endif
    hud_dirty = 0;
}
static void draw_field(void)
{
    clear_screen();
    box(0, 0, 64, 1, C_TXT);
    box(0, 31, 64, 1, C_TXT);
    box(0, 0, 1, 32, C_TXT);
    box(63, 0, 1, 32, C_TXT);
    draw_obstacles();
    if (phase_no == 0) draw_aim(C_TXT);
    draw_ball();
    draw_hud();
}
static void finish_game(int won)
{
    last_result = won;
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    clear_screen();
    panel_line(1, won ? "CAMPEAO GREEN!" : "FIM DO JOGO",
               C_ACC);
    panel_line(3, "PRO-AM PUTTING", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "BURACOS ", matches_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "TACADAS ", done_no);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "PAR TOTAL ", seconds_no);
        panel_line(7, buf, C_TXT);
        buf[0] = 0; pair(buf, "PONTOS ", total_pts);
        panel_line(8, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(9, buf, C_ACC);
    }
    panel_line(10, "ENTER VOLTA", C_ACC);
    panel_line(11, "MARCELO COELHO SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static int line_y_at(int x)
{
    int dx;
    dx = pat[2] - start_bx;
    if (dx == 0) return start_by;
    return start_by + (pat[3] - start_by) * (x - start_bx) / dx;
}
static void start_hole(void)
{
    int i, tries, best, best_dot, d, dist;
    pat[0] = (unsigned char)(4 + rnd(10));
    pat[1] = (unsigned char)(5 + rnd(22));
    pat[2] = (unsigned char)(42 + rnd(16));
    pat[3] = (unsigned char)(6 + rnd(20));
    start_bx = pat[0]; start_by = pat[1];
    dist = iabs(pat[2] - pat[0]) + iabs(pat[3] - pat[1]);
    pat[14] = dist < 34 ? 2 : (dist < 48 ? 3 : 4);
    /* areia e agua fora da linha direta */
    pat[6] = (unsigned char)(20 + rnd(14));
    pat[7] = (unsigned char)(line_y_at(pat[6]) > 15
                             ? 3 + rnd(4) : 23 + rnd(4));
    pat[8] = (unsigned char)(24 + rnd(14));
    pat[9] = (unsigned char)(pat[7] < 15
                             ? 23 + rnd(4) : 3 + rnd(4));
    for (i = 0; i < 3; i++) {
        for (tries = 0; tries < 20; tries++) {
            tree_x[i] = 10 + rnd(44);
            tree_y[i] = 3 + rnd(24);
            if (iabs(tree_y[i] - line_y_at(tree_x[i])) > 5)
                break;
        }
    }
    pat[10] = (unsigned char)tree_x[0];
    pat[11] = (unsigned char)tree_y[0];
    /* mira inicial para o buraco */
    best = 3; best_dot = -9999;
    for (i = 0; i < 12; i++) {
        d = dir_x[i] * (pat[2] - pat[0])
          + dir_y[i] * (pat[3] - pat[1]);
        if (d > best_dot) { best_dot = d; best = i; }
    }
    pat[4] = (unsigned char)best;
    pat[5] = 8;
    pat[15] = 0;
    bx16 = pat[0] * 16; by16 = pat[1] * 16;
    sp_no = 0; cursor_x = 0; cursor_y = 0;
    phase_no = 0; view_left = 0;
    act_cool = 0; move_cool = 0; fire_prev = 1;
    lives_no = 10;
    set_msg("MIRA E BATE!");
    draw_field();
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    matches_no = 0; done_no = 0; peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    time_left = 0; total_pts = 0; sel_on = 0;
    nsym_no = opt_lives ? 9 : 18;
    level_no = opt_speed;
    last_result = 0; end_reason = 0;
    peek_left = 0;
    sync_score();
    game_state = 2;
    start_hole();
}
static void hole_done(int sunk)
{
    int pts;
    seconds_no += pat[14];
    matches_no++;
    if (sunk) {
        pts = 60 + (pat[14] - pat[15]) * 20;
        if (pat[15] == 1) pts += 50;
        if (pts < 10) pts = 10;
        total_pts += pts;
        if (pat[15] < pat[14]) peeks_no++;
        set_msg(pat[15] == 1 ? "HOLE IN ONE!" :
                pat[15] < pat[14] ? "BIRDIE!" :
                pat[15] == pat[14] ? "PAR!" : "NO BURACO!");
        sfx_fanfare();
    } else {
        set_msg("DESISTIU DO BURACO");
        sfx_bad();
    }
    sync_score();
    phase_no = 2;
    view_left = 90;
    hud_dirty = 1;
}
static void next_hole(void)
{
    if (matches_no >= nsym_no) {
        finish_game(done_no <= seconds_no + nsym_no);
        return;
    }
    start_hole();
}
static int in_rect(int x, int y, int rx, int ry)
{
    if (x < rx || x >= rx + 10) return 0;
    if (y < ry || y >= ry + 5) return 0;
    return 1;
}
static void shoot(void)
{
    draw_aim(C_BG);
    draw_obstacles();
    start_bx = pat[0]; start_by = pat[1];
    cur_dx = dir_x[pat[4]];
    cur_dy = dir_y[pat[4]];
    sp_no = pat[5] * 3;
    pat[15]++;
    done_no++;
    turns_no++;
    lives_no = 10 - pat[15];
    phase_no = 1;
    set_msg("ROLANDO...");
    sfx_flag();
    hud_dirty = 1;
}
static void stop_ball(const char *msg)
{
    sp_no = 0; cursor_x = 0; cursor_y = 0;
    if (pat[15] >= 10) {
        hole_done(0);
        return;
    }
    phase_no = 0;
    fire_prev = 1;
    set_msg(msg);
    draw_aim(C_TXT);
    draw_ball();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire, i, nx, ny;
    fire = (input & MOVE_FIRE) ? 1 : 0;
    if (phase_no == 2) {
        fire_prev = fire;
        if (view_left > 0) view_left--;
        else next_hole();
        if (hud_dirty) draw_hud();
        return;
    }
    if (phase_no == 0) {
        if (move_cool > 0) move_cool--;
        if (act_cool > 0) act_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                draw_aim(C_BG); draw_obstacles();
                pat[4] = pat[4] == 0 ? 11 : pat[4] - 1;
                draw_aim(C_TXT); draw_ball();
                move_cool = 6; sfx_ok();
            } else if (input & MOVE_RIGHT) {
                draw_aim(C_BG); draw_obstacles();
                pat[4] = pat[4] == 11 ? 0 : pat[4] + 1;
                draw_aim(C_TXT); draw_ball();
                move_cool = 6; sfx_ok();
            }
        }
        if (act_cool == 0) {
            if (input & MOVE_UP) {
                if (pat[5] < 20) pat[5]++;
                draw_aim(C_BG); draw_obstacles();
                draw_aim(C_TXT); draw_ball();
                act_cool = 5; hud_dirty = 1;
            } else if (input & MOVE_DOWN) {
                if (pat[5] > 1) pat[5]--;
                draw_aim(C_BG); draw_obstacles();
                draw_aim(C_TXT); draw_ball();
                act_cool = 5; hud_dirty = 1;
            }
        }
        if (fire && !fire_prev)
            shoot();
        fire_prev = fire;
        if (hud_dirty) draw_hud();
        return;
    }
    /* rolando */
    fire_prev = fire;
    cursor_x = cur_dx * sp_no / 16;
    cursor_y = cur_dy * sp_no / 16;
    bx16 += cursor_x;
    by16 += cursor_y;
    if (bx16 < 32) { bx16 = 32; cur_dx = -cur_dx; sfx_ok(); }
    if (bx16 > 61 * 16) { bx16 = 61 * 16; cur_dx = -cur_dx; sfx_ok(); }
    if (by16 < 32) { by16 = 32; cur_dy = -cur_dy; sfx_ok(); }
    if (by16 > 29 * 16) { by16 = 29 * 16; cur_dy = -cur_dy; sfx_ok(); }
    nx = bx16 / 16; ny = by16 / 16;
    erase_ball();
    pat[0] = (unsigned char)nx;
    pat[1] = (unsigned char)ny;
    draw_ball();
    /* buraco: devagar cai, rapido passa */
    if (iabs(nx - pat[2]) <= 1 && iabs(ny - pat[3]) <= 1) {
        if (sp_no <= 15) {
            pat[0] = pat[2]; pat[1] = pat[3];
            erase_ball(); draw_ball();
            hole_done(1);
            if (hud_dirty) draw_hud();
            return;
        }
    }
    if (in_rect(nx, ny, pat[8], pat[9])) {
        pat[15]++; done_no++;
        lives_no = 10 - pat[15];
        erase_ball();
        pat[0] = (unsigned char)start_bx;
        pat[1] = (unsigned char)start_by;
        bx16 = pat[0] * 16; by16 = pat[1] * 16;
        draw_ball();
        sfx_boom();
        stop_ball("AGUA! +1 TACADA");
        if (hud_dirty) draw_hud();
        return;
    }
    for (i = 0; i < 3; i++) {
        if (iabs(nx - (tree_x[i] + 1)) <= 1
            && iabs(ny - (tree_y[i] + 1)) <= 2) {
            sfx_bad();
            stop_ball("BATEU NA ARVORE");
            if (hud_dirty) draw_hud();
            return;
        }
    }
    if (in_rect(nx, ny, pat[6], pat[7]))
        sp_no -= 3;
    if (opt_speed == 0) {
        if (frame_no & 1) sp_no--;
    } else if (opt_speed == 2) {
        sp_no -= 2;
    } else {
        sp_no--;
    }
    sel_on = sp_no;
    if (sp_no <= 0)
        stop_ball("MIRA DE NOVO");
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
    buf[0] = 0; scat(buf, "B ");
    scat(buf, opt_lives ? "9 BURACOS" : "18 BURACOS");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "PRO-AM GOLF", C_ACC);
    panel_line(1, "PUTTING", C_ACC);
    panel_line(2, "OP MIRA FORCA", C_TXT);
    panel_line(3, "M BATE BURACO", C_TXT);
    panel_line(4, "AREIA E AGUA", C_TXT);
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
    panel_line(1, "O P GIRA A MIRA", C_TXT);
    panel_line(2, "12 DIRECOES", C_TXT);
    panel_line(3, "A Z FORCA 1 A 20", C_ACC);
    panel_line(4, "M OU ESPACO BATE", C_TXT);
    panel_line(5, "DEVAGAR BURACO", C_TXT);
    panel_line(6, "AREIA FREIA A BOLA", C_TXT);
    panel_line(7, "AGUA +1 TACADA", C_ACC);
    panel_line(8, "BOLA NA ARVORE", C_TXT);
    panel_line(9, "JOY MIRA+FOGO", C_TXT);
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
    lives_no = 10; nsym_no = 0;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("MIRA E BATE!");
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
