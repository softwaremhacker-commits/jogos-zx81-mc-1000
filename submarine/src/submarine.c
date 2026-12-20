/*
 * SUBMARINE ZX81 -> MC-1000
 * (troca declarada)
 * Cogitado The Hokey Cokey: sem edicao
 * ZX81/TS1000 confirmada nas buscas
 * (NVG/WOS, Sinclair Library,
 * Timex/Sinclair Computers, zx81stuff)
 * - e a danca de festa. Substituto:
 * Submarine, da Intercomputer Inc.,
 * para TS1000 16K (catalogo
 * Timex/Sinclair Computers; pacote
 * Combo Pak IV): comandar o navio
 * cacador contra 5 submarinos
 * inimigos, com sonar limitado por
 * submarino. Slug submarine livre no
 * catalogo, no repo e na sequencia
 * 140 (conferido antes de fixar e de
 * novo antes de escrever).
 * Mecanica recriada da descricao
 * publica, adaptacoes declaradas:
 * navio na superficie O/P, A/Z marca
 * a profundidade da carga, M solta a
 * carga; sonar automatico periodico
 * (12 ecos por submarino) mostra a
 * distancia e revela o vulto por um
 * instante; submarino oculto navega
 * e contra-ataca com torpedo; 3
 * vidas; opcoes no titulo: submarinos
 * (3/5/7) e velocidade. Joystick 1
 * move o navio e a marca, fogo solta
 * a carga; Q e o baixo do joystick 1,
 * inerte no teclado. Quem comeca
 * escolhe; nao misture.
 * Textos pt-BR proprios, sem
 * ROM/codigo/arte copiados.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 140, ZX 81. Modo de jogo,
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


/* ---------------- o jogo: SUBMARINE ---------------- */
int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_subs, opt_speed;
int level_no, seconds_no, total_pts;
int aim_x, aim_y, paim_x, paim_y;
int presented_no, hits_no, shots_no, miss_no;
int alive_no, cart_no, sub_px, sub_py;
int lives_no, pings_no, sonar_dist;
static char msg_buf[24];
static unsigned int rng_state;
static int sub_x16, sub_y, sub_vx, sub_alive;
static int psub_x, psub_y, ghost_tick;
static int charge_on, charge_x, charge_y, pcharge_y;
static int torp_on, torp_x, torp_y, ptorp_y;
static int ping_tick, cool_tick, torp_cool;
static int fire_prev, boom_tick, boom_x, boom_y;
static int msg_tick, invuln_tick;

#if defined(SG6)
#define C_SKY 4
#define C_SEA 2
#define C_SHIP 1
#define C_SUB 3
#define C_MARK 1
#define C_BOOM 3
#elif defined(MONO)
#define C_SKY 1
#define C_SEA 1
#define C_SHIP 0
#define C_SUB 0
#define C_MARK 0
#define C_BOOM 0
#else
#define C_SKY 1
#define C_SEA 2
#define C_SHIP 3
#define C_SUB 0
#define C_MARK 1
#define C_BOOM 3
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
static int iabs(int v) { return v < 0 ? -v : v; }

