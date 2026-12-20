/*
 * BRIDGE ZX81 -> CCE MC-1000
 * Edicao ZX81 confirmada: Bridge Master
 * (Serin Software, 1983), pacote de ensino
 * de bridge; SpectrumComputing lista
 * "OTHER VERSIONS: ZX81" e a ZX Computing
 * de out/nov 1983 resenhou o pacote com
 * preco de 19,95 libras para o ZX81 (24,95
 * no Spectrum). Slug bridge ausente no
 * CATALOGO-ZX81.md e no repo (bridgehead
 * e london-bridge sao outros jogos).
 * Recriacao original das regras publicas
 * do bridge de contrato, sem ROM, codigo
 * ou arte copiados. Adaptacoes declaradas:
 * sem leilao completo - contrato dado pelos
 * pontos de honra NS e maior naipe
 * combinado (8+ trunfo, senao sem trunfo),
 * voce carteia Sul e o morto Norte, Oeste
 * sai, pontuacao simplificada, primeiro a
 * 1000. Naipes E C O P, X = 10. Rival
 * facil/normal, velocidade e som no
 * titulo, pausa. Textos pt-BR sem acentos.
 * Titulo: A rival, Z velocidade, 2 som,
 * H ajuda, M/ENTER teclado, fogo joystick
 * 1 (Q = baixo do joystick; nao misture).
 * Jogo: O/P escolhe a carta, M joga;
 * joystick esq/dir +-1, cima/baixo +-4,
 * fogo joga, esq+dir pausa. Seguir o
 * naipe e obrigatorio.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 121, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria, matriz AY
 * reg7 reescrito a cada varredura, desenho
 * incremental. CG6 $98, RG6 -DMONO $9E
 * (preto sobre branco), SG6 -DSG6 $60
 * (A/S global, tudo em blocos; EMU1000 nao
 * renderiza SG6). BSS<$4000. Sem soma de
 * comparacoes booleanas.
 */
#include <arch/z80.h>
#include <string.h>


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
 * ameaca vermelha, gema verde */
#define C_BG      0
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
    ld      (hl), 0x00  /* feltro verde CG6 */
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

/* matriz completa: 8 linhas (latch ~(1<<linha)),
 * 6 colunas; colunas @ABCDEFG / HIJKLMNO /
 * PQRSTUVW / XYZ[\\]^_ ([ = ENTER, \\ = espaco,
 * ] = apaga) / 01234567 / 89:;,-./
 * Borda de subida por tecla, ev_char = tecla nova. */
static unsigned char ev_prev_mat[8];

static void poll_input(void)
{
    static const char *const col_chars[6] = {
        "@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
        "XYZ[\\]^_", "01234567", "89:;,-./"
    };
    int line, col;
    unsigned char cur, fresh;
    ev_char = 0;
    for (line = 0; line < 8; line++) {
        cur = scan_line((unsigned char)~(1 << line))
              & 0x3F;
        fresh = (unsigned char)(cur
                & (unsigned char)~ev_prev_mat[line]);
        if (fresh && !ev_char) {
            for (col = 0; col < 6; col++) {
                if (fresh & (1 << col)) {
                    const char *cs = col_chars[col];
                    ev_char = cs[line];
                    break;
                }
            }
        }
        ev_prev_mat[line] = cur;
    }
}

