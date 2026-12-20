/* SAVE FREDDIE ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Frogs Desiring a King
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas: e a
 * fabula de Esopo, sem jogo
 * ZX81 localizado com esse
 * titulo.
 * Substituto: Save Freddie,
 * de David Knight, de
 * Newcastle-under-Lyme,
 * Staffs, type-in para o ZX81
 * em Sinclair Programs,
 * janeiro de 1984, p. 62.
 * Descricao publica: Freddie
 * caiu de um aviao num dia
 * frio de inverno sem o
 * paraquedas; guiar com as
 * teclas 5 e 8 ate o lago que
 * amortece a queda, mas o lago
 * esta congelado e so ha uma
 * pequena abertura no gelo
 * para manobrar Freddie ate
 * ela.
 * Slug save-freddie livre no
 * catalogo, no repo e nas
 * sequencias (conferido antes
 * de fixar, com/sem hifen, e a
 * fonte revista+edicao+pagina;
 * Sky Diver, da mesma edicao,
 * ja convertido, e outro
 * titulo). A pasta reservada
 * the-frogs-desiring-a-king/
 * foi renomeada numa colisao
 * com outro conversor da
 * sequencia 231 (Enigma) e
 * esta conversao ficou em
 * save-freddie/, criada apos
 * confirmar que nao existia.
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada do titulo/descricao
 * publica, adaptacoes
 * declaradas: Freddie cai em
 * grade de 16 colunas e o
 * jogador guia com O/P (5/8
 * do original), A freia a
 * queda abrindo os bracos e Z
 * mergulha; o buraco no gelo
 * tem 5 casas no facil e 3 no
 * normal/dificil, cair no
 * centro vale bonus, cair no
 * gelo custa uma vida; rajadas
 * de vento empurram Freddie,
 * um passaro cruza o ceu e o
 * empurra se encostar, e
 * M/fogo grita e espanta o
 * passaro da mesma fileira,
 * com recarga; o frio da um
 * tempo limite por queda e
 * estourar custa vida; na
 * metade da cota a queda e o
 * passaro aceleram. Resgate
 * vale 100, centro +50.
 * Q inerte no teclado (e o
 * baixo do joystick 1).
 * Cota 6/10 resgates (B),
 * A nivel, ESPACO pausa
 * (R recomeca, T titulo),
 * H ajuda. Bonus de 25 por
 * vida e 2 por tempo restante.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 231, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6
 * (ceu azul, gelo amarelo,
 * Freddie vermelho),
 * RG6 -DMONO (preto sobre
 * branco), SG6 -DSG6 (placar
 * em blocos, EMU1000 nao
 * renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes
 * booleanas.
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
/* CG6: fundo verde, texto
 * amarelo, destaque vermelho,
 * faixas azuis */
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
    ld      (hl), 0x00  /* quintal verde? nao: 0xAA=azul; campo verde vem de C_SPACE */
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
         * Z desce, M ruge (seguradas). Q nao e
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
#define MSG_Y 39
#define ROWS 10
#else
#define MSG_Y 164
#define ROWS 12
#endif

/* cursor_x/y=coluna/fileira
 *   do Freddie (16 colunas)
 * pcursor_x=coluna do passaro
 * pcursor_y=fileira do passaro
 * pat[0]=buraco: primeira casa
 * pat[1]=largura do buraco
 * pat[2]=vento 0 esq 1 calmo
 *   2 direita
 * pat[3]=periodo da queda
 * pat[4]=baixo do joystick
 * pat[5]=sentido do passaro
 *   0 esquerda 1 direita
 * pat[6]=resultado da queda
 *   0 caindo 1 salvo 2 gelo
 *   3 frio (tempo)
 * pat[7]=periodo do passaro
 * pat[8]=tempo da queda
 * pat[9]=contador da queda
 * pat[10]=campo visivel
 * pat[11]=metade da cota
 * pat[12]=quedas perdidas
 * pat[13]=contador do passaro
 * pat[14]=caiu no centro
 * pat[15]=ultimo evento
 *   1 salvo 2 gelo 3 passaro
 *   4 vento 5 guia 6 ritmo
 *   7 grito 8 frio
 * sel_x=resgates sel_y=perdas
 * matches=resgates nsym=cota
 * peeks=empurroes do passaro
 * done=resgates no centro
 * turns=quedas fechadas
 * phase 0 caindo 2 resultado */