static void draw_sea(void)
{
    int i;
    fill_r(0, 16, 128, 32, C_SKY);
    fill_r(0, 48, 128, 128, C_SEA);
    /* ondas na superficie */
    for (i = 0; i < 8; i++)
        fill_r(4 + i * 16, 50, 8, 2, C_MARK);
    /* fundo do mar */
    fill_r(0, 172, 128, 4, C_SUB);
}
static void draw_ship_at(int x, unsigned char c,
                         unsigned char sea)
{
    fill_r(x - 12, 42, 24, 5, c);
    fill_r(x - 8, 47, 16, 3, c);
    fill_r(x - 3, 34, 7, 8, c);
    fill_r(x + 6, 30, 2, 12, c);
    fill_r(x - 12, 50, 24, 2, sea);
}
static void draw_sub_at(int x, int y, unsigned char c)
{
    int dir;
    dir = sub_vx > 0 ? 1 : -1;
    fill_r(x - 11, y, 22, 6, c);
    fill_r(x - 3, y - 5, 7, 5, c);
    if (dir > 0) fill_r(x - 15, y - 2, 4, 10, c);
    else fill_r(x + 11, y - 2, 4, 10, c);
}
static void erase_sub(void)
{ fill_r(psub_x - 16, psub_y - 6, 32, 14, C_SEA); }
static void draw_mark_at(int x, int y, unsigned char c)
{
    int i;
    for (i = 0; i < 8; i++)
        fill_r(i * 16 + 2, y, 8, 2, c);
    fill_r(x - 1, y - 4, 3, 10, c);
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " S", hits_no);
    pair(buf, "/", opt_subs);
    pair(buf, " V", lives_no);
    text_at(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "C", cart_no);
    pair(buf, " E", pings_no);
    pair(buf, " D", sonar_dist);
    text_at(
#ifdef SG6
        45
#else
        176
#endif
        , buf, C_ACC);
}
static void draw_field(void)
{
    clear_screen();
    draw_sea();
    draw_mark_at(aim_x, aim_y, C_MARK);
    draw_ship_at(aim_x, C_SHIP, C_SEA);
    if (ghost_tick > 0 && sub_alive)
        draw_sub_at(sub_x16 / 16, sub_y, C_SUB);
    paim_x = aim_x; paim_y = aim_y;
    psub_x = sub_x16 / 16; psub_y = sub_y;
}
static void msg_show(void)
{
    text_at(
#ifdef SG6
        4
#else
        16
#endif
        , msg_buf, C_ACC);
    /* text_at apaga a faixa: repoe ceu/navio */
    fill_r(0, 32, 128, 16, C_SKY);
    draw_ship_at(aim_x, C_SHIP, C_SEA);
}

static void spawn_sub(void)
{
    int sp;
    presented_no++;
    level_no = presented_no;
    sp = 6 + opt_speed * 4 + presented_no;
    if (rnd(2)) { sub_x16 = 16 * 16; sub_vx = sp; }
    else { sub_x16 = 112 * 16; sub_vx = -sp; }
    sub_y = 72 + rnd(84);
    sub_alive = 1; alive_no = 1;
    pings_no = 12; sonar_dist = 99;
    ping_tick = 30; ghost_tick = 0;
    torp_on = 0; torp_cool = 200;
    sub_px = sub_x16 / 16; sub_py = sub_y;
    psub_x = sub_px; psub_y = sub_y;
    set_msg("SUB A VISTA");
    msg_show();
    draw_hud();
}
static void setup_game(void)
{
    games++;
    seconds_no = 0; total_pts = 0;
    hits_no = 0; shots_no = 0; miss_no = 0;
    presented_no = 0; alive_no = 0;
    level_no = 1; lives_no = 3;
    aim_x = 64; aim_y = 110;
    paim_x = aim_x; paim_y = aim_y;
    sub_alive = 0; charge_on = 0; torp_on = 0;
    cool_tick = 0; boom_tick = 0; invuln_tick = 0;
    fire_prev = 0; msg_tick = 0; ghost_tick = 0;
    end_reason = 0; last_result = 0;
    game_state = 2;
    sync_score();
    draw_field();
    spawn_sub();
    cart_no = opt_subs * 6;
    draw_hud();
    phase_no = 4;
}
static void finish_game(void)
{
    char buf[24];
    int win;
    game_state = 5;
    end_reason = 1;
    win = hits_no >= opt_subs ? 1 : 0;
    if (win) total_pts += cart_no * 5 + lives_no * 50;
    sync_score();
    clear_screen();
    panel_line(1, "FIM DE JOGO", C_ACC);
    if (win) panel_line(3, "MAR LIMPO", C_TXT);
    else panel_line(3, "NAVIO PERDIDO", C_TXT);
    buf[0] = 0; pair(buf, "PONTOS ", total_pts);
    panel_line(5, buf, C_TXT);
    buf[0] = 0; pair(buf, "AFUNDADOS ", hits_no);
    panel_line(6, buf, C_TXT);
    buf[0] = 0; pair(buf, "CARGAS ", shots_no);
    pair(buf, " SEG ", seconds_no);
    panel_line(7, buf, C_ACC);
    panel_line(9, "ENTER TITULO", C_TXT);
    if (win) sfx_fanfare(); else sfx_boom();
}
static void explode_charge(void)
{
    int dx, dy, pts;
    boom_tick = 18; boom_x = charge_x; boom_y = charge_y;
    fill_r(boom_x - 10, boom_y - 8, 20, 16, C_BOOM);
    fill_r(boom_x - 5, boom_y - 12, 10, 24, C_BOOM);
    sfx_boom();
    last_result = 0;
    if (sub_alive) {
        dx = iabs(charge_x - sub_x16 / 16);
        dy = iabs(charge_y - sub_y);
        if (dx <= 16 && dy <= 12) {
            pts = 200 + pings_no * 10;
            last_result = pts;
            total_pts += pts;
            hits_no++;
            sub_alive = 0; alive_no = 0;
            ghost_tick = 0;
            set_msg("AFUNDOU");
            sfx_ok();
        } else if (dx <= 30 && dy <= 22) {
            set_msg("PERTO");
            sfx_flag();
        } else {
            set_msg("LONGE");
            miss_no++;
        }
    }
    sync_score();
    msg_show();
    draw_hud();
}
static void drop_charge(void)
{
    if (charge_on || cart_no <= 0) return;
    shots_no++;
    cart_no--;
    charge_on = 1;
    charge_x = aim_x; charge_y = 52;
    pcharge_y = charge_y;
    cool_tick = 20;
    sfx_flag();
    draw_hud();
}
static void ping(void)
{
    int dx, dy;
    if (!sub_alive || pings_no <= 0) return;
    pings_no--;
    dx = iabs(aim_x - sub_x16 / 16);
    dy = iabs(aim_y - sub_y);
    sonar_dist = dx + dy;
    if (sonar_dist > 99) sonar_dist = 99;
    ghost_tick = 28;
    psub_x = sub_x16 / 16; psub_y = sub_y;
    draw_sub_at(psub_x, psub_y, C_SUB);
    /* eco mais agudo quando perto */
    ay_tone(0, 80 + sonar_dist * 3, 9);
    sfx_left = 5;
    draw_hud();
}
static void ship_hit(void)
{
    lives_no--;
    torp_on = 0;
    invuln_tick = 120;
    fill_r(aim_x - 14, 28, 28, 24, C_BOOM);
    sfx_boom();
    set_msg("TORPEDO ACERTOU");
    msg_show();
    draw_hud();
    if (lives_no <= 0) finish_game();
}