static void input_reset(void)
{
    int i;
    for (i = 0; i < 8; i++)
        ev_prev_mat[i] = 0;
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

/* som sem bloquear: o tom fica
 * ligado por alguns quadros e o laco
 * principal desliga
 */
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

/* ---------------- o jogo ---------------- */
int game_state;          /* 0 titulo 1 ajuda 2 exibe
                            3 responde 4 retorno
                            5 fim 6 pausa 7 rodada */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int level_no, start_opt, speed_opt, sound_opt;
int cycle_no, correct_no, hits_no, errors_no;
int attempts_no, result_no, end_reason;
int number_value, digit_target, digit_sel;
int num_digits[5];
int cycle_result[5];     /* 0 pendente 1 certo 2 erro */
int phase_no, time_left, quota_no, skill_mode;
int player_x, player_y, cell_x, cell_y;
int target_x, target_y, wins_no, deaths;
int show_y, timer_no, prev_state, last_answer;

/* ---------------- o jogo: bridge ----------------
 * Adaptacao declarada: sem leilao completo.
 * O contrato e dado pelo programa a partir
 * dos pontos de honra Norte-Sul e do maior
 * naipe combinado (8+ cartas vira trunfo,
 * senao sem trunfo); voce e o carteador
 * (Sul) e joga tambem o morto (Norte).
 * Oeste sai. Seguir o naipe e obrigatorio.
 * Naipes E C O P (espadas copas ouros paus),
 * X = 10. Pontuacao simplificada declarada
 * no README. Primeiro a 1000 vence. */
#if defined(SG6)
#define C_SEL 2
#elif defined(MONO)
#define C_SEL 0
#else
#define C_SEL 2
#endif

int game_state;   /* 0 titulo 1 ajuda 2 carteio
                     3 fim da vaza 4 fim da mao
                     5 fim da partida 6 pausa */
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int level_no, start_opt, speed_opt, sound_opt;
int cycle_no, correct_no, hits_no, errors_no;
int attempts_no, result_no, end_reason;
int phase_no, time_left, quota_no, skill_mode;
int player_x, player_y, cell_x, cell_y;
int target_x, target_y, wins_no, deaths;
int trump_suit;       /* 0..3 ou 4 sem trunfo */
int contract_level, declarer_no;
int current_player, trick_leader, trick_count;
int trick_card[4];    /* por jogador, -1 nada */
int hand_card[4][13]; /* id 0..51, -1 jogada */
int hand_count[4];
int cursor_pos, sel_card, legal_count;
int ns_points, ew_points, ns_hcp;
int contract_made, under_tricks, over_tricks;
int ai_timer, last_trick_winner, illegal_no;
int follow_violations, deck_unique, hand_no;
int prev_state;

static int prev_input;
static unsigned int rng_state;
static char msg_buf[24];

static const char suit_ch[5] = "ECOP";
static const char rank_ch[14] = "23456789XJQKA";
static const char player_ch[5] = "NLSO";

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
static int rng_next(int mod)
{
    rng_state = rng_state * 251 + 11;
    return (int)((rng_state >> 8) % (unsigned int)mod);
}
static void beep(int kind)
{
    if (sound_opt) sfx(kind);
}
static void sync_score(void)
{
    phase_no = (game_state == 5) ? 2
             : (game_state >= 2) ? 1 : 0;
    round_no = 12100 + hand_no;
    quota_no = 6 + contract_level;
    time_left = ai_timer;
    skill_mode = start_opt;
    player_x = current_player;
    player_y = trick_count;
    cell_x = cursor_pos;
    cell_y = sel_card;
    target_x = trump_suit;
    target_y = contract_level;
    level_no = contract_level;
    cycle_no = trick_count;
    correct_no = hits_no;
    errors_no = deaths;
    score = (unsigned int)ns_points;
    if (score > hi_score) hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}
static void big_text(int y, const char *s,
                     unsigned char c)
{
#ifdef SG6
    int x, r, col;
    unsigned int g;
    x = (64 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 3)) & 7)
                    & (4 >> col))
                    rect_el(x + col * 2, y + r * 2,
                            2, 2, c);
        x += 8;
    }
#else
    int x;
    x = (128 - slen(s) * 12) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, c, 3);
#endif
}

/* linha de 16 colunas: apaga e escreve a
 * esquerda a partir da coluna dada */
static void erase_row(int row)
{
#ifdef SG6
    rect_el(0, row * 4, 64, 3, C_BG);
#else
    rect(0, row * 16, 128, 16, C_BG);
#endif
}
static void draw_left(int row, int col,
                      const char *s, unsigned char c)
{
#ifdef SG6
    mini_text(col * 4, row * 4, s, c);
#else
    draw_text_xy(col * 8, row * 16 + 2, s, c, 2);
#endif
}
static void underline_sel(int row, int col)
{
#ifdef SG6
    rect_el(col * 4, row * 4 + 3, 4, 1, C_SEL);
#else
    rect(col * 8, row * 16 + 13, 8, 2, C_SEL);
#endif
}

static int card_suit(int card) { return card / 13; }
static int card_rank(int card) { return card % 13; }

