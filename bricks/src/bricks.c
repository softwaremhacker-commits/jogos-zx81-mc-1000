/* BRICKS ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Neskowinmen Apprentice Rat
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas, sem
 * jogo ZX81 localizado com
 * esse titulo. Substituto:
 * Bricks, type-in para ZX81
 * 16K, secao Open Forum,
 * revista Popular Computing
 * Weekly vol. 1 n. 23, 23 de
 * setembro de 1982, primeira
 * pagina do Open Forum.
 * Corpo da edicao conferido:
 * o cabecalho diz "on ZX81",
 * 84 tijolos na base da tela
 * removidos a bomba por uma
 * nave que vai e volta pelo
 * topo, velocidade da nave
 * escolhida pelo jogador,
 * fileiras avancando para o
 * topo conforme os tijolos
 * diminuem e missao de
 * destruir todos antes de
 * chegarem ao topo; e ZX81,
 * nao Spectrum nem ZX80
 * (Rocket Blaster, da edicao
 * de 17/06/1982, e VIC-20).
 * Titulo, slug e variantes
 * livres nos 3 catalogos,
 * repo e todas as sequencias;
 * 23 Bricks, Brick Catcher,
 * Brick Buster e Brick-Stop
 * sao outros jogos. Pasta
 * reservada cogitado-
 * neskowinmen-apprentice-rat/
 * renomeada para bricks/ logo
 * ao decidir o substituto.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada do
 * titulo/descricao publica,
 * adaptacoes declaradas:
 * parede 14x6 = 84 tijolos,
 * nave comandada O/P/A/Z ou
 * joystick 1 (no original ela
 * vai e volta sozinha e o
 * jogador escolhe a
 * velocidade, que vira o
 * nivel A), M/fogo solta a
 * bomba, uma por vez; tijolo
 * vale 10, limpar a coluna
 * +20; bomba no chao custa 1
 * das 3 vidas; parede sobe um
 * degrau a cada 14 tijolos;
 * cota 42/84 tijolos (B),
 * metade da cota vida extra,
 * bonus 300 da cota e 100/
 * vida. Q inerte no teclado
 * (baixo do joystick 1).
 * ESPACO pausa (ENTER/R/T),
 * H ajuda. Quem comeca
 * escolhe controle, sem
 * misturar. pt-BR sem
 * acentos. Credito:
 * Preparado por Marcelo
 * Coelho Silva.
 * Sequencia 581, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6,
 * RG6 -DMONO preto/branco,
 * SG6 -DSG6 placar blocos.
 * BSS<$4000.
 */
#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_FIELD   4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     0
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    3
#define C_PACK    2
#define C_SKIN    1
#define C_BEAM    2
#define C_TRAP    3
#define C_WIN     0
#define C_BORDER  2
#define C_PAREDE    0
#define C_FRIGHT  3
#define C_DIRTY   2
#define C_PIGEON   2
#define C_MAN  1
#define C_GOLD    1
#define C_FRAME  1
#define C_SQUEEGEE  0
#elif defined(MONO)
#define C_BG      1
#define C_FIELD   0
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     0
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
#define C_DIRTY   0
#define C_PIGEON   0
#define C_MAN  0
#define C_GOLD    0
#define C_FRAME  0
#define C_SQUEEGEE  0
#else
/* CG6: ceu azul, textos
 * amarelos, destaque
 * vermelho */
#define C_BG      2
#define C_FIELD   0
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     1
#define C_EYE     2
#define C_SUIT    0
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    1
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  1
#define C_PAREDE    0
#define C_FRIGHT  3
#define C_DIRTY   3
#define C_PIGEON   3
#define C_MAN  3
#define C_GOLD    1
#define C_FRAME  1
#define C_SQUEEGEE  0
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

static const unsigned int font[50] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38, 0x72C2, 0x2F9F, 0x1491, 0x4494, 0x1511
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
    if (ch == '$') return font[46];
    if (ch == '(') return font[47];
    if (ch == ')') return font[48];
    if (ch == '<') return font[49];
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
                        rect_raw(x + col * scale,
                                 y + r * scale,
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
/* letras de bloco 3x3 (placar/muro SG6) */
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        unsigned int g = glyph_for(*s);
        if (*s == '=') {
            sg_plot_el(x, y + 1, c);
            sg_plot_el(x + 1, y + 1, c);
            sg_plot_el(x + 2, y + 1, c);
            x += 4;
            continue;
        }
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 6)) & 7) & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

