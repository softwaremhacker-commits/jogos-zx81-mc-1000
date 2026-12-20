/*
 * MINES OF SATURN ZX81 -> CCE MC-1000
 * TROCA DECLARADA: o pedido era
 * Mina the Hollower, action-adventure
 * da Yacht Club Games lancado em 2026
 * para Linux, macOS, Nintendo Switch,
 * Switch 2, PlayStation 5, Windows e
 * Xbox Series X/S, sem edicao ZX81.
 * O substituto e MINES OF SATURN,
 * classico com edicao ZX81 16K
 * (Mikro-Gen/Saturnsoft, 1982;
 * descricoes publicas: tempestade de
 * radiacao forca pouso perto de base
 * de mineracao abandonada e e preciso
 * achar cristais de dilitio para
 * reabastecer a nave; a continuacao
 * era Return to Earth). Slug
 * "mines-of-saturn" e titulo "Mines of
 * Saturn" ausentes dos 406 titulos do
 * repositorio e do catalogo
 * (conferido com grep -i no titulo e
 * no slug), reservado na sequencia
 * 103 sem colisao com os demais
 * titulos dela. Recriacao original a
 * partir da descricao publica, sem
 * ROM, codigo, arte ou texto
 * copiados: as 6 minas sao novas e o
 * adventure de texto vira exploracao
 * em grade (adaptacao declarada).
 * Regras: recolher todos os cristais
 * da mina e voltar a nave antes do
 * oxigenio acabar; aranhas patrulham
 * a cada 4 turnos e encostar mata;
 * arma de raio zap aranha no alcance
 * 6; remos cruzam agua; ponte fragil
 * quebra ao sair dela; radiacao
 * consome 5 de oxigenio; cristal 100,
 * aranha 50, mina 200+oxigenio, vida
 * extra a cada 1000. No titulo, A gira
 * a mina inicial de 1 a 6 e 2 alterna
 * normal/treino (9 vidas, oxigenio
 * em dobro). Adaptacoes declaradas:
 * grade em vez de texto, minas e
 * numero delas, oxigenio por turno,
 * aranhas, arma, remos, ponte,
 * radiacao, pontuacao e treino.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 103, conjunto ZX 81 - MC 1000.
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
    x = (64 - (slen(s) << 2)) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - (slen(s) << 3)) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row << 2, s, c);
#else
    text_at(row << 4, s, c);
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
    /* H M 9 T espaco ENTER A Z 2 O P Y 1 R I Q */
    static const unsigned char latch[16] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFB, 0xFD, 0xFD};
    static const unsigned char mask[16] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x04, 0x02, 0x04};
    static const char chars[16] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'R', 'I', 'Q'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 16; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 16; i++)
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
int held_i, held_q;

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
    held_i = held_q = 0;
    if (!control_joystick_mode) {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) held_o = 1;
        if (scan_line(0xFE) & 0x04) held_p = 1;
        if (scan_line(0xFD) & 0x01) held_a = 1;
        if (scan_line(0xFB) & 0x08) held_z = 1;
        if (scan_line(0xFD) & 0x02) held_i = 1;
        if (scan_line(0xFD) & 0x04) held_q = 1;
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
static void small_text_at(int pos, const char *s,
                          unsigned char c)
{
#ifdef SG6
    text_at(pos, s, c);
#else
    int x;
    rect(0, pos, 128, 8, C_BG);
    x = (128 - (slen(s) << 2)) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 1, s, c, 1);
#endif
}

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}
/* ---------------- o jogo: MINES OF SATURN ----------------
 * Pouso forcado perto de uma base de
 * mineracao abandonada: explorar 6
 * minas originais, recolher os
 * cristais de dilitio e voltar a nave
 * antes que o oxigenio acabe.
 * Aranhas patrulham (tiro de raio as
 * zap), remos cruzam a agua, ponte
 * fragil quebra ao sair dela e
 * radiacao consome oxigenio. */
#if defined(SG6)
#define COL_BG     4
#define COL_WALL   2
#define COL_CRYST  1
#define COL_PLAYER 0
#define COL_HEAD   1
#define COL_SHIP   1
#define COL_SPIDER 3
#define COL_WATER  0
#define COL_BRIDGE 1
#define COL_RAD    3
#define COL_ITEM   1
#elif defined(MONO)
/* RG6 fiel: entidades pretas (0) sobre
 * fundo branco (1), como no ZX81 */
#define COL_BG     1
#define COL_WALL   0
#define COL_CRYST  0
#define COL_PLAYER 0
#define COL_HEAD   0
#define COL_SHIP   0
#define COL_SPIDER 0
#define COL_WATER  0
#define COL_BRIDGE 0
#define COL_RAD    0
#define COL_ITEM   0
#else
/* CG6: fundo azul, rocha vermelha,
 * cristal amarelo, jogador verde */