/* carta na posicao pos da lista restante */
static int card_at_pos(int player, int pos)
{
    int i, n, card;
    n = 0;
    for (i = 0; i < 13; i++) {
        card = hand_card[player][i];
        if (card >= 0) {
            if (n == pos) return card;
            n++;
        }
    }
    return -1;
}
static int has_suit(int player, int suit)
{
    int i, card;
    for (i = 0; i < 13; i++) {
        card = hand_card[player][i];
        if (card >= 0 && card_suit(card) == suit)
            return 1;
    }
    return 0;
}
static int lead_suit(void)
{
    int card;
    if (trick_count == 0) return -1;
    card = trick_card[trick_leader];
    if (card < 0) return -1;
    return card_suit(card);
}
static int is_legal(int player, int card)
{
    int ls;
    if (card < 0) return 0;
    ls = lead_suit();
    if (ls < 0) return 1;
    if (card_suit(card) == ls) return 1;
    if (has_suit(player, ls)) return 0;
    return 1;
}
static void refresh_sel(void)
{
    int i, card;
    sel_card = card_at_pos(current_player, cursor_pos);
    legal_count = 0;
    for (i = 0; i < hand_count[current_player]; i++) {
        card = card_at_pos(current_player, i);
        if (is_legal(current_player, card))
            legal_count++;
    }
}
static void cursor_first_legal(void)
{
    int i, card;
    cursor_pos = 0;
    for (i = 0; i < hand_count[current_player]; i++) {
        card = card_at_pos(current_player, i);
        if (is_legal(current_player, card)) {
            cursor_pos = i;
            break;
        }
    }
    refresh_sel();
}