static void play_frame(int input)
{
    int x;
    if (phase_no == 4) {
        if (!(input & MOVE_FIRE)) phase_no = 0;
        return;
    }
    /* navio e marca de profundidade */
    if (input & MOVE_LEFT) aim_x -= 2;
    if (input & MOVE_RIGHT) aim_x += 2;
    if (input & MOVE_UP) aim_y -= 2;
    if (input & MOVE_DOWN) aim_y += 2;
    if (aim_x < 14) aim_x = 14;
    if (aim_x > 114) aim_x = 114;
    if (aim_y < 60) aim_y = 60;
    if (aim_y > 164) aim_y = 164;
    if (aim_x != paim_x || aim_y != paim_y) {
        draw_mark_at(paim_x, paim_y, C_SEA);
        if (aim_x != paim_x) {
            draw_ship_at(paim_x, C_SKY, C_SEA);
            draw_ship_at(aim_x, C_SHIP, C_SEA);
        }
        draw_mark_at(aim_x, aim_y, C_MARK);
        paim_x = aim_x; paim_y = aim_y;
    }
    /* submarino oculto navega */
    if (sub_alive) {
        if (ghost_tick > 0) erase_sub();
        sub_x16 += sub_vx;
        x = sub_x16 / 16;
        if (x < 18) { sub_x16 = 18 * 16; sub_vx = -sub_vx; }
        if (x > 110) { sub_x16 = 110 * 16; sub_vx = -sub_vx; }
        if ((frame_no & 63) == 0) {
            sub_y += rnd(3) - 1;
            if (sub_y < 64) sub_y = 64;
            if (sub_y > 160) sub_y = 160;
        }
        sub_px = sub_x16 / 16; sub_py = sub_y;
        if (ghost_tick > 0) {
            ghost_tick--;
            psub_x = sub_px; psub_y = sub_y;
            if (ghost_tick > 0)
                draw_sub_at(psub_x, psub_y, C_SUB);
        }
        /* sonar periodico */
        if (ping_tick > 0) ping_tick--;
        else { ping(); ping_tick = 95; }
        /* contra-ataque com torpedo */
        if (torp_cool > 0) torp_cool--;
        if (!torp_on && torp_cool == 0
            && iabs(sub_px - aim_x) < 26
            && invuln_tick == 0) {
            torp_on = 1;
            torp_x = sub_px; torp_y = sub_y - 8;
            ptorp_y = torp_y;
            torp_cool = 260 - opt_speed * 50;
            set_msg("TORPEDO");
            msg_show();
        }
    }
    /* torpedo sobe */
    if (torp_on) {
        fill_r(torp_x - 2, ptorp_y, 4, 8, C_SEA);
        torp_y -= 2;
        ptorp_y = torp_y;
        fill_r(torp_x - 1, torp_y, 3, 8, C_BOOM);
        if (torp_y <= 50) {
            fill_r(torp_x - 2, torp_y, 4, 8, C_SEA);
            torp_on = 0;
            if (iabs(torp_x - aim_x) <= 13
                && invuln_tick == 0)
                ship_hit();
            else {
                draw_ship_at(aim_x, C_SHIP, C_SEA);
                set_msg("ERROU");
                msg_show();
            }
        }
    }
    /* carga afunda ate a marca */
    if (charge_on) {
        fill_r(charge_x - 3, pcharge_y, 6, 6, C_SEA);
        draw_mark_at(aim_x, aim_y, C_MARK);
        charge_y += 3;
        if (charge_y >= aim_y) {
            charge_y = aim_y;
            charge_on = 0;
            explode_charge();
        } else {
            pcharge_y = charge_y;
            fill_r(charge_x - 2, charge_y, 5, 6, C_BOOM);
        }
    }
    if (boom_tick > 0) {
        boom_tick--;
        if (boom_tick == 0) {
            fill_r(boom_x - 10, boom_y - 12, 20, 24, C_SEA);
            draw_mark_at(aim_x, aim_y, C_MARK);
            if (hits_no >= opt_subs) { finish_game(); return; }
            if (!sub_alive && presented_no < opt_subs)
                spawn_sub();
            else if (cart_no <= 0 && !charge_on)
                finish_game();
        }
    }
    if (cool_tick > 0) cool_tick--;
    if (invuln_tick > 0) {
        invuln_tick--;
        if (invuln_tick == 0)
            draw_ship_at(aim_x, C_SHIP, C_SEA);
    }
    if (input & MOVE_FIRE) {
        if (!fire_prev && cool_tick == 0)
            drop_charge();
        fire_prev = 1;
    } else
        fire_prev = 0;
    if (msg_tick > 0) {
        msg_tick--;
        if (msg_tick == 0) {
            text_at(
#ifdef SG6
                4
#else
                16
#endif
                , "", C_ACC);
            fill_r(0, 16, 128, 32, C_SKY);
            draw_ship_at(aim_x, C_SHIP, C_SEA);
        }
    }
    if (cart_no <= 0 && !charge_on && boom_tick == 0
        && sub_alive)
        finish_game();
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
    buf[0] = 0; pair(buf, "A SUBS ", opt_subs);
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B VELOC ");
    scat(buf, speed_name());
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    clear_screen();
    panel_line(0, "SUBMARINE", C_ACC);
    panel_line(1, "CACA AO SUBMARINO", C_TXT);
    panel_line(2, "SONAR MOSTRA DIST", C_TXT);
    panel_line(3, "12 ECOS POR SUB", C_ACC);
    panel_line(4, "CUIDADO O TORPEDO", C_TXT);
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
    panel_line(2, "O P MOVE O NAVIO", C_TXT);
    panel_line(3, "A Z MARCA FUNDO", C_TXT);
    panel_line(4, "M SOLTA A CARGA", C_ACC);
    panel_line(5, "JOY MOVE E SOLTA", C_TXT);
    panel_line(6, "ECO REVELA O VULTO", C_TXT);
    panel_line(7, "3 VIDAS", C_TXT);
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
    round_no = 14001;
    games = 0; hi_score = 0; frame_no = 0;
    opt_subs = 5; opt_speed = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    aim_x = 64; aim_y = 110;
    paim_x = aim_x; paim_y = aim_y;
    presented_no = 0; hits_no = 0;
    shots_no = 0; miss_no = 0;
    alive_no = 0; cart_no = 30;
    sub_px = 0; sub_py = 0;
    lives_no = 3; pings_no = 12;
    sonar_dist = 99;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("SUBMARINE");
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
                if (opt_subs == 3) opt_subs = 5;
                else if (opt_subs == 5)
                    opt_subs = 7;
                else opt_subs = 3;
                draw_title_status();
            } else if (ev_char == 'B') {
                opt_speed++;
                if (opt_speed > 2) opt_speed = 0;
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