/* linha de texto: apaga a faixa e escreve centrado.
 * row 0..11 nas telas de muro; no jogo, pos e o y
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
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-cai=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas extras:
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


static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        /* joystick 1 na linha Y1: I sobe, Q cai,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O/P esquerda/
         * direita, A/Z sobe/desce,
         * M atira.
         * Q nao e usado
         * no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;
        if (y1 & 0x01) input |= MOVE_UP;
        if (scan_line(0xFB) & 0x08) input |= MOVE_DOWN;
        if (scan_line(0xDF) & 0x02) {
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

/* som sem bloquear o jogo */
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


/* ---------------- o jogo ---------------- */
int game_state;

unsigned int score, hi_score;
int round_no, games, frame_no;
int phase_no, last_result;
int opt_speed, opt_lives;
int seconds_no, total_pts;
int cursor_x, cursor_y, pcursor_x, pcursor_y;
int lives_no, done_no, matches_no;
int peeks_no, turns_no, nsym_no;
int time_left, view_left, hud_dirty;
int fire_prev, move_cool;
int sel_x, sel_y;
static int act_cool;
unsigned char pat[16];
unsigned char inv_on[6];
unsigned char inv_x[6];
unsigned char inv_y[6];
unsigned char stun_no[6];
static char msg_buf[24];
static unsigned int rng_state;
static int msg_tick;
static void pair(char *buf, const char *rotulo, int v)
{
    char num[10];
    scat(buf, rotulo);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{ scopy(msg_buf, s); msg_tick = 150; hud_dirty = 1; }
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
int bingo_card[40];
unsigned char bingo_mark[40];
int call_list[40];
int call_idx, called_no;
int remain_no[4];
static void present_call(void);
static void round_won(void);
static void round_lost_cpu(void);
static void end_round_pending(int code);
unsigned char grid[200];
unsigned char target[126];
unsigned char painted[126];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int px, py;
static int gx, gy, ex;
static int hp_no, spells_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_x, spar_timer;
int base_no, faixa_no;
int quest_kind, quest_arg, quest_ans;
int var_a, var_b, var_k, var_k2;
int var_c;
int correct_no, kind_offset;
int card_val[4];
char prog[4][24];
char card_str[4][8];
char correct_str[8];
static char hud_old[3][24];
static int hud_force;
static int grid_dirty;
int rect_x, rect_y;
int rect_w, rect_h;
static int target_j;
static int target_k;
static int quest_no;
static int table_dirty;
static int cards_dirty;
static int hud_same(const char *a, const char *b)
{
    int i;
    for (i = 0; i < 24; i++) {
        if (a[i] != b[i]) return 0;
        if (a[i] == 0) return 1;
    }
    return 1;
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " V", lives_no);
    if (hud_force || !hud_same(buf, hud_old[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_old[2])) {
#ifdef SG6
        text_at(40, msg_buf, C_TXT);
#else
        panel_line(10, msg_buf, C_TXT);
#endif
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void fmt_dec(char *buf, int v)
{
    if (v < 0) {
        buf[0] = '-';
        num_to_str(buf + 1, -v);
    } else
        num_to_str(buf, v);
}

/* Bricks: nave e bomba.
 * rocket_x/cross_y = nave
 * ball_x/ball_y = bomba
 * matches_no = tijolos fora
 * nsym_no = cota 42/84
 * done_no = bombas resolvidas
 * ore_price = bombas no chao
 * weight_no = bombas soltas
 * hung_no = colunas limpas
 * year_no = ticks de bomba
 * timer_no = tijolos na parede
 * base_y = degraus de subida
 * grid[0]=bomba x grid[1]=caindo
 * grid[3]=coluna da nave
 * grid[4]=bomba y
 * grid[10]=tijolos+1
 * grid[11]=tijolos na parede
 * grid[20]=14 grid[21]=cota
 * grid[22]=6
 * grid[30..43]=altura coluna
 * target[84]=tijolo vivo
 * card_val[0..3]=parede/bomba y/
 * tijolos/perdidas */
static int timer_no, altitude_no;
static int rocket_x, rocket_px;
static int cross_y, cross_py;
static int ball_x, ball_y, ball_dx, ball_dy;
static int ball_px, ball_py;
static int base_y, flap_no;
static int extra_given;
static int pending_code, tick_timer;
static int count_period(void)
{
    if (opt_speed == 0) return 3;
    if (opt_speed == 2) return 1;
    return 2;
}
static int ball_sx(int bx)
{
#ifdef SG6
    return 3 + bx * 56 / 100;
#else
    return 6 + bx * 112 / 100;
#endif
}
static int ball_sy(int by)
{
#ifdef SG6
    return 35 - by * 27 / 100;
#else
    return 146 - by * 112 / 100;
#endif
}

static int rise_steps(void)
{
    int r;
    r = matches_no / 14;
    if (r > 5) r = 5;
    return r;
}
static int col_of_x(int bx)
{
    int c;
    c = bx * 14 / 100;
    if (c < 0) c = 0;
    if (c > 13) c = 13;
    return c;
}
static void draw_brick(int col, int row, int on)
{
    int x, y;
    unsigned char c;
#ifdef SG6
    x = 4 + col * 4;
    y = 26 + row - rise_steps();
    /* SG6: cor e por celula, parede
     * de uma cor so para nao misturar */
    c = on ? 3 : C_BG;
    rect_el(x, y, 3, 1, c);
#else
    x = 8 + col * 8;
    y = 118 + row * 6 - rise_steps() * 6;
#ifdef MONO
    c = on ? 0 : C_BG;
#else
    if (!on) c = C_BG;
    else if (row & 1) c = 1;
    else c = 3;
#endif
    rect(x, y, 7, 5, c);
#endif
}
static void draw_wall(void)
{
    int col, row, idx;
    idx = 0;
    for (row = 0; row < 6; row++) {
        for (col = 0; col < 14; col++) {
            if (target[idx])
                draw_brick(col, row, 1);
            idx++;
        }
    }
}
static void erase_wall_area(void)
{
#ifdef SG6
    rect_el(3, 21, 58, 13, C_BG);
#else
    rect(6, 86, 116, 70, C_BG);
#endif
}
static void draw_craft_at(int bx, int by, int on)
{
    int x, y;
    unsigned char c, w;
    x = ball_sx(bx); y = ball_sy(by);
#ifdef SG6
    c = on ? 1 : C_BG;
    w = on ? 3 : C_BG;
    rect_el(x - 3, y, 7, 1, c);
    rect_el(x - 1, y - 1, 3, 1, w);
    rect_el(x - 2, y + 1, 1, 1, w);
    rect_el(x + 2, y + 1, 1, 1, w);
#else
#ifdef MONO
    c = on ? 0 : C_BG;
    w = c;
#else
    c = on ? 3 : C_BG;
    w = on ? 1 : C_BG;
#endif
    rect(x - 7, y, 15, 4, c);
    rect(x - 3, y - 4, 7, 4, w);
    rect(x - 6, y + 4, 3, 3, w);
    rect(x + 4, y + 4, 3, 3, w);
#endif
}

static void draw_bomb_at(int cx, int cy, int on)
{
    int x, y;
    unsigned char c;
    x = ball_sx(cx); y = ball_sy(cy);
#ifdef SG6
    c = on ? 3 : C_BG;
    rect_el(x, y - 1, 1, 2, c);
#else
#ifdef MONO
    c = on ? 0 : C_BG;
#else
    c = on ? 1 : C_BG;
#endif
    rect(x - 1, y - 3, 3, 6, c);
    rect(x, y - 5, 1, 2, c);
#endif
}

static void draw_arena(void)
{
#ifdef SG6
    rect_el(1, 5, 62, 1, 2);
    rect_el(1, 5, 1, 33, 2);
    rect_el(62, 5, 1, 33, 2);
    rect_el(0, 38, 64, 1, 0);
    rect_el(0, 34, 3, 4, 0);
    rect_el(61, 34, 3, 4, 0);
    rect_el(10, 9, 8, 1, 1);
    rect_el(46, 12, 8, 1, 1);
#else
    rect(2, 26, 124, 3, C_TXT);
    rect(2, 26, 3, 130, C_TXT);
    rect(123, 26, 3, 130, C_TXT);
    rect(0, 156, 128, 3, C_FIELD);
    rect(0, 144, 4, 12, C_FIELD);
    rect(124, 144, 4, 12, C_FIELD);
    rect(20, 40, 18, 4, C_TXT);
    rect(90, 52, 18, 4, C_TXT);
#endif
}
static void draw_bar(void)
{
    int w;
#ifdef SG6
    rect_el(2, 4, 60, 1, C_BG);
    w = matches_no * 60 / nsym_no;
    if (w > 0) rect_el(2, 4, w, 1, 0);
#else
    rect(4, 20, 120, 4, C_BG);
    w = matches_no * 120 / nsym_no;
    if (w > 0) rect(4, 20, w, 4, C_FIELD);
#endif
}

static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, "TIJOLOS ");
    pair(buf, "", matches_no);
    pair(buf, "/", nsym_no);
    scopy(prog[0], buf);
    buf[0] = 0;
    if (phase_no == 1) {
        scat(buf, "BOMBA CAINDO");
    } else {
        scat(buf, "PAREDE ");
        pair(buf, "", timer_no);
        pair(buf, " SOBE ", rise_steps());
    }
    if (hud_same(buf, prog[1]))
        return;
#ifdef SG6
    text_at(44, buf, C_TXT);
#else
    panel_line(11, buf, C_TXT);
#endif
    scopy(prog[1], buf);
}

static void draw_field(void)
{
    clear_screen();
    hud_force = 1;
    prog[1][0] = 0;
    draw_arena();
    draw_bar();
    draw_wall();
    rocket_px = rocket_x;
    cross_py = cross_y;
    ball_px = ball_x; ball_py = ball_y;
    draw_craft_at(rocket_x, cross_y, 1);
    if (phase_no == 1)
        draw_bomb_at(ball_x, ball_y, 1);
    draw_info_lines();
    draw_hud();
}

static void sync_pat(void)
{
    altitude_no = ball_y;
    pat[0] = (unsigned char)phase_no;
    pat[1] = (unsigned char)ball_x;
    pat[2] = (unsigned char)extra_given;
    pat[3] = (unsigned char)(timer_no / 10);
    pat[5] = (unsigned char)(matches_no >= nsym_no);
    pat[6] = (unsigned char)ball_y;
    pat[7] = (unsigned char)timer_no;
    pat[8] = (unsigned char)(nsym_no - matches_no);
    pat[9] = (unsigned char)count_period();
    pat[10] = (unsigned char)(phase_no == 1);
    pat[11] = (unsigned char)done_no;
    pat[12] = (unsigned char)matches_no;
    pat[13] = (unsigned char)rocket_x;
    pat[14] = (unsigned char)(nsym_no - matches_no);
    grid[0] = (unsigned char)ball_x;
    grid[1] = (unsigned char)(phase_no == 1);
    grid[3] = (unsigned char)col_of_x(rocket_x);
    grid[4] = (unsigned char)ball_y;
    grid[10] = (unsigned char)(matches_no + 1);
    grid[11] = (unsigned char)timer_no;
    grid[20] = 14;
    grid[21] = (unsigned char)nsym_no;
    grid[22] = 6;
    card_val[0] = timer_no;
    card_val[1] = ball_y;
    card_val[2] = matches_no;
    card_val[3] = ore_price;
    quest_kind = matches_no + 1;
    quest_arg = count_period();
    correct_no = matches_no + 1;
    var_b = 14;
    var_c = nsym_no;
    var_k = matches_no + 1;
    var_k2 = nsym_no;
    sel_no = col_of_x(rocket_x);
    cursor_x = rocket_x;
    cursor_y = cross_y;
    fmt_dec(card_str[0], timer_no);
    fmt_dec(card_str[1], ball_y);
    fmt_dec(card_str[2], matches_no);
    fmt_dec(card_str[3], ore_price);
}
static void finish_game(int won)
{
    char buf[24];
    last_result = won;
    game_state = 5;
    clear_screen();
    panel_line(1, won ? "COTA CUMPRIDA" : "FIM DE JOGO",
               C_ACC);
    panel_line(3, won ? "PAREDE NO CHAO" : "PAREDE VENCEU",
               C_TXT);
    panel_line(4, won ? "84 TIJOLOS!" : "SEM BOMBAS",
               C_TXT);
    buf[0] = 0;
    scat(buf, "PONTOS ");
    pair(buf, "", total_pts);
    panel_line(6, buf, C_ACC);
    buf[0] = 0;
    scat(buf, "TIJOLOS ");
    pair(buf, "", matches_no);
    pair(buf, "/", nsym_no);
    panel_line(7, buf, C_TXT);
    panel_line(9, "ENTER TITULO", C_ACC);
    hud_force = 1;
}
static void end_round_pending(int code)
{
    pending_code = code;
    phase_no = 2;
    view_left = 45;
    sync_pat();
    hud_dirty = 1;
}

static void setup_round(void)
{
    int i;
    timer_no = 84;
    rocket_x = 50;
    rocket_px = 50;
    cross_y = 84;
    cross_py = 84;
    tick_timer = 0;
    flap_no = 0;
    base_y = 0;
    ball_x = 50;
    ball_y = 80;
    ball_dx = 0;
    ball_dy = 0;
    for (i = 0; i < 84; i++)
        target[i] = 1;
    for (i = 0; i < 14; i++)
        grid[30 + i] = 6;
    phase_no = 0;
    fire_prev = 1;
    set_msg("M SOLTA A BOMBA");
    sync_pat();
}
static void setup_game(void)
{
    games++;
    total_pts = 0;
    matches_no = 0;
    done_no = 0;
    ore_price = 0;
    weight_no = 0;
    hung_no = 0;
    year_no = 0;
    lives_no = 3;
    nsym_no = opt_lives ? 42 : 84;
    extra_given = 0;
    pending_code = 0;
    game_state = 2;
    setup_round();
    draw_field();
    sync_score();
}
static void apply_pending(void)
{
    int p;
    p = pending_code;
    pending_code = 0;
    if (p == 1) {
        total_pts += 300 + lives_no * 100;
        sync_score();
        finish_game(1);
    } else if (p == 2) {
        finish_game(0);
    } else {
        setup_round();
        draw_field();
    }
}

static void lose_bomb(void)
{
    lives_no--;
    ore_price++;
    done_no++;
    phase_no = 0;
    pat[15] = 8;
    sfx_boom();
    set_msg("BOMBA NO CHAO!");
    sync_pat();
    draw_info_lines();
    hud_dirty = 1;
    if (lives_no <= 0)
        end_round_pending(2);
}

static void hit_brick(int col)
{
    int h, row, pts, old_rise;
    h = grid[30 + col];
    row = 6 - h;
    old_rise = rise_steps();
    target[row * 14 + col] = 0;
    grid[30 + col] = (unsigned char)(h - 1);
    done_no++;
    matches_no++;
    timer_no = 84 - matches_no;
    pts = 10;
    if (h == 1) {
        hung_no++;
        pts += 20;
    }
    total_pts += pts;
    phase_no = 0;
    pat[15] = 1;
    set_msg(h == 1 ? "COLUNA LIMPA +20" : "TIJOLO FORA!");
    sfx_fanfare();
    if (!extra_given && matches_no * 2 >= nsym_no) {
        extra_given = 1;
        lives_no++;
        set_msg("METADE! VIDA +1");
    }
    if (rise_steps() != old_rise) {
        base_y = rise_steps();
        erase_wall_area();
        draw_wall();
        set_msg("PAREDE SUBIU!");
    } else {
        draw_brick(col, row, 0);
    }
    sync_score();
    sync_pat();
    draw_bar();
    draw_info_lines();
    hud_dirty = 1;
    if (matches_no >= nsym_no)
        end_round_pending(1);
}

static void drop_bomb(void)
{
    phase_no = 1;
    ball_x = rocket_x;
    ball_y = cross_y - 5;
    weight_no++;
    tick_timer = 0;
    sfx_ok();
    set_msg("BOMBA SOLTA!");
    draw_bomb_at(ball_x, ball_y, 1);
    sync_pat();
    draw_info_lines();
    hud_dirty = 1;
}

static void move_craft(int input)
{
    int dx, dy, step;
    dx = 0; dy = 0;
    step = 4 - count_period();
    if (input & MOVE_LEFT) dx = -step;
    if (input & MOVE_RIGHT) dx = step;
    if (input & MOVE_UP) dy = 2;
    if (input & MOVE_DOWN) dy = -2;
    if (dx == 0 && dy == 0) return;
    draw_craft_at(rocket_x, cross_y, 0);
    rocket_x += dx;
    cross_y += dy;
    if (rocket_x < 3) rocket_x = 3;
    if (rocket_x > 97) rocket_x = 97;
    if (cross_y < 64) cross_y = 64;
    if (cross_y > 96) cross_y = 96;
    draw_craft_at(rocket_x, cross_y, 1);
#ifdef SG6
    rect_el(1, 5, 1, 33, 2);
    rect_el(62, 5, 1, 33, 2);
#else
    rect(2, 26, 3, 130, C_TXT);
    rect(123, 26, 3, 130, C_TXT);
#endif
    rocket_px = rocket_x;
    cross_py = cross_y;
}

static void bomb_tick(void)
{
    int col, h, surf;
    draw_bomb_at(ball_x, ball_y, 0);
    flap_no++;
    ball_y -= 3;
    col = col_of_x(ball_x);
    h = grid[30 + col];
    surf = (h - 1) * 5 + rise_steps() * 5;
    if (h > 0 && ball_y <= surf + 2) {
        hit_brick(col);
        draw_craft_at(rocket_x, cross_y, 1);
        return;
    }
    if (ball_y <= 2) {
        ball_y = 2;
        lose_bomb();
        draw_craft_at(rocket_x, cross_y, 1);
        return;
    }
    draw_bomb_at(ball_x, ball_y, 1);
    draw_craft_at(rocket_x, cross_y, 1);
    ball_px = ball_x; ball_py = ball_y;
    sync_pat();
    hud_dirty = 1;
}

static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else {
        move_craft(input);
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (fire && !fire_prev && phase_no == 0) {
            fire_prev = fire;
            drop_bomb();
        } else {
            fire_prev = fire;
        }
        if (phase_no == 1) {
            tick_timer++;
            if (tick_timer >= 1) {
                tick_timer = 0;
                year_no++;
                bomb_tick();
            }
        }
        sync_pat();
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    if (msg_tick > 0) msg_tick--;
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
    buf[0] = 0; scat(buf, "B COTA ");
    scat(buf, opt_lives ? "42" : "84");
    panel_line(7, buf, C_TXT);
}

static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "BRICKS", C_ACC);
    panel_line(1, "PCW 1982", C_TXT);
    panel_line(2, "OPEN FORUM", C_ACC);
    panel_line(3, "84 TIJOLOS", C_TXT);
    panel_line(4, "O/P/A/Z NAVE", C_ACC);
    panel_line(5, "M SOLTA BOMBA", C_TXT);
    draw_title_status();
    panel_line(8, "ENTER JOGA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
}

