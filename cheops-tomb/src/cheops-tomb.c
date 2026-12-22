/* CHEOPS TOMB
 * ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Ridgefieldmen Apprentice
 * Rat nao tem edicao
 * ZX81/TS1000 confirmada nas
 * buscas, sem jogo ZX81
 * localizado com esse titulo.
 * Substituto: Cheops Tomb,
 * aventura ZX81 16K da Algor,
 * resenhada por Philip Joy em
 * Sinclair User no. 10,
 * janeiro de 1983, secao Mind
 * Games (p. 69): sair da
 * tumba, labirinto de salas
 * 16 por 5 com tesouros,
 * armas, deuses, monstros,
 * passagens e portas
 * trancadas que pedem
 * chaves; lutar com monstros
 * de forca variavel e achar
 * a chave grande para sair.
 * Slug cheops-tomb livre nos
 * tres catalogos, repo e
 * todas as sequencias,
 * variantes com/sem hifen e
 * Cheops' Tomb; distinto de
 * Pharaoh's Tomb (Phipps,
 * 1982) e Pharaoh's Revenge;
 * fonte+edicao+secao livres.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada da
 * descricao publica,
 * adaptacoes declaradas:
 * grade 16x5 em tempo real,
 * cursor O/P/A/Z ou joystick
 * 1, M/fogo acende a tocha
 * e atordoa os deuses,
 * chaves pequenas abrem
 * portas, arma vence
 * monstro, tesouro vale 100,
 * fuga vale 200 mais o
 * tempo restante, relogio
 * por tumba; nivel (A) muda
 * deuses/tempo, cota 2/3
 * fugas (B), 3 vidas, metade
 * da cota vida extra, bonus
 * 300 da cota e 100/vida.
 * Q inerte no teclado
 * (baixo do joystick 1).
 * ESPACO pausa (ENTER/R/T),
 * H ajuda. Quem comeca
 * escolhe controle, sem
 * misturar. pt-BR sem
 * acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 583, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental, CG6
 * colorida, RG6 fiel preto
 * sobre branco (-DMONO) e
 * SG6 em blocos (-DSG6),
 * gaming/TLOAD e reserva
 * BASIC, cabe em 16 KB. */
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
/* CG6: fundo azul, grade
 * e textos amarelos,
 * destaque vermelho */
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
         * M confirma o cartao.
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
/* Cheops Tomb: matches=fugas
 * nsym=cota grid[80]=salas
 * 16x5 card_val=chaves/
 * grande/arma/tesouros */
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
int correct_no, kind_offset;
int card_val[4];
static char prog[4][24];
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

/* ---------------- Cheops Tomb ----------------
 * Tumba de salas 16x5: achar chaves pequenas,
 * abrir portas, pegar a chave grande e sair
 * pela saida, fugindo dos deuses que vagam.
 * Celulas: 0 vazia 1 parede 2 tesouro
 * 3 chave 4 porta 5 monstro 7 chave grande
 * 8 saida 9 arma. */
static int small_keys, great_key, weapon_no;
static int treasures_no, god_count, god_cool;
static int stun_left, shown_year, shown_keys;
static int shown_great, shown_weapon, shown_time;
static int shown_spells, shown_lives;
static int god_x[3], god_y[3], god_dir[3];
static int pgod_x[3], pgod_y[3];
static int pplayer_x, pplayer_y;
#if defined(SG6)
#define C_FLOOR 4
#define C_WALL 0
#define C_LETTER 1
#elif defined(MONO)
#define C_FLOOR 1
#define C_WALL 0
#define C_LETTER 1
#else
#define C_FLOOR 2
#define C_WALL 1
#define C_LETTER 1
#endif