#define COL_BG     2
#define COL_WALL   3
#define COL_CRYST  1
#define COL_PLAYER 0
#define COL_HEAD   1
#define COL_SHIP   1
#define COL_SPIDER 3
#define COL_WATER  0
#define COL_BRIDGE 1
#define COL_RAD    3
#define COL_ITEM   1
#endif

#define MAXOPP 4
#define MAXPICK 6
#define GW 16
#define GH 11
#define NLEVELS 6
#define CELL_EMPTY 0
#define CELL_WALL  1
#define CELL_CRYST 2
#define CELL_SHIP  3
#define CELL_WATER 4
#define CELL_BRIDGE 5
#define CELL_PIT   6
#define CELL_GUN   7
#define CELL_OARS  8
#define CELL_OXY   9
#define CELL_RAD   10
#define MAXSPIDER 4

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
int treasure_x[MAXPICK], treasure_y[MAXPICK];
unsigned char treasure_state[MAXPICK];
int guard_x[MAXOPP], guard_y[MAXOPP];
unsigned char guard_state[MAXOPP];
unsigned char guard_speed[MAXOPP];
unsigned char maze_cells[32];
unsigned char grid_cells[GW * GH];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;
int moves_no, pushes_no, drops_no, retries_no;
int start_level_no, par_no;

static unsigned char grid[GH][GW];
static int start_x, start_y;
static int moves_level, crystals_total, crystals_got;
static int oxygen_no, charges_no, oars_no;
static int spider_n, spider_x[MAXSPIDER];
static int spider_y[MAXSPIDER], spider_dir[MAXSPIDER];
static unsigned char spider_alive[MAXSPIDER];
static int prev_dir, repeat_no, prev_fire, prev_wait;
static int msg_timer, header_key, bottom_key;
static int field_dirty, tone_timer, noise_on;
static int dirty_n, dirty_x[8], dirty_y[8];
static int prev_px, prev_py, full_dirty, beam_on;
static int prev_sx[MAXSPIDER], prev_sy[MAXSPIDER];
static int next_extra;
static char msg_buf[24];

/* minas originais: # rocha, . piso,
 * P nave, C cristal, G arma de raio,
 * O remos, + oxigenio, W agua,
 * B ponte fragil, R radiacao,
 * X aranha horizontal, Y vertical.
 * Solucoes conferidas por busca:
 * 51/44/50/60/50/58 passos. */
static const unsigned char level_data[NLEVELS * GH * 8] = {
    0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x31,0x00,0x00,0x01,0x00,0x20,0x00,0x10,
    0x01,0x00,0x00,0x01,0x00,0x00,0x00,0x10,0x01,0x70,0x00,0x01,0xB0,0x00,0x00,0x10,
    0x01,0x00,0x00,0x11,0x01,0x11,0x11,0x11,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x10,
    0x01,0x20,0x00,0x00,0x10,0x01,0x00,0x10,0x01,0x00,0x00,0x00,0x10,0x01,0x20,0x10,
    0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x10,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x10,
    0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,
    0x31,0x00,0x10,0x00,0x00,0x20,0x00,0x10,0x01,0x00,0x10,0x00,0x00,0x00,0x00,0x10,
    0x01,0x08,0x10,0x00,0x44,0x44,0x04,0x10,0x01,0x00,0x10,0x01,0x04,0x00,0x04,0x10,
    0x01,0x00,0x00,0x00,0x04,0x02,0x04,0x10,0x01,0x50,0x00,0x00,0x44,0x44,0x04,0x10,
    0x01,0x50,0x00,0x00,0x00,0x00,0x00,0x10,0x01,0x20,0x00,0x00,0x0B,0x00,0x00,0x10,
    0x01,0x00,0x00,0x00,0x00,0x20,0x00,0x10,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,
    0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x31,0x00,0x00,0x01,0x00,0x20,0x00,0x10,
    0x01,0x70,0x00,0x01,0x00,0x00,0x00,0x10,0x01,0x00,0x00,0x01,0xAA,0xAA,0x00,0x10,
    0x11,0x01,0x11,0x01,0x0A,0xA0,0x20,0x10,0x01,0x00,0x00,0x00,0xAA,0xAA,0x00,0x10,
    0x01,0x20,0x00,0x00,0x00,0x00,0x00,0x10,0x01,0x00,0x00,0x11,0x10,0x11,0x01,0x10,
    0x01,0x90,0x00,0x11,0x00,0x00,0xC1,0x10,0x01,0x00,0x00,0x11,0x20,0x00,0x01,0x10,
    0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,
    0x31,0x00,0x01,0x00,0x00,0x20,0x00,0x10,0x01,0x00,0x01,0x40,0x44,0x04,0x00,0x10,
    0x01,0x07,0x01,0x40,0x00,0x04,0x0B,0x10,0x01,0x00,0x11,0x40,0x44,0x04,0x00,0x10,
    0x01,0x00,0x00,0x10,0x00,0x11,0x11,0x10,0x01,0x20,0x00,0x10,0x00,0x00,0x00,0x10,
    0x01,0x00,0x00,0x10,0x11,0x10,0x11,0x10,0x01,0x08,0x00,0x10,0x00,0x10,0x20,0x10,
    0x01,0x20,0x00,0x10,0x00,0x10,0x11,0x10,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,
    0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x31,0x00,0x00,0x01,0x00,0x20,0x00,0x10,
    0x01,0x10,0x00,0x01,0x00,0x00,0x00,0x10,0x01,0x10,0x00,0x11,0x01,0x11,0x10,0x11,
    0x01,0x10,0x00,0x00,0x00,0x01,0x00,0x10,0x01,0x10,0x11,0x01,0x01,0x01,0xB2,0x10,
    0x01,0x00,0x00,0x01,0x01,0x11,0x11,0x10,0x01,0x07,0x02,0x01,0x00,0x01,0x00,0x10,
    0x01,0x00,0x00,0x11,0x11,0x01,0x11,0x10,0x01,0x90,0x00,0x00,0x00,0x0B,0x20,0x10,
    0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,
    0x31,0x00,0x10,0x00,0x00,0x20,0x00,0x10,0x01,0x07,0x10,0x00,0x44,0x44,0x04,0x10,
    0x01,0x00,0x10,0x00,0x04,0x02,0x04,0x10,0x01,0x08,0x10,0x01,0x44,0x40,0x04,0x10,
    0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x10,0x01,0x20,0x00,0x00,0x01,0xAA,0x0A,0x10,
    0x01,0x00,0xB0,0x00,0x01,0x2A,0x0A,0x10,0x01,0x00,0x00,0x00,0x01,0xAA,0x0A,0x10,
    0x01,0x20,0x00,0x00,0x01,0x00,0x20,0x10,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,
};
static const unsigned char level_oxygen[NLEVELS] =
    {90, 100, 110, 120, 120, 140};