unsigned char grid[144];
#ifdef MONO
#define C_SKY   C_WIN
#define C_ICE   C_TXT
#define C_WATER C_WIN
#define C_BODY  C_TXT
#define C_BIRD  C_TXT
#define C_CLOUD C_TXT
#elif defined(SG6)
#define C_SKY   4
#define C_ICE   C_TXT
#define C_WATER 2
#define C_BODY  C_ACC
#define C_BIRD  0
#define C_CLOUD C_TXT
#else
#define C_SKY   2
#define C_ICE   C_TXT
#define C_WATER 0
#define C_BODY  C_ACC
#define C_BIRD  0
#define C_CLOUD C_TXT
#endif

#ifdef SG6
#define CELL_X(i) ((i) * 4)
#define CELL_Y(j) (4 + (j) * 3)
#define CELL_W 4
#define CELL_H 3
#define ICE_Y 34
#else
#define CELL_X(i) ((i) * 8)
#define CELL_Y(j) (34 + (j) * 9)
#define CELL_W 8
#define CELL_H 9
#define ICE_Y 142
#endif

static int cloud_at(int col, int row)
{
    int v;
    v = col + row * 5;
    if (v % 9 == 3) return 1;
    return 0;
}

static void draw_cell(int col, int row)
{
    int x, y;
    x = CELL_X(col);
    y = CELL_Y(row);
    fillr(x, y, CELL_W, CELL_H, C_SKY);
    if (cloud_at(col, row)) {
#ifdef SG6
        fillr(x, y + 1, 3, 1, C_CLOUD);
#else
        fillr(x + 1, y + 3, 6, 2, C_CLOUD);
#endif
    }
}

static void draw_freddie(void)
{
    int x, y;
    x = CELL_X(cursor_x);
    y = CELL_Y(cursor_y);
#ifdef SG6
    fillr(x, y, 4, 1, C_BODY);
    fillr(x + 1, y + 1, 2, 2, C_BODY);
    fillr(x + 1, y, 2, 1, C_SKIN);
#else
    fillr(x + 3, y, 2, 2, C_SKIN);
    fillr(x, y + 2, 8, 1, C_BODY);
    fillr(x + 3, y + 2, 2, 4, C_BODY);
    fillr(x + 2, y + 6, 1, 3, C_BODY);
    fillr(x + 5, y + 6, 1, 3, C_BODY);
#endif
}

static void draw_bird(void)
{
    int x, y;
    if (!inv_on[1]) return;
    x = CELL_X(pcursor_x);
    y = CELL_Y(pcursor_y);
#ifdef SG6
    fillr(x, y + 1, 4, 1, C_BIRD);
    fillr(x + 1, y, 2, 1, C_BIRD);
#else
    fillr(x, y + 2, 3, 1, C_BIRD);
    fillr(x + 5, y + 2, 3, 1, C_BIRD);
    fillr(x + 3, y + 3, 2, 2, C_BIRD);
    fillr(x + 3, y + 1, 2, 2, C_BIRD);
#endif
}

static void draw_ice(void)
{
    int i;
#ifdef SG6
    fillr(0, ICE_Y, 64, 4, C_ICE);
    for (i = 0; i < pat[1]; i++)
        fillr(CELL_X(pat[0] + i), ICE_Y, 4, 4,
              C_WATER);
#else
    fillr(0, ICE_Y, 128, 14, C_ICE);
    for (i = 0; i < pat[1]; i++)
        fillr(CELL_X(pat[0] + i), ICE_Y, 8, 14,
              C_WATER);
#endif
}

