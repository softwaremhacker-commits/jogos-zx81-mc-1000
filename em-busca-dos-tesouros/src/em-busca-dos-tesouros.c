/*
 * EM BUSCA DOS TESOUROS ZX81
 * -> CCE MC-1000
 * TROCA DECLARADA (dupla): o
 * pedido era ASSASSIN'S CREED
 * HEXE (Codename Hexe, Ubisoft,
 * anunciado em 2022, sem data
 * nem plataformas oficiais) --
 * nao ha edicao ZX81. O
 * substituto indicado, GOLD
 * RUSH (Interface Publications,
 * 1983), tambem NAO se confirmou
 * ZX81 nas descricoes publicas:
 * o registro da Interface e de
 * maquina 48K (ZX Spectrum, do
 * livro 49 Explosive Games for
 * the ZX Spectrum) e o Gold
 * Rush da Thorn EMI (1983) e
 * ZX Spectrum 16K. O substituto
 * final e EM BUSCA DOS
 * TESOUROS, classico brasileiro
 * do ZX81 com edicao confirmada:
 * Micro Sistemas, novembro de
 * 1986, de Tadeu Curinga da
 * Silva, plataforma no estilo
 * Pitfall com 313 telas e 15
 * inimigos nas descricoes
 * publicas. Titulo e slug
 * em-busca-dos-tesouros
 * conferidos com grep -i contra
 * as pastas do repositorio (430
 * titulos) e contra o
 * CATALOGO-ZX81.md: ausentes.
 * Pasta gold-rush mantida por
 * ter sido a reservada nesta
 * sequencia 109. Recriacao
 * original a partir da
 * descricao publica da
 * mecanica, sem ROM, codigo ou
 * arte copiados; numero de
 * telas, inimigos, valores e
 * ritmo sao adaptacao
 * declarada (16 telas em anel,
 * 8 tesouros, 3 tipos de
 * inimigo).
 * Opcoes no titulo: A
 * dificuldade FACIL/NORMAL/
 * DIFICIL, Z vidas extra,
 * 2 velocidade 1-4. Teclado
 * O/P corre, I ou M pula,
 * Q cai rapido; joystick 1
 * corre, cima ou fogo pula,
 * baixo cai rapido (Q e o
 * baixo do joystick 1).
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 109, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura, quem comeca escolhe
 * teclado/joystick.
 * CG6 $98, RG6 -DMONO $9E (entidades
 * pretas sobre fundo branco), SG6 -DSG6
 * $60 (A/S global, painel em letras de
 * bloco, EMU1000 nao renderiza SG6).
 * BSS<$4000. Sem soma de booleanos:
 * padroes que o sccz80 miscompila
 * (soma de comparacoes, indice signed
 * em array unsigned, elemento de array
 * direto em expressao) sao evitados e
 * escritos em passos simples.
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
    static const unsigned char latch[15] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFD, 0xFB,
         0xFB, 0x7F, 0xFE, 0xFD, 0xFD, 0xFD, 0xFD};
    static const unsigned char mask[15] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x01, 0x08,
         0x10, 0x02, 0x04, 0x08, 0x10, 0x02, 0x04};
    static const char chars[15] =
        {'H', 'M', '9', 'T', '\\', '[', 'A', 'Z',
         '2', 'O', 'P', 'Y', '1', 'I', 'Q'};
    unsigned int cur = 0;
    int i;
    for (i = 0; i < 15; i++)
        if (scan_line(latch[i]) & mask[i])
            cur |= (unsigned int)(1 << i);
    ev_char = 0;
    for (i = 0; i < 15; i++)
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
    if (y1 & 0x02) input |= MOVE_UP;      /* I / joystick sobe */
    if (y1 & 0x04) input |= MOVE_DOWN;    /* Q / joystick desce */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    held_p = held_o = held_a = 0;
    held_s = held_k = held_l = 0;
    held_z = held_m = 0;
    if (control_joystick_mode) {
        if (y1 & 0x08) input |= MOVE_LEFT;   /* joystick esq ou Y */
        if (y1 & 0x10) input |= MOVE_RIGHT;  /* joystick dir ou 1 */
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* O esquerda, P direita, M fogo (seguradas) */
        if (scan_line(0x7F) & 0x02) { held_o = 1; input |= MOVE_LEFT; }
        if (scan_line(0xFE) & 0x04) { held_p = 1; input |= MOVE_RIGHT; }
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
/* ---------------- o jogo: TESOUROS ----------------
 * Plataforma de selva em telas
 * laterais (anel de 16 telas,
 * adaptacao das 313 do
 * original): correr, pular
 * plataformas e fossos, pegar
 * os 8 tesouros (um nas telas
 * pares) e gemas de bonus nas
 * impares, desviar de
 * escorpioes, cobras e
 * morcegos (ou pisar neles) e
 * terminar antes do tempo.
 * Tocar num inimigo, cair no
 * fosso ou zerar o tempo custa
 * uma vida. Limpar a busca
 * abre outra, com inimigos
 * mais rapidos e menos tempo. */
#if defined(SG6)
#define COL_BG     4
#define COL_PLAYER 1
#define COL_ENEMY  3
#define COL_GROUND 0
#define COL_PLAT   1
#define COL_TREE   0
#define COL_TRUNK  3
#define COL_PIT    2
#define COL_TREAS  1
#define COL_GEM    2
#define COL_SUN    1
#elif defined(MONO)
#define COL_BG     1
#define COL_PLAYER 0
#define COL_ENEMY  0
#define COL_GROUND 0
#define COL_PLAT   0
#define COL_TREE   0
#define COL_TRUNK  0
#define COL_PIT    0
#define COL_TREAS  0
#define COL_GEM    0
#define COL_SUN    0
#else
#define COL_BG     2
#define COL_PLAYER 1
#define COL_ENEMY  3
#define COL_GROUND 0
#define COL_PLAT   1
#define COL_TREE   0
#define COL_TRUNK  3
#define COL_PIT    2
#define COL_TREAS  1
#define COL_GEM    1
#define COL_SUN    1
#endif

#define FIELD_Y 32
#define FIELD_B 144
#define GROUND_Y 132
#define PL_W 8
#define PL_H 12
#define MAXE 3
#define NSCREEN 16
#define NTREAS 8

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
int screen_no, time_sec_no, on_ground_no, vy_no;
int treasure_x[8], treasure_y[8];
unsigned char treasure_state[8];
int guard_x[12], guard_y[12];
unsigned char guard_state[12];
unsigned char guard_speed[12];
unsigned char maze_cells[32];
unsigned char defl_cells[64];
int wave_kills, alien_no, bomb_no, bullet_no;
int invuln_no, spawn_no, landed_no;

static const char *const mode_tab[3] = {
    "FACIL", "NORMAL", "DIFICIL"
};

static int diff_opt, lives_opt, spd_opt;
static int px, py, prev_px, prev_py, face, vy, on_ground;
static int ex[MAXE], ey[MAXE], prev_ex[MAXE], prev_ey[MAXE];
static int e_min[MAXE], e_max[MAXE], e_dir[MAXE], e_type[MAXE];
static unsigned char e_on[MAXE];
static int e_count, e_timer, e_period;
static int plat_x[3], plat_y[3], plat_w[3];
static int pit_x, pit_w, treas_x, treas_y, treas_on;
static int gem_x, gem_y, gem_on;
static unsigned char treas_got[NSCREEN];
static unsigned char gem_got[NSCREEN];
static int time_frames, invuln, rng_state;
static int prev_input, field_full;
static char msg_buf[24];
static char last_lines[5][24];
static int lines_valid;

static int iabs(int v) { return v < 0 ? -v : v; }
static int rnd(int n)
{
    rng_state = rng_state * 25173 + 13849;
    return ((rng_state >> 8) & 0x7FFF) % n;
}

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
    msg_id++;
}