static int spiders_alive(void)
{
    int i, n;
    n = 0;
    for (i = 0; i < spider_n; i++)
        if (spider_alive[i])
            n++;
    return n;
}

static void sync_score(void)
{
    int x, y, i, n;
    if (score > hi_score)
        hi_score = score;
    round_no = 10300 + level_no;
    cell_x = player_x;
    cell_y = player_y;
    timer_no = moves_level;
    shots_no = pushes_no;
    cross_no = drops_no;
    hits_no = kills_no;
    treasure_got = crystals_got;
    treasure_left = crystals_total - crystals_got;
    time_left = oxygen_no;
    clues_no = oars_no;
    facing_no = prev_dir;
    speed_no = skill_mode;
    dist_no = moves_no;
    lamp_left = lives;
    phase_no = players_mode;
    invuln_no = retries_no;
    target_x = exit_x;
    target_y = exit_y;
    exit_open = treasure_left == 0 ? 1 : 0;
    reveal_no = 1;
    bullet_no = charges_no;
    wave_kills = landed_no;
    par_no = level_oxygen[level_no - 1];
    i = 0;
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++, i++) {
            grid_cells[i] = grid[y][x];
            if (i < 32)
                maze_cells[i] = grid[y][x];
        }
    n = spiders_alive();
    quota_no = n;
    enemy_no = n;
    guard_no = n;
    alien_no = n;
    bomb_no = n;
    for (i = 0; i < MAXOPP; i++) {
        if (i < spider_n && spider_alive[i]) {
            guard_x[i] = spider_x[i];
            guard_y[i] = spider_y[i];
            guard_state[i] = 1;
            guard_speed[i] =
                (unsigned char)spider_dir[i];
        } else {
            guard_x[i] = -20;
            guard_y[i] = -20;
            guard_state[i] = 0;
            guard_speed[i] = 1;
        }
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
    msg_timer = 60;
    msg_id++;
}

/* caixa em coordenadas logicas 128x192;
 * na SG6 vira elementos 64x48 */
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

/* celula da grade: CG6/RG6 8x12 px a
 * partir de (0,34); SG6 4x3 elementos
 * a partir de (0,8) */
static void cell_box(int cx, int cy, int dx, int dy,
                     int w, int h, unsigned char c)
{
#ifdef SG6
    int ew, eh;
    ew = (w + 1) >> 1;
    if (ew < 1) ew = 1;
    eh = (h + 2) >> 2;
    if (eh < 1) eh = 1;
    rect_el((cx << 2) + (dx >> 1),
            8 + cy + cy + cy + (dy >> 2),
            ew, eh, c);
#else
    rect((cx << 3) + dx,
         34 + (cy << 3) + (cy << 2) + dy, w, h, c);
#endif
}

