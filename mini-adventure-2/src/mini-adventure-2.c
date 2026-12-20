/* MINI ADVENTURE II ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Fox as King nao tem
 * edicao ZX81/TS1000 distinta
 * confirmada nas buscas: e
 * fabula de Esopo, sem jogo
 * ZX81 localizado.
 * Substituto: Mini Adventure
 * II, de Russell Wooberry,
 * type-in para o ZX81 1K em
 * Sinclair Programs, junho
 * de 1984, p. 51 (sumario na
 * secao ZX-81; corpo confere:
 * 1K ZX-81). Descricao
 * publica: a deriva no
 * espaco, investigar estacao
 * aparentemente deserta;
 * escapar achando a nave no
 * hangar; lutas, saltos de
 * vaos e coleta de dinheiro;
 * decisoes com 1 (primeira
 * opcao/sim) e 2 (segunda/
 * nao). Inimigos do original
 * robo/alien/sentinela,
 * porta, vao, campo de forca
 * e hangar com custo.
 * Slug mini-adventure-2 livre
 * no catalogo, repo e todas
 * sequencias (titulo, slug
 * com/sem hifen e fonte
 * conferidos).
 * Pasta reservada
 * the-fox-as-king/ renomeada
 * apos confirmar destino
 * livre.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo e da
 * descricao publica, com
 * adaptacoes declaradas:
 * salas em sequencia com
 * duas opcoes (cursor O/P,
 * A/Z e M, teclas 1/2 no
 * teclado, joystick 1),
 * forca/impulso/bateria/
 * dinheiro em creditos,
 * hangar exige 20 creditos,
 * drone que rouba 5 s,
 * relogio por estacao,
 * pontos, vidas e cota 3/5
 * fugas (B). A nivel: facil
 * 6 salas/60 s, normal 8/50,
 * dificil 10/40 e inimigos
 * mais fortes. 3 vidas,
 * metade da cota da vida
 * extra, bonus 300 da cota
 * e 100 por vida.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 286, ZX 81. Modo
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
#define C_DIRTY   0
#define C_PIGEON   0
#define C_MAN  0
#define C_GOLD    0
#define C_FRAME  0
#define C_SQUEEGEE  0
#else
/* CG6: espaco azul, nave e
 * astronauta amarelos,
 * perigo vermelho, parede
 * verde */
#define C_BG      2
#define C_FIELD   2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     1
#define C_EYE     2
#define C_SUIT    3
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    1
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  1
#define C_PAREDE    2
#define C_FRIGHT  3
#define C_DIRTY   3
#define C_PIGEON   3
#define C_MAN  3
#define C_GOLD    1
#define C_FRAME  1
#define C_SQUEEGEE  2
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
         * M lanca luz.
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
static void fillr(int x, int y, int w, int h,
                  unsigned char c)
{
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x, y, w, h, c);
#endif
}
/* Mini Adventure II: estacao
 * espacial deserta, salas em
 * sequencia ate o hangar.
 * Cada sala e uma decisao de
 * duas opcoes, como o 1/2 do
 * original: porta (abrir/
 * contornar, luz verde ou
 * vermelha), inimigo robo/
 * alien/sentinela (lutar/
 * fugir e descansar), vao
 * (pular se a largura cabe
 * no impulso/contornar),
 * dinheiro (pegar, com ou
 * sem alarme/deixar), campo
 * de forca (desligar com a
 * bateria/atravessar) e
 * hangar (embarcar por 20
 * creditos/ficar coletando).
 * Forca 20 por estacao; sem
 * forca ou sem tempo custa
 * vida. Drone cruza o topo e
 * rouba 5 s. Cota B: 3 ou 5
 * fugas. Nivel A: facil 6
 * salas e 60 s, normal 8 e
 * 50 s, dificil 10 e 40 s.
 * grid 20x10: 0 vazio,
 * 1 estrutura, 2 detalhe,
 * 3 verde, 4 amarelo,
 * 5 vermelho, 6 astronauta,
 * 7 destaque, 8 parede/chao,
 * 9 hangar, 10 drone.
 * pat0=fugas pat1=estacao
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=cursor pat7=opcao boa
 * pat8=faltam pat9=decisoes
 * pat10=cena pat11=salas
 * pat12=vidas perdidas
 * pat13=tempo limite (s)
 * pat14=faltam
 * pat15=evento 1 sucesso
 * 3 drone 5 metade 7 cota
 * 8 dano 9 tempo 4 recuo
 * 6 dinheiro
 * inv0 cursor/boa
 * inv1 astronauta/drone
 * inv2 vidas/tempo
 * inv3 faltam/cota ok
 * inv4 fugas/decisoes
 * inv5 nivel/evento
 * matches=fugas nsym=cota
 * ore=creditos ore_price=dano
 * sel_x=cursor sel_y=boa
 * hung=decisoes
 * weight=forca
 * limit=tempo limite (s)
 * slot=cursor sel=nivel */