static int overlap(int x, int y, int w, int h,
                   int x2, int y2, int w2, int h2)
{
    if (x + w <= x2) return 0;
    if (x >= x2 + w2) return 0;
    if (y + h <= y2) return 0;
    if (y >= y2 + h2) return 0;
    return 1;
}

/* cenario da tela atual: sol, arvores,
 * plataformas, chao com fosso, tesouro/gema.
 * Tudo em retangulos reconstrutiveis, para o
 * desenho incremental apagar so entidades. */
static int clip_x, clip_y, clip_w, clip_h;
static void draw_scenery_clipped(void);
static void draw_scenery(void)
{
    clip_x = 0;
    clip_y = FIELD_Y;
    clip_w = 128;
    clip_h = FIELD_B - FIELD_Y;
    draw_scenery_clipped();
}

/* redesenha so a intersecao de um retangulo do
 * cenario com a area suja (desenho incremental
 * barato: nada de reconstruir a tela toda) */
static void clip_box(int x, int y, int w, int h,
                     unsigned char c)
{
    int x2, y2;
    x2 = x + w;
    y2 = y + h;
    if (x < clip_x) x = clip_x;
    if (y < clip_y) y = clip_y;
    if (x2 > clip_x + clip_w) x2 = clip_x + clip_w;
    if (y2 > clip_y + clip_h) y2 = clip_y + clip_h;
    if (x2 <= x || y2 <= y) return;
    box_log(x, y, x2 - x, y2 - y, c);
}