/* ---------------- desenho da mesa ---------------- */
static void contract_str(char *buf)
{
    int n;
    buf[0] = (char)('0' + contract_level);
    if (trump_suit >= 4) {
        buf[1] = 'S'; buf[2] = 'T'; buf[3] = 0;
    } else {
        buf[1] = suit_ch[trump_suit];
        buf[2] = 0;
    }
    n = slen(buf);
    (void)n;
}
static void draw_hud(void)
{
    char buf[24], cs[6];
    contract_str(cs);
    buf[0] = 0; scat(buf, cs);
    pair(buf, " NS", hits_no);
    pair(buf, "-EW", deaths);
    pair(buf, " M", hand_no);
    panel_line(0, buf, C_TXT);
}
static void draw_hand_row(int player, int suit)
{
    int i, card, col, row;
    char pre[20], one[2];
    unsigned char sc;
    row = (player == 0 ? 1 : 6) + suit;
    erase_row(row);
    pre[0] = player_ch[player];
    pre[1] = suit_ch[suit];
    pre[2] = ':';
    pre[3] = 0;
    sc = (suit == 1 || suit == 2) ? C_ACC : C_TXT;
    draw_left(row, 0, pre, sc);
    col = 3;
    for (i = 0; i < 13; i++) {
        card = hand_card[player][i];
        if (card < 0) continue;
        if (card_suit(card) != suit) continue;
        if (col > 15) break;
        one[0] = rank_ch[card_rank(card)];
        one[1] = 0;
        if (player == current_player
            && game_state == 2
            && (player == 0 || player == 2)
            && card == sel_card) {
            draw_left(row, col, one, C_SEL);
            underline_sel(row, col);
        } else {
            draw_left(row, col, one, sc);
        }
        col++;
    }
    if (col == 3)
        draw_left(row, 3, "-", sc);
}
static void draw_hand(int player, int row0)
{
    int suit;
    (void)row0;
    for (suit = 0; suit < 4; suit++)
        draw_hand_row(player, suit);
}
static void draw_trick(void)
{
    char buf[24], one[5];
    int k, p, card;
    buf[0] = 0;
    for (k = 0; k < 4; k++) {
        p = trick_leader + k;
        if (p > 3) p -= 4;
        card = trick_card[p];
        one[0] = player_ch[p];
        if (card >= 0) {
            one[1] = rank_ch[card_rank(card)];
            one[2] = suit_ch[card_suit(card)];
        } else {
            one[1] = '-'; one[2] = '-';
        }
        one[3] = 0;
        if (k > 0) scat(buf, " ");
        scat(buf, one);
    }
    panel_line(5, buf, C_ACC);
}
static void draw_table(void)
{
    char buf[24];
    sync_score();
    draw_hud();
    draw_hand(0, 1);
    draw_trick();
    draw_hand(2, 6);
    panel_line(10, msg_buf, C_ACC);
    buf[0] = 0; pair(buf, "NS", ns_points);
    pair(buf, " EW", ew_points);
    if (slen(buf) <= 9) {
        pair(buf, " L", hand_count[1]);
        pair(buf, " O", hand_count[3]);
    }
    panel_line(11, buf, C_TXT);
}
/* redesenho parcial: so o que mudou */
static void draw_table_partial(int player, int suit)
{
    char buf[24];
    sync_score();
    draw_hud();
    if (player == 0 || player == 2)
        draw_hand_row(player, suit);
    draw_trick();
    panel_line(10, msg_buf, C_ACC);
    buf[0] = 0; pair(buf, "NS", ns_points);
    pair(buf, " EW", ew_points);
    if (slen(buf) <= 9) {
        pair(buf, " L", hand_count[1]);
        pair(buf, " O", hand_count[3]);
    }
    panel_line(11, buf, C_TXT);
}
static void draw_title_status(void)
{
    static const char *const sp[3] = {
        "LENTA", "NORMAL", "RAPIDA"};
    char buf[24];
    buf[0] = 0; scat(buf, "A RIVAL ");
    scat(buf, start_opt ? "NORMAL" : "FACIL");
    panel_line(8, buf, C_ACC);
    buf[0] = 0; scat(buf, "Z VELOC ");
    scat(buf, sp[speed_opt]);
    panel_line(9, buf, C_TXT);
    panel_line(10, sound_opt ? "2 SOM SIM"
                             : "2 SOM NAO", C_ACC);
    panel_line(11, "M JOGA H AJUDA", C_TXT);
}
static void draw_title(void)
{
    phase_no = 0; clear_screen();
    panel_line(0, "BRIDGE", C_ACC);
    panel_line(1, "CARTEIO SUL", C_TXT);
#ifdef SG6
    big_text(8, "AE", C_TXT);
#else
    big_text(40, "AE", C_TXT);
#endif
    panel_line(5, "PREPARADO POR", C_TXT);
    panel_line(6, "MARCELO COELHO", C_TXT);
    panel_line(7, "SILVA", C_TXT);
    draw_title_status();
}
static void draw_help(void)
{
    static const char *const ls[8] = {
        "CONTRATO DADO",
        "SEM LEILAO: NS",
        "CUMPRE O NIVEL",
        "VOCE JOGA SUL E",
        "O MORTO NORTE",
        "SIGA O NAIPE",
        "TRUNFO CORTA",
        "X VALE 10"
    };
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_lines(ls, 8, 2);
    panel_line(10, "O/P ESCOLHE M", C_TXT);
    panel_line(11, "M TITULO", C_ACC);
}
static void draw_hand_end(void)
{
    char buf[24], cs[6];
    clear_screen();
    contract_str(cs);
    buf[0] = 0; scat(buf, "CONTRATO "); scat(buf, cs);
    panel_line(0, buf, C_ACC);
    panel_line(1, contract_made ? "CUMPRIDO"
                                : "CAIU", C_TXT);
    buf[0] = 0; pair(buf, "VAZAS NS ", hits_no);
    pair(buf, " EW ", deaths);
    panel_line(3, buf, C_TXT);
    buf[0] = 0; pair(buf, "NS ", ns_points);
    pair(buf, " EW ", ew_points);
    panel_line(4, buf, C_ACC);
    buf[0] = 0; pair(buf, "HONRA NS ", ns_hcp);
    panel_line(5, buf, C_TXT);
    panel_line(7, "PREPARADO POR", C_TXT);
    panel_line(8, "MARCELO COELHO", C_TXT);
    panel_line(9, "SILVA", C_TXT);
    panel_line(11, "M MAO T TITULO", C_ACC);
}
static void draw_match_end(void)
{
    char buf[24];
    clear_screen();
    panel_line(0, end_reason == 1 ? "NS VENCEU"
                                  : "EW VENCEU",
               C_ACC);
    buf[0] = 0; pair(buf, "NS ", ns_points);
    pair(buf, " EW ", ew_points);
    panel_line(2, buf, C_TXT);
    buf[0] = 0; pair(buf, "MAOS ", games);
    panel_line(3, buf, C_ACC);
    panel_line(5, "PREPARADO POR", C_TXT);
    panel_line(6, "MARCELO COELHO", C_TXT);
    panel_line(7, "SILVA", C_TXT);
    panel_line(9, "M NOVO T TITULO", C_ACC);
}

