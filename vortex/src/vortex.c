/* VORTEX ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Lion and the Bulls
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e a
 * fabula de Esopo, sem jogo
 * ZX81 localizado com esse
 * titulo.
 * Substituto: Vortex, de Shaun
 * Beales, de Wisbech, Cambs,
 * type-in para o ZX81 de 1K em
 * Sinclair Programs, maio de
 * 1984, p. 25 (texto da
 * pagina: atrair o alien para
 * o vortice com a nave de
 * comando; as teclas de cursor
 * movem a nave e o alien a
 * segue automaticamente; se
 * chegar perto demais, gruda
 * na nave e a Terra e
 * destruida; para destruir o
 * alien, leva-lo pelo centro
 * do vortice).
 * Slug vortex livre no
 * catalogo, no repo e nas
 * sequencias (conferido antes
 * de fixar, com/sem hifen, e a
 * fonte revista+edicao+
 * pagina; Vortex Software, ja
 * citada em outros titulos, e
 * editora, nao este jogo).
 * A pasta reservada
 * the-lion-and-the-bulls/ foi
 * renomeada para vortex/ apos
 * confirmar que o destino nao
 * existia.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo/descricao
 * publica, adaptacoes
 * declaradas: espaco em grade
 * 16x8 com faixa do vortice
 * no topo e a Terra embaixo;
 * o centro do vortice muda de
 * lugar a cada alien; o alien
 * da um passo em direcao a
 * nave a cada intervalo e
 * grudar custa uma das 3
 * vidas; passar pelo centro
 * destroi o alien (100
 * pontos); energia de 100
 * cai a cada passo do alien
 * e sobe 10 por alien
 * destruido; M ou fogo solta
 * um pulso que afasta o alien
 * proximo (custa 5 de
 * energia); na metade da cota
 * o alien acelera. O/P/A/Z ou
 * joystick movem a nave (Q
 * inerte no teclado, e o
 * baixo do joystick 1).
 * Cota 6/10 aliens (B),
 * A nivel, ESPACO pausa
 * (R recomeca, T titulo),
 * H ajuda. Bonus de 100 por
 * vida e 2 por energia.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 232, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6
 * (espaco azul, nave amarela,
 * alien e vortice vermelhos),
 * RG6 -DMONO (preto sobre
 * branco), SG6 -DSG6 (placar
 * em blocos, EMU1000 nao
 * renderiza SG6).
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
#define C_FIELD   4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    3
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    4
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    1
#define C_FRIGHT  3
#elif defined(MONO)
#define C_BG      1
#define C_FIELD   1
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
#else
/* CG6: espaco azul, nave e
 * textos amarelos, alien e
 * vortice vermelhos */
#define C_BG      2
#define C_FIELD   2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    3
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    0
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    1
#define C_FRIGHT  3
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
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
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
        /* joystick 1 na linha Y1: I sobe, Q desce,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O esquerda, P direita, A sobe,
         * Z desce, M atira. Q nao e
         * usado no teclado: e o baixo do joystick */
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

/* som sem bloquear o jogo: o tom fica
 * ligado por alguns quadros e o laco
 * principal desliga (pulo e queda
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

/* ---------------- o jogo ---------------- */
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
unsigned char inv_on[6];
unsigned char inv_x[6];
unsigned char inv_y[6];
unsigned char stun_no[6];
static char msg_buf[20];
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
static void fillr(int x, int y, int w, int h,
                  unsigned char c)
{
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x, y, w, h, c);
#endif
}

#ifdef SG6
#define GX(i) ((i) * 4)
#define GY(j) (6 + (j) * 3)
#define GW 4
#define GH 3
#define MSG_Y 39
#else
#define GX(i) ((i) * 8)
#define GY(j) (32 + (j) * 12)
#define GW 8
#define GH 12
#define MSG_Y 164
#endif