static void mark_dirty(int x, int y)
{
    if (dirty_n < 8) {
        dirty_x[dirty_n] = x;
        dirty_y[dirty_n] = y;
        dirty_n++;
    }
}

static int spider_at(int x, int y)
{
    int i;
    for (i = 0; i < spider_n; i++)
        if (spider_alive[i]
            && spider_x[i] == x && spider_y[i] == y)
            return i;
    return -1;
}

/* formas das celulas: dx,dy,w,h,cor
 * (0 fundo 1 rocha 2 cristal 3 nave
 * 4 agua 5 ponte 6 radiacao 7 item
 * 8 aranha 9 jogador 10 capacete),
 * 255 termina cada forma */
static const unsigned char cell_col[11] = {
    COL_BG, COL_WALL, COL_CRYST, COL_SHIP,
    COL_WATER, COL_BRIDGE, COL_RAD, COL_ITEM,
    COL_SPIDER, COL_PLAYER, COL_HEAD
};
static const unsigned char cell_shapes[] =
    "\377"
    "\0\0\10\14\1\0\13\10\1\0\2\0\1\13\0\1\3\2\2\0\377"
    "\3\1\2\2\2\2\3\4\3\2\3\6\2\3\2\3\11\2\2\2\377"
    "\3\0\2\3\3\2\3\4\4\3\0\7\10\2\3\1\11\2\3\3\5\11\2\3\3\377"
    "\0\0\10\14\4\1\3\3\1\0\4\7\3\1\0\1\12\3\1\0\377"
    "\0\2\10\2\5\0\5\10\2\5\0\10\10\2\5\377"
    "\1\1\6\12\1\2\2\4\10\0\377"
    "\1\5\5\2\7\5\4\3\2\7\2\7\2\3\7\377"
    "\1\1\2\4\7\3\4\2\4\7\5\7\2\4\7\377"
    "\3\1\2\2\7\2\3\4\10\7\3\5\2\3\0\377"
    "\3\2\2\2\6\1\5\2\3\6\5\5\2\3\6\3\10\2\2\6\377";
static const unsigned char shape_off[11] = {
    0, 1, 22, 43, 69, 90, 106, 117, 133, 149, 165
};
static const unsigned char spider_shape[] =
    "\2\4\4\4\10\3\3\2\2\10\0\2\2\1\10"
    "\6\2\2\1\10\0\6\2\1\10\6\6\2\1\10"
    "\0\12\2\1\10\6\12\2\1\10\377";
static const unsigned char player_shape[] =
    "\2\1\4\4\12\3\2\2\2\0\2\5\4\3\11"
    "\1\5\1\3\11\6\5\1\3\11\2\10\2\4\11"
    "\5\10\2\4\11\377";

static void draw_shape(int x, int y,
                       const unsigned char *sh)
{
    while (*sh != 255) {
        cell_box(x, y, sh[0], sh[1], sh[2], sh[3],
                 cell_col[sh[4]]);
        sh += 5;
    }
}

static void draw_cell(int x, int y)
{
    unsigned char t = grid[y][x];
    cell_box(x, y, 0, 0, 8, 12, COL_BG);
    if (t == CELL_WALL) {
        draw_shape(x, y, cell_shapes + shape_off[1]);
        cell_box(x, y, (y & 1) ? 2 : 6, 0, 1, 11,
                 COL_BG);
    } else if (t >= 2 && t <= 10)
        draw_shape(x, y, cell_shapes + shape_off[t]);
    if (t == CELL_SHIP
        && crystals_got >= crystals_total)
        cell_box(x, y, 3, 4, 2, 2, COL_BG);
    if (spider_at(x, y) >= 0)
        draw_shape(x, y, spider_shape);
    if (x == player_x && y == player_y)
        draw_shape(x, y, player_shape);
}

static void draw_header(void)
{
    char buf[40];
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MINA", level_no);
    if (players_mode == 2)
        scat(buf, " TREINO");
    else
        pair(buf, " V", lives);
    pair(buf, " C", crystals_got);
    scat(buf, "/");
    pair(buf, "", crystals_total);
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
    pair(buf, "OXI ", oxygen_no);
    pair(buf, " RAIO ", charges_no);
    if (oars_no)
        scat(buf, " REMOS");
    panel_line(11, buf, C_TXT);
}