unsigned char grid[200];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int ammo_no;
static int px, py;
static int gx, gy, ex;
static int hp_no, spells_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_state, spar_x, spar_timer, spar_target;
int stock_no[3];
int slot_item[9];
static int bee_x, bee_dir, bee_tick;
static int q_entry, q_pic, q_correct, q_off;
static char opt_word[4][10];
static int opt_dirty;
static int ev_stat, ev_flag, sala_no, salas_need;
static int forca_no, bateria_no, impulso_no;
static int ev_keep, pending_choice;
static const char *ev_name[8] = {
    "PORTA", "ROBO", "ALIEN", "SENTINELA",
    "VAO", "DINHEIRO", "CAMPO", "NAVE"
};
static const char *ev_opt[8][2] = {
    {"ABRIR", "CONTORNAR"},
    {"LUTAR", "FUGIR"},
    {"LUTAR", "FUGIR"},
    {"LUTAR", "FUGIR"},
    {"PULAR", "CONTORNAR"},
    {"PEGAR", "DEIXAR"},
    {"DESLIGAR", "ATRAVESSAR"},
    {"EMBARCAR", "FICAR"}
};
/* desenhos proprios 8x6:
 * # estrutura, o corpo,
 * * perigo, + detalhe,
 * X destaque */
static const char *pic[8] = {
    ".######." ".#oooo#." ".#o##+#." ".#oooo#."
    ".#oooo#." ".######.",
    "..####.." ".#oooo#." ".#o##o#." "..oooo.."
    ".#oooo#." ".#....#.",
    "...##..." "..#oo#.." ".oooooo." "o#oooo#o"
    ".oooooo." "..#..#..",
    "...##..." "..oooo.." ".#oooo#." ".oooooo."
    "..oooo.." ".##..##.",
    "##....##" "##....##" "##....##" "##....##"
    "##....##" "##....##",
    ".******." "*oooooo*" "*o####o*" "*o#XX#o*"
    "*oooooo*" ".******.",
    "#.#.#.#." ".#.#.#.#" "#.#.X.#." ".#.#.#.#"
    "#.#.#.#." ".#.#.#.#",
    "...##..." "..#oo#.." ".#oooo#." "#oooooo#"
    "#oo##oo#" ".#....#."
};
static char hud_old[3][20];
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
        text_at(34, msg_buf, C_TXT);
#else
        panel_line(10, msg_buf, C_TXT);