/* pat[0]=aliens destruidos
 * pat[1]=nave saiu do centro
 * pat[2]=metade da cota
 *   (alien mais rapido)
 * pat[3]=cota (6/10)
 * pat[4]=baixo do joystick
 * pat[5]=ultimo pulso acertou
 * pat[6]=direcao olhada
 *   0 dir 1 esq 2 cima 3 baixo
 * pat[7]=energia inicial (100)
 * pat[8,9]=nave desenhada
 * pat[10]=nave na tela
 * pat[11]=aliens surgidos
 * pat[12]=vidas perdidas
 * pat[13]=quadros por passo
 *   do alien
 * pat[14]=faltam p a cota
 * pat[15]=ultimo evento
 *   1 destruido 2 pulso longe
 *   3 grudou 4 sem energia
 *   5 metade 6 pulso
 * sel_on=nave visivel,
 *   sel_x=destruidos,
 *   sel_y=perdas
 * inv[0]=nave (on/x/y)
 * inv[1]=alien (on/x/y)
 * inv[2]=centro do vortice
 * stun_no[0]=contador passo
 *   do alien
 * stun_no[1]=contador deriva
 * stun_no[2]=pulso na tela
 * stun_no[3]=recarga do pulso
 * grid 16x9: 0 espaco
 *   2 nebulosa 3 estrela
 *   (linhas 1..8)
 * matches=destruidos,
 * nsym=cota, peeks=pulsos,
 * turns=passos da nave
 * time_left=energia (100)
 * phase 0 prepare 1 jogo 2 fim */
unsigned char grid[144];
#ifdef MONO
#define C_SPACE  C_WIN
#define C_EARTH  C_TXT
#define C_GOLD   C_TXT
#define C_ROCK   C_TXT
#define C_BAND   C_TXT
#define C_LIFT   C_TXT
#define C_MAN    C_TXT
#define C_HELM   C_WIN
#define C_GHOSTD C_TXT
#elif defined(SG6)
#define C_SPACE  4
#define C_EARTH  C_ACC
#define C_GOLD   C_TXT
#define C_ROCK   C_TXT
#define C_BAND   C_ACC
#define C_LIFT   C_TXT
#define C_MAN    C_TXT
#define C_HELM   C_ACC
#define C_GHOSTD C_TXT
#else
#define C_SPACE  C_BG
#define C_EARTH  C_ACC
#define C_GOLD   C_TXT
#define C_ROCK   C_TXT
#define C_BAND   C_ACC
#define C_LIFT   C_TXT
#define C_MAN    C_TXT
#define C_HELM   C_ACC
#define C_GHOSTD C_TXT
#endif