static int cell_at(int cx, int cy)
{
    int idx;
    idx = cy * 16 + cx;
    return grid[idx];
}
static void set_cell(int cx, int cy, int v)
{
    int idx;
    idx = cy * 16 + cx;
    grid[idx] = (unsigned char)v;
}
static int god_period(void)
{
    if (opt_speed == 0) return 180;
    if (opt_speed == 2) return 100;
    return 140;
}
static int time_limit(void)
{
    if (opt_speed == 0) return 180;
    if (opt_speed == 2) return 120;
    return 150;
}
static void sync_pat(void)
{
    int faltam, i;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    slot_no = faltam;
    peeks_no = hung_no;
    sel_x = cursor_x; sel_y = cursor_y;
    sel_no = cursor_y * 16 + cursor_x;
    time_left = time_left;
    base_no = small_keys;
    faixa_no = great_key;
    rect_x = cursor_x; rect_y = cursor_y;
    rect_w = 16; rect_h = 5;
    var_a = cursor_x; var_b = cursor_y;
    var_k = small_keys; var_k2 = great_key;
    quest_kind = god_count;
    quest_arg = god_period();
    quest_ans = 15;
    correct_no = 15;
    limit_no = time_limit();
    spar_x = god_x[0];
    spar_timer = stun_left;
    card_val[0] = small_keys;
    card_val[1] = great_key;
    card_val[2] = weapon_no;
    card_val[3] = treasures_no;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)matches_no;
    inv_y[0] = (unsigned char)faltam;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)cursor_x;
    inv_y[1] = (unsigned char)cursor_y;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)matches_no;
    inv_y[2] = (unsigned char)lives_no;
    for (i = 0; i < 3; i++) {
        inv_on[3 + i] =
            (unsigned char)(i < god_count);
        inv_x[3 + i] = (unsigned char)god_x[i];
        inv_y[3 + i] = (unsigned char)god_y[i];
    }
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[3] = (unsigned char)nsym_no;
    pat[5] = (unsigned char)(matches_no >= nsym_no);
    pat[6] = (unsigned char)treasures_no;
    pat[7] = (unsigned char)faltam;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)god_period();
    pat[13] = (unsigned char)cursor_x;
    pat[14] = (unsigned char)faltam;
    grid[100] = 16; grid[101] = 5;
    grid[102] = (unsigned char)small_keys;
    grid[103] = (unsigned char)great_key;
}
static void cell_rect(int cx, int cy, unsigned char c)
{
#ifdef SG6
    rect_el(cx * 4, 8 + cy * 6, 3, 5, c);
#else
    rect(4 + cx * 7, 34 + cy * 20, 6, 18, c);
#endif
}
static void cell_letter(int cx, int cy, const char *s,
                        unsigned char c)
{
#ifdef SG6
    mini_text(cx * 4, 9 + cy * 6, s, c);
#else
    draw_text_xy(5 + cx * 7, 40 + cy * 20, s, c, 1);
#endif
}
static void draw_cell(int cx, int cy)
{
    int v;
    v = cell_at(cx, cy);
    cell_rect(cx, cy, C_FLOOR);
#ifndef SG6
    if (v == 0)
        rect(6 + cx * 7, 42 + cy * 20, 2, 2, C_WALL);
#endif
    if (v == 1) {
        cell_rect(cx, cy, C_WALL);
    } else if (v == 2) {
        cell_letter(cx, cy, "T", C_GOLD);
    } else if (v == 3) {
        cell_letter(cx, cy, "C", C_TXT);
    } else if (v == 4) {
        cell_rect(cx, cy, C_ACC);
        cell_letter(cx, cy, "P", C_LETTER);
    } else if (v == 5) {
        cell_letter(cx, cy, "M", C_ACC);
    } else if (v == 7) {
        cell_letter(cx, cy, "G", C_ACC);
    } else if (v == 8) {
        cell_rect(cx, cy, C_WALL);
        cell_letter(cx, cy, "S", C_ACC);
    } else if (v == 9) {
        cell_letter(cx, cy, "A", C_TXT);
    }
}
static void draw_player(void)
{
#ifdef SG6
    rect_el(cursor_x * 4, 8 + cursor_y * 6, 3, 5,
            C_ACC);
    mini_text(cursor_x * 4, 9 + cursor_y * 6, "E",
              C_LETTER);
#else
    rect(5 + cursor_x * 7, 36 + cursor_y * 20, 4, 14,
         C_ACC);
    draw_text_xy(5 + cursor_x * 7, 40 + cursor_y * 20,
                 "E", C_LETTER, 1);
#endif
}
static void draw_gods(void)
{
    int i;
    for (i = 0; i < god_count; i++) {
#ifdef SG6
        rect_el(god_x[i] * 4, 8 + god_y[i] * 6, 3, 5,
                C_PACK);
        mini_text(god_x[i] * 4, 9 + god_y[i] * 6, "D",
                  C_LETTER);
#else
        rect(5 + god_x[i] * 7, 36 + god_y[i] * 20, 4,
             14, C_PACK);
        draw_text_xy(5 + god_x[i] * 7,
                     40 + god_y[i] * 20, "D",
                     C_LETTER, 1);
#endif
    }
}
static void draw_info(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "T", year_no);
    pair(buf, " C", small_keys);
    if (great_key) scat(buf, " G");
    pair(buf, " A", weapon_no);
    pair(buf, " ", time_left);
    panel_line(1, buf, C_ACC);
    shown_year = year_no;
    shown_keys = small_keys;
    shown_great = great_key;
    shown_weapon = weapon_no;
    shown_time = time_left;
    shown_spells = spells_no;
    shown_lives = lives_no;
}
static int info_dirty(void)
{
    if (shown_year != year_no) return 1;
    if (shown_keys != small_keys) return 1;
    if (shown_great != great_key) return 1;
    if (shown_weapon != weapon_no) return 1;
    if (shown_time != time_left) return 1;
    if (shown_spells != spells_no) return 1;
    if (shown_lives != lives_no) return 1;
    return 0;
}
static void draw_arena(void)
{
    int cx, cy, idx;
    for (cy = 0; cy < 5; cy++) {
        for (cx = 0; cx < 16; cx++) {
            draw_cell(cx, cy);
            idx = cy * 16 + cx;
            prev_grid[idx] = grid[idx];
        }
    }
    draw_gods();
    draw_player();
    pplayer_x = cursor_x; pplayer_y = cursor_y;
    for (cx = 0; cx < 3; cx++) {
        pgod_x[cx] = god_x[cx];
        pgod_y[cx] = god_y[cx];
    }
#ifdef SG6
    text_at(44, "O/P A/Z M TOCHA", C_TXT);
#else
    draw_text_xy(12, 138, "T TESOURO C CHAVE G GRANDE",
                 C_TXT, 1);
    draw_text_xy(12, 148, "P PORTA M MONSTRO D DEUS",
                 C_TXT, 1);
    panel_line(11, "O/P A/Z M TOCHA", C_TXT);
#endif
    draw_info();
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
static void draw_entities(void)
{
    int cx, cy, idx, i, dirty;
    dirty = 0;
    for (cy = 0; cy < 5; cy++) {
        for (cx = 0; cx < 16; cx++) {
            idx = cy * 16 + cx;
            if (grid[idx] != prev_grid[idx]) {
                draw_cell(cx, cy);
                prev_grid[idx] = grid[idx];
                dirty = 1;
            }
        }
    }
    if (pplayer_x != cursor_x || pplayer_y != cursor_y) {
        draw_cell(pplayer_x, pplayer_y);
        dirty = 1;
    }
    for (i = 0; i < god_count; i++) {
        if (pgod_x[i] != god_x[i]
            || pgod_y[i] != god_y[i]) {
            draw_cell(pgod_x[i], pgod_y[i]);
            dirty = 1;
        }
    }
    if (dirty) {
        draw_gods();
        draw_player();
    }
    pplayer_x = cursor_x; pplayer_y = cursor_y;
    for (i = 0; i < 3; i++) {
        pgod_x[i] = god_x[i];
        pgod_y[i] = god_y[i];
    }
    if (info_dirty()) draw_info();
}
static void finish_game(int won)
{
    last_result = won;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "SAIU DA TUMBA!", C_ACC);
    else
        panel_line(1, "PRESO NA TUMBA", C_ACC);
    panel_line(2, "CHEOPS TOMB", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "FUGAS ", matches_no);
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
static void place_item(int v, int x0, int x1)
{
    int tries, cx, cy, cell;
    for (tries = 0; tries < 300; tries++) {
        cx = x0 + rnd(x1 - x0 + 1);
        cy = rnd(5);
        cell = cell_at(cx, cy);
        if (v == 5 && ((cx == 5 && cy == 2)
            || (cx == 9 && cy == 0)
            || (cx == 13 && cy == 3)))
            cell = 1;
        if (cell == 0 && !(cx == 0 && cy == 4)) {
            set_cell(cx, cy, v);
            return;
        }
    }
    for (cy = 0; cy < 5; cy++) {
        for (cx = x0; cx <= x1; cx++) {
            cell = cell_at(cx, cy);
            if (v == 5 && ((cx == 5 && cy == 2)
                || (cx == 9 && cy == 0)
                || (cx == 13 && cy == 3)))
                cell = 1;
            if (cell == 0 && !(cx == 0 && cy == 4)) {
                set_cell(cx, cy, v);
                return;
            }
        }
    }
}
static void setup_round(void)
{
    int cx, cy, i;
    pat[11]++;
    year_no++;
    for (cy = 0; cy < 5; cy++)
        for (cx = 0; cx < 16; cx++)
            set_cell(cx, cy, 0);
    for (cy = 0; cy < 5; cy++) {
        set_cell(4, cy, 1);
        set_cell(8, cy, 1);
        set_cell(12, cy, 1);
    }
    set_cell(4, 2, 4);   /* porta 1 */
    set_cell(8, 0, 0);   /* passagem */
    set_cell(12, 3, 4);  /* porta 2 */
    set_cell(15, 0, 8);  /* saida */
    place_item(3, 0, 3);    /* chave 1 */
    place_item(2, 0, 3);    /* tesouro */
    place_item(9, 5, 7);    /* arma */
    place_item(2, 5, 7);
    place_item(5, 5, 7);    /* monstro */
    place_item(3, 9, 11);   /* chave 2 */
    place_item(2, 9, 11);
    place_item(5, 9, 11);
    place_item(7, 13, 15);  /* chave grande */
    place_item(2, 13, 15);
    place_item(5, 13, 15);
    cursor_x = 0; cursor_y = 4;
    small_keys = 0; great_key = 0;
    weapon_no = 0; treasures_no = 0;
    spells_no = 3;
    god_count = opt_speed + 1;
    god_x[0] = 7; god_y[0] = 0;
    god_x[1] = 11; god_y[1] = 4;
    god_x[2] = 14; god_y[2] = 2;
    god_dir[0] = 1; god_dir[1] = -1; god_dir[2] = 1;
    for (i = 0; i < 3; i++) {
        pgod_x[i] = god_x[i];
        pgod_y[i] = god_y[i];
    }
    pplayer_x = cursor_x; pplayer_y = cursor_y;
    time_left = time_limit();
    round_timer = 0;
    god_cool = 0; stun_left = 0;
    move_cool = 0; fire_prev = 1;
    phase_no = 0; view_left = 0;
    set_msg("ACHE A CHAVE");
    sync_pat();
}
static void setup_game(void)
{
    int i;
    games++;
    total_pts = 0; score = 0;
    matches_no = 0; done_no = 0;
    lives_no = 3; ore_price = 0;
    hung_no = 0; weight_no = 0;
    year_no = 0; seconds_no = 0;
    nsym_no = opt_lives ? 2 : 3;
    pat[2] = 0; pat[5] = 0; pat[15] = 0;
    for (i = 0; i < 6; i++) {
        inv_on[i] = 0; stun_no[i] = 0;
    }
    game_state = 2;
    setup_round();
    draw_field();
    sync_score();
}
static void lose_life(const char *msg)
{
    lives_no--;
    ore_price++;
    pat[15] = 4;
    set_msg(msg);
    sfx_bad();
    if (lives_no <= 0) {
        phase_no = 2;
        view_left = 40;
    } else {
        cursor_x = 0; cursor_y = 4;
        stun_left = 150;
    }
    sync_score();
    sync_pat();
    hud_dirty = 1;
}
static void escape_tomb(void)
{
    matches_no++;
    done_no++;
    total_pts += 200 + time_left;
    pat[15] = 1;
    set_msg("FUGA! +200");
    sfx_ok();
    if (!pat[2] && matches_no * 2 >= nsym_no) {
        pat[2] = 1;
        lives_no++;
        set_msg("VIDA EXTRA +1");
        sfx_flag();
    }
    phase_no = 2;
    view_left = 40;
    sync_score();
    sync_pat();
    hud_dirty = 1;
}
static void apply_pending(void)
{
    if (matches_no >= nsym_no) {
        total_pts += 300 + 100 * lives_no;
        sync_score();
        sync_pat();
        finish_game(1);
    } else if (lives_no <= 0) {
        finish_game(0);
    } else {
        setup_round();
        draw_field();
    }
}
static void god_contact(void)
{
    int i;
    if (phase_no != 0 || stun_left > 0) return;
    for (i = 0; i < god_count; i++) {
        if (god_x[i] == cursor_x
            && god_y[i] == cursor_y) {
            lose_life("DEUS TE PEGOU");
            return;
        }
    }
}
static void try_move(int nx, int ny)
{
    int v;
    if (nx < 0 || nx > 15 || ny < 0 || ny > 4)
        return;
    v = cell_at(nx, ny);
    if (v == 1) {
        set_msg("PAREDE DE PEDRA");
        sfx_bad();
        return;
    }
    if (v == 4 && small_keys <= 0) {
        set_msg("PORTA TRANCADA");
        sfx_bad();
        return;
    }
    if (v == 8 && !great_key) {
        set_msg("FALTA A GRANDE");
        sfx_bad();
        return;
    }
    if (v == 5 && weapon_no <= 0) {
        lose_life("MONSTRO VENCEU");
        return;
    }
    cursor_x = nx; cursor_y = ny;
    hung_no++;
    total_pts += 1;
    if (v == 4) {
        small_keys--;
        set_cell(nx, ny, 0);
        total_pts += 25;
        set_msg("PORTA ABERTA");
        sfx_flag();
    } else if (v == 2) {
        set_cell(nx, ny, 0);
        treasures_no++;
        weight_no++;
        total_pts += 100;
        pat[15] = 2;
        set_msg("TESOURO +100");
        sfx_ok();
    } else if (v == 3) {
        set_cell(nx, ny, 0);
        small_keys++;
        total_pts += 25;
        pat[15] = 3;
        set_msg("CHAVE PEQUENA");
        sfx_ok();
    } else if (v == 9) {
        set_cell(nx, ny, 0);
        weapon_no++;
        total_pts += 25;
        set_msg("ARMA NA MAO");
        sfx_ok();
    } else if (v == 7) {
        set_cell(nx, ny, 0);
        great_key = 1;
        total_pts += 150;
        pat[15] = 7;
        set_msg("CHAVE GRANDE!");
        sfx_flag();
    } else if (v == 5) {
        set_cell(nx, ny, 0);
        weapon_no--;
        total_pts += 50;
        pat[15] = 5;
        set_msg("MONSTRO CAIU");
        sfx_ok();
    } else if (v == 8) {
        escape_tomb();
        return;
    }
    god_contact();
    sync_score();
    sync_pat();
    hud_dirty = 1;
}
static void move_gods(void)
{
    int i, nx, v;
    for (i = 0; i < god_count; i++) {
        nx = god_x[i] + god_dir[i];
        v = 1;
        if (nx >= 0 && nx <= 15)
            v = cell_at(nx, god_y[i]);
        if (v != 0) {
            god_dir[i] = -god_dir[i];
            nx = god_x[i] + god_dir[i];
            v = 1;
            if (nx >= 0 && nx <= 15)
                v = cell_at(nx, god_y[i]);
        }
        if (v == 0)
            god_x[i] = nx;
    }
    god_contact();
    sync_pat();
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode && (input & MOVE_DOWN))
        pat[4] = 1;
    if (move_cool > 0) move_cool--;
    if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            if (game_state == 2) draw_entities();
            if (hud_dirty && game_state == 2)
                draw_hud();
            return;
        }
        draw_entities();
        if (hud_dirty) draw_hud();
        return;
    }
    /* relogio da tumba */
    round_timer++;
    if (round_timer >= 30) {
        round_timer = 0;
        if (time_left > 0) time_left--;
        if (time_left <= 0) {
            lives_no--;
            ore_price++;
            pat[15] = 4;
            set_msg("TEMPO ESGOTADO");
            sfx_bad();
            sync_score();
            if (lives_no <= 0) {
                phase_no = 2;
                view_left = 40;
                sync_pat();
            } else {
                setup_round();
                draw_field();
            }
            if (hud_dirty) draw_hud();
            return;
        }
    }
    if (move_cool == 0) {
        if (input & MOVE_LEFT) {
            try_move(cursor_x - 1, cursor_y);
            move_cool = 5;
        } else if (input & MOVE_RIGHT) {
            try_move(cursor_x + 1, cursor_y);
            move_cool = 5;
        } else if (input & MOVE_UP) {
            try_move(cursor_x, cursor_y - 1);
            move_cool = 5;
        } else if (input & MOVE_DOWN) {
            try_move(cursor_x, cursor_y + 1);
            move_cool = 5;
        }
    }
    fire = (input & MOVE_FIRE) ? 1 : 0;
    if (fire && !fire_prev && phase_no == 0) {
        if (spells_no > 0) {
            spells_no--;
            stun_left = 240;
            pat[15] = 6;
            set_msg("TOCHA ACESA");
            sfx_flag();
            sync_pat();
            hud_dirty = 1;
        } else {
            set_msg("SEM TOCHA");
            sfx_bad();
        }
    }
    fire_prev = fire;
    if (stun_left > 0) {
        stun_left--;
    } else if (phase_no == 0) {
        god_cool++;
        if (god_cool >= god_period()) {
            god_cool = 0;
            move_gods();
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
    scat(buf, opt_lives ? "2" : "3");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "CHEOPS TOMB", C_ACC);
    panel_line(1, "TUMBA 16 POR 5", C_TXT);
    panel_line(2, "ACHE A CHAVE", C_ACC);
    panel_line(3, "GRANDE E SAIA", C_TXT);
    panel_line(4, "TESOURO +100", C_ACC);
    panel_line(5, "DEUS PERSEGUE", C_TXT);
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
    panel_line(1, "CHEOPS TOMB", C_TXT);
    panel_line(2, "O/P A/Z MOVE", C_ACC);
    panel_line(3, "C CHAVE P PORTA", C_TXT);
    panel_line(4, "G E SAIDA S", C_ACC);
    panel_line(5, "T TESOURO +100", C_TXT);
    panel_line(6, "ARMA M MONSTRO", C_ACC);
    panel_line(7, "D DEUS FUJA", C_TXT);
    panel_line(8, "M TOCHA ATORDOA", C_ACC);
    panel_line(9, "SAIA ANTES DO", C_TXT);
    panel_line(10, "TEMPO ACABAR", C_ACC);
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
    round_no = 5831;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 4;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 2;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("ACHE A CHAVE");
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