static void draw_scenery_clipped(void)
{
    int i, tx;
    clip_box(104, FIELD_Y + 6, 12, 12, COL_SUN);
    for (i = 0; i < 3; i++) {
        tx = 8 + ((screen_no * 29 + i * 43) % 100);
        clip_box(tx, 86, 16, 18, COL_TREE);
        clip_box(tx + 6, 104, 4, GROUND_Y - 104,
                 COL_TRUNK);
    }
    for (i = 0; i < 3; i++)
        clip_box(plat_x[i], plat_y[i], plat_w[i], 4,
                 COL_PLAT);
    if (pit_w > 0) {
        clip_box(0, GROUND_Y, pit_x,
                 FIELD_B - GROUND_Y, COL_GROUND);
        clip_box(pit_x + pit_w, GROUND_Y,
                 128 - pit_x - pit_w,
                 FIELD_B - GROUND_Y, COL_GROUND);
        clip_box(pit_x, GROUND_Y + 8, pit_w, 4,
                 COL_PIT);
    } else
        clip_box(0, GROUND_Y, 128,
                 FIELD_B - GROUND_Y, COL_GROUND);
    if (treas_on) {
        clip_box(treas_x, treas_y, 10, 8, COL_TREAS);
        clip_box(treas_x + 4, treas_y, 2, 8,
                 COL_ENEMY);
    }
    if (gem_on) {
        clip_box(gem_x + 2, gem_y, 2, 6, COL_GEM);
        clip_box(gem_x, gem_y + 2, 6, 2, COL_GEM);
    }
}

static void erase_entity(int x, int y, int w, int h)
{
    box_log(x, y, w, h, COL_BG);
    clip_x = x;
    clip_y = y;
    clip_w = w;
    clip_h = h;
    draw_scenery_clipped();
}

static void draw_player_at(int x, int y)
{
    /* explorador: chapeu, corpo, pernas */
    box_log(x, y, 8, 2, COL_ENEMY);
    box_log(x + 2, y + 2, 4, 3, COL_PLAYER);
    box_log(x + 2, y + 5, 4, 4, COL_PLAYER);
    box_log(x + 1, y + 9, 2, 3, COL_ENEMY);
    box_log(x + 5, y + 9, 2, 3, COL_ENEMY);
}