static void draw_machine(void)
{
    int col, row;
#ifdef SG6
    fillr(0, 4, 64, 34, C_SKY);
#else
    fillr(0, 32, 128, 124, C_SKY);
#endif
    for (row = 0; row < ROWS; row++)
        for (col = 0; col < 16; col++)
            if (cloud_at(col, row))
                draw_cell(col, row);
    draw_ice();
    draw_bird();
    draw_freddie();
    pat[10] = 1;
    sel_on = 1;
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
    buf[0] = 0;
    pair(buf, "P", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        text_at(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    buf[0] = 0;
    pair(buf, "V", lives_no);
    pair(buf, " T", time_left);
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
    clear_screen();
    draw_machine();
    hud_force = 1;
    draw_hud();
}
static void draw_arena(void)
{
    draw_machine();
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
    panel_line(3, "SAVE FREDDIE", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "RESGATES ", matches_no);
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
static void spawn_bird(void)
{
    inv_on[1] = 1;
    pat[5] = (unsigned char)rnd(2);
    pcursor_x = pat[5] ? 0 : 15;
    pcursor_y = 2 + rnd(ROWS - 4);
    inv_x[1] = (unsigned char)pcursor_x;
    inv_y[1] = (unsigned char)pcursor_y;
    pat[13] = 0;
}
static void setup_round(void)
{
    int t;
    cursor_x = 2 + rnd(12);
    cursor_y = 0;
    pat[0] = (unsigned char)rnd(17 - pat[1]);
    pat[2] = 1;
    pat[6] = 0;
    pat[9] = 0;
    pat[14] = 0;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = 0;
    inv_on[2] = 1;
    inv_x[2] = pat[0];
    inv_y[2] = (unsigned char)ROWS;
    spawn_bird();
    t = pat[8];
    time_left = t;
    stun_no[0] = 0;
    stun_no[1] = 0;
    stun_no[2] = 0;
    act_cool = 0;
    phase_no = 0;
    view_left = 45;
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
    for (i = 0; i < 144; i++) grid[i] = 0;
    sel_on = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 6 : 10;
    peeks_no = 0;
    done_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    total_pts = 0;
    if (opt_speed == 0) {
#ifdef SG6
        pat[1] = 5; pat[3] = 32;
#else
        pat[1] = 5; pat[3] = 26;
#endif
        pat[7] = 12; pat[8] = 18;
        lives_no = 4;
    } else if (opt_speed == 2) {
#ifdef SG6
        pat[1] = 3; pat[3] = 18;
#else
        pat[1] = 3; pat[3] = 14;
#endif
        pat[7] = 8; pat[8] = 9;
        lives_no = 3;
    } else {
#ifdef SG6
        pat[1] = 3; pat[3] = 24;
#else
        pat[1] = 3; pat[3] = 20;
#endif
        pat[7] = 10; pat[8] = 12;
        lives_no = 3;
    }
    setup_round();
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    sync_score();
    game_state = 2;
    draw_field();
    set_msg("SALVE O FREDDIE");
}
static void end_fall(int result)
{
    turns_no++;
    pat[6] = (unsigned char)result;
    if (result == 1) {
        matches_no++;
        sel_x = matches_no;
        total_pts += 100;
        if (pat[14]) {
            done_no++;
            total_pts += 50;
            set_msg("CENTRO! +50");
        } else
            set_msg("FREDDIE SALVO!");
        pat[15] = 1;
        if (!pat[11] && matches_no * 2 >= nsym_no)
            pat[11] = 1;
        if (matches_no >= nsym_no) {
            total_pts += lives_no * 25;
            total_pts += time_left * 2;
        }
        sfx_fanfare();
    } else {
        pat[12]++;
        sel_y = pat[12];
        lives_no--;
        if (result == 3) {
            pat[15] = 8;
            set_msg("CONGELOU NO AR!");
        } else {
            pat[15] = 2;
            set_msg("CAIU NO GELO!");
        }
        sfx_boom();
    }
    sync_score();
    phase_no = 2;
    view_left = 45;
    draw_machine();
    hud_dirty = 1;
}
static void land(void)
{
    int center;
    center = pat[0] + pat[1] / 2;
    pat[14] = cursor_x == center ? 1 : 0;
    if (cursor_x >= pat[0]
        && cursor_x < pat[0] + pat[1])
        end_fall(1);
    else
        end_fall(2);
}
static void move_freddie(int dx, int dy)
{
    int nx, ny;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    if (nx < 0) nx = 0;
    if (nx > 15) nx = 15;
    if (ny < 0) ny = 0;
    if (ny >= ROWS) {
        draw_cell(cursor_x, cursor_y);
        cursor_x = nx;
        cursor_y = ROWS - 1;
        draw_freddie();
        land();
        return;
    }
    if (nx == cursor_x && ny == cursor_y)
        return;
    draw_cell(cursor_x, cursor_y);
    if (inv_on[1] && pcursor_x == cursor_x
        && pcursor_y == cursor_y)
        draw_bird();
    cursor_x = nx;
    cursor_y = ny;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    draw_freddie();
}
static void bird_hit(void)
{
    int dir;
    peeks_no++;
    pat[15] = 3;
    set_msg("PASSARO EMPURROU!");
    sfx_bad();
    dir = pat[5] ? 2 : -2;
    draw_cell(pcursor_x, pcursor_y);
    inv_on[1] = 0;
    move_freddie(dir, 0);
    spawn_bird();
    draw_bird();
    if (phase_no == 0)
        draw_freddie();
}
static void check_bird(void)
{
    if (phase_no != 0) return;
    if (!inv_on[1]) return;
    if (pcursor_x == cursor_x
        && pcursor_y == cursor_y)
        bird_hit();
}
static void shout(void)
{
    pat[15] = 7;
    if (act_cool > 0) return;
    act_cool = 90;
    sfx_flag();
    if (inv_on[1] && pcursor_y == cursor_y) {
        draw_cell(pcursor_x, pcursor_y);
        set_msg("PASSARO ESPANTADO");
        spawn_bird();
        draw_bird();
        draw_freddie();
    } else
        set_msg("FREDDIE!");
}
static int fall_period(int input)
{
    int p;
    p = pat[3];
    if (pat[11]) p -= 3;
    if (input & MOVE_UP) p = p * 2;
    if (input & MOVE_DOWN) {
        p = p / 2;
        if (p < 4) p = 4;
    }
    return p;
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    fire = (input & MOVE_FIRE) ? 1 : 0;
    if (act_cool > 0) act_cool--;
    if (phase_no == 2) {
        fire_prev = fire;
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
            setup_round();
            draw_arena();
            set_msg("SALVE O FREDDIE");
            hud_dirty = 1;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_RIGHT) {
                move_freddie(1, 0);
                pat[15] = 5;
                move_cool = 5;
            } else if (input & MOVE_LEFT) {
                move_freddie(-1, 0);
                pat[15] = 5;
                move_cool = 5;
            }
        }
        if (input & MOVE_UP) {
            if (pat[15] != 6) pat[15] = 6;
        }
        if (fire && !fire_prev)
            shout();
        fire_prev = fire;
        check_bird();
        if (phase_no == 0) {
            /* passaro cruza o ceu */
            pat[13]++;
            if (pat[13] >= pat[7]) {
                pat[13] = 0;
                draw_cell(pcursor_x, pcursor_y);
                if (cursor_x == pcursor_x
                    && cursor_y == pcursor_y)
                    draw_freddie();
                pcursor_x += pat[5] ? 1 : -1;
                if (pcursor_x < 0 || pcursor_x > 15) {
                    spawn_bird();
                } else {
                    inv_x[1] =
                        (unsigned char)pcursor_x;
                }
                draw_bird();
                check_bird();
            }
        }
        if (phase_no == 0) {
            /* rajadas de vento */
            stun_no[1]++;
            if (stun_no[1] >= 150) {
                stun_no[1] = 0;
                pat[2] = (unsigned char)rnd(3);
                pat[15] = 4;
                if (pat[2] == 0)
                    set_msg("VENTO <<");
                else if (pat[2] == 2)
                    set_msg("VENTO >>");
                else
                    set_msg("SEM VENTO");
            }
            stun_no[2]++;
            if (stun_no[2] >= 36) {
                stun_no[2] = 0;
                if (pat[2] == 0)
                    move_freddie(-1, 0);
                else if (pat[2] == 2)
                    move_freddie(1, 0);
                check_bird();
            }
        }
        if (phase_no == 0) {
            pat[9]++;
            if (pat[9] >= fall_period(input)) {
                pat[9] = 0;
                move_freddie(0, 1);
                check_bird();
            }
        }
        if (phase_no == 0) {
            stun_no[0]++;
            if (stun_no[0] >= 30) {
                stun_no[0] = 0;
                if (time_left > 0) time_left--;
                hud_dirty = 1;
                if (time_left == 0)
                    end_fall(3);
                else if (time_left == 3)
                    set_msg("FRIO APERTANDO!");
            }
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
    panel_line(0, "SAVE FREDDIE", C_ACC);
    panel_line(1, "CAIU DO AVIAO", C_TXT);
    panel_line(2, "SEM PARAQUEDAS", C_TXT);
    panel_line(3, "GUIE AO BURACO", C_TXT);
    panel_line(4, "GELO CUSTA VIDA", C_ACC);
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
    panel_line(1, "OP GUIA FREDDIE", C_TXT);
    panel_line(2, "A FREIA A QUEDA", C_ACC);
    panel_line(3, "Z MERGULHA", C_TXT);
    panel_line(4, "M GRITA PASSARO", C_TXT);
    panel_line(5, "VENTO EMPURRA", C_ACC);
    panel_line(6, "CENTRO VALE 50", C_TXT);
    panel_line(7, "GELO PERDE VIDA", C_TXT);
    panel_line(8, "FRIO TEM TEMPO", C_ACC);
    panel_line(9, "COTA DE RESGATES", C_TXT);
    panel_line(10, "Q INERTE", C_TXT);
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
    round_no = 23101;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 8; nsym_no = 6;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("SALVE O FREDDIE");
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