/*
 * DEFLEXX II ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * TUROK: ORIGINS, shooter da Saber
 * Interactive anunciado para
 * PlayStation 5, Xbox Series X/S,
 * Nintendo Switch 2 e PC (Steam/
 * Epic), lancamento previsto para
 * a primavera de 2027 nas
 * descricoes publicas (guerreiros
 * Turok contra dinossauros e ameaca
 * alienigena, cooperativo) -- nao
 * ha edicao ZX81 dele. O substituto
 * e DEFLEXX II, classico com edicao
 * ZX81 confirmada em descricoes
 * publicas: consta da lista publica
 * de jogos do ZX81 (DK'Tronics,
 * 1981, 16K, na fita Deflexx I & II),
 * a linha do Deflex de Jeff Minter
 * (Llamasoft), tambem em PET/VIC-20/
 * ZX Spectrum. Titulo e slug
 * deflexx-ii conferidos com grep -i
 * contra as pastas do repositorio
 * (414 titulos) e contra o
 * CATALOGO-ZX81.md: ausentes dos
 * dois (so o Deflexx I, ja
 * convertido). Pasta reservada com
 * mkdir na sequencia 105, sem
 * colidir com as demais.
 * Recriacao original a partir da
 * descricao publica da mecanica,
 * sem ROM, codigo ou arte copiados:
 * bola ricocheteando so em direcoes
 * cardinais e rebatendo a 180 graus
 * nas bordas; o botao faz surgir um
 * defletor (/ ou barra invertida)
 * na posicao da bola, desviando-a
 * de 90 graus; o defletor fica na
 * tela e inverte a cada batida; o
 * objetivo e guiar a bola ate o
 * alvo antes do limite de tempo.
 * Adaptacao declarada do II: as
 * descricoes publicas nao detalham
 * a diferenca para o I, entao esta
 * conversao adota as variacoes
 * descritas nas edicoes posteriores
 * do Deflex -- alvos multiplos
 * numerados tocados em ordem e
 * paredes pre-colocadas -- para se
 * distinguir do Deflexx I ja
 * convertido (um alvo, sem paredes).
 * Teclado O poe /, P poe barra
 * invertida; joystick 1 esquerda/
 * cima/fogo poe /, direita/baixo
 * (Q=baixo) poe barra invertida.
 * Habilidade 0-6 com A e alvos
 * 3/4 com 2 no titulo.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 105, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, Q=baixo do joystick 1,
 * quem comeca escolhe teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, painel em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos.
 */
#include <string.h>
#include <arch/z80.h>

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
 * alien vermelho, chao verde */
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
    return (unsigned char)~z80_inp(0x40);
}

int control_joystick_mode;
static int input_fire_joy;
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 */
    static const unsigned char latch[13] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD};
    static const unsigned char mask[13] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10};
    static const char chars[13] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 13; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 13; i++)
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
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (!control_joystick_mode) {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xDF) & 0x02) {
            held_m = 1;
            input_fire_key = 1;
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

static void ay_noise(int period, int vol)
{
    ay_write(6, (unsigned char)(period & 0x1F));
    ay_write(10, (unsigned char)vol);
}

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
    ay_noise(16, 0);
}

static void beep(int period, int vol, int frames)
{
    int i;
    ay_tone(0, period, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_tone(0, 0, 0);
}

static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    if (kind == 4)
        ay_noise(12, 8);
    beep(per[kind], 10, kind == 3 ? 6 : 3);
    if (kind == 4)
        ay_noise(16, 0);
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
/* ---------------- o jogo: DEFLEXX II ----------------
 * Bola em grade 16x16, direcoes
 * cardinais, rebate 180 graus em
 * borda/parede. O/P (ou joystick)
 * poe defletor / ou barra
 * invertida na celula da bola,
 * desviando 90 graus; o defletor
 * fica e inverte a cada batida
 * (inclusive a da colocacao).
 * Toque os alvos numerados em
 * ordem antes do tempo acabar. */
#if defined(SG6)
#define COL_BG     4
#define COL_WALL   2
#define COL_BALL   1
#define COL_SLASH  1
#define COL_BACK   3
#define COL_TGT    0
#define COL_CUR    3
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0)
 * sobre fundo branco (1), ZX81 */
#define COL_BG     1
#define COL_WALL   0
#define COL_BALL   0
#define COL_SLASH  0
#define COL_BACK   0
#define COL_TGT    0
#define COL_CUR    0
#else
/* CG6: campo azul, paredes
 * vermelhas, bola e / amarelos,
 * barra invertida vermelha,
 * alvos verdes, atual amarelo */
#define COL_BG     2
#define COL_WALL   3
#define COL_BALL   1
#define COL_SLASH  1
#define COL_BACK   3
#define COL_TGT    0
#define COL_CUR    1
#endif

#define MAXOPP 12
#define MAXPICK 8
#define NTGT 4
#define GRID_W 16
#define GRID_H 16
#define CELL_W 8
#define CELL_H 8
#define PLAY_Y 32
#define DIR_R 0
#define DIR_D 1
#define DIR_L 2
#define DIR_U 3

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
int treasure_x[MAXPICK], treasure_y[MAXPICK];
unsigned char treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
unsigned char guard_state[MAXOPP];
unsigned char guard_speed[MAXOPP];
unsigned char maze_cells[32];
unsigned char defl_cells[64];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
/* paredes: 2 layouts (nivel par/impar) */
static const unsigned char wall_rows[2][32] = {
    {0x00,0x00, 0x00,0x00, 0x20,0x00, 0x20,0x00,
     0x20,0x00, 0x20,0x00, 0x00,0x18, 0x00,0x00,
     0x00,0x00, 0x00,0x00, 0x00,0x04, 0x00,0x04,
     0x00,0x04, 0x00,0x04, 0x00,0x00, 0x00,0x00},
    {0x00,0x00, 0x00,0x00, 0x00,0x02, 0x00,0x02,
     0x00,0x02, 0x00,0x02, 0x18,0x00, 0x00,0x00,
     0x00,0x00, 0x00,0x00, 0x08,0x00, 0x08,0x00,
     0x08,0x00, 0x08,0x00, 0x00,0x00, 0x00,0x00}
};
static const int tgt_spots[2][NTGT][2] = {
    {{14,2},{2,13},{14,13},{2,2}},
    {{2,2},{14,13},{2,13},{14,2}}
};
static const int dir_dx[4] = {1,0,-1,0};
static const int dir_dy[4] = {0,1,0,-1};
static unsigned char defl_grid[GRID_W * GRID_H];
static int tgt_x[NTGT], tgt_y[NTGT];
static unsigned char tgt_on[NTGT];
static int ball_dir, cur_tgt, n_tgt, n_defl;
static int prev_cell_x, prev_cell_y;
static int msg_timer, tone_timer, noise_on;
static int header_key, bottom_key;
static int ball_cd, time_frames, charges;
static int next_extra, prev_joy;
static int field_dirty, last_defl_x, last_defl_y;
static int sync_dirty;
static unsigned int rng_state;
static char msg_buf[24];

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFFU;
}

static int iabs(int v) { return v < 0 ? -v : v; }

static void box_log(int x, int y, int w, int h,
                    unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = w >> 1;
    if (ew < 1) ew = 1;
    eh = h >> 2;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
#else
    rect(x, y, w, h, c);
#endif
}

static int layout_no(void)
{
    return (level_no - 1) & 1;
}

static int is_wall(int x, int y)
{
    if (x < 0 || x >= GRID_W || y < 0 || y >= GRID_H)
        return 1;
    return (wall_rows[layout_no()][y * 2 + (x >> 3)]
            >> (x & 7)) & 1;
}

static int ball_interval(void)
{
    int v = 12 - skill_mode - (level_no - 1);
    if (v < 5) v = 5;
    return v;
}

/* defletor 1=/ 2=barra invertida:
 * / : R->U U->R L->D D->L
 * \ : R->D D->R L->U U->L */
static int deflect(int dir, int kind)
{
    if (kind == 1) {
        if (dir == DIR_R) return DIR_U;
        if (dir == DIR_U) return DIR_R;
        if (dir == DIR_L) return DIR_D;
        return DIR_L;
    }
    if (dir == DIR_R) return DIR_D;
    if (dir == DIR_D) return DIR_R;
    if (dir == DIR_L) return DIR_U;
    return DIR_L;
}

static void sync_score(void)
{
    int i, x, y, gi;
    if (score > hi_score)
        hi_score = score;
    round_no = 10500 + level_no;
    quota_no = n_tgt;
    treasure_left = n_tgt - wave_kills;
    if (treasure_left < 0) treasure_left = 0;
    time_left = time_frames / 30;
    timer_no = time_left;
    lamp_left = charges;
    phase_no = cur_tgt;
    invuln_no = 0;
    treasure_got = wave_kills;
    clues_no = players_mode;
    speed_no = ball_interval();
    reveal_no = n_defl;
    enemy_no = n_defl;
    guard_no = n_defl;
    alien_no = n_defl;
    bomb_no = n_defl;
    bullet_no = shots_no;
    landed_no = deaths;
    facing_no = ball_dir;
    ball_dx = dir_dx[ball_dir];
    ball_dy = dir_dy[ball_dir];
    player_x = cell_x * CELL_W;
    player_y = PLAY_Y + cell_y * CELL_H;
    exit_open = (cur_tgt >= n_tgt - 1) ? 1 : 0;
    if (sync_dirty) {
    sync_dirty = 0;
    for (i = 0; i < 32; i++)
        maze_cells[i] = wall_rows[layout_no()][i];
    for (i = 0; i < 64; i++)
        defl_cells[i] = 0;
    gi = 0;
    for (y = 0; y < GRID_H; y++)
        for (x = 0; x < GRID_W; x++) {
            int v = defl_grid[y * GRID_W + x];
            int idx = y * GRID_W + x;
            if (v)
                defl_cells[idx >> 2] |=
                    (unsigned char)(v << ((idx & 3) * 2));
            if (v && gi < MAXOPP) {
                guard_x[gi] = x;
                guard_y[gi] = y;
                guard_state[gi] = (unsigned char)v;
                guard_speed[gi] =
                    (unsigned char)speed_no;
                gi++;
            }
        }
    for (i = gi; i < MAXOPP; i++) {
        guard_x[i] = -20;
        guard_y[i] = -20;
        guard_state[i] = 0;
        guard_speed[i] = 1;
    }
    }
    for (i = 0; i < MAXPICK; i++) {
        if (i < NTGT) {
            treasure_x[i] = tgt_x[i];
            treasure_y[i] = tgt_y[i];
            if (!tgt_on[i] || i >= n_tgt)
                treasure_state[i] = 0;
            else if (i == cur_tgt)
                treasure_state[i] = 2;
            else
                treasure_state[i] = 1;
        } else {
            treasure_x[i] = -20;
            treasure_y[i] = -20;
            treasure_state[i] = 0;
        }
    }
    if (cur_tgt < NTGT) {
        target_x = tgt_x[cur_tgt];
        target_y = tgt_y[cur_tgt];
        exit_x = target_x;
        exit_y = target_y;
        dist_no = iabs(target_x - cell_x)
                + iabs(target_y - cell_y);
    }
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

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
    msg_timer = 45;
    msg_id++;
}

/* desenhos proprios: bola,
 * defletores diagonais, alvos */
static void draw_ball_at(int cx, int cy)
{
    int x = cx * CELL_W;
    int y = PLAY_Y + cy * CELL_H;
    box_log(x + 2, y + 1, 4, 2, COL_BALL);
    box_log(x + 1, y + 3, 6, 3, COL_BALL);
    box_log(x + 2, y + 6, 4, 2, COL_BALL);
}

static void draw_defl_at(int cx, int cy, int kind)
{
    int x = cx * CELL_W;
    int y = PLAY_Y + cy * CELL_H;
    unsigned char c = (kind == 1) ? COL_SLASH : COL_BACK;
    if (kind == 1) {          /* / */
        box_log(x + 6, y, 2, 2, c);
        box_log(x + 4, y + 2, 2, 2, c);
        box_log(x + 2, y + 4, 2, 2, c);
        box_log(x, y + 6, 2, 2, c);
    } else {                  /* barra invertida */
        box_log(x, y, 2, 2, c);
        box_log(x + 2, y + 2, 2, 2, c);
        box_log(x + 4, y + 4, 2, 2, c);
        box_log(x + 6, y + 6, 2, 2, c);
    }
}

static void draw_cell(int cx, int cy)
{
    int x = cx * CELL_W;
    int y = PLAY_Y + cy * CELL_H;
    int i, v;
    box_log(x, y, CELL_W, CELL_H, COL_BG);
    if (is_wall(cx, cy)) {
        box_log(x, y, CELL_W, CELL_H, COL_WALL);
        box_log(x + 1, y + 1, 2, 2, COL_BG);
        box_log(x + 5, y + 5, 2, 2, COL_BG);
        return;
    }
    for (i = 0; i < n_tgt; i++)
        if (tgt_on[i] && tgt_x[i] == cx
            && tgt_y[i] == cy) {
            unsigned char c = (i == cur_tgt)
                ? COL_CUR : COL_TGT;
            char num[2];
            box_log(x, y, CELL_W, 1, c);
            box_log(x, y + CELL_H - 1, CELL_W, 1, c);
            box_log(x, y, 1, CELL_H, c);
            box_log(x + CELL_W - 1, y, 1, CELL_H, c);
            num[0] = (char)('1' + i);
            num[1] = 0;
#ifndef SG6
            draw_text_xy(x + 3, y + 2, num, c, 1);
#else
            box_log(x + 3, y + 3, 2, 3, c);
#endif
        }
    v = defl_grid[cy * GRID_W + cx];
    if (v)
        draw_defl_at(cx, cy, v);
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " VIDAS ", lives);
    panel_line(1, buf, C_ACC);
}

static void draw_bottom(void)
{
    char buf[40];
    if (msg_timer > 0) {
        panel_line(11, msg_buf, C_ACC);
        return;
    }
    buf[0] = 0;
    pair(buf, "A", cur_tgt + 1);
    pair(buf, "/", n_tgt);
    pair(buf, " DEF", charges);
    pair(buf, " T", time_left);
    panel_line(11, buf, C_TXT);
}

static void draw_field(void)
{
    int hk, bk, cx, cy;
    sync_score();
    hk = (int)score * 7 + lives * 131 + level_no * 4;
    if (hk != header_key) {
        draw_header();
        header_key = hk;
    }
    if (field_dirty) {
        field_dirty = 0;
        for (cy = 0; cy < GRID_H; cy++)
            for (cx = 0; cx < GRID_W; cx++)
                draw_cell(cx, cy);
    } else {
        draw_cell(prev_cell_x, prev_cell_y);
        draw_cell(last_defl_x, last_defl_y);
        draw_cell(cell_x, cell_y);
    }
    draw_ball_at(cell_x, cell_y);
    prev_cell_x = cell_x;
    prev_cell_y = cell_y;
    bk = msg_id * 1000 + (msg_timer > 0 ? 500 : 0)
        + charges * 30 + cur_tgt * 7 + time_left;
    if (bk != bottom_key) {
        draw_bottom();
        bottom_key = bk;
    }
}

static void draw_scene_title(void)
{
    int i;
    box_log(0, 0, 128, 80, COL_BG);
    for (i = 0; i < 8; i++)
        box_log(4 + i * 16, 6 + (i & 1) * 5, 2, 2,
                COL_BALL);
    /* bola, defletores e alvo grandes */
    box_log(14, 34, 16, 6, COL_BALL);
    box_log(10, 40, 24, 10, COL_BALL);
    box_log(14, 50, 16, 6, COL_BALL);
    for (i = 0; i < 5; i++)
        box_log(48 + i * 4, 54 - i * 5, 4, 5,
                COL_SLASH);
    for (i = 0; i < 5; i++)
        box_log(76 + i * 4, 30 + i * 5, 4, 5,
                COL_BACK);
    box_log(104, 34, 18, 3, COL_TGT);
    box_log(104, 55, 18, 3, COL_TGT);
    box_log(104, 34, 3, 24, COL_TGT);
    box_log(119, 34, 3, 24, COL_TGT);
    box_log(110, 42, 6, 8, COL_CUR);
    box_log(0, 74, 128, 3, COL_WALL);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[6] = {
        "DEFLEXX II", "ZX81 DKTRONICS",
        "DESVIE A BOLA", "ALVOS EM ORDEM",
        "DEFLETOR INVERTE", "M COMECA"};
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 6, 5);
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "HAB ", skill_mode);
    pair(buf, " ALVOS ", players_mode);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "O POE / P POE BARRA",
        "JOY ESQ CIMA FOGO /",
        "JOY DIR BAIXO BARRA",
        "Q=BAIXO NO JOY",
        "ALVOS 1 2 3 4 ORDEM",
        "TEMPO POR ALVO",
        "ENTER PAUSA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "NIVEL ", level_no);
    pair(buf, " ALVOS ", hits_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, level_no >= 3 ? "MESTRE DO DESVIO"
               : hits_no >= 8 ? "BOLA DOMADA"
               : level_no >= 2 ? "PASSOU DE NIVEL"
                                : "TREINE MAIS",
               C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void tone_set(int period, int vol, int frames,
                     int noise)
{
    ay_tone(0, period, vol);
    if (noise) {
        ay_noise(10, 9);
        noise_on = 1;
    }
    tone_timer = frames;
}

static int target_time(void)
{
    int v = 900 - (level_no - 1) * 60
          - skill_mode * 30;
    if (v < 450) v = 450;
    return v;
}

static void reset_ball(void)
{
    cell_x = 1;
    cell_y = 8;
    ball_dir = DIR_R;
    ball_cd = ball_interval() * 2;
    prev_cell_x = cell_x;
    prev_cell_y = cell_y;
}

static void init_positions(void)
{
    int i, lay;
    lay = layout_no();
    for (i = 0; i < GRID_W * GRID_H; i++)
        defl_grid[i] = 0;
    n_defl = 0;
    last_defl_x = 0;
    last_defl_y = 0;
    for (i = 0; i < NTGT; i++) {
        tgt_x[i] = tgt_spots[lay][i][0];
        tgt_y[i] = tgt_spots[lay][i][1];
        tgt_on[i] = 1;
    }
    cur_tgt = 0;
    wave_kills = 0;
    sync_dirty = 1;
    reset_ball();
}

static void start_level(void)
{
    n_tgt = players_mode;
    quota_no = n_tgt;
    charges = 40;
    prev_joy = 0;
    time_frames = target_time();
    header_key = -999;
    bottom_key = -999;
    init_positions();
    field_dirty = 1;
    spawn_no++;
    clear_screen();
    sync_score();
    draw_field();
}

static void start_game(void)
{
    score = 0;
    level_no = 1;
    kills_no = 0;
    hits_no = 0;
    shots_no = 0;
    deaths = 0;
    cross_no = 0;
    spawn_no = 0;
    landed_no = 0;
    scroll_no = 0;
    end_reason = 0;
    tone_timer = 0;
    noise_on = 0;
    next_extra = 2000;
    lives = 3;
    game_state = 2;
    start_level();
    set_msg("ALVO 1!");
    draw_field();
}

static void setup_game(void)
{
    games++;
    rng_state = (unsigned int)(105082 + frame_no * 97
                               + games * 7919);
    (void)rnd();
    cur_player = 0;
    start_game();
    sfx_flag();
}

static void game_over(void)
{
    sync_score();
    game_state = 5;
    draw_game_over();
    sfx_bad();
}

static void add_score(int pts)
{
    score += pts;
    if ((int)score >= next_extra) {
        next_extra += 2000;
        if (lives < 5) {
            lives++;
            set_msg("VIDA EXTRA!");
        }
    }
}

static void lose_life(void)
{
    lives--;
    deaths++;
    end_reason = 2;
    tone_set(420, 10, 5, 1);
    if (lives <= 0) {
        lives = 0;
        sync_score();
        game_over();
        return;
    }
    set_msg("TEMPO ESGOTADO!");
    time_frames = target_time();
    reset_ball();
    field_dirty = 1;
}

static void level_clear(void)
{
    score += 200;
    cross_no++;
    level_no++;
    set_msg("NIVEL COMPLETO!");
    tone_set(128, 10, 6, 0);
    start_level();
    set_msg("ALVO 1!");
    draw_field();
}

static void place_deflector(int kind)
{
    int idx;
    idx = cell_y * GRID_W + cell_x;
    if (defl_grid[idx]) {
        set_msg("JA TEM DEFLETOR");
        tone_set(500, 8, 3, 0);
        return;
    }
    if (charges <= 0) {
        set_msg("SEM DEFLETORES!");
        tone_set(500, 8, 3, 0);
        return;
    }
    charges--;
    shots_no++;
    n_defl++;
    ball_dir = deflect(ball_dir, kind);
    /* o defletor fica invertido apos
     * a batida da colocacao */
    defl_grid[idx] = (unsigned char)(3 - kind);
    last_defl_x = cell_x;
    last_defl_y = cell_y;
    sync_dirty = 1;
    tone_set(kind == 1 ? 170 : 220, 9, 2, 0);
}

static void hit_target(void)
{
    tgt_on[cur_tgt] = 0;
    wave_kills++;
    hits_no++;
    kills_no++;
    add_score(100 + time_left * 2);
    cur_tgt++;
    field_dirty = 1;
    if (cur_tgt >= n_tgt) {
        level_clear();
        return;
    }
    time_frames = target_time();
    set_msg("ALVO CERTO!");
    tone_set(140, 10, 3, 0);
}

static void step_ball(void)
{
    int nx, ny, v;
    nx = cell_x + dir_dx[ball_dir];
    ny = cell_y + dir_dy[ball_dir];
    if (is_wall(nx, ny)) {
        /* rebate a 180 graus */
        ball_dir = (ball_dir + 2) & 3;
        tone_set(300, 6, 1, 0);
        return;
    }
    cell_x = nx;
    cell_y = ny;
    if (cur_tgt < n_tgt && tgt_on[cur_tgt]
        && cell_x == tgt_x[cur_tgt]
        && cell_y == tgt_y[cur_tgt]) {
        hit_target();
        return;
    }
    v = defl_grid[cell_y * GRID_W + cell_x];
    if (v) {
        ball_dir = deflect(ball_dir, v);
        defl_grid[cell_y * GRID_W + cell_x] =
            (unsigned char)(3 - v);
        last_defl_x = cell_x;
        last_defl_y = cell_y;
        sync_dirty = 1;
        tone_set(200, 7, 1, 0);
    }
}

static void play_frame(int input)
{
    int joy;
    if (tone_timer > 0) {
        tone_timer--;
        if (tone_timer == 0) {
            ay_tone(0, 0, 0);
            if (noise_on) {
                ay_noise(16, 0);
                noise_on = 0;
            }
        }
    }
    if (msg_timer > 0) msg_timer--;
    scroll_no++;
    time_frames--;
    if (time_frames <= 0) {
        lose_life();
        if (game_state != 2) return;
        draw_field();
        return;
    }
    /* colocacao de defletor */
    if (control_joystick_mode) {
        joy = input & (MOVE_LEFT | MOVE_RIGHT
                       | MOVE_UP | MOVE_DOWN
                       | MOVE_FIRE);
        if ((joy & (MOVE_LEFT | MOVE_UP | MOVE_FIRE))
            && !(prev_joy
                 & (MOVE_LEFT | MOVE_UP | MOVE_FIRE)))
            place_deflector(1);
        else if ((joy & (MOVE_RIGHT | MOVE_DOWN))
            && !(prev_joy
                 & (MOVE_RIGHT | MOVE_DOWN)))
            place_deflector(2);
        prev_joy = joy;
    } else {
        if (ev_char == 'O')
            place_deflector(1);
        else if (ev_char == 'P')
            place_deflector(2);
    }
    ball_cd--;
    if (ball_cd <= 0) {
        ball_cd = ball_interval();
        step_ball();
        if (game_state != 2) return;
    }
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
    round_no = 10501;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 2;
    players_mode = 4;          /* alvos por nivel */
    cur_player = 0;
    lives = 3;
    level_no = 1;
    n_tgt = 4;
    charges = 40;
    time_frames = 900;
    init_positions();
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
                skill_mode++;
                if (skill_mode > 6) skill_mode = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode = 7 - players_mode;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1 || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title();
                game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == '[') {
                game_state = 2;
                field_dirty = 1;
                header_key = -999;
                bottom_key = -999;
                draw_field();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else if (ev_char == '['
                     && !control_joystick_mode) {
                game_state = 3;
                panel_line(5, "PAUSA", C_ACC);
            } else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
