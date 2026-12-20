/*
 * SPACE MAN APOLLO ZX81 -> MC-1000
 * (troca declarada)
 * Cogitado Kick the Can: sem edicao
 * ZX81/TS1000 confirmada nas buscas
 * (NVG/WOS, Sinclair Library,
 * Timex/Sinclair Computers, zx81stuff)
 * -- so a brincadeira de rua de
 * esconde-esconde com lata e jogos
 * modernos homonimos; nao consta nos
 * catalogos ZX81 e nao estava
 * convertido sob outro nome.
 * Substituto: Space Man Apollo, edicao
 * ZX81 confirmada (ICT Software, 1984,
 * na lista de jogos ZX81; fita listada
 * no zx81stuff). Slug space-man-apollo
 * livre no catalogo, no repo e na
 * sequencia 136 (conferido antes de
 * fixar e de novo antes de escrever;
 * vizinhos ball-and-bucket, chase e
 * ski-run).
 * A mecanica do original nao consta
 * das descricoes publicas localizadas;
 * recriada do titulo, com textos pt-BR
 * proprios: sem ROM/codigo/arte
 * copiados. Adaptacoes declaradas:
 * astronauta Apollo colhe 5 pedras da
 * Lua por nivel e volta ao modulo
 * lunar, pulando crateras com a
 * gravidade fraca, desviando de
 * meteoros, com oxigenio e 3 vidas;
 * nivel seguinte tem meteoro mais
 * rapido e bonus de oxigenio.
 * Teclado O/P move, M pula, T pausa,
 * R recomeca; joystick 1 move, cima
 * ou fogo pula, baixo desce rapido;
 * Q e o baixo do joystick 1, inerte
 * no teclado. Quem comeca escolhe;
 * nao misture.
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
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_ACC     0
#else
/* CG6: espaco azul, texto amarelo,
 * detalhe vermelho, solo verde */
#define C_BG      2
#define C_TXT     1
#define C_ACC     3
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
         * Z desce, M pula (seguradas). Q nao e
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




/* ---------------- o jogo: SPACE MAN APOLLO ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int tempo_opt, tempo_no, def_opt;
int level_no, rocks_no, rocks_mask, jumps_no;
int player_x, player_y, player_py, player_vy;
int on_ground, face_no, invuln_no;
int met_x, met_y, met_state, met_timer, hits_no;
int wins_no, best_no, seconds_no, timer_no;
int total_pts, points_no, time_left, lives_no;
static char msg_buf[24];
static unsigned int rng_state;

#if defined(SG6)
#define C_FLOOR 2
#define C_SUIT  1
#define C_PACK  3
#define C_ROCK  3
#define C_LM    1
#define C_MET   3
#define C_STAR  1
#elif defined(MONO)
#define C_FLOOR 0
#define C_SUIT  0
#define C_PACK  0
#define C_ROCK  0
#define C_LM    0
#define C_MET   0
#define C_STAR  0
#else
#define C_FLOOR 0
#define C_SUIT  1
#define C_PACK  3
#define C_ROCK  3
#define C_LM    1
#define C_MET   3
#define C_STAR  1
#endif
#define FLOOR_Y 150
#define LM_X    106
static const int rock_xs[5] = {24, 36, 64, 92, 100};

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
static void erase_box(int x, int y, int w, int h)
{
    fill_r(x, y, w, h, C_BG);
}
/* astronauta de perfil, pes em player_y */
static void draw_player(void)
{
    int x, y;
    x = player_x; y = player_y;
    if (invuln_no > 0 && (frame_no & 4)) return;
    fill_r(x + 3, y - 34, 6, 6, C_SUIT);   /* capacete */
    fill_r(x + 5, y - 32, 4, 3, C_ACC);    /* viseira */
    fill_r(x + 1, y - 27, 4, 12, C_PACK);  /* mochila */
    fill_r(x + 5, y - 28, 6, 13, C_SUIT);  /* tronco */
    fill_r(x + 9, y - 25, 5, 3, C_SUIT);   /* braco */
    fill_r(x + 5, y - 15, 3, 12, C_SUIT);  /* pernas */
    fill_r(x + 9, y - 15, 3, 12, C_SUIT);
    fill_r(x + 4, y - 3, 5, 3, C_PACK);    /* botas */
    fill_r(x + 9, y - 3, 5, 3, C_PACK);
}
static void draw_rock_at(int x)
{
    fill_r(x - 3, FLOOR_Y - 5, 7, 5, C_ROCK);
    fill_r(x - 1, FLOOR_Y - 8, 4, 3, C_ROCK);
    fill_r(x, FLOOR_Y - 6, 2, 2, C_STAR);
}
static void draw_rocks(void)
{
    int i;
    for (i = 0; i < 5; i++)
        if (!(rocks_mask & (1 << i)))
            draw_rock_at(rock_xs[i]);
}
static void draw_lm(void)
{
    /* modulo lunar a direita */
    fill_r(LM_X + 4, FLOOR_Y - 34, 14, 14, C_LM);
    fill_r(LM_X + 7, FLOOR_Y - 31, 4, 4, C_ACC);
    fill_r(LM_X + 13, FLOOR_Y - 31, 4, 4, C_ACC);
    fill_r(LM_X + 2, FLOOR_Y - 20, 18, 8, C_PACK);
    fill_r(LM_X + 3, FLOOR_Y - 12, 3, 12, C_LM);
    fill_r(LM_X + 16, FLOOR_Y - 12, 3, 12, C_LM);
    fill_r(LM_X + 1, FLOOR_Y - 2, 7, 2, C_LM);
    fill_r(LM_X + 14, FLOOR_Y - 2, 7, 2, C_LM);
    fill_r(LM_X + 10, FLOOR_Y - 42, 2, 8, C_LM);
    fill_r(LM_X + 12, FLOOR_Y - 42, 6, 4, C_ACC);
}
static void draw_floor(void)
{
    int i;
    fill_r(0, FLOOR_Y, 128, 8, C_FLOOR);
    fill_r(0, FLOOR_Y, 128, 2, C_STAR);
    /* crateras: buracos no solo */
    erase_box(44, FLOOR_Y, 14, 8);
    erase_box(72, FLOOR_Y, 14, 8);
    fill_r(44, FLOOR_Y + 6, 14, 2, C_ACC);
    fill_r(72, FLOOR_Y + 6, 14, 2, C_ACC);
    for (i = 0; i < 8; i++)
        fill_r(6 + i * 16, FLOOR_Y + 4, 4, 2, C_BG);
}
static void draw_scene(void)
{
    int i;
    clear_screen();
    /* estrelas e a Terra */
    for (i = 0; i < 18; i++)
        fill_r(4 + (i * 23) % 120, 38 + (i * 13) % 56,
               2, 2, C_STAR);
    fill_r(104, 40, 14, 12, C_FLOOR);
    fill_r(107, 43, 5, 4, C_STAR);
    fill_r(113, 47, 4, 3, C_STAR);
    /* montanhas ao fundo */
    for (i = 0; i < 6; i++) {
        fill_r(i * 22, 138 - (i % 3) * 6, 20, 12, C_FLOOR);
    }
    draw_floor();
    draw_rocks();
    draw_lm();
}
static void draw_meteor(void)
{
    if (met_state != 1) return;
    fill_r(met_x - 2, met_y - 2, 5, 5, C_MET);
    fill_r(met_x, met_y - 8, 2, 6, C_ACC);
    fill_r(met_x - 5, met_y - 6, 2, 4, C_STAR);
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "PTS ", total_pts);
    pair(buf, " PED ", rocks_no);
    scat(buf, "/5");
#ifdef SG6
    text_at(0, buf, C_TXT);
    text_at(4, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "O2 ", time_left);
    pair(buf, " V", lives_no);
    pair(buf, " NIV ", level_no);
    text_at(43, buf, C_TXT);