static void draw_field(void)
{
    int x, y, hk, bk, i;
    sync_score();
    hk = (int)score * 7 + lives * 131 + level_no * 4
        + crystals_got * 17 + players_mode;
    if (hk != header_key) {
        draw_header();
        header_key = hk;
    }
    if (field_dirty) {
        field_dirty = 0;
        if (full_dirty) {
            full_dirty = 0;
            beam_on = 0;
            box_log(0, 32, 128, 144, COL_BG);
            for (y = 0; y < GH; y++) {
                x = 0;
                while (x < GW) {
                    int x0;
                    if (grid[y][x] != CELL_WALL) {
                        draw_cell(x, y);
                        x++;
                        continue;
                    }
                    x0 = x;
                    while (x < GW
                           && grid[y][x] == CELL_WALL)
                        x++;
                    box_log(x0 << 3,
                            34 + (y << 3) + (y << 2),
                            (x - x0) << 3, 12, COL_WALL);
                    box_log(x0 << 3,
                            43 + (y << 3) + (y << 2),
                            (x - x0) << 3, 1, COL_BG);
                    for (hk = x0; hk < x; hk++)
                        if (((hk + y) & 1) == 0)
                            cell_box(hk, y, 6, 0, 1, 11,
                                     COL_BG);
                }
            }
            draw_cell(player_x, player_y);
        } else {
            for (i = 0; i < dirty_n; i++)
                draw_cell(dirty_x[i], dirty_y[i]);
            dirty_n = 0;
            draw_cell(prev_px, prev_py);
            for (i = 0; i < spider_n; i++) {
                if (prev_sx[i] >= 0)
                    draw_cell(prev_sx[i], prev_sy[i]);
                if (spider_alive[i])
                    draw_cell(spider_x[i],
                              spider_y[i]);
            }
            draw_cell(player_x, player_y);
        }
        prev_px = player_x;
        prev_py = player_y;
        for (i = 0; i < MAXSPIDER; i++) {
            if (i < spider_n && spider_alive[i]) {
                prev_sx[i] = spider_x[i];
                prev_sy[i] = spider_y[i];
            } else {
                prev_sx[i] = -1;
                prev_sy[i] = -1;
            }
        }
    }
    bk = msg_id * 1000 + (msg_timer > 0 ? 500 : 0)
        + oxygen_no * 10 + charges_no + oars_no * 100;
    if (bk != bottom_key) {
        draw_bottom();
        bottom_key = bk;
    }
}

/* cena do titulo/fim: Saturno com
 * aneis sobre a entrada da mina */
static const unsigned char scene_boxes[] =
    "\64\44\30\4\2\60\50\40\14\2\64\64\30\4\2\60\54\40\2\1\60\61\40\2\0\34\56\110\2\7\44\62\70\2\7\0\104\200\14\1\0\117\200\1\0\24\74\3\10\2\23\76\5\3\2\150\74\3\10\2\147\76\5\3\2\74\72\10\4\3\70\76\20\3\3\72\101\3\3\3\103\101\3\3\3\130\76\6\5\10\125\74\3\1\10\136\74\3\1\10\125\102\3\1\10\136\102\3\1\10\377";
static void draw_scene_title(void)
{
    const unsigned char *b;
    box_log(0, 32, 128, 48, COL_BG);
    b = scene_boxes;
    while (*b != 255) {
        box_log(b[0], b[1], b[2], b[3], cell_col[b[4]]);
        b += 5;
    }
}

static void draw_title(void)
{
    static const char *const ls[6] = {
        "MINES OF SATURN", "ZX81 16K",
        "POUSO FORCADO!", "ACHE O DILITIO",
        "VOLTE A NAVE", "M OU FOGO"};
    char buf[36];
    clear_screen();
    draw_scene_title();
    panel_lines(ls, 6, 5);
    buf[0] = 0;
    pair(buf, "MINA ", skill_mode);
    scat(buf, players_mode == 2 ? " TREINO"
                                : " NORMAL");
    panel_line(11, buf, C_ACC);
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    pair(buf, "MINA ", skill_mode);
    scat(buf, players_mode == 2 ? " TREINO"
                                : " NORMAL");
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[8] = {"AJUDA",
        "O P ESQ DIR", "I SOBE Q DESCE",
        "JOY: Y 1 I Q", "M OU FOGO ATIRA",
        "Z ESPERA", "REMOS CRUZAM AGUA",
        "PONTE QUEBRA"};
    clear_screen();
    panel_lines(ls, 8, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    draw_scene_title();
    panel_line(5, end_reason == 1 ? "VOCE DECOLOU!"
                                  : "SEM VIDAS",
               C_ACC);
    buf[0] = 0;
    pair(buf, "PTS ", (int)score);
    pair(buf, " REC ", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "MINA ", level_no);
    pair(buf, " MOV ", moves_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, end_reason == 1 ? "NAVE REABASTECIDA"
               : landed_no >= 4 ? "QUASE LA"
               : landed_no >= 2 ? "BOM GARIMPO"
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

static void load_level(void)
{
    int x, y, ci;
    int ch;
    moves_level = 0;
    crystals_got = 0;
    crystals_total = 0;
    spider_n = 0;
    oars_no = 0;
    oxygen_no = level_oxygen[level_no - 1];
    if (players_mode == 2)
        oxygen_no += oxygen_no;
    prev_dir = 2;
    repeat_no = 0;
    header_key = -999;
    bottom_key = -999;
    field_dirty = 1;
    full_dirty = 1;
    dirty_n = 0;
    ci = 0;
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++) {
            ch = level_data[((level_no - 1) * GH + y) * 8 + (x >> 1)];
            ch = (x & 1) ? (ch >> 4) : (ch & 15);
            grid[y][x] = CELL_EMPTY;
            if (ch == 1)
                grid[y][x] = CELL_WALL;
            else if (ch == 2) {
                grid[y][x] = CELL_CRYST;
                crystals_total++;
                if (ci < MAXPICK) {
                    treasure_x[ci] = x;
                    treasure_y[ci] = y;
                    treasure_state[ci] = 1;
                    ci++;
                }
            } else if (ch == 3) {
                grid[y][x] = CELL_SHIP;
                start_x = x;
                start_y = y;
                exit_x = x;
                exit_y = y;
                player_x = x;
                player_y = y;
            } else if (ch == 4)
                grid[y][x] = CELL_WATER;
            else if (ch == 5)
                grid[y][x] = CELL_BRIDGE;
            else if (ch == 7)
                grid[y][x] = CELL_GUN;
            else if (ch == 8)
                grid[y][x] = CELL_OARS;
            else if (ch == 9)
                grid[y][x] = CELL_OXY;
            else if (ch == 10)
                grid[y][x] = CELL_RAD;
            else if (ch >= 11) {
                if (spider_n < MAXSPIDER) {
                    spider_x[spider_n] = x;
                    spider_y[spider_n] = y;
                    spider_dir[spider_n] =
                        ch == 11 ? 2 : 4;
                    spider_alive[spider_n] = 1;
                    spider_n++;
                }
            }
        }
    for (; ci < MAXPICK; ci++) {
        treasure_x[ci] = exit_x;
        treasure_y[ci] = exit_y;
        treasure_state[ci] = 0;
    }
    spawn_no++;
    clear_screen();
    sync_score();
    draw_field();
}

static void start_game(void)
{
    score = 0;
    lives = players_mode == 2 ? 9 : 3;
    level_no = skill_mode;
    start_level_no = skill_mode;
    kills_no = 0;
    moves_no = 0;
    pushes_no = 0;      /* tiros */
    drops_no = 0;       /* cristais no total */
    retries_no = 0;
    deaths = 0;
    landed_no = 0;      /* minas limpas */
    charges_no = 0;
    end_reason = 0;
    tone_timer = 0;
    noise_on = 0;
    next_extra = 1000;
    prev_fire = 1;   /* a tecla que comecou
                      * nao atira */
    prev_wait = 0;
    game_state = 2;
    load_level();
    set_msg("ACHE O DILITIO!");
    draw_field();
}

static void setup_game(void)
{
    games++;
    cur_player = 0;
    start_game();
    sfx_flag();
}

static void game_over(void)
{
    sync_score();
    game_state = 5;
    draw_game_over();
    if (end_reason == 1)
        sfx_fanfare();
    else
        sfx_bad();
}

static void add_score(int pts)
{
    score += pts;
    if ((int)score >= next_extra) {
        lives++;
        next_extra += 1000;
        set_msg("VIDA EXTRA!");
    }
}

static void die(const char *why)
{
    deaths++;
    lives--;
    charges_no = 0;
    if (lives <= 0) {
        lives = 0;
        end_reason = 2;
        sync_score();
        game_over();
        return;
    }
    load_level();
    set_msg(why);
    tone_set(500, 10, 6, 1);
    draw_field();
}

static void retry_level(void)
{
    retries_no++;
    die("RECOMECOU!");
}

static void clear_mine(void)
{
    int bonus;
    bonus = 200 + oxygen_no;
    add_score(bonus);
    landed_no++;
    tone_set(128, 10, 6, 0);
    if (level_no >= NLEVELS) {
        end_reason = 1;
        game_over();
        return;
    }
    level_no++;
    load_level();
    set_msg("MINA LIMPA!");
    draw_field();
}

static int spider_passable(int x, int y, int self)
{
    unsigned char t;
    int i;
    if (x < 0 || x >= GW || y < 0 || y >= GH)
        return 0;
    t = grid[y][x];
    if (t != CELL_EMPTY && t != CELL_BRIDGE
        && t != CELL_RAD)
        return 0;
    for (i = 0; i < spider_n; i++)
        if (i != self && spider_alive[i]
            && spider_x[i] == x && spider_y[i] == y)
            return 0;
    return 1;
}

/* aranhas andam a cada 4 turnos do
 * jogador; encostar mata. Devolve 1
 * se o jogador morreu. */
static int move_spiders(void)
{
    int i, dx, dy, nx, ny, nd;
    for (i = 0; i < spider_n; i++) {
        if (!spider_alive[i])
            continue;
        dx = 0;
        dy = 0;
        if (spider_dir[i] == 1) dx = -1;
        if (spider_dir[i] == 2) dx = 1;
        if (spider_dir[i] == 3) dy = -1;
        if (spider_dir[i] == 4) dy = 1;
        nx = spider_x[i] + dx;
        ny = spider_y[i] + dy;
        if (!spider_passable(nx, ny, i)) {
            nd = spider_dir[i];
            if (nd == 1) nd = 2;
            else if (nd == 2) nd = 1;
            else if (nd == 3) nd = 4;
            else nd = 3;
            spider_dir[i] = nd;
            dx = -dx;
            dy = -dy;
            nx = spider_x[i] + dx;
            ny = spider_y[i] + dy;
            if (!spider_passable(nx, ny, i))
                continue;
        }
        spider_x[i] = nx;
        spider_y[i] = ny;
        if (nx == player_x && ny == player_y) {
            die("ARANHA!");
            return 1;
        }
    }
    return 0;
}

/* fim de um turno (passo, tiro ou
 * espera): oxigenio e aranhas.
 * Devolve 1 se morreu/limpou. */
static int advance_turn(void)
{
    oxygen_no--;
    if (oxygen_no <= 0) {
        oxygen_no = 0;
        die("SEM OXIGENIO!");
        return 1;
    }
    if ((moves_level & 3) == 0 && moves_level > 0) {
        if (move_spiders())
            return 1;
    }
    field_dirty = 1;
    draw_field();
    return 0;
}

/* um passo: dir 1 esq 2 dir 3 sobe
 * 4 desce. Mirar: tentar andar ja
 * vira o jogador, mesmo bloqueado. */
static void step_dir(int dir)
{
    int dx, dy, tx, ty;
    unsigned char t;
    prev_dir = dir;
    dx = 0;
    dy = 0;
    if (dir == 1) dx = -1;
    if (dir == 2) dx = 1;
    if (dir == 3) dy = -1;
    if (dir == 4) dy = 1;
    tx = player_x + dx;
    ty = player_y + dy;
    if (tx < 0 || tx >= GW || ty < 0 || ty >= GH)
        return;
    t = grid[ty][tx];
    if (t == CELL_WALL || t == CELL_PIT) {
        tone_set(500, 6, 2, 0);
        return;
    }
    if (t == CELL_WATER && !oars_no) {
        set_msg("PRECISA REMOS!");
        tone_set(500, 6, 2, 0);
        draw_field();
        return;
    }
    if (beam_on) {
        full_dirty = 1;
        beam_on = 0;
    }
    /* ponte fragil quebra ao sair */
    if (grid[player_y][player_x] == CELL_BRIDGE) {
        grid[player_y][player_x] = CELL_PIT;
        mark_dirty(player_x, player_y);
    }
    player_x = tx;
    player_y = ty;
    moves_no++;
    moves_level++;
    scroll_no++;
    if (spider_at(tx, ty) >= 0) {
        die("ARANHA!");
        return;
    }
    if (t == CELL_CRYST) {
        grid[ty][tx] = CELL_EMPTY;
        mark_dirty(tx, ty);
        mark_dirty(tx, ty);
        mark_dirty(tx, ty);
        mark_dirty(tx, ty);
        crystals_got++;
        drops_no++;
        add_score(100);
        set_msg("CRISTAL!");
        tone_set(170, 10, 4, 0);
    } else if (t == CELL_GUN) {
        grid[ty][tx] = CELL_EMPTY;
        mark_dirty(tx, ty);
        mark_dirty(tx, ty);
        mark_dirty(tx, ty);
        charges_no += 4;
        set_msg("ARMA DE RAIO!");
        tone_set(220, 9, 3, 0);
    } else if (t == CELL_OARS) {
        grid[ty][tx] = CELL_EMPTY;
        mark_dirty(tx, ty);
        mark_dirty(tx, ty);
        mark_dirty(tx, ty);
        oars_no = 1;
        set_msg("REMOS!");
        tone_set(220, 9, 3, 0);
    } else if (t == CELL_OXY) {
        grid[ty][tx] = CELL_EMPTY;
        mark_dirty(tx, ty);
        mark_dirty(tx, ty);
        mark_dirty(tx, ty);
        oxygen_no += 40;
        set_msg("OXIGENIO +40");
        tone_set(200, 9, 3, 0);
    } else if (t == CELL_RAD) {
        oxygen_no -= 5;
        set_msg("RADIACAO!");
        tone_set(420, 9, 3, 1);
    } else if (t == CELL_WATER) {
        tone_set(300, 5, 2, 0);
    } else
        tone_set(320, 5, 2, 0);
    field_dirty = 1;
    if (t == CELL_SHIP
        && crystals_got >= crystals_total
        && moves_level > 0) {
        draw_field();
        clear_mine();
        return;
    }
    advance_turn();
}

/* tiro de raio na direcao mirada,
 * alcance 6, rocha bloqueia */
static void fire_ray(void)
{
    int dx, dy, i, x, y, hit;
    if (charges_no <= 0) {
        set_msg("SEM CARGAS!");
        tone_set(500, 6, 2, 0);
        draw_field();
        return;
    }
    charges_no--;
    pushes_no++;
    moves_no++;
    moves_level++;
    dx = 0;
    dy = 0;
    if (prev_dir == 1) dx = -1;
    if (prev_dir == 2) dx = 1;
    if (prev_dir == 3) dy = -1;
    if (prev_dir == 4) dy = 1;
    hit = -1;
    field_dirty = 1;
    draw_field();
    for (i = 1; i <= 6; i++) {
        x = player_x + dx * i;
        y = player_y + dy * i;
        if (x < 0 || x >= GW || y < 0 || y >= GH)
            break;
        if (grid[y][x] == CELL_WALL)
            break;
        cell_box(x, y, 3, 5, 2, 2, COL_CRYST);
        beam_on = 1;
        hit = spider_at(x, y);
        if (hit >= 0)
            break;
    }
    if (hit >= 0) {
        spider_alive[hit] = 0;
        mark_dirty(spider_x[hit], spider_y[hit]);
        kills_no++;
        add_score(50);
        set_msg("ARANHA ZAP!");
        tone_set(90, 10, 5, 1);
        full_dirty = 1;
    } else
        tone_set(140, 9, 3, 0);
    advance_turn();
    if (game_state == 2 && beam_on)
        draw_field();
}

static void wait_turn(void)
{
    moves_no++;
    moves_level++;
    if (beam_on) {
        full_dirty = 1;
        beam_on = 0;
    }
    tone_set(360, 4, 2, 0);
    advance_turn();
}

static void play_frame(int input)
{
    int dir, fire, wait;
    dir = 0;
    fire = 0;
    wait = 0;
    if (control_joystick_mode) {
        if (input & MOVE_LEFT) dir = 1;
        if (input & MOVE_RIGHT) dir = 2;
        if (input & MOVE_UP) dir = 3;
        if (input & MOVE_DOWN) dir = 4; /* Q=baixo */
        if (input & MOVE_FIRE) fire = 1;
    } else {
        if (held_o) dir = 1;
        if (held_p) dir = 2;
        if (held_i) dir = 3;
        if (held_q) dir = 4;
        if (held_m) fire = 1;
        if (held_z) wait = 1;
    }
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
    if (msg_timer > 0) {
        msg_timer--;
        if (msg_timer == 0)
            draw_field();
    }
    if (fire && !prev_fire) {
        prev_fire = fire;
        fire_ray();
        return;
    }
    prev_fire = fire;
    if (wait && !prev_wait) {
        prev_wait = wait;
        wait_turn();
        return;
    }
    prev_wait = wait;
    if (dir == 0) {
        repeat_no = 0;
    } else if (dir != prev_dir || repeat_no == 0) {
        repeat_no = 7;
        step_dir(dir);
    } else {
        repeat_no--;
        if (repeat_no <= 0) {
            repeat_no = 5;
            step_dir(dir);
        }
    }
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
    int i, x, y;
    round_no = 10301;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;            /* mina inicial */
    players_mode = 1;          /* 1 normal, 2 treino */
    cur_player = 0;
    lives = 3;
    level_no = 1;
    par_no = level_oxygen[0];
    player_x = 1;
    player_y = 1;
    start_x = 1;
    start_y = 1;
    exit_x = 1;
    exit_y = 1;
    phase_no = 0;
    crystals_total = 3;
    for (y = 0; y < GH; y++)
        for (x = 0; x < GW; x++)
            grid[y][x] = CELL_WALL;
    grid[1][1] = CELL_SHIP;
    for (i = 0; i < MAXOPP; i++) {
        guard_x[i] = -20;
        guard_y[i] = -20;
        guard_speed[i] = 1;
        guard_state[i] = 0;
    }
    for (i = 0; i < MAXPICK; i++) {
        treasure_x[i] = 1;
        treasure_y[i] = 1;
        treasure_state[i] = 0;
    }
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
        if (game_state != 2 || (frame_no & 3) == 0)
            poll_input();
        else
            ev_char = 0;
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
                game_state = 1;
            } else if (ev_char == 'A') {
                skill_mode++;
                if (skill_mode > NLEVELS)
                    skill_mode = 1;
                draw_title_status();
            } else if (ev_char == '2') {
                players_mode = 3 - players_mode;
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
        } else if (game_state == 2) {
            if (ev_char == 'T')
                draw_title(), game_state = 0;
            else if (ev_char == 'R')
                retry_level();
            else
                play_frame(input);
        }
        frame_wait();
    }
    return 0;
}