static void draw_enemy_at(int i)
{
    int x, y;
    x = ex[i];
    y = ey[i];
    if (e_type[i] == 1) {
        /* morcego: asas e corpo */
        box_log(x, y + 1, 4, 2, COL_ENEMY);
        box_log(x + 8, y + 1, 4, 2, COL_ENEMY);
        box_log(x + 4, y, 4, 5, COL_ENEMY);
    } else if (e_type[i] == 2) {
        /* cobra na plataforma */
        box_log(x, y + 3, 10, 3, COL_ENEMY);
        box_log(x + 7, y, 3, 3, COL_ENEMY);
    } else {
        /* escorpiao no chao */
        box_log(x + 2, y + 2, 7, 4, COL_ENEMY);
        box_log(x, y, 3, 3, COL_ENEMY);
        box_log(x + 9, y, 3, 3, COL_ENEMY);
    }
}

static int enemy_w(int i)
{
    return e_type[i] == 1 ? 12 : 10;
}

static void sync_score(void)
{
    int i, best, d;
    if (score > hi_score)
        hi_score = score;
    round_no = 10900 + level_no;
    player_x = px;
    player_y = py;
    cell_x = screen_no;
    cell_y = treasure_got;
    scroll_no = screen_no;
    time_sec_no = time_frames / 30;
    time_left = time_sec_no;
    timer_no = time_sec_no;
    bullet_no = time_sec_no;
    quota_no = NTREAS - treasure_got;
    treasure_left = quota_no;
    enemy_no = e_count;
    guard_no = e_count;
    lamp_left = spd_opt + 1;
    speed_no = e_period;
    clues_no = diff_opt;
    phase_no = on_ground;
    on_ground_no = on_ground;
    vy_no = vy;
    reveal_no = invuln > 0 ? 1 : 0;
    invuln_no = invuln;
    facing_no = face;
    ball_dx = face == 3 ? 1 : -1;
    ball_dy = vy;
    exit_x = pit_w > 0 ? pit_x : -20;
    exit_y = pit_w;
    exit_open = treasure_got >= NTREAS ? 1 : 0;
    bomb_no = deaths;
    landed_no = deaths;
    alien_no = hits_no;
    best = 9999;
    target_x = -20;
    target_y = -20;
    for (i = 0; i < MAXE; i++) {
        if (e_on[i]) {
            d = iabs(ex[i] - px) + iabs(ey[i] - py);
            if (d < best) {
                best = d;
                target_x = ex[i];
                target_y = ey[i];
            }
        }
    }
    dist_no = best > 9000 ? -1 : best;
    for (i = 0; i < 8; i++) {
        treasure_x[i] = -20;
        treasure_y[i] = -20;
        treasure_state[i] = 0;
    }
    if (treas_on) {
        treasure_x[0] = treas_x;
        treasure_y[0] = treas_y;
        treasure_state[0] = 1;
    } else if (gem_on) {
        treasure_x[0] = gem_x;
        treasure_y[0] = gem_y;
        treasure_state[0] = 2;
    }
    for (i = 0; i < 12; i++) {
        guard_x[i] = -20;
        guard_y[i] = -20;
        guard_state[i] = 0;
        guard_speed[i] = 1;
    }
    for (i = 0; i < MAXE; i++) {
        if (e_on[i]) {
            guard_x[i] = ex[i];
            guard_y[i] = ey[i];
            guard_state[i] = 1;
        }
    }
    for (i = 0; i < 32; i++) {
        maze_cells[i] = 0;
        defl_cells[i] = 0;
        defl_cells[i + 32] = 0;
    }
    for (i = 0; i < NSCREEN; i++)
        if (treas_got[i])
            defl_cells[i >> 3] |=
                (unsigned char)(1 << (i & 7));
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

static void draw_line_cached(int idx, int row,
                             const char *s,
                             unsigned char c)
{
    int i, same;
    same = lines_valid;
    if (same) {
        for (i = 0; i < 24; i++) {
            if (last_lines[idx][i] != s[i]) {
                same = 0;
                break;
            }
            if (!s[i]) break;
        }
    }
    if (same) return;
    for (i = 0; i < 23 && s[i]; i++)
        last_lines[idx][i] = s[i];
    last_lines[idx][i] = 0;
    panel_line(row, s, c);
}

static int hud_key_a, hud_key_b;
static void draw_hud(void)
{
    char buf[36];
    int ka, kb;
    ka = (int)score * 131 + screen_no * 17 + lives;
    kb = treasure_got * 10000
       + (time_frames / 30) * 10 + msg_id;
    if (lines_valid && ka == hud_key_a
        && kb == hud_key_b)
        return;
    hud_key_a = ka;
    hud_key_b = kb;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " TEL", screen_no + 1);
    draw_line_cached(0, 0, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TES", treasure_got);
    scat(buf, "/8");
    pair(buf, " VID", lives);
    pair(buf, " T", time_frames / 30);
    draw_line_cached(1, 1, buf, C_ACC);
    if (msg_buf[0])
        draw_line_cached(2, 9, msg_buf, C_TXT);
    else
        draw_line_cached(2, 9, "ACHE TESOUROS",
                         C_TXT);
    buf[0] = 0;
    scat(buf, mode_tab[diff_opt]);
    pair(buf, " REC", (int)hi_score);
    draw_line_cached(3, 10, buf, C_ACC);
    draw_line_cached(4, 11, control_joystick_mode
                     ? "JOY FOGO PULA"
                     : "OP I PULA", C_TXT);
    lines_valid = 1;
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAXE; i++)
        if (e_on[i])
            draw_enemy_at(i);
    draw_player_at(px, py);
}

static void remember_prev(void)
{
    int i;
    prev_px = px;
    prev_py = py;
    for (i = 0; i < MAXE; i++) {
        if (e_on[i]) {
            prev_ex[i] = ex[i];
            prev_ey[i] = ey[i];
        } else
            prev_ex[i] = -20;
    }
}

/* limpa so a area do campo, preservando o HUD
 * em cache: troca de tela nao pode redesenhar
 * a tela toda nem as linhas de texto */
static void clear_field(void)
{
#ifdef SG6
    rect_el(0, 8, 64, 28, COL_BG);
#else
#asm
    ld      hl, 0x8400
    ld      de, 0x8401
    ld      bc, 3583
#endasm
#ifdef MONO
#asm
    ld      (hl), 0xFF
    ldir
#endasm
#else
#asm
    ld      (hl), 0xAA
    ldir
#endasm
#endif
#endif
}

static void draw_field_full(void)
{
    clear_field();
    draw_scenery();
    draw_entities();
    remember_prev();
    field_full = 0;
    draw_hud();
    sync_score();
}

static void draw_field(void)
{
    int i;
    if (field_full) {
        draw_field_full();
        return;
    }
    /* desenho incremental: apaga so o que
     * moveu/morreu reconstruindo o cenario
     * atras, e redesenha as entidades vivas */
    if (prev_px != px || prev_py != py)
        erase_entity(prev_px, prev_py, PL_W, PL_H);
    for (i = 0; i < MAXE; i++) {
        if (prev_ex[i] >= 0
            && (!e_on[i] || prev_ex[i] != ex[i]
                || prev_ey[i] != ey[i]))
            erase_entity(prev_ex[i], prev_ey[i],
                         enemy_w(i), 6);
    }
    draw_entities();
    remember_prev();
    draw_hud();
    sync_score();
}

static void draw_scene_title(void)
{
    int i, tx;
    box_log(104, 8, 12, 12, COL_SUN);
    for (i = 0; i < 3; i++) {
        tx = 8 + i * 40;
        box_log(tx, 28, 16, 18, COL_TREE);
        box_log(tx + 6, 46, 4, 22, COL_TRUNK);
    }
    box_log(0, 68, 128, 12, COL_GROUND);
    box_log(20, 56, 10, 8, COL_TREAS);
    box_log(24, 56, 2, 8, COL_ENEMY);
    draw_player_at(64, 56);
    box_log(80, 62, 7, 4, COL_ENEMY);
    box_log(78, 60, 3, 3, COL_ENEMY);
    box_log(87, 60, 3, 3, COL_ENEMY);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "EM BUSCA DOS", "TESOUROS",
        "ZX81 1986", "M TECLADO"};
    clear_screen();
    lines_valid = 0;
    draw_scene_title();
    panel_lines(ls, 4, 5);
    draw_title_status();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A ");
    scat(buf, mode_tab[diff_opt]);
    panel_line(9, buf, C_ACC);
    buf[0] = 0;
    scat(buf, lives_opt ? "Z VIDAS EXTRA"
                        : "Z VIDAS NORMAL");
    panel_line(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 VELOCIDADE ", spd_opt + 1);
    panel_line(11, buf, C_ACC);
}

static void draw_help(void)
{
    static const char *const ls[10] = {"AJUDA",
        "ACHE 8 TESOUROS",
        "16 TELAS EM ANEL",
        "OP CORRE I PULA",
        "Q CAI RAPIDO",
        "PISE NO INIMIGO",
        "CUIDADO FOSSO",
        "GEMAS VALEM 50",
        "TESOURO VALE 200",
        "ENTER PAUSA"};
    clear_screen();
    lines_valid = 0;
    panel_lines(ls, 10, 1);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    lines_valid = 0;
    draw_scene_title();
    panel_line(5, "FIM DO JOGO", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TESOUROS ", treasure_got);
    pair(buf, " BUSCAS ", kills_no);
    panel_line(7, buf, C_TXT);
    panel_line(8, kills_no >= 1 ? "TESOURO ACHADO"
               : treasure_got >= 4 ? "QUASE LA"
                                   : "A SELVA VENCEU",
               C_ACC);
    panel_line(10, "M TITULO", C_TXT);
}

static void setup_screen(int s, int entry_x)
{
    int i, n;
    screen_no = s;
    plat_x[0] = 12 + ((s * 23) % 40);
    plat_y[0] = 104;
    plat_w[0] = 36;
    plat_x[1] = 56 + ((s * 31) % 36);
    plat_y[1] = 84;
    plat_w[1] = 32;
    plat_x[2] = 16 + ((s * 17) % 64);
    plat_y[2] = 64;
    plat_w[2] = 28;
    if (s % 3 == 2) {
        pit_x = 52 + ((s * 7) % 20);
        pit_w = 24;
    } else {
        pit_x = -20;
        pit_w = 0;
    }
    treas_on = 0;
    gem_on = 0;
    if ((s & 1) == 0 && !treas_got[s]) {
        treas_on = 1;
        treas_x = 92;
        treas_y = GROUND_Y - 8;
    }
    if ((s & 1) == 1 && !gem_got[s]) {
        gem_on = 1;
        gem_x = plat_x[1] + 13;
        gem_y = plat_y[1] - 6;
    }
    n = 1 + diff_opt;
    if (level_no > 1) n++;
    if (n > MAXE) n = MAXE;
    e_period = 5 - diff_opt - (level_no - 1);
    if (e_period < 1) e_period = 1;
    e_count = 0;
    e_timer = 0;
    for (i = 0; i < MAXE; i++) {
        e_on[i] = 0;
        prev_ex[i] = -20;
        if (i < n) {
            e_on[i] = 1;
            e_type[i] = i;
            e_dir[i] = 1;
            if (i == 0) {
                e_min[i] = 40;
                e_max[i] = 100;
                ex[i] = 64;
                ey[i] = GROUND_Y - 6;
            } else if (i == 1) {
                e_min[i] = 16;
                e_max[i] = 104;
                ex[i] = 40 + (s * 9) % 48;
                ey[i] = 72;
            } else {
                e_min[i] = plat_x[0] + 2;
                e_max[i] = plat_x[0] + plat_w[0] - 12;
                ex[i] = plat_x[0] + 12;
                ey[i] = plat_y[0] - 6;
            }
            e_count++;
            spawn_no++;
        }
    }
    px = entry_x;
    py = GROUND_Y - PL_H;
    vy = 0;
    on_ground = 1;
    field_full = 1;
}

static void setup_level(void)
{
    int i;
    for (i = 0; i < NSCREEN; i++) {
        treas_got[i] = 0;
        gem_got[i] = 0;
    }
    treasure_got = 0;
    time_frames = (150 - diff_opt * 30
                   - (level_no - 1) * 15) * 30;
    if (time_frames < 60 * 30)
        time_frames = 60 * 30;
    invuln = 60;
    face = 3;
    setup_screen(0, 8);
    set_msg("ACHE TESOUROS");
    game_state = 2;
    prev_input = read_input();
    draw_field();
}

static void setup_game(void)
{
    score = 0;
    lives = lives_opt ? 5 : 3;
    level_no = 1;
    kills_no = 0;
    deaths = 0;
    hits_no = 0;
    shots_no = 0;
    spawn_no = 0;
    rng_state = 12345 + frame_no * 37;
    games++;
    setup_level();
}

static void game_over(void)
{
    game_state = 5;
    sync_score();
    draw_game_over();
}

static void add_score(int pts)
{
    score += (unsigned int)pts;
    if (score > hi_score)
        hi_score = score;
}

static void level_cleared(void)
{
    kills_no++;
    add_score(500 + (time_frames / 30) * 2);
    if (lives < 9) lives++;
    set_msg("BUSCA COMPLETA");
    draw_field();
    sfx_fanfare();
    beep(90, 10, 4);
    level_no++;
    setup_level();
    set_msg("NOVA BUSCA");
    draw_field();
}

static void lose_life(int reason)
{
    end_reason = reason;
    if (reason == 2)
        set_msg("CAIU NO FOSSO");
    else if (reason == 3)
        set_msg("TEMPO ESGOTADO");
    else
        set_msg("INIMIGO PEGOU");
    draw_field();
    sfx_boom();
    beep(300, 10, 4);
    if (diff_opt == 0 && reason != 3) {
        /* FACIL e modo de aprendizado: inimigo e
         * fosso tiram 10 segundos, nao uma vida */
        time_frames -= 10 * 30;
        if (time_frames < 30 * 30)
            time_frames = 30 * 30;
        setup_screen(screen_no, 8);
        invuln = 120;
        set_msg("FACIL -10S");
        draw_field();
        return;
    }
    deaths++;
    lives--;
    if (lives <= 0) {
        game_over();
        return;
    }
    if (reason == 3)
        time_frames = 90 * 30;
    setup_screen(screen_no, 8);
    invuln = 120;
    draw_field();
}

static void move_enemies(void)
{
    int i, tri;
    e_timer++;
    if (e_timer < e_period)
        return;
    e_timer = 0;
    for (i = 0; i < MAXE; i++) {
        if (!e_on[i]) continue;
        ex[i] += e_dir[i];
        if (ex[i] >= e_max[i]) {
            ex[i] = e_max[i];
            e_dir[i] = -1;
        }
        if (ex[i] <= e_min[i]) {
            ex[i] = e_min[i];
            e_dir[i] = 1;
        }
        if (e_type[i] == 1) {
            tri = (frame_no >> 2) & 15;
            if (tri > 8) tri = 16 - tri;
            ey[i] = 68 + tri;
        }
    }
}

static void play_frame(int input)
{
    int edge, i, sp, nx, prev_feet, cx, in_pit;
    edge = input & ~prev_input;
    prev_input = input;
    sp = spd_opt + 1;
    nx = px;
    if (input & MOVE_LEFT) { nx -= sp; face = 2; }
    if (input & MOVE_RIGHT) { nx += sp; face = 3; }
    px = nx;
    /* troca de tela nas bordas (anel) */
    if (px > 120) {
        setup_screen((screen_no + 1) & 15, 4);
        draw_field();
        return;
    }
    if (px < 0) {
        setup_screen((screen_no + 15) & 15, 112);
        face = 2;
        draw_field();
        return;
    }
    if (on_ground && (edge & (MOVE_UP | MOVE_FIRE))) {
        vy = -9;
        on_ground = 0;
        shots_no++;
        sfx_ok();
    }
    if (!on_ground && (input & MOVE_DOWN)) {
        vy += 3;
        if (vy > 10) vy = 10;
    }
    prev_feet = py + PL_H;
    vy++;
    if (vy > 8) vy = 8;
    py += vy;
    if (py < FIELD_Y) {
        py = FIELD_Y;
        vy = 0;
    }
    on_ground = 0;
    if (vy >= 0) {
        for (i = 0; i < 3; i++) {
            if (px + PL_W > plat_x[i]
                && px < plat_x[i] + plat_w[i]
                && prev_feet <= plat_y[i] + 2
                && py + PL_H >= plat_y[i]) {
                py = plat_y[i] - PL_H;
                vy = 0;
                on_ground = 1;
            }
        }
        cx = px + 4;
        in_pit = 0;
        if (pit_w > 0 && cx > pit_x
            && cx < pit_x + pit_w)
            in_pit = 1;
        if (!on_ground && !in_pit
            && prev_feet <= GROUND_Y + 6
            && py + PL_H >= GROUND_Y) {
            py = GROUND_Y - PL_H;
            vy = 0;
            on_ground = 1;
        }
    }
    if (py > FIELD_B - 4) {
        lose_life(2);
        return;
    }
    move_enemies();
    /* tesouro e gema */
    if (treas_on && overlap(px, py, PL_W, PL_H,
                            treas_x, treas_y, 10, 8)) {
        treas_on = 0;
        treas_got[screen_no] = 1;
        treasure_got++;
        add_score(200);
        set_msg("TESOURO +200");
        sfx_flag();
        erase_entity(treas_x, treas_y, 10, 8);
        if (treasure_got >= NTREAS) {
            level_cleared();
            return;
        }
    }
    if (gem_on && overlap(px, py, PL_W, PL_H,
                          gem_x, gem_y, 6, 6)) {
        gem_on = 0;
        gem_got[screen_no] = 1;
        add_score(50);
        set_msg("GEMA +50");
        sfx_flag();
        erase_entity(gem_x, gem_y, 6, 6);
    }
    /* inimigos: pisar mata, encostar fere */
    for (i = 0; i < MAXE; i++) {
        if (!e_on[i]) continue;
        if (!overlap(px, py, PL_W, PL_H,
                     ex[i], ey[i], enemy_w(i), 6))
            continue;
        if (vy > 1 && py + PL_H - ey[i] < 10) {
            e_on[i] = 0;
            e_count--;
            hits_no++;
            add_score(100);
            vy = -5;
            on_ground = 0;
            set_msg("PISOU +100");
            sfx_flag();
        } else if (invuln <= 0) {
            lose_life(1);
            return;
        }
    }
    if (invuln > 0)
        invuln--;
    time_frames--;
    if (time_frames <= 0) {
        lose_life(3);
        return;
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
    round_no = 10901;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    skill_mode = 1;
    players_mode = 0;
    cur_player = 0;
    lives = 3;
    level_no = 1;
    diff_opt = 1;
    lives_opt = 0;
    spd_opt = 1;
    px = 8;
    py = GROUND_Y - PL_H;
    face = 3;
    vy = 0;
    on_ground = 1;
    treasure_got = 0;
    time_frames = 120 * 30;
    invuln = 0;
    rng_state = 12345;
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
    ticks = 0;
    next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    setup_screen(0, 8);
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
                diff_opt++;
                if (diff_opt > 2) diff_opt = 0;
                skill_mode = diff_opt;
                draw_title_status();
            } else if (ev_char == 'Z') {
                lives_opt = lives_opt ? 0 : 1;
                players_mode = lives_opt;
                draw_title_status();
            } else if (ev_char == '2') {
                spd_opt++;
                if (spd_opt > 3) spd_opt = 0;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9' || ev_char == 'Y'
                       || ev_char == '1' || ev_char == 'I'
                       || ev_char == 'Q') {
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
                prev_input = read_input();
                field_full = 1;
                draw_field();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
                game_state = 0;
            } else if (ev_char == '['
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