/* ---------------- regras ---------------- */
static int ai_delay(void)
{
    static const int d[3] = {36, 18, 5};
    return d[speed_opt];
}
static int trick_pause(void)
{
    static const int d[3] = {50, 30, 10};
    return d[speed_opt];
}
static void sort_hand(int player)
{
    int i, j, a, b, tmp, ka, kb;
    for (i = 0; i < 12; i++)
        for (j = i + 1; j < 13; j++) {
            a = hand_card[player][i];
            b = hand_card[player][j];
            ka = card_suit(a) * 13 + (12 - card_rank(a));
            kb = card_suit(b) * 13 + (12 - card_rank(b));
            if (kb < ka) {
                tmp = a;
                hand_card[player][i] = b;
                hand_card[player][j] = tmp;
            }
        }
}
static void deal_hand(void)
{
    int deck[52], seen[52];
    int i, j, tmp, p, suit, len[4], best;
    for (i = 0; i < 52; i++) {
        deck[i] = i; seen[i] = 0;
    }
    for (i = 51; i > 0; i--) {
        j = rng_next(i + 1);
        tmp = deck[i]; deck[i] = deck[j]; deck[j] = tmp;
    }
    deck_unique = 0;
    for (i = 0; i < 52; i++) {
        tmp = deck[i];
        if (!seen[tmp]) deck_unique++;
        seen[tmp] = 1;
    }
    for (p = 0; p < 4; p++) {
        hand_count[p] = 13;
        for (i = 0; i < 13; i++)
            hand_card[p][i] = deck[p * 13 + i];
        sort_hand(p);
        trick_card[p] = -1;
    }
    /* honra e contrato dado (sem leilao) */
    ns_hcp = 0;
    for (suit = 0; suit < 4; suit++) len[suit] = 0;
    for (p = 0; p < 4; p += 2) {
        for (i = 0; i < 13; i++) {
            tmp = hand_card[p][i];
            len[card_suit(tmp)]++;
            if (card_rank(tmp) >= 9)
                ns_hcp += card_rank(tmp) - 8;
        }
    }
    best = 0;
    for (suit = 1; suit < 4; suit++)
        if (len[suit] > len[best]) best = suit;
    if (len[best] >= 8) trump_suit = best;
    else trump_suit = 4;
    contract_level = (ns_hcp - 16) / 3;
    if (contract_level < 1) contract_level = 1;
    if (contract_level > 5) contract_level = 5;
    declarer_no = 2;
    hits_no = 0; deaths = 0;
    attempts_no = 0; illegal_no = 0;
    follow_violations = 0;
    trick_leader = 3;          /* Oeste sai */
    current_player = 3;
    trick_count = 0;
    last_trick_winner = -1;
    contract_made = 0;
    under_tricks = 0; over_tricks = 0;
    ai_timer = ai_delay();
    set_msg("OESTE SAI");
    cursor_pos = 0;
    refresh_sel();
    game_state = 2;
    sync_score(); draw_table();
}
static void setup_match(void)
{
    ns_points = 0; ew_points = 0;
    hand_no = 1; games = 0;
    wins_no = 0; result_no = 0; end_reason = 0;
    deal_hand();
}
/* vencedor parcial da vaza, -1 se vazia */
static int trick_winner_now(void)
{
    int k, p, card, win, win_card, ls;
    win = -1; win_card = -1;
    ls = lead_suit();
    for (k = 0; k < 4; k++) {
        p = trick_leader + k;
        if (p > 3) p -= 4;
        card = trick_card[p];
        if (card < 0) continue;
        if (win < 0) {
            win = p; win_card = card;
        } else if (card_suit(card)
                   == card_suit(win_card)) {
            if (card_rank(card) > card_rank(win_card)) {
                win = p; win_card = card;
            }
        } else if (card_suit(card) == trump_suit
                   && card_suit(win_card) != trump_suit) {
            win = p; win_card = card;
        }
    }
    (void)ls;
    return win;
}
static void finish_hand(void)
{
    int need, pts, game_bonus;
    games++;
    need = 6 + contract_level;
    if (hits_no >= need) {
        contract_made = 1;
        over_tricks = hits_no - need;
        under_tricks = 0;
        if (trump_suit >= 4)
            pts = contract_level * 30 + 10;
        else if (trump_suit <= 1)
            pts = contract_level * 30;
        else
            pts = contract_level * 20;
        game_bonus = 50;
        if (trump_suit >= 4 && contract_level >= 3)
            game_bonus = 300;
        if (trump_suit <= 1 && contract_level >= 4)
            game_bonus = 300;
        if (trump_suit >= 2 && trump_suit <= 3
            && contract_level >= 5)
            game_bonus = 300;
        ns_points += pts + over_tricks * 30
                     + game_bonus;
        beep(3);
    } else {
        contract_made = 0;
        under_tricks = need - hits_no;
        over_tricks = 0;
        ew_points += under_tricks * 50;
        beep(4);
    }
    result_no = contract_made ? 1 : 2;
    if (ns_points >= 1000 || ew_points >= 1000) {
        end_reason = ns_points >= ew_points ? 1 : 2;
        if (end_reason == 1) wins_no++;
        game_state = 5;
        sync_score(); draw_match_end();
    } else {
        game_state = 4;
        sync_score(); draw_hand_end();
    }
}
static void play_card(int player, int card)
{
    int i;
    if (!is_legal(player, card))
        follow_violations++;
    for (i = 0; i < 13; i++) {
        if (hand_card[player][i] == card) {
            hand_card[player][i] = -1;
            break;
        }
    }
    hand_count[player]--;
    trick_card[player] = card;
    trick_count++;
    attempts_no++;
    beep(2);
    if (trick_count >= 4) {
        last_trick_winner = trick_winner_now();
        if (last_trick_winner == 0
            || last_trick_winner == 2) {
            hits_no++;
            set_msg(last_trick_winner == 0
                    ? "VAZA DO NORTE"
                    : "VAZA DO SUL");
        } else {
            deaths++;
            set_msg(last_trick_winner == 1
                    ? "VAZA DO LESTE"
                    : "VAZA DO OESTE");
        }
        game_state = 3;
        ai_timer = trick_pause();
    } else {
        current_player = player + 1;
        if (current_player > 3) current_player = 0;
        if (current_player == 0
            || current_player == 2) {
            set_msg(current_player == 0
                    ? "NORTE: O/P+M"
                    : "SUL: O/P+M");
            cursor_first_legal();
        } else {
            set_msg(current_player == 1
                    ? "LESTE PENSA" : "OESTE PENSA");
            ai_timer = ai_delay();
        }
    }
    sync_score();
    draw_table_partial(player, card_suit(card));
    if (game_state == 2
        && (current_player == 0
            || current_player == 2)
        && current_player != player)
        draw_hand_row(current_player,
                      card_suit(sel_card));
}
static int ai_choose(int player)
{
    int i, card, best, ls, win, partner;
    int win_card, suit, best_len, len;
    ls = lead_suit();
    if (start_opt == 0) {
        /* facil: menor carta legal */
        best = -1;
        for (i = 0; i < 13; i++) {
            card = hand_card[player][i];
            if (card < 0) continue;
            if (!is_legal(player, card)) continue;
            if (best < 0
                || card_rank(card) < card_rank(best))
                best = card;
        }
        return best;
    }
    if (trick_count == 0) {
        /* sai da maior carta do naipe mais
         * longo sem ser trunfo, se houver */
        best = -1; best_len = -1;
        for (suit = 0; suit < 4; suit++) {
            if (suit == trump_suit) continue;
            len = 0;
            for (i = 0; i < 13; i++) {
                card = hand_card[player][i];
                if (card >= 0
                    && card_suit(card) == suit)
                    len++;
            }
            if (len > best_len) {
                best_len = len;
                best = suit;
            }
        }
        if (best_len <= 0) best = trump_suit;
        card = -1;
        for (i = 0; i < 13; i++) {
            int c2;
            c2 = hand_card[player][i];
            if (c2 < 0) continue;
            if (card_suit(c2) != best) continue;
            if (card < 0
                || card_rank(c2) > card_rank(card))
                card = c2;
        }
        return card;
    }
    win = trick_winner_now();
    partner = player + 2;
    if (partner > 3) partner -= 4;
    if (win == partner) {
        /* parceiro ganhando: menor legal */
        best = -1;
        for (i = 0; i < 13; i++) {
            card = hand_card[player][i];
            if (card < 0) continue;
            if (!is_legal(player, card)) continue;
            if (best < 0
                || card_rank(card) < card_rank(best))
                best = card;
        }
        return best;
    }
    /* menor carta que ganha a vaza */
    win_card = trick_card[win];
    best = -1;
    for (i = 0; i < 13; i++) {
        card = hand_card[player][i];
        if (card < 0) continue;
        if (!is_legal(player, card)) continue;
        if (card_suit(card) == card_suit(win_card)) {
            if (card_rank(card) <= card_rank(win_card))
                continue;
        } else if (card_suit(card) == trump_suit
                   && card_suit(win_card)
                      != trump_suit) {
            /* corta */
        } else {
            continue;
        }
        if (best < 0
            || card_rank(card) < card_rank(best))
            best = card;
    }
    if (best >= 0) return best;
    /* nao ganha: descarta menor sem trunfo */
    for (i = 0; i < 13; i++) {
        card = hand_card[player][i];
        if (card < 0) continue;
        if (!is_legal(player, card)) continue;
        if (card_suit(card) == trump_suit
            && ls != trump_suit)
            continue;
        if (best < 0
            || card_rank(card) < card_rank(best))
            best = card;
    }
    if (best >= 0) return best;
    for (i = 0; i < 13; i++) {
        card = hand_card[player][i];
        if (card >= 0 && is_legal(player, card))
            return card;
    }
    return -1;
}
static void move_cursor(int delta)
{
    int n, old_suit;
    n = hand_count[current_player];
    if (n <= 0) return;
    old_suit = card_suit(sel_card);
    cursor_pos += delta;
    while (cursor_pos < 0) cursor_pos += n;
    while (cursor_pos >= n) cursor_pos -= n;
    refresh_sel();
    beep(2);
    sync_score();
    draw_hand_row(current_player, old_suit);
    if (card_suit(sel_card) != old_suit)
        draw_hand_row(current_player,
                      card_suit(sel_card));
}
static void human_play(void)
{
    refresh_sel();
    if (!is_legal(current_player, sel_card)) {
        illegal_no++;
        set_msg("SIGA O NAIPE!");
        beep(1);
        sync_score();
        panel_line(10, msg_buf, C_ACC);
        return;
    }
    play_card(current_player, sel_card);
}
static void play_frame(int input)
{
    int edge, card;
    edge = input & ~prev_input;
    prev_input = input;
    if (game_state == 3) {
        ai_timer--;
        if (ai_timer <= 0) {
            if (hits_no + deaths >= 13) {
                finish_hand();
                return;
            }
            trick_leader = last_trick_winner;
            current_player = trick_leader;
            trick_count = 0;
            trick_card[0] = -1; trick_card[1] = -1;
            trick_card[2] = -1; trick_card[3] = -1;
            game_state = 2;
            if (current_player == 0
                || current_player == 2) {
                set_msg(current_player == 0
                        ? "NORTE SAI O/P+M"
                        : "SUL SAI O/P+M");
                cursor_first_legal();
            } else {
                set_msg(current_player == 1
                        ? "LESTE SAI" : "OESTE SAI");
                ai_timer = ai_delay();
            }
            sync_score();
            draw_table_partial(current_player,
                (current_player == 0
                 || current_player == 2)
                ? card_suit(sel_card) : 0);
        }
        return;
    }
    if (game_state != 2) return;
    if (current_player == 1 || current_player == 3) {
        ai_timer--;
        if (ai_timer <= 0) {
            card = ai_choose(current_player);
            if (card >= 0)
                play_card(current_player, card);
        }
        return;
    }
    /* vez do jogador (Norte ou Sul) */
    if (control_joystick_mode) {
        if (edge & MOVE_LEFT) move_cursor(-1);
        else if (edge & MOVE_RIGHT) move_cursor(1);
        else if (edge & MOVE_UP) move_cursor(-4);
        else if (edge & MOVE_DOWN) move_cursor(4);
        else if (edge & MOVE_FIRE) human_play();
    } else {
        if (ev_char == 'O') move_cursor(-1);
        else if (ev_char == 'P') move_cursor(1);
        else if (ev_char == 'M' || ev_char == '\\'
                 || ev_char == '[')
            human_play();
    }
    sync_score();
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
    int i, p;
    round_no = 12101; games = 0; wins_no = 0;
    hi_score = 0; score = 0; frame_no = 0; msg_id = 0;
    start_opt = 1; speed_opt = 1; sound_opt = 1;
    level_no = 1; cycle_no = 0; correct_no = 0;
    hits_no = 0; errors_no = 0; attempts_no = 0;
    result_no = 0; end_reason = 0; deaths = 0;
    phase_no = 0; time_left = 0; quota_no = 7;
    skill_mode = 1; prev_input = 0;
    player_x = 3; player_y = 0;
    cell_x = 0; cell_y = -1;
    target_x = 4; target_y = 1;
    trump_suit = 4; contract_level = 1;
    declarer_no = 2; current_player = 3;
    trick_leader = 3; trick_count = 0;
    cursor_pos = 0; sel_card = -1; legal_count = 0;
    ns_points = 0; ew_points = 0; ns_hcp = 20;
    contract_made = 0; under_tricks = 0;
    over_tricks = 0; ai_timer = 0;
    last_trick_winner = -1; illegal_no = 0;
    follow_violations = 0; deck_unique = 52;
    hand_no = 1; prev_state = 2;
    for (p = 0; p < 4; p++) {
        hand_count[p] = 13;
        trick_card[p] = -1;
        for (i = 0; i < 13; i++)
            hand_card[p][i] = p * 13 + i;
    }
    scopy(msg_buf, "BRIDGE");
    rng_state = 12107;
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
    ticks = 0; next_frame = 0; input_reset();
    __asm__("\tei\n");
    sync_score(); draw_title();
    for (;;) {
        int input;
        poll_input(); input = read_input(); frame_no++;
        if (game_state == 0) {
            rng_state++;
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                start_opt = start_opt ? 0 : 1;
                draw_title_status();
            } else if (ev_char == 'Z') {
                speed_opt++;
                if (speed_opt > 2) speed_opt = 0;
                draw_title_status();
            } else if (ev_char == '2') {
                sound_opt = sound_opt ? 0 : 1;
                draw_title_status();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_match();
            } else if (ev_char == '9' || ev_char == 'Y'
                       || ev_char == '1' || ev_char == 'I'
                       || ev_char == 'Q') {
                control_joystick_mode = 1;
                setup_match();
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                draw_title(); game_state = 0;
            }
        } else if (game_state == 4) {
            if (ev_char == 'T') {
                draw_title(); game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\'
                       || ev_char == '[') {
                hand_no++;
                deal_hand();
            }
        } else if (game_state == 5) {
            if (ev_char == 'T') {
                draw_title(); game_state = 0;
            } else if (ev_char == 'M' || ev_char == '9'
                       || ev_char == '\\'
                       || ev_char == '[') {
                setup_match();
            }
        } else if (game_state == 6) {
            if (ev_char == ':' && !control_joystick_mode) {
                game_state = prev_state;
                draw_table();
            } else if (ev_char == 'T'
                       && !control_joystick_mode) {
                draw_title(); game_state = 0;
            } else if (control_joystick_mode
                       && (input & (MOVE_LEFT | MOVE_RIGHT))
                          == (MOVE_LEFT | MOVE_RIGHT)
                       && !(prev_input
                            & (MOVE_LEFT | MOVE_RIGHT))) {
                game_state = prev_state;
                draw_table();
            }
            prev_input = input;
        } else if (ev_char == ':'
                   && !control_joystick_mode
                   && (game_state == 2
                       || game_state == 3)) {
            prev_state = game_state;
            game_state = 6;
            panel_line(10, "PAUSA", C_ACC);
            panel_line(11, ": VOLTA T TITULO", C_TXT);
            prev_input = input;
        } else if (control_joystick_mode
                   && (game_state == 2
                       || game_state == 3)
                   && (input & (MOVE_LEFT | MOVE_RIGHT))
                      == (MOVE_LEFT | MOVE_RIGHT)
                   && !(prev_input
                        & (MOVE_LEFT | MOVE_RIGHT))) {
            prev_state = game_state;
            game_state = 6;
            panel_line(10, "PAUSA", C_ACC);
            panel_line(11, "ESQ+DIR VOLTA", C_TXT);
            prev_input = input;
        } else {
            play_frame(input);
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