#else
    text_at(0, buf, C_TXT);
    text_at(16, msg_buf, C_ACC);
    buf[0] = 0;
    pair(buf, "O2 ", time_left);
    pair(buf, " V", lives_no);
    pair(buf, " NIV ", level_no);
    text_at(160, buf, C_TXT);
    rect(0, 176, 128, 16, C_BG);
    draw_text_xy(2, 178, "APOLLO", C_TXT, 2);
    /* barra de oxigenio */
    rect(56, 180, 66, 8, C_TXT);
#ifdef MONO
    rect(57, 181, 64, 6, C_BG);
#endif
    if (time_left > 0) {
        int w;
        w = time_left * 64 / tempo_no;
        if (w > 64) w = 64;
        if (w > 0) rect(57, 181, w, 6, C_ACC);
    }
#endif
}
static const char *met_name(void)
{
    if (def_opt == 0) return "LENTO";
    if (def_opt == 2) return "RAPIDO";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "A O2 ", tempo_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    scat(buf, "B MET ");
    scat(buf, met_name());
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "REC ", best_no);
    pair(buf, " NIVEIS ", wins_no);
    panel_line(8, buf, C_ACC);
}
static void draw_title(void)
{
    int i;
    clear_screen();
    for (i = 0; i < 14; i++)
        fill_r(4 + (i * 19) % 120, 36 + (i * 7) % 40,
               2, 2, C_STAR);
    fill_r(0, 84, 128, 4, C_FLOOR);
    fill_r(0, 84, 128, 2, C_STAR);
    /* astronauta e modulo na cena do titulo */
    player_x = 24; player_y = 84; invuln_no = 0;
    draw_player();
    draw_rock_at(48);
    draw_rock_at(62);
    {
        int save_y;
        save_y = player_y;
        /* modulo menor, desenhado a mao */
        fill_r(92, 52, 14, 12, C_LM);
        fill_r(95, 55, 4, 4, C_ACC);
        fill_r(90, 64, 18, 7, C_PACK);
        fill_r(92, 71, 3, 13, C_LM);
        fill_r(105, 71, 3, 13, C_LM);
        fill_r(102, 44, 2, 8, C_LM);
        fill_r(104, 44, 6, 4, C_ACC);
        player_y = save_y;
    }
    panel_line(0, "SPACE MAN", C_ACC);
    panel_line(1, "APOLLO ZX81", C_TXT);
    draw_title_status();
    panel_line(9, "H AJUDA", C_TXT);
    panel_line(10, "M OU ENTER JOGA", C_ACC);
    panel_line(11, "COLHA 5 PEDRAS", C_TXT);
}
static void draw_help(void)
{
    static const char *const ls[] = {
        "COMO JOGAR","OP MOVE M PULA",
        "COLHA 5 PEDRAS","DA LUA E VOLTE",
        "AO MODULO LUNAR","PASSE AS CRATERAS",
        "DESVIE DO METEORO","CUIDE O OXIGENIO",
        "M VOLTA","PREPARADO POR",
        "MARCELO COELHO","SILVA."
    };
    clear_screen();
    panel_lines(ls, 12, 0);
}
static void respawn(void)
{
    player_x = 8;
    player_y = FLOOR_Y;
    player_py = player_y * 16;
    player_vy = 0;
    on_ground = 1;
    invuln_no = 90;
}
static void new_level(void)
{
    rocks_no = 0;
    rocks_mask = 0;
    met_state = 0;
    met_timer = 120;
    met_x = 60; met_y = 36;
    respawn();
    invuln_no = 0;
    set_msg("COLHA AS PEDRAS");
    draw_scene();
    draw_player();
    draw_hud();
}
static void redraw_play(void)
{
    draw_scene();
    draw_player();
    draw_meteor();
    draw_hud();
}
static void setup_game(void)
{
    games++;
    level_no = 1;
    jumps_no = 0; hits_no = 0;
    seconds_no = 0;
    total_pts = 0; points_no = 0;
    last_result = 0; end_reason = 0;
    time_left = tempo_no;
    lives_no = 3;
    sync_score();
    game_state = 2;
    phase_no = 0;
    new_level();
}
static void finish_game(void)
{
    last_result = 0;
    if (total_pts > best_no) best_no = total_pts;
    set_msg(end_reason == 2 ? "SEM OXIGENIO"
                             : "FIM DA MISSAO");
    sync_score();
    game_state = 5;
    panel_line(4, msg_buf, C_ACC);
    {
        char buf[24];
        buf[0] = 0;
        pair(buf, "PTS ", total_pts);
        pair(buf, " NIVEL ", level_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0;
        pair(buf, "PEDRAS ", rocks_no);
        pair(buf, " PULOS ", jumps_no);
        panel_line(6, buf, C_TXT);
    }
    panel_line(8, "M VOLTA", C_TXT);
}
static void lose_life(int reason)
{
    lives_no--;
    hits_no++;
    sfx_boom();
    if (lives_no <= 0) {
        end_reason = reason;
        finish_game();
        return;
    }
    set_msg(reason == 3 ? "CAIU NA CRATERA"
                         : "METEORO ACERTOU");
    met_state = 0;
    met_timer = 120;
    respawn();
    redraw_play();
}
static void complete_level(void)
{
    points_no = 200 + time_left * 2;
    total_pts += points_no;
    wins_no++;
    level_no++;
    time_left += 30;
    if (time_left > tempo_no) time_left = tempo_no;
    sfx_fanfare();
    sync_score();
    new_level();
    set_msg("NIVEL COMPLETO");
    draw_hud();
}

/* repoe so o trecho sob o astronauta
 * (desenho incremental, sem flicker) */
static void redraw_under(int x)
{
    int i;
    fill_r(x - 2, FLOOR_Y, 20, 8, C_FLOOR);
    fill_r(x - 2, FLOOR_Y, 20, 2, C_STAR);
    if (x + 16 >= 44 && x - 2 <= 58) {
        erase_box(44, FLOOR_Y, 14, 8);
        fill_r(44, FLOOR_Y + 6, 14, 2, C_ACC);
    }
    if (x + 16 >= 72 && x - 2 <= 86) {
        erase_box(72, FLOOR_Y, 14, 8);
        fill_r(72, FLOOR_Y + 6, 14, 2, C_ACC);
    }
    for (i = 0; i < 5; i++)
        if (!(rocks_mask & (1 << i))
            && rock_xs[i] >= x - 6
            && rock_xs[i] <= x + 20)
            draw_rock_at(rock_xs[i]);
    if (x + 16 >= LM_X) draw_lm();
}
static int over_crater(int cx)
{
    if (cx >= 46 && cx <= 56) return 1;
    if (cx >= 74 && cx <= 84) return 1;
    return 0;
}
static void meteor_step(void)
{
    int speed;
    if (met_state == 0) {
        met_timer--;
        if (met_timer <= 0) {
            met_state = 1;
            met_x = 12 + rnd(96);
            /* nao nasce em cima do astronauta */
            if (met_x >= player_x - 20
                && met_x <= player_x + 32) {
                met_x += 44;
                if (met_x > 112) met_x -= 88;
            }
            met_y = 38;
        }
        return;
    }
    erase_box(met_x - 6, met_y - 10, 13, 14);
    speed = 1 + def_opt;
    if (level_no >= 3) speed++;
    if (level_no >= 5) speed++;
    met_y += speed;
    met_x += (frame_no & 8) ? 0 : 1;
    if (met_y >= FLOOR_Y - 2) {
        met_state = 0;
        met_timer = 70;
        draw_floor();
        draw_rocks();
        draw_lm();
        sfx_bad();
        return;
    }
    /* acerto no astronauta */
    if (invuln_no <= 0
        && met_x >= player_x + 2
        && met_x <= player_x + 11
        && met_y >= player_y - 30
        && met_y <= player_y - 4) {
        lose_life(1);
        return;
    }
    draw_meteor();
}
static void collect_check(void)
{
    int i, cx;
    cx = player_x + 7;
    for (i = 0; i < 5; i++) {
        if (!(rocks_mask & (1 << i))
            && cx >= rock_xs[i] - 7
            && cx <= rock_xs[i] + 7
            && player_y >= FLOOR_Y - 14) {
            rocks_mask |= (1 << i);
            rocks_no++;
            points_no = 50;
            total_pts += 50;
            set_msg(rocks_no >= 5 ? "VOLTE AO MODULO"
                                  : "PEDRA +50");
            sfx_ok();
            sync_score();
            erase_box(rock_xs[i] - 4, FLOOR_Y - 9,
                      9, 9);
            draw_floor();
            draw_hud();
        }
    }
    if (player_x >= LM_X - 4) {
        if (rocks_no >= 5) {
            complete_level();
        } else if (msg_id >= 0
                   && player_x >= LM_X + 2) {
            player_x = LM_X + 2;
        }
    }
}
static void play_frame(int input)
{
    int fire, move, down;
    int old_x, old_y;
    fire = 0; move = 0; down = 0;
    if (control_joystick_mode) {
        if (input & MOVE_FIRE) fire = 1;
        if (input & MOVE_UP) fire = 1;
        if (input & MOVE_LEFT) move = -1;
        if (input & MOVE_RIGHT) move = 1;
        if (input & MOVE_DOWN) down = 1;
    } else {
        if (held_m) fire = 1;
        if (held_a) fire = 1;
        if (held_o) move = -1;
        if (held_p) move = 1;
        /* Q inerte no teclado */
    }
    old_x = player_x; old_y = player_y;
    if (move != 0) {
        face_no = move;
        player_x += move * 2;
        if (player_x < 2) player_x = 2;
        if (player_x > 112) player_x = 112;
    }
    if (fire && on_ground) {
        on_ground = 0;
        player_vy = -48;
        jumps_no++;
        sfx_flag();
    }
    if (!on_ground) {
        player_py += player_vy;
        player_vy += down ? 12 : 6;
        player_y = player_py / 16;
        if (player_y >= FLOOR_Y) {
            player_y = FLOOR_Y;
            player_py = player_y * 16;
            player_vy = 0;
            on_ground = 1;
        }
        if (player_y < 70) {
            player_y = 70;
            player_py = player_y * 16;
            player_vy = 0;
        }
    }
    if (invuln_no > 0) invuln_no--;
    /* desenho incremental: apaga a caixa
     * antiga, repoe solo/pedras/modulo e
     * desenha na posicao nova */
    erase_box(old_x - 1, old_y - 36, 17, 37);
    redraw_under(old_x);
    redraw_under(player_x);
    if (game_state != 2) return;
    collect_check();
    if (game_state != 2) return;
    if (on_ground && over_crater(player_x + 7)) {
        lose_life(3);
        return;
    }
    meteor_step();
    if (game_state == 2) draw_player();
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
    tempo_opt = 1; tempo_no = 90; def_opt = 1;
    score = 0; total_pts = 0; points_no = 0;
    level_no = 1; rocks_no = 0; rocks_mask = 0;
    jumps_no = 0; player_x = 8; player_y = 150;
    player_py = 2400; player_vy = 0;
    on_ground = 1; face_no = 1; invuln_no = 0;
    met_x = 60; met_y = 38; met_state = 0;
    met_timer = 120; hits_no = 0; lives_no = 3;
    time_left = 90; timer_no = 0;
    seconds_no = 0; last_result = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    wins_no = 0; best_no = 0;
    rng_state = 0xACE1U;
    set_msg("SPACE MAN APOLLO");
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
                time_left--;
                draw_hud();
                if (time_left <= 0) {
                    end_reason = 2;
                    finish_game();
                }
            }
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                tempo_opt++;
                if (tempo_opt > 2) tempo_opt = 0;
                tempo_no = 60 + tempo_opt * 30;
                draw_title_status();
            } else if (ev_char == 'B') {
                def_opt++;
                if (def_opt > 2) def_opt = 0;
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