#endif
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static unsigned char cell_color(int code)
{
#ifdef SG6
    if (code == 1) return 1;
    if (code == 2) return 3;
    if (code == 3) return 0;
    if (code == 4) return 1;
    if (code == 5) return 3;
    if (code == 6) return 1;
    if (code == 7) return 3;
    if (code == 8) return 0;
    if (code == 9) return 1;
    if (code == 10) return 3;
    return 4;
#elif defined(MONO)
    if (code == 0) return 1;
    return 0;
#else
    if (code == 1) return 1;
    if (code == 2) return 3;
    if (code == 3) return 0;
    if (code == 4) return 1;
    if (code == 5) return 3;
    if (code == 6) return 1;
    if (code == 7) return 3;
    if (code == 8) return 0;
    if (code == 9) return 1;
    if (code == 10) return 3;
    return 2;
#endif
}
static void draw_cell(int col, int row)
{
    int code, x, y;
    code = grid[row * 20 + col];
#ifdef SG6
    x = 2 + col * 3;
    y = 11 + row;
    fillr(x, y, 3, 1, C_BG);
    if (code != 0) {
        fillr(x, y, 3, 1, cell_color(code));
    }
#else
    x = 4 + col * 6;
    y = 48 + row * 8;
    fillr(x, y, 6, 8, C_BG);
    if (code == 6 || code == 10) {
        fillr(x, y + 3, 6, 3, cell_color(code));
        fillr(x + 2, y, 2, 3, cell_color(code));
        fillr(x + 1, y + 6, 1, 2, cell_color(code));
        fillr(x + 4, y + 6, 1, 2, cell_color(code));
    } else if (code == 8) {
        fillr(x, y + 4, 6, 4, cell_color(code));
        fillr(x + 1, y + 2, 4, 2, cell_color(code));
    } else if (code == 9) {
        fillr(x, y + 1, 6, 6, cell_color(code));
#ifdef MONO
        fillr(x + 1, y + 3, 4, 2, 1);
#else
        fillr(x + 1, y + 3, 4, 2, C_BG);
#endif
    } else if (code != 0) {
        fillr(x, y, 6, 8, cell_color(code));
    }
#endif
}
static void build_grid(void)
{
    int i, r, c, code;
    char ch;
    const char *p;
    for (i = 0; i < 200; i++) grid[i] = 0;
    /* comporta a esquerda */
    for (r = 4; r < 9; r++)
        for (c = 0; c < 4; c++)
            if ((r + c) % 3 != 0)
                grid[r * 20 + c] = 8;
    grid[3 * 20 + 1] = 8;
    grid[3 * 20 + 2] = 8;
    /* hangar a direita */
    for (r = 3; r < 7; r++)
        for (c = 16; c < 19; c++)
            grid[r * 20 + c] = 9;
    grid[2 * 20 + 17] = 9;
    grid[7 * 20 + 17] = 1;
    grid[8 * 20 + 17] = 1;
    /* piso da estacao */
    for (c = 0; c < 20; c++)
        grid[9 * 20 + c] = 8;
    /* evento central 8x6 */
    p = pic[q_pic];
    for (r = 0; r < 6; r++) {
        for (c = 0; c < 8; c++) {
            ch = p[r * 8 + c];
            code = 0;
            if (ch == '#') code = 3;
            else if (ch == 'o') code = 4;
            else if (ch == '*') code = 5;
            else if (ch == '+') code = 2;
            else if (ch == 'X') {
                if ((frame_no / 15) % 2 == 0)
                    code = 7;
                else
                    code = 3;
            }
            if (code != 0)
                grid[(2 + r) * 20 + 6 + c] =
                    (unsigned char)code;
        }
    }
    /* astronauta entre comporta e hangar */
    if (bee_x >= 0 && bee_x < 20)
        grid[1 * 20 + bee_x] = 6;
    /* drone cruzando o topo */
    if (spar_state == 1 && spar_x >= 0 && spar_x < 20)
        grid[spar_x] = 10;
    if (boom_left > 0)
        grid[boom_y * 20 + boom_x] = 7;
}
static void draw_options(void)
{
    int i;
    char buf[16];
#ifdef SG6
    rect_el(0, 22, 64, 5, C_BG);
    rect_el(0, 28, 64, 5, C_BG);
#else
    rect(0, 130, 128, 14, C_BG);
    rect(0, 144, 128, 14, C_BG);
#endif
    for (i = 0; i < 2; i++) {
        buf[0] = 0;
        pair(buf, "", i + 1);
        if (i == slot_no) scat(buf, ">");
        else scat(buf, " ");
        scat(buf, opt_word[i]);
#ifdef SG6
        draw_text_xy(2, 22 + i * 6, buf,
                     i == slot_no ? C_ACC : C_TXT, 1);
#else
        draw_text_xy(8, 132 + i * 14,
                     buf, i == slot_no ? C_ACC : C_TXT, 2);
#endif
    }
    opt_dirty = 0;
}
static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    buf[0] = 0;
    scat(buf, ev_name[q_entry]);
    pair(buf, " ", sala_no);
    pair(buf, "/", salas_need);
    panel_line(1, buf, C_ACC);
    buf[0] = 0;
    pair(buf, "F", forca_no);
    pair(buf, " CR", ore_no);
    pair(buf, " T", round_timer / 30);
    panel_line(2, buf, C_ACC);
    sb_shown = round_timer / 30 + forca_no * 100
        + ore_no * 10000 + sala_no * 100000;
}
static void draw_entities(void)
{
    int i, col, row, key;
    build_grid();
    for (i = 0; i < 200; i++) {
        if (prev_grid[i] != grid[i]) {
            col = i;
            row = 0;
            while (col >= 20) { col -= 20; row++; }
            draw_cell(col, row);
            prev_grid[i] = grid[i];
        }
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    key = round_timer / 30 + forca_no * 100
        + ore_no * 10000 + sala_no * 100000;
    if (sb_shown != key)
        draw_info_lines();
    if (opt_dirty)
        draw_options();
}
static void draw_arena(void)
{
    int i, col, row;
#ifdef SG6
    fillr(0, 21, 64, 1, C_TXT);
#else
    fillr(2, 46, 124, 2, C_TXT);
    fillr(2, 128, 124, 2, C_TXT);
#endif
    build_grid();
    for (i = 0; i < 200; i++) {
        col = i;
        row = 0;
        while (col >= 20) { col -= 20; row++; }
        draw_cell(col, row);
        prev_grid[i] = grid[i];
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    draw_info_lines();
    draw_options();
#ifdef SG6
    text_at(38, "O/P A/Z M OPCAO", C_TXT);
#else
    panel_line(11, "O/P A/Z M OPCAO", C_TXT);
#endif
    pat[10] = 1;
    hud_force = 1;
    hud_dirty = 1;
}
static void draw_field(void)
{
    clear_screen();
    draw_arena();
    hud_force = 1;
    draw_hud();
}
static void finish_game(int won)
{
    last_result = won;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "ESCAPOU!", C_ACC);
    else
        panel_line(1, "PRESO NA ESTACAO", C_ACC);
    panel_line(2, "MINI ADVENTURE 2", C_TXT);
    panel_line(3, "FUGAS", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
        buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "PLACAR ", total_pts);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(7, buf, C_ACC);
    }
    panel_line(8, "ENTER VOLTA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void sync_pat(void)
{
    int faltam, t;
    cursor_x = slot_no;
    cursor_y = q_correct;
    px = slot_no;
    py = q_correct;
    gx = bee_x;
    gy = spar_state;
    ex = spar_x;
    hp_no = round_timer / 30;
    ammo_no = matches_no;
    t = hung_no;
    spells_no = t;
    peeks_no = hung_no;
    weight_no = forca_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)slot_no;
    inv_y[0] = (unsigned char)q_correct;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)bee_x;
    inv_y[1] = (unsigned char)spar_state;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)lives_no;
    inv_y[2] = (unsigned char)(round_timer / 30);
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)matches_no;
    inv_y[4] = (unsigned char)hung_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)opt_speed;
    inv_y[5] = (unsigned char)q_entry;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)slot_no;
    pat[7] = (unsigned char)q_correct;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)hung_no;
    pat[11] = (unsigned char)sala_no;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
    sel_x = slot_no;
    sel_y = q_correct;
    time_left = round_timer;
    sel_no = opt_speed;
    stock_no[0] = opt_speed;
    stock_no[1] = q_entry;
    stock_no[2] = bee_x;
    slot_item[0] = q_correct;
    slot_item[1] = slot_no;
    slot_item[2] = sala_no;
    slot_item[3] = salas_need;
}
static void setup_event(void)
{
    static const unsigned char pattern[8] = {
        0, 1, 4, 5, 6, 1, 5, 4
    };
    char buf[20];
    if (!ev_keep) {
        if (sala_no >= salas_need && ore_no >= 20) {
            q_entry = 7;
        } else if (sala_no >= salas_need) {
            q_entry = (sala_no % 2 == 0) ? 5 : 1;
        } else {
            q_entry = pattern[sala_no % 8];
            if (q_entry == 1)
                q_entry = 1 + rnd(3);
        }
        if (q_entry == 0) {
            ev_flag = rnd(2);
            ev_stat = ev_flag;
        } else if (q_entry >= 1 && q_entry <= 3) {
            ev_stat = 4 + rnd(5) + opt_speed * 2;
            ev_flag = q_entry;
        } else if (q_entry == 4) {
            ev_stat = 3 + rnd(7);
        } else if (q_entry == 5) {
            ev_stat = 10 + 10 * rnd(3);
            ev_flag = rnd(2);
        } else if (q_entry == 6) {
            ev_stat = 3 + rnd(6);
        } else {
            ev_stat = 20;
        }
    }
    ev_keep = 0;
    q_pic = q_entry;
    scopy(opt_word[0], ev_opt[q_entry][0]);
    scopy(opt_word[1], ev_opt[q_entry][1]);
    /* opcao recomendada, em
     * passos simples */
    q_correct = 0;
    if (q_entry == 0 && ev_flag == 0) q_correct = 1;
    if (q_entry >= 1 && q_entry <= 3
        && forca_no <= ev_stat) q_correct = 1;
    if (q_entry == 4 && ev_stat > impulso_no)
        q_correct = 1;
    if (q_entry == 5 && ev_flag == 1 && ore_no >= 20)
        q_correct = 1;
    if (q_entry == 6 && bateria_no < ev_stat)
        q_correct = 1;
    slot_no = 0;
    opt_dirty = 1;
    sb_shown = -1;
    buf[0] = 0;
    if (q_entry == 0) {
        scat(buf, ev_flag ? "LUZ VERDE" : "LUZ VERMELHA");
    } else if (q_entry >= 1 && q_entry <= 3) {
        pair(buf, "PODER ", ev_stat);
    } else if (q_entry == 4) {
        pair(buf, "LARGURA ", ev_stat);
        pair(buf, " IMP ", impulso_no);
    } else if (q_entry == 5) {
        pair(buf, "CR ", ev_stat);
        scat(buf, ev_flag ? " ALARME" : " LIVRE");
    } else if (q_entry == 6) {
        pair(buf, "INTENS ", ev_stat);
        pair(buf, " BAT ", bateria_no);
    } else {
        scat(buf, "CR 20 P/ SAIR");
    }
    set_msg(buf);
    sync_pat();
    hud_dirty = 1;
}
static void setup_round(void)
{
    pat[11] = 0;
    year_no++;
    sala_no = 0;
    ev_keep = 0;
    forca_no = 20;
    bateria_no = 8;
    if (opt_speed == 0) {
        salas_need = 6;
        round_timer = 1800;
        impulso_no = 8;
    } else if (opt_speed == 2) {
        salas_need = 10;
        round_timer = 1200;
        impulso_no = 6;
    } else {
        salas_need = 8;
        round_timer = 1500;
        impulso_no = 7;
    }
    limit_no = round_timer / 30;
    spar_state = 0;
    spar_x = 0;
    spar_target = 17;
    spar_timer = 360;
    bee_x = 4;
    bee_dir = 1;
    bee_tick = 0;
    boom_left = 0;
    pending_choice = -1;
    act_cool = 0;
    setup_event();
    sync_pat();
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 3 : 5;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 0;
    turns_no = 0;
    hung_no = 0;
    weight_no = 20;
    q_off = rnd(6);
    cursor_x = 0;
    cursor_y = 0;
    pcursor_x = 0;
    pcursor_y = 0;
    setup_round();
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 30;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_round_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 50;
    act_cool = 20;
    sync_pat();
    hud_dirty = 1;
}
static void lose_life(const char *msg, int ev)
{
    lives_no--;
    ore_price++;
    pat[12]++;
    pat[15] = (unsigned char)ev;
    sfx_boom();
    last_result = 0;
    set_msg(msg);
    sync_pat();
    if (lives_no <= 0)
        end_round_pending(2);
    else
        end_round_pending(1);
}
static void win_round(const char *msg)
{
    matches_no++;
    done_no++;
    pat[15] = 1;
    last_result = 1;
    set_msg(msg);
    sfx_ok();
    if (matches_no * 2 >= nsym_no && !pat[2]) {
        pat[2] = 1;
        if (lives_no < 9) lives_no++;
        pat[15] = 5;
        set_msg("METADE! VIDA +1");
        sfx_flag();
    }
    sync_score();
    sync_pat();
    if (matches_no >= nsym_no) {
        total_pts += 300;
        pat[15] = 7;
        sync_score();
        sfx_fanfare();
        set_msg("COTA CUMPRIDA!");
        end_round_pending(3);
    } else {
        end_round_pending(1);
    }
}
static void apply_pending(void)
{
    int p;
    p = stun_no[5];
    stun_no[5] = 0;
    if (p == 3) {
        total_pts += lives_no * 100;
        sync_score();
        finish_game(1);
    } else if (p == 2) {
        finish_game(0);
    } else {
        setup_round();
        phase_no = 0;
        view_left = 30;
        draw_field();
    }
}
static void boom_at(int x, int y, int left)
{
    boom_x = x;
    boom_y = y;
    boom_left = left;
}
static void decide(int choice)
{
    char buf[20];
    int pts, dano;
    hung_no++;
    turns_no++;
    pts = 0;
    dano = 0;
    pat[15] = 1;
    buf[0] = 0;
    if (q_entry == 0) {
        if (choice == 0 && ev_flag == 1) {
            pts = 30; sala_no++;
            scat(buf, "PORTA ABERTA +30");
        } else if (choice == 0) {
            pts = 10; dano = 5; sala_no++;
            scat(buf, "ARMADILHA! F-5");
        } else {
            dano = 1; sala_no++;
            pat[15] = 4;
            scat(buf, "CONTORNOU F-1");
        }
    } else if (q_entry >= 1 && q_entry <= 3) {
        if (choice == 0) {
            dano = ev_stat / 2;
            ore_no += 10 + ev_stat;
            pts = 20 + ev_stat * 5;
            sala_no++;
            pair(buf, "VENCEU! CR+", 10 + ev_stat);
        } else {
            if (sala_no > 0) sala_no--;
            forca_no += 3;
            if (forca_no > 20) forca_no = 20;
            if (round_timer > 90) round_timer -= 90;
            pat[15] = 4;
            scat(buf, "FUGIU! FORCA +3");
        }
    } else if (q_entry == 4) {
        if (choice == 0 && ev_stat <= impulso_no) {
            pts = 40; sala_no++;
            scat(buf, "PULOU O VAO +40");
        } else if (choice == 0) {
            dano = 6; ev_keep = 1;
            scat(buf, "CAIU! FORCA -6");
        } else {
            dano = 2; sala_no++;
            pat[15] = 4;
            scat(buf, "CONTORNOU F-2");
        }
    } else if (q_entry == 5) {
        if (choice == 0) {
            ore_no += ev_stat;
            pts = ev_stat;
            sala_no++;
            pat[15] = 6;
            if (ev_flag == 1) {
                dano = 4;
                pair(buf, "ALARME! CR+", ev_stat);
            } else {
                pair(buf, "PEGOU CR+", ev_stat);
            }
        } else {
            sala_no++;
            pat[15] = 4;
            scat(buf, "DEIXOU O DINHEIRO");
        }
    } else if (q_entry == 6) {
        if (choice == 0 && bateria_no >= ev_stat) {
            bateria_no -= ev_stat;
            pts = 30; sala_no++;
            scat(buf, "CAMPO DESLIGADO");
        } else if (choice == 0) {
            bateria_no = 0;
            dano = 3; sala_no++;
            scat(buf, "SEM BATERIA F-3");
        } else {
            dano = ev_stat; pts = 10; sala_no++;
            scat(buf, "ATRAVESSOU! DANO");
        }
    } else {
        if (choice == 0) {
            ore_no -= 20;
            pts = 100 + round_timer / 30;
            total_pts += pts;
            boom_at(17, 4, 30);
            pair(buf, "ESCAPOU! +", pts);
            sync_score();
            win_round(buf);
            sync_pat();
            hud_dirty = 1;
            return;
        } else {
            sala_no++;
            pat[15] = 4;
            scat(buf, "FICOU COLETANDO");
        }
    }
    if (dano > 0) {
        forca_no -= dano;
        ore_price++;
        if (pat[15] == 1) pat[15] = 8;
        boom_at(9, 2, 40);
        sfx_bad();
    } else {
        sfx_ok();
    }
    total_pts += pts;
    if (sala_no > 0 && bateria_no < 12)
        bateria_no++;
    set_msg(buf);
    sync_score();
    if (forca_no <= 0) {
        forca_no = 0;
        sync_pat();
        lose_life("SEM FORCA!", 8);
    } else {
        phase_no = 4;
        view_left = 35;
        act_cool = 15;
        sync_pat();
    }
    hud_dirty = 1;
}
static void bee_step(void)
{
    bee_tick++;
    if (bee_tick < 4) return;
    bee_tick = 0;
    bee_x += bee_dir;
    if (bee_x >= 15) bee_dir = -1;
    if (bee_x <= 4) bee_dir = 1;
    sync_pat();
}
static void wasp_step(void)
{
    if (spar_timer > 0) spar_timer--;
    if (spar_timer > 0) return;
    if (spar_state == 0) {
        spar_state = 1;
        spar_x = 0;
        spar_timer = 6;
        set_msg("DRONE VEM!");
        sfx_flag();
    } else if (spar_state == 1) {
        spar_x++;
        spar_timer = 6;
        if (spar_x >= spar_target) {
            spar_state = 0;
            spar_x = 0;
            spar_timer = 600;
            if (round_timer > 180)
                round_timer -= 150;
            pat[15] = 3;
            set_msg("DRONE -5S!");
            sfx_bad();
        }
    }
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
    if (act_cool > 0) act_cool--;
    if (boom_left > 0) boom_left--;
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        pending_choice = -1;
        bee_step();
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        bee_step();
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else if (phase_no == 4) {
        bee_step();
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        pending_choice = -1;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            setup_event();
            phase_no = 1;
            draw_field();
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if ((input & MOVE_LEFT)
                || (input & MOVE_UP)) {
                if (slot_no != 0) {
                    slot_no = 0;
                    opt_dirty = 1;
                }
                move_cool = 6;
                sync_pat();
                hud_dirty = 1;
            } else if ((input & MOVE_RIGHT)
                       || (input & MOVE_DOWN)) {
                if (slot_no != 1) {
                    slot_no = 1;
                    opt_dirty = 1;
                }
                move_cool = 6;
                sync_pat();
                hud_dirty = 1;
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (phase_no == 1 && pending_choice >= 0) {
            slot_no = pending_choice;
            pending_choice = -1;
            decide(slot_no);
        } else if (phase_no == 1 && fire && !fire_prev) {
            decide(slot_no);
        }
        fire_prev = fire;
        if (phase_no == 1) {
            bee_step();
            wasp_step();
        }
        if (phase_no == 1) {
            if (round_timer > 0) round_timer--;
            if (round_timer == 150) {
                set_msg("TEMPO ACABANDO!");
                sfx_bad();
            }
            if (round_timer == 0) {
                boom_at(9, 2, 40);
                lose_life("SEM TEMPO!", 9);
            }
            sync_pat();
        }
    }
    draw_entities();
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
    scat(buf, opt_lives ? "3" : "5");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "MINI", C_ACC);
    panel_line(1, "ADVENTURE 2", C_TXT);
    panel_line(2, "ESTACAO DESERTA", C_ACC);
    panel_line(3, "ACHE A NAVE", C_TXT);
    panel_line(4, "O/P A/Z OPCAO", C_ACC);
    panel_line(5, "M OU 1/2 DECIDE", C_TXT);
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
    panel_line(1, "SALAS ATE O HANGAR", C_TXT);
    panel_line(2, "DECIDA 1 OU 2", C_ACC);
    panel_line(3, "PORTA INIMIGO VAO", C_TXT);
    panel_line(4, "DINHEIRO E CAMPO", C_ACC);
    panel_line(5, "HANGAR CUSTA CR20", C_TXT);
    panel_line(6, "FORCA 20 P/ ESTACAO", C_ACC);
    panel_line(7, "DRONE ROUBA 5S", C_TXT);
    panel_line(8, "SEM FORCA VIDA -1", C_ACC);
    panel_line(9, "COTA 3 OU 5 FUGAS", C_TXT);
    panel_line(10, "METADE VIDA +1", C_ACC);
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
    round_no = 28601;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 0; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 3;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    phase_no = 0; frame_div = 0;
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
            if (!control_joystick_mode
                && (ev_char == '1' || ev_char == '2'))
                pending_choice = ev_char - '1';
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