static int cell_code(int cx, int cy)
{
    int v;
    v = grid[cy * 16 + cx];
    return v;
}
static void set_cell(int cx, int cy, int v)
{
    grid[cy * 16 + cx] = (unsigned char)v;
}
static int iabs(int v)
{
    if (v < 0) return -v;
    return v;
}
static void draw_cell(int cx, int cy)
{
    int x, y, code, vx, vy, dx, dy;
    x = GX(cx); y = GY(cy);
    code = cell_code(cx, cy);
    fillr(x, y, GW, GH, C_SPACE);
    if (code == 2) {
        /* nebulosa */
#ifdef SG6
        fillr(x, y + 1, 4, 1, C_GOLD);
        sg_plot_el(x + 1, y, C_GOLD);
#else
        fillr(x, y + 5, 8, 3, C_GOLD);
        fillr(x + 2, y + 3, 4, 2, C_GOLD);
#endif
    } else if (code == 3) {
        /* estrela */
#ifdef SG6
        sg_plot_el(x + 1, y + 1, C_GOLD);
#else
        fillr(x + 3, y + 4, 2, 2, C_GOLD);
        fillr(x + 2, y + 5, 4, 1, C_GOLD);
#endif
    }
    /* vortice: anel em volta do
     * centro e miolo escuro */
    vx = inv_x[2];
    vy = inv_y[2];
    dx = iabs(cx - vx);
    dy = iabs(cy - vy);
    if (inv_on[2] && dx <= 1 && dy <= 1) {
        if (dx == 0 && dy == 0) {
#ifdef SG6
            fillr(x, y, 4, 3, C_SPACE);
            sg_plot_el(x + 1, y + 1, C_EARTH);
            sg_plot_el(x + 2, y + 1, C_EARTH);
#else
            fillr(x, y, 8, 12, C_SPACE);
            fillr(x + 2, y + 4, 4, 4, C_EARTH);
            fillr(x + 3, y + 5, 2, 2, C_SPACE);
#endif
        } else {
#ifdef SG6
            fillr(x + 1, y + 1, 2, 1, C_EARTH);
#else
            fillr(x + 1, y + 4, 6, 4, C_EARTH);
            fillr(x + 3, y + 5, 2, 2, C_GOLD);
#endif
        }
    }
    if (inv_on[1] && inv_x[1] == cx
        && inv_y[1] == cy) {
        /* alien perseguidor */
#ifdef SG6
        fillr(x, y + 1, 4, 1, C_EARTH);
        sg_plot_el(x + 1, y, C_EARTH);
        sg_plot_el(x + 2, y, C_EARTH);
        sg_plot_el(x + 1, y + 2, C_GOLD);
        sg_plot_el(x + 2, y + 2, C_GOLD);
#else
        fillr(x, y + 5, 8, 3, C_EARTH);
        fillr(x + 3, y + 2, 2, 3, C_EARTH);
        fillr(x + 2, y + 8, 4, 2, C_GOLD);
        fillr(x + 3, y + 5, 2, 2, C_SPACE);
#endif
    }
    if (inv_on[0] && inv_x[0] == cx
        && inv_y[0] == cy) {
        /* nave de comando */
#ifdef SG6
        sg_plot_el(x + 1, y, C_GOLD);
        sg_plot_el(x + 2, y, C_GOLD);
        fillr(x, y + 1, 4, 1, C_GOLD);
        sg_plot_el(x + 1, y + 2, C_EARTH);
        sg_plot_el(x + 2, y + 2, C_EARTH);
#else
#ifdef MONO
        fillr(x + 1, y + 1, 6, 10, C_HELM);
#endif
        fillr(x + 3, y, 2, 5, C_GOLD);
        fillr(x, y + 4, 8, 2, C_GOLD);
        fillr(x + 2, y + 7, 4, 4, C_EARTH);
#endif
    }
}
static void draw_lane(int cy)
{
    int cx, x, y, px;
    y = GY(cy);
    if (cy == 0) {
        /* faixa do vortice: marca
         * na coluna do centro,
         * blip do alien e da nave */
        fillr(0, y, GX(16), GH, C_BAND);
        for (cx = 0; cx < 16; cx++) {
            x = GX(cx);
#ifdef SG6
            fillr(x + 1, y + 1, 2, 1, C_SPACE);
#else
            fillr(x + 2, y + 4, 4, 4, C_SPACE);
#endif
        }
        px = inv_x[2];
        x = GX(px);
#ifdef SG6
        fillr(x, y, 4, 3, C_GOLD);
#else
        fillr(x + 1, y + 2, 6, 8, C_GOLD);
#endif
        if (inv_on[1]) {
            px = inv_x[1];
            x = GX(px);
#ifdef SG6
            sg_plot_el(x + 1, y + 1, C_SPACE);
            sg_plot_el(x + 2, y + 1, C_SPACE);
#else
            fillr(x + 3, y + 4, 2, 4, C_SPACE);
#endif
        }
        x = GX(cursor_x);
#ifdef SG6
        sg_plot_el(x + 1, y + 2, C_SPACE);
        sg_plot_el(x + 2, y + 2, C_SPACE);
#else
        fillr(x + 3, y + 9, 2, 3, C_SPACE);
#endif
        return;
    }
    if (cy == 9) {
        /* a Terra, embaixo */
        fillr(0, y, GX(16), GH, C_EARTH);
        for (cx = 0; cx < 16; cx++) {
            x = GX(cx);
#ifdef SG6
            fillr(x + 1, y, 2, 1, C_GOLD);
#else
            fillr(x + 2, y + 2, 4, 4, C_GOLD);
#endif
        }
        return;
    }
    for (cx = 0; cx < 16; cx++)
        draw_cell(cx, cy);
}
static char hud_cache[3][20];
static int hud_force;
static int hud_same(const char *a, const char *b)
{
    int i;
    for (i = 0; i < 20; i++) {
        if (a[i] != b[i]) return 0;
        if (a[i] == 0) return 1;
    }
    return 1;
}
static void draw_hud(void)
{
    char buf[24];
    int v;
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    v = pat[14];
    pair(buf, " F", v);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        text_at(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "V", lives_no);
    pair(buf, " EN ", time_left);
    v = pat[11];
    pair(buf, " AL", v);
    if (hud_force || !hud_same(buf, hud_cache[1])) {
#ifdef SG6
        text_at(43, buf, C_TXT);
#else
        text_at(16, buf, C_TXT);
#endif
        scopy(hud_cache[1], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        text_at(MSG_Y, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void draw_field(void)
{
    int j;
    clear_screen();
    for (j = 0; j < 10; j++)
        draw_lane(j);
    pat[8] = (unsigned char)cursor_x;
    pat[9] = (unsigned char)cursor_y;
    hud_force = 1;
    draw_hud();
}
static void draw_arena(void)
{
    int j;
    for (j = 0; j < 10; j++)
        draw_lane(j);
    pat[8] = (unsigned char)cursor_x;
    pat[9] = (unsigned char)cursor_y;
}
static void finish_game(int won)
{
    last_result = won;
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "VOCE VENCEU!", C_ACC);
    else
        panel_line(1, "FIM DO JOGO", C_ACC);
    panel_line(3, "VORTEX", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "ALIENS ", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "PLACAR ", total_pts);
        panel_line(7, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(8, buf, C_ACC);
    }
    panel_line(9, "ENTER VOLTA", C_ACC);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static int alien_frames(void)
{
    int d;
    if (opt_speed == 0) d = 40;
    else if (opt_speed == 2) d = 22;
    else d = 30;
    if (pat[2]) d -= 6;
    return d;
}
static void scatter(int code, int count)
{
    int i, guard, x, y;
    for (i = 0; i < count; i++) {
        guard = 0;
        for (;;) {
            x = rnd(16);
            y = 1 + rnd(8);
            guard++;
            if (cell_code(x, y) == 0) break;
            if (guard > 200) break;
        }
        if (cell_code(x, y) == 0)
            set_cell(x, y, code);
    }
}
static void setup_screen(void)
{
    int cx, cy, vx, vy, ax, ay;
    for (cy = 0; cy < 9; cy++)
        for (cx = 0; cx < 16; cx++)
            set_cell(cx, cy, 0);
    scatter(2, 5);
    scatter(3, 11);
    pat[11]++;
    pat[13] = (unsigned char)alien_frames();
    pat[3] = (unsigned char)nsym_no;
    pat[14] = (unsigned char)(nsym_no - matches_no);
    if (pat[14] > 20) pat[14] = 0;
    vx = 6 + rnd(5);
    vy = 3 + rnd(4);
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)vx;
    inv_y[2] = (unsigned char)vy;
    cursor_x = 1; cursor_y = 4;
    pcursor_x = 1; pcursor_y = 4;
    inv_on[0] = 1; inv_x[0] = 1; inv_y[0] = 4;
    ax = 14;
    ay = 1 + rnd(8);
    if (ay == vy) ay = 1;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)ax;
    inv_y[1] = (unsigned char)ay;
    pat[10] = 1;
    sel_on = 1;
    stun_no[0] = 0;
    stun_no[1] = 0;
    stun_no[2] = 0;
    stun_no[3] = 0;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    for (i = 0; i < 6; i++) {
        inv_on[i] = 0; inv_x[i] = 0;
        inv_y[i] = 0; stun_no[i] = 0;
    }
    sel_on = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 6 : 10;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    lives_no = 3;
    total_pts = 0;
    time_left = 100;
    pat[7] = 100;
    setup_screen();
    done_no = 0;
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 30;
    sync_score();
    game_state = 2;
    draw_field();
    set_msg("PREPARE!");
}
static void win_round(void)
{
    matches_no++;
    sel_x = matches_no;
    done_no = matches_no;
    pat[0] = (unsigned char)matches_no;
    pat[14] = (unsigned char)(nsym_no - matches_no);
    if (pat[14] > 20) pat[14] = 0;
    pat[15] = 1;
    if (!pat[2] && matches_no * 2 >= nsym_no) {
        pat[2] = 1;
        pat[15] = 5;
    }
    time_left += 10;
    if (time_left > 100) time_left = 100;
    if (matches_no >= nsym_no) {
        total_pts += lives_no * 100;
        total_pts += time_left * 2;
    }
    sync_score();
    sfx_fanfare();
    last_result = 1;
    phase_no = 2;
    view_left = 45;
    if (matches_no >= nsym_no)
        set_msg("COTA CUMPRIDA!");
    else if (pat[15] == 5)
        set_msg("METADE ACELERA");
    else
        set_msg("DESTRUIDO!");
    hud_dirty = 1;
}
static void lose_round(const char *msg)
{
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    sfx_bad();
    last_result = 0;
    phase_no = 2;
    view_left = 45;
    set_msg(msg);
    hud_dirty = 1;
}
static void move_ship(int nx, int ny)
{
    int ox, oy;
    ox = cursor_x; oy = cursor_y;
    cursor_x = nx; cursor_y = ny;
    pcursor_x = ox; pcursor_y = oy;
    inv_x[0] = (unsigned char)nx;
    inv_y[0] = (unsigned char)ny;
    pat[8] = (unsigned char)nx;
    pat[9] = (unsigned char)ny;
    draw_cell(ox, oy);
    draw_cell(nx, ny);
    draw_lane(0);
    turns_no++;
}
static void try_move(int dx, int dy, int dir)
{
    int nx, ny;
    pat[6] = (unsigned char)dir;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    if (nx < 0 || nx > 15 || ny < 1 || ny > 8) {
        move_cool = 3;
        return;
    }
    move_cool = 3;
    if (nx != 1) pat[1] = 1;
    if (ny != 4) pat[1] = 1;
    move_ship(nx, ny);
    hud_dirty = 1;
}
static void pulse(void)
{
    int ax, ay, dx, dy, nx, ny, dist;
    if (stun_no[3] > 0) return;
    if (phase_no != 1) return;
    stun_no[3] = 20;
    peeks_no++;
    pat[15] = 6;
    ax = inv_x[1];
    ay = inv_y[1];
    dx = ax - cursor_x;
    dy = ay - cursor_y;
    dist = iabs(dx);
    dist += iabs(dy);
    if (dist > 4) {
        pat[5] = 0;
        pat[15] = 2;
        sfx_bad();
        set_msg("PULSO LONGE!");
        hud_dirty = 1;
        return;
    }
    pat[5] = 1;
    time_left -= 5;
    if (time_left < 0) time_left = 0;
    nx = ax;
    ny = ay;
    if (iabs(dx) >= iabs(dy)) {
        if (dx > 0) nx = ax + 2;
        else if (dx < 0) nx = ax - 2;
        else ny = ay + 2;
    } else {
        if (dy > 0) ny = ay + 2;
        else ny = ay - 2;
    }
    if (nx < 0) nx = 0;
    if (nx > 15) nx = 15;
    if (ny < 1) ny = 1;
    if (ny > 8) ny = 8;
    inv_x[1] = (unsigned char)nx;
    inv_y[1] = (unsigned char)ny;
    draw_cell(ax, ay);
    draw_cell(nx, ny);
    draw_lane(0);
    sfx_ok();
    set_msg("PULSO! AFASTOU");
    hud_dirty = 1;
}
static void alien_step(void)
{
    int ax, ay, nx, ny, dx, dy, vx, vy;
    ax = inv_x[1];
    ay = inv_y[1];
    vx = inv_x[2];
    vy = inv_y[2];
    dx = cursor_x - ax;
    dy = cursor_y - ay;
    nx = ax;
    ny = ay;
    if (iabs(dx) >= iabs(dy)) {
        if (dx > 0) nx = ax + 1;
        else if (dx < 0) nx = ax - 1;
        else if (dy > 0) ny = ay + 1;
        else if (dy < 0) ny = ay - 1;
    } else {
        if (dy > 0) ny = ay + 1;
        else ny = ay - 1;
    }
    time_left--;
    if (nx == vx && ny == vy) {
        /* pelo centro do vortice:
         * o alien e destruido */
        inv_on[1] = 0;
        draw_cell(ax, ay);
        draw_cell(vx, vy);
        draw_lane(0);
        total_pts += 100;
        sync_score();
        win_round();
        return;
    }
    inv_x[1] = (unsigned char)nx;
    inv_y[1] = (unsigned char)ny;
    draw_cell(ax, ay);
    draw_cell(nx, ny);
    draw_lane(0);
    if (nx == cursor_x && ny == cursor_y) {
        pat[15] = 3;
        lose_round("GRUDOU NA NAVE");
        return;
    }
    if (time_left <= 0) {
        pat[15] = 4;
        lose_round("SEM ENERGIA!");
        return;
    }
    dx = iabs(cursor_x - nx);
    dy = iabs(cursor_y - ny);
    if (dx + dy <= 2)
        set_msg("ELE TA PERTO!");
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            draw_arena();
            set_msg("ATRAIA CENTRO");
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            if (matches_no >= nsym_no) {
                finish_game(1);
                return;
            }
            if (lives_no <= 0) {
                finish_game(0);
                return;
            }
            setup_screen();
            phase_no = 0;
            view_left = 30;
            draw_arena();
            set_msg("PREPARE!");
            hud_dirty = 1;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT)
                try_move(-1, 0, 1);
            else if (input & MOVE_RIGHT)
                try_move(1, 0, 0);
            else if (input & MOVE_UP)
                try_move(0, -1, 2);
            else if (input & MOVE_DOWN)
                try_move(0, 1, 3);
        }
        if (phase_no == 1) {
            if (stun_no[3] > 0) stun_no[3]--;
            stun_no[0]++;
            if (stun_no[0] >= alien_frames()) {
                stun_no[0] = 0;
                alien_step();
            }
        }
        if (phase_no == 1) {
            fire = (input & MOVE_FIRE) ? 1 : 0;
            if (fire && !fire_prev)
                pulse();
            fire_prev = fire;
        }
    }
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
    scat(buf, opt_lives ? "6" : "10");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "VORTEX", C_ACC);
    panel_line(1, "O VORTICE", C_TXT);
    panel_line(2, "ATRAIA O ALIEN", C_TXT);
    panel_line(3, "PELO CENTRO", C_TXT);
    panel_line(4, "NAO COLA NELE", C_ACC);
    panel_line(5, "H AJUDA", C_TXT);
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
    panel_line(1, "MOVE OP AZ", C_TXT);
    panel_line(2, "M PULSO AFASTA", C_ACC);
    panel_line(3, "ALIEN TE SEGUE", C_TXT);
    panel_line(4, "CENTRO DESTRUI", C_TXT);
    panel_line(5, "GRUDAR CUSTA 1", C_ACC);
    panel_line(6, "3 VIDAS", C_TXT);
    panel_line(7, "METADE ACELERA", C_ACC);
    panel_line(8, "COTA DE ALIENS", C_TXT);
    panel_line(9, "Q INERTE", C_TXT);
    panel_line(10, "SEM MISTURAR", C_TXT);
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
    round_no = 23201;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 1; cursor_y = 4;
    pcursor_x = 1; pcursor_y = 4;
    lives_no = 3; nsym_no = 3;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("PREPARE!");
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
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