static void draw_help(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_line(1, "BRICKS", C_TXT);
    panel_line(2, "EX BOMBA NO TIJOLO", C_ACC);
    panel_line(3, "TIJOLO VALE 10", C_TXT);
    panel_line(4, "COLUNA LIMPA +20", C_ACC);
    panel_line(5, "PAREDE SOBE", C_TXT);
    panel_line(6, "CHAO PERDE VIDA", C_ACC);
    panel_line(7, "O/P/A/Z MOVE NAVE", C_TXT);
    panel_line(8, "M SOLTA BOMBA", C_ACC);
    panel_line(9, "UMA BOMBA POR VEZ", C_TXT);
    panel_line(10, "COTA 42 OU 84", C_ACC);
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
    round_no = 5811;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 50; cursor_y = 84;
    pcursor_x = 50; pcursor_y = 0;
    lives_no = 3; nsym_no = 42;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("VAMOS LA!");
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
            if (ev_char == 'R') {
                setup_game();
            } else if (ev_char == 'T') {
                draw_title(); game_state = 0;
            } else if (ev_char == '['
                       || ev_char == '\\') {
                game_state = 2;
                redraw_play();
            }
        } else if (game_state == 2) {
            if (ev_char == '\\') {
                game_state = 3;
                panel_line(4, "PAUSA", C_ACC);
                panel_line(5, "ENTER VOLTA", C_TXT);
                panel_line(6, "R RECOMECA", C_TXT);
                panel_line(7, "T TITULO", C_TXT);
            }
            if (game_state == 2) play_frame(input);
        }
        if (msg_tick > 0) msg_tick--;
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        if (hud_dirty && game_state == 2) draw_hud();
        frame_wait();
    }
    return 0;
}
