/*
 * ELIZA ZX81 -> CCE MC-1000
 * Edicao ZX81/TS1000 confirmada em
 * descricoes publicas: ELIZA da
 * Sinclair Softech para o TS1000
 * (o ZX81 americano; "simula
 * psicoterapia/inteligencia do
 * computador"), tambem no pacote
 * "4 ZX81 games" (Eliza, Luna Lander,
 * Mad Mine, RocPilot) e como type-in
 * da epoca (ELIZA-like que simula um
 * terapeuta, Synchro-Sette, maio de
 * 1982). O classico e o programa de
 * conversa de Joseph Weizenbaum
 * (1964-66, roteiro DOCTOR): procura
 * palavras-chave na frase e devolve
 * perguntas que refletem as palavras
 * do paciente. Titulo e slug
 * eliza-zx81 conferidos com grep -i
 * contra as pastas do repositorio
 * (438 titulos) e contra o
 * CATALOGO-ZX81.md: ausentes dos dois.
 * Recriacao original a partir da
 * descricao publica da mecanica, sem
 * ROM, codigo ou texto copiados;
 * ADAPTACAO DECLARADA: conversa em
 * pt-BR sem acentos (fonte 3x5),
 * palavras-chave e respostas novas,
 * meta de temas descobertos, humor,
 * limite de falas e frases prontas
 * no joystick sao desenho desta
 * conversao. Nao e terapia de verdade.
 * Opcoes no titulo: A tom
 * CALMA/DIRETA/SONHADORA, Z sessao
 * CURTA (6 temas) ou LONGA (9),
 * 2 velocidade do texto 1-4.
 * Teclado: digite e ENTER envia,
 * ] apaga, TCHAU encerra; joystick 1:
 * I/Q/Y/1 escolhem a frase pronta
 * (Q e o baixo do joystick 1) e o
 * fogo envia. Quem comeca escolhe o
 * controle; nao misture.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 111, conjunto ZX 81 - MC 1000.
 * Modo de jogo, IRQ propria sem encadear
 * a da ROM, matriz AY reg7 reescrito a
 * cada varredura.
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

static const unsigned int font[49] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38, 0x72C2, 0x0014, 0x6496, 0x3493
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
    if (ch == ',') return font[46];
    if (ch == ']') return font[47];
    if (ch == '[') return font[48];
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
    /* texto e o gargalo da digitacao:
     * funde pixels vizinhos da mesma
     * linha do glifo num retangulo so e
     * evita multiplicacao/deslocamento
     * variavel do sccz80 */
    int r, col, run, gx, gy;
    unsigned int g, rowbits;
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        gy = y;
        for (r = 0; r < 5; r++) {
            rowbits = (g >> 12) & 7;
            g <<= 3;
            gx = x;
            col = 0;
            while (col < 3) {
                if (rowbits & (4 >> col)) {
                    run = 1;
                    while (col + run < 3
                           && (rowbits
                               & (4 >> (col + run))))
                        run++;
#ifdef SG6
                    rect_el(gx, gy, run, 1, c);
#else
                    if (scale > 1)
                        rect(gx, gy, run << 1, 2, c);
                    else if (run > 1)
                        rect(gx, gy, run, 1, c);
                    else
                        plot_raw(gx, gy, c);
#endif
                    col += run;
#ifdef SG6
                    gx += run;
#else
                    gx += run << (scale > 1 ? 1 : 0);
#endif
                } else {
                    col++;
#ifdef SG6
                    gx++;
#else
                    gx += scale;
#endif
                }
            }
#ifdef SG6
            gy++;
#else
            gy += scale;
#endif
        }
#ifdef SG6
        x += 4;
#else
        x += scale << 2;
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
    rect_el(0, pos, 64, 4, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
    x = (128 - (slen(s) << 3)) >> 1;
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
static unsigned int ev_prev;
int ev_char;

/* Matriz completa p/ digitar: 8 linhas
 * (latch ~(1<<r)) x 6 colunas; colunas
 * @ABCDEFG / HIJKLMNO / PQRSTUVW /
 * XYZ[\]^_ ([ = ENTER, \ = espaco,
 * ] = apagar) / 01234567 / 89:;,-./
 * ev_char = tecla nova (borda). */
static const char *const key_cols[6] = {
    "@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
    "XYZ[\\]^_", "01234567", "89:;,-./"
};
static unsigned char prev_lines[8];

static void poll_input(void)
{
    int r, c;
    unsigned char cur, edge;
    ev_char = 0;
    for (r = 0; r < 8; r++) {
        cur = scan_line((unsigned char)~(1 << r)) & 0x3F;
        edge = cur & (unsigned char)~prev_lines[r];
        prev_lines[r] = cur;
        for (c = 0; c < 6; c++) {
            if (edge & (1 << c))
                ev_char = key_cols[c][r];
        }
    }
}

static void input_reset(void)
{
    int r;
    for (r = 0; r < 8; r++)
        prev_lines[r] = 0;
    ev_prev = 0;
    ev_char = 0;
}

/* joystick 1 na linha Y1 da matriz:
 * I sobe, Q desce (Q e o baixo do
 * joystick 1), Y esquerda, 1 direita,
 * 9 fogo. No teclado quem manda e o
 * ev_char da matriz completa; nao
 * misture os dois controles. */
static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;
    if (y1 & 0x04) input |= MOVE_DOWN;
    if (y1 & 0x08) input |= MOVE_LEFT;
    if (y1 & 0x10) input |= MOVE_RIGHT;
    input_fire_joy = (y1 & 0x20) != 0;
    if (input_fire_joy) input |= MOVE_FIRE;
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
    next_frame += 6;                    /* ~60 fps: digitar pede varredura rapida */
    if ((int)(ticks - next_frame) > 6)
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
    sfx_left = kind == 3 ? 36 : 8;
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
/* ---------------- o jogo: ELIZA ----------------
 * Conversa com a terapeuta de palavras-
 * chave: digite uma frase em pt-BR e a
 * ELIZA procura temas (familia, medo,
 * trabalho...) e devolve perguntas que
 * refletem as suas palavras, como no
 * classico. Cada tema novo vale pontos;
 * descubra a meta de temas antes de
 * acabarem as falas da sessao. O humor
 * sobe e desce com os temas. TCHAU
 * encerra a sessao. No joystick, as
 * frases prontas substituem a digitacao. */
#if defined(SG6)
#define COL_BG     4
#define COL_SKIN   1
#define COL_HAIR   3
#define COL_DRESS  0
#define COL_BUBBLE 1
#define COL_DARK   0
#elif defined(MONO)
#define COL_BG     1
#define COL_SKIN   1
#define COL_HAIR   0
#define COL_DRESS  0
#define COL_BUBBLE 1
#define COL_DARK   0
#else
#define COL_BG     2
#define COL_SKIN   1
#define COL_HAIR   3
#define COL_DRESS  0
#define COL_BUBBLE 1
#define COL_DARK   0
#endif

#define NCAT 16

int game_state;
unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int lives, level_no, skill_mode;
int player_x, player_y, deaths, end_reason;
int hits_no, shots_no, time_left, target_x, target_y;
int players_mode;
int timer_no, exit_open;
int phase_no, kills_no, quota_no;
int cell_x, cell_y;
int enemy_no, facing_no;
int lamp_left, bullet_no, spawn_no;
int trapped_no, digs_no, bonks_no, bottle_no;
int dist_no;
int treasure_x[1], treasure_y[1];
unsigned char treasure_state[1];
int guard_x[8], guard_y[8];

static const char *const tone_tab[3] = {
    "CALMA", "DIRETA", "SONHADORA"
};
static const char *const cat_keys[NCAT] = {
    "MAE PAI FAMILIA IRMAO",
    "TRABALHO CHEFE EMPREGO",
    "AMOR NAMORO NAMORADA",
    "MEDO ASSUSTADO PANICO",
    "TRISTE CHORAR INFELIZ",
    "CANSADO SONO DORMIR",
    "DINHEIRO DIVIDA SALARIO",
    "COMPUTADOR MAQUINA ROBO",
    "SONHO SONHEI PESADELO",
    "RAIVA ODIO IRRITADO",
    "SOZINHO SOLIDAO NINGUEM",
    "FELIZ ALEGRE CONTENTE",
    "CULPA CULPADO ERREI",
    "AMIGO AMIGA AMIGOS",
    "DOR DOENTE SAUDE",
    "ESCOLA ESTUDO PROVA"
};
static const char *const cat_reply[NCAT][2] = {
    {"FALE DA FAMILIA.", "FAMILIA PESA?"},
    {"TRABALHO CANSA?", "O QUE CANSA?"},
    {"AMOR MUDA VOCE?", "QUEM E A PESSOA?"},
    {"MEDO DE QUE?", "MEDO VEM DE ONDE?"},
    {"POR QUE TRISTE?", "CONTE A TRISTEZA."},
    {"VOCE DESCANSA?", "CANSACO DE QUE?"},
    {"DINHEIRO PREOCUPA?", "ELE MUDA O QUE?"},
    {"MAQUINA ENTENDE?", "CONFIA NELA?"},
    {"CONTE O SONHO.", "SONHO DIZ QUE?"},
    {"RAIVA GUARDA QUE?", "QUEM IRRITOU?"},
    {"SOLIDAO DOI?", "QUEM FAZ FALTA?"},
    {"QUE BOM. MOTIVO?", "ALEGRIA DE ONDE?"},
    {"CULPA DE QUE?", "VOCE SE PERDOA?"},
    {"AMIGO ESCUTA?", "AMIZADE AJUDA?"},
    {"CORPO FALA QUE?", "DOR DESDE QUANDO?"},
    {"ESTUDAR PESA?", "ESCOLA COBRA?"}
};
static const int cat_mood[NCAT] = {
    0, -1, 1, -1, -2, -1, -1, 0,
    0, -1, -2, 2, -1, 1, -1, -1
};
static const char *const generic_reply[3] = {
    "CONTE MAIS.",
    "SEJA DIRETO: E DAI?",
    "COMO NUVEM... E?"
};
static const char *const phrases[16] = {
    "ESTOU TRISTE", "TENHO MEDO",
    "TRABALHO PESA", "MINHA MAE",
    "ESTOU CANSADO", "QUERO AMOR",
    "SONHEI ONTEM", "ESTOU FELIZ",
    "SEM DINHEIRO", "SINTO RAIVA",
    "ESTOU SOZINHO", "SINTO CULPA",
    "AMIGO SUMIU", "SINTO DOR",
    "PROVA ESCOLA", "TCHAU ELIZA"
};

static int tone_opt, long_opt, spd_opt;
static int themes_no, mood_no, goal_no;
static unsigned int themes_mask;
static unsigned char cat_count[NCAT];
static int sel_no, prev_input, field_dirty;
static int pending_n, pending_i, pending_timer;
static int end_pending, last_cat, generic_no;
static char input_buf[49];
static int input_len;
static char reply_buf[64];
static char msg_buf[20];
static char lines_buf[6][16];
static unsigned char lines_col[6];
static char pending_buf[6][16];
static unsigned char pending_col[6];
static char last_rows[12][16];
static unsigned char row_valid[12];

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

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    round_no = 11100 + themes_no;
    level_no = themes_no + 1;
    skill_mode = tone_opt;
    players_mode = long_opt;
    lamp_left = spd_opt + 1;
    quota_no = goal_no;
    enemy_no = themes_no;
    bullet_no = goal_no;
    time_left = lives;
    timer_no = lives;
    phase_no = pending_n > pending_i ? 1 : 0;
    trapped_no = pending_n - pending_i;
    player_x = control_joystick_mode ? sel_no : input_len;
    player_y = mood_no;
    target_x = input_len;
    target_y = sel_no;
    facing_no = last_cat;
    dist_no = slen(reply_buf);
    exit_open = themes_no >= goal_no ? 1 : 0;
    guard_x[0] = sel_no;
    guard_y[0] = mood_no;
    treasure_x[0] = themes_no;
    treasure_y[0] = goal_no;
    treasure_state[0] =
        (unsigned char)(themes_no >= goal_no ? 1 : 0);
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
}

/* desenho incremental: so a linha de
 * painel que mudou e redesenhada */
static void draw_row(int row, const char *s,
                     unsigned char c)
{
    int i, same;
    same = row_valid[row];
    if (same) {
        for (i = 0; i < 16; i++) {
            if (last_rows[row][i] != s[i]) {
                same = 0;
                break;
            }
            if (!s[i]) break;
        }
    }
    if (same) return;
    for (i = 0; i < 15 && s[i]; i++)
        last_rows[row][i] = s[i];
    last_rows[row][i] = 0;
    row_valid[row] = 1;
    panel_line(row, s, c);
}

static void rows_reset(void)
{
    int i;
    for (i = 0; i < 12; i++)
        row_valid[i] = 0;
}

static void push_line(const char *s, unsigned char c)
{
    int i;
    for (i = 0; i < 5; i++) {
        scopy(lines_buf[i], lines_buf[i + 1]);
        lines_col[i] = lines_col[i + 1];
    }
    scopy(lines_buf[5], s);
    lines_col[5] = c;
    field_dirty = 1;
}

static int wrap_queue;
static unsigned char wrap_col;
static void wrap_emit(const char *s)
{
    if (wrap_queue) {
        if (pending_n < 6) {
            scopy(pending_buf[pending_n], s);
            pending_col[pending_n] = wrap_col;
            pending_n++;
        }
    } else
        push_line(s, wrap_col);
}

/* quebra o texto em linhas de ate 15
 * caracteres, com prefixo "E: "/"V: " */
static void wrap_text(const char *text,
                      const char *prefix,
                      unsigned char c, int queue)
{
    char cur[16];
    int i, start, wlen, j, emitted;
    wrap_queue = queue;
    wrap_col = c;
    scopy(cur, prefix);
    i = 0;
    emitted = 0;
    while (text[i]) {
        while (text[i] == ' ')
            i++;
        if (!text[i])
            break;
        start = i;
        while (text[i] && text[i] != ' ')
            i++;
        wlen = i - start;
        if (slen(cur) > 3
            && slen(cur) + 1 + wlen > 15) {
            wrap_emit(cur);
            emitted++;
            scopy(cur, "   ");
        }
        while (wlen > 12) {
            if (slen(cur) > 3)
                scat(cur, " ");
            for (j = 0; j < 12; j++) {
                int n;
                n = slen(cur);
                cur[n] = text[start + j];
                cur[n + 1] = 0;
            }
            wrap_emit(cur);
            emitted++;
            scopy(cur, "   ");
            start += 12;
            wlen -= 12;
        }
        if (slen(cur) > 3)
            scat(cur, " ");
        for (j = 0; j < wlen; j++) {
            int n;
            n = slen(cur);
            cur[n] = text[start + j];
            cur[n + 1] = 0;
        }
    }
    if (slen(cur) > 3 || !emitted)
        wrap_emit(cur);
}

/* ---------------- palavras e respostas ---------------- */

static int word_in(const char *text, const char *word)
{
    int i, j, wlen;
    wlen = slen(word);
    i = 0;
    while (text[i]) {
        while (text[i] == ' ' || text[i] == '.'
               || text[i] == ',' || text[i] == '!')
            i++;
        if (!text[i])
            break;
        j = 0;
        while (text[i + j] && text[i + j] == word[j])
            j++;
        if (j == wlen) {
            char after;
            after = text[i + j];
            if (!after || after == ' ' || after == '.'
                || after == ',' || after == '!'
                || after == '?')
                return 1;
        }
        while (text[i] && text[i] != ' ')
            i++;
    }
    return 0;
}

static int keys_in(const char *text, const char *keys)
{
    char word[16];
    int i, j;
    i = 0;
    while (keys[i]) {
        j = 0;
        while (keys[i] && keys[i] != ' ') {
            word[j] = keys[i];
            j++;
            i++;
        }
        word[j] = 0;
        if (keys[i] == ' ')
            i++;
        if (word_in(text, word))
            return 1;
    }
    return 0;
}

static int starts_with(const char *text, const char *pre)
{
    int i;
    i = 0;
    while (pre[i]) {
        if (text[i] != pre[i])
            return 0;
        i++;
    }
    return 1;
}

/* troca pronomes ao refletir a frase:
 * EU->VOCE, MEU->SEU, COMIGO->COM VOCE */
static void swap_tail(char *dst, const char *src)
{
    char word[16];
    int i, j;
    dst[0] = 0;
    i = 0;
    while (src[i]) {
        while (src[i] == ' ')
            i++;
        if (!src[i])
            break;
        j = 0;
        while (src[i] && src[i] != ' ' && j < 15) {
            word[j] = src[i];
            j++;
            i++;
        }
        word[j] = 0;
        while (src[i] && src[i] != ' ')
            i++;
        if (dst[0])
            scat(dst, " ");
        if (!strcmp(word, "EU"))
            scat(dst, "VOCE");
        else if (!strcmp(word, "MEU")
                 || !strcmp(word, "MEUS"))
            scat(dst, "SEU");
        else if (!strcmp(word, "MINHA")
                 || !strcmp(word, "MINHAS"))
            scat(dst, "SUA");
        else if (!strcmp(word, "COMIGO")
                 || !strcmp(word, "MIM"))
            scat(dst, "COM VOCE");
        else if (!strcmp(word, "ESTOU"))
            scat(dst, "ESTA");
        else if (!strcmp(word, "SOU"))
            scat(dst, "E");
        else
            scat(dst, word);
    }
}

static void add_score(int pts)
{
    score += (unsigned int)pts;
    if (score > hi_score)
        hi_score = score;
}

static void clamp_mood(void)
{
    if (mood_no > 5) mood_no = 5;
    if (mood_no < -5) mood_no = -5;
}

static int reveal_interval(void)
{
    static const int tab[4] = {36, 24, 14, 6};
    return tab[spd_opt];
}

static void queue_reply(const char *text)
{
    pending_n = 0;
    pending_i = 0;
    wrap_text(text, "E: ", C_ACC, 1);
    pending_timer = reveal_interval();
    field_dirty = 1;
    sync_score();
}

/* monta a resposta da ELIZA para a frase;
 * devolve 1 se a sessao deve encerrar */
static int make_reply(const char *text)
{
    int cat, idx;
    char tail[44];
    last_cat = -1;
    if (word_in(text, "TCHAU") || word_in(text, "SAIR")
        || word_in(text, "ADEUS")) {
        scopy(reply_buf,
              "ATE LOGO. CUIDE-SE.");
        end_reason = 3;
        add_score(2);
        return 1;
    }
    if (word_in(text, "OI") || word_in(text, "OLA")) {
        scopy(reply_buf,
              "OLA. COMO ESTA HOJE?");
        add_score(2);
        return 0;
    }
    for (cat = 0; cat < NCAT; cat++) {
        const char *keys;
        keys = cat_keys[cat];
        if (keys_in(text, keys)) {
            unsigned int bit;
            const char *rep;
            last_cat = cat;
            bit = 1u << cat;
            if (themes_mask & bit) {
                add_score(5);
                set_msg("TEMA REPETIDO");
            } else {
                themes_mask |= bit;
                themes_no++;
                hits_no++;
                add_score(25);
                set_msg("TEMA NOVO");
            }
            mood_no += cat_mood[cat];
            clamp_mood();
            idx = cat_count[cat] + tone_opt;
            cat_count[cat]++;
            rep = cat_reply[cat][idx & 1];
            scopy(reply_buf, rep);
            if (slen(text) >= 24)
                add_score(5);
            return 0;
        }
    }
    if (word_in(text, "PORQUE")) {
        scopy(reply_buf,
              "POR QUE ACHA ISSO?");
        add_score(2);
        return 0;
    }
    if (word_in(text, "SIM")) {
        scopy(reply_buf, "SIM? CONTE MAIS.");
        add_score(2);
        return 0;
    }
    if (word_in(text, "NAO")) {
        scopy(reply_buf, "NAO? POR QUE NAO?");
        add_score(2);
        return 0;
    }
    if (word_in(text, "VOCE")) {
        scopy(reply_buf,
              "FALAMOS DE VOCE.");
        add_score(2);
        return 0;
    }
    /* reflexao classica: EU ESTOU/QUERO/
     * SINTO/SOU/TENHO ... -> pergunta */
    if (starts_with(text, "EU ESTOU ")) {
        swap_tail(tail, text + 9);
        scopy(reply_buf, "POR QUE VOCE ESTA ");
        scat(reply_buf, tail);
        scat(reply_buf, "?");
        add_score(4);
        return 0;
    }
    if (starts_with(text, "EU QUERO ")) {
        swap_tail(tail, text + 9);
        scopy(reply_buf, "SE TIVESSE ");
        scat(reply_buf, tail);
        scat(reply_buf, ", E DAI?");
        add_score(4);
        return 0;
    }
    if (starts_with(text, "EU SINTO ")) {
        swap_tail(tail, text + 9);
        scopy(reply_buf, "SENTIR ");
        scat(reply_buf, tail);
        scat(reply_buf, " SEMPRE?");
        add_score(4);
        return 0;
    }
    if (starts_with(text, "EU SOU ")) {
        swap_tail(tail, text + 7);
        scopy(reply_buf, "SER ");
        scat(reply_buf, tail);
        scat(reply_buf, " PESA?");
        add_score(4);
        return 0;
    }
    if (starts_with(text, "ESTOU ")) {
        swap_tail(tail, text + 6);
        scopy(reply_buf, "ESTAR ");
        scat(reply_buf, tail);
        scat(reply_buf, " DESDE QUANDO?");
        add_score(4);
        return 0;
    }
    if (starts_with(text, "QUERO ")) {
        swap_tail(tail, text + 6);
        scopy(reply_buf, "QUERER ");
        scat(reply_buf, tail);
        scat(reply_buf, " DIZ QUE?");
        add_score(4);
        return 0;
    }
    {
        const char *rep;
        rep = generic_reply[(tone_opt + generic_no) % 3];
        generic_no++;
        spawn_no++;
        scopy(reply_buf, rep);
        add_score(2);
    }
    return 0;
}

static void draw_field(void);
static void finish_session(void);

static void send_message(const char *text)
{
    int ends;
    if (!text[0])
        return;
    shots_no++;
    lives--;
    wrap_text(text, "V: ", C_TXT, 0);
    ends = make_reply(text);
    if (themes_no >= goal_no) {
        end_reason = 1;
        ends = 1;
    } else if (lives <= 0 && !ends) {
        end_reason = 2;
        scopy(reply_buf,
              "TEMPO ACABOU HOJE.");
        ends = 1;
    }
    end_pending = ends;
    queue_reply(reply_buf);
    sfx_flag();
    draw_field();
}

/* ---------------- telas ---------------- */

static void draw_face_scene(void)
{
    box_log(0, 0, 128, 80, COL_BG);
    /* cabelo, rosto, vestido */
    box_log(40, 4, 48, 56, COL_HAIR);
    box_log(47, 13, 34, 38, COL_SKIN);
    box_log(55, 27, 4, 4, COL_DARK);
    box_log(69, 27, 4, 4, COL_DARK);
    box_log(60, 42, 9, 2, COL_HAIR);
    box_log(42, 56, 44, 22, COL_DRESS);
    box_log(58, 51, 12, 8, COL_SKIN);
    /* balao de conversa */
    box_log(92, 8, 34, 24, COL_DARK);
    box_log(94, 10, 30, 20, COL_BUBBLE);
    box_log(88, 26, 6, 6, COL_DARK);
    box_log(99, 17, 4, 4, COL_DARK);
    box_log(107, 17, 4, 4, COL_DARK);
    box_log(115, 17, 4, 4, COL_DARK);
}

static void draw_title_status(void);
static void draw_title(void)
{
    static const char *const ls[4] = {
        "ELIZA", "H AJUDA",
        "M TECLADO", "FOGO JOYSTICK"};
    clear_screen();
    rows_reset();
    draw_face_scene();
    panel_lines(ls, 4, 5);
    draw_title_status();
    sync_score();
}

static void draw_title_status(void)
{
    char buf[36];
    buf[0] = 0;
    scat(buf, "A TOM ");
    scat(buf, tone_tab[tone_opt]);
    draw_row(9, buf, C_ACC);
    buf[0] = 0;
    if (long_opt)
        scat(buf, "Z LONGA 9 TEMAS");
    else
        scat(buf, "Z CURTA 6 TEMAS");
    draw_row(10, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "2 TEXTO ", spd_opt + 1);
    draw_row(11, buf, C_ACC);
    sync_score();
}

static void draw_help(void)
{
    static const char *const ls[6] = {"AJUDA",
        "CONVERSE", "DIGITE E ENTER",
        "] APAGA", "TEMA DA PONTO",
        "TCHAU ENCERRA"};
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    rows_reset();
    panel_lines(ls, 6, 1);
    panel_line(10, "M VOLTA", C_TXT);
}

static void draw_game_over(void)
{
    char buf[40];
    clear_screen();
    rows_reset();
    draw_face_scene();
    if (end_reason == 1)
        panel_line(5, "SESSAO COMPLETA", C_ACC);
    else if (end_reason == 3)
        panel_line(5, "ATE LOGO", C_ACC);
    else
        panel_line(5, "TEMPO ESGOTADO", C_ACC);
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " REC", (int)hi_score);
    panel_line(6, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "TEMAS ", themes_no);
    pair(buf, "/", goal_no);
    panel_line(7, buf, C_TXT);
    buf[0] = 0;
    pair(buf, "FALAS ", shots_no);
    pair(buf, " HUMOR ", mood_no);
    panel_line(8, buf, C_TXT);
    panel_line(10, "M TITULO", C_TXT);
}

static void finish_session(void)
{
    if (end_reason == 1) {
        kills_no++;
        add_score(100 + lives * 5);
        sfx_fanfare();
    } else {
        deaths++;
        sfx_bad();
    }
    game_state = 5;
    sync_score();
    draw_game_over();
}

static void draw_field(void)
{
    char buf[40];
    int i;
    buf[0] = 0;
    pair(buf, "PTS", (int)score);
    pair(buf, " TEMA", themes_no);
    pair(buf, "/", goal_no);
    draw_row(0, buf, C_TXT);
    for (i = 0; i < 6; i++)
        draw_row(1 + i, lines_buf[i], lines_col[i]);
    if (control_joystick_mode) {
        int page, k;
        page = sel_no / 4;
        for (k = 0; k < 4; k++) {
            int idx;
            idx = page * 4 + k;
            buf[0] = 0;
            scat(buf, idx == sel_no ? "> " : "  ");
            scat(buf, phrases[idx]);
            draw_row(7 + k, buf,
                     idx == sel_no ? C_ACC : C_TXT);
        }
        buf[0] = 0;
        scat(buf, "FOGO ENVIA P");
        pair(buf, "", page + 1);
        scat(buf, "/4");
        draw_row(11, buf, C_TXT);
    } else {
        int start, n;
        if (pending_n > pending_i)
            draw_row(7, "ELIZA PENSA...", C_ACC);
        else
            draw_row(7, msg_buf, C_ACC);
        start = input_len > 24 ? input_len - 24 : 0;
        buf[0] = 0;
        scat(buf, "> ");
        n = input_len - start;
        if (n > 12) n = 12;
        for (i = 0; i < n; i++) {
            int m;
            m = slen(buf);
            buf[m] = input_buf[start + i];
            buf[m + 1] = 0;
        }
        if (input_len - start <= 12)
            scat(buf, "-");
        draw_row(8, buf, C_TXT);
        buf[0] = 0;
        scat(buf, "  ");
        if (input_len - start > 12) {
            for (i = 12; i < input_len - start; i++) {
                int m;
                m = slen(buf);
                buf[m] = input_buf[start + i];
                buf[m + 1] = 0;
            }
            scat(buf, "-");
        }
        draw_row(9, buf, C_TXT);
        draw_row(10, "] APAGA", C_TXT);
        buf[0] = 0;
        scat(buf, "HUMOR");
        if (mood_no >= 0)
            scat(buf, "+");
        pair(buf, "", mood_no);
        pair(buf, " FAL", lives);
        draw_row(11, buf, C_ACC);
    }
    field_dirty = 0;
    sync_score();
}

static void setup_game(void)
{
    int i;
    score = 0;
    goal_no = long_opt ? 9 : 6;
    lives = long_opt ? 24 : 16;
    themes_no = 0;
    themes_mask = 0;
    mood_no = 0;
    sel_no = 0;
    shots_no = 0;
    digs_no = 0;
    hits_no = 0;
    bottle_no = 0;
    bonks_no = 0;
    spawn_no = 0;
    generic_no = 0;
    end_reason = 0;
    end_pending = 0;
    last_cat = -1;
    input_len = 0;
    input_buf[0] = 0;
    reply_buf[0] = 0;
    for (i = 0; i < NCAT; i++)
        cat_count[i] = 0;
    for (i = 0; i < 6; i++) {
        lines_buf[i][0] = 0;
        lines_col[i] = C_TXT;
    }
    games++;
    game_state = 2;
    clear_screen();
    box_log(0, 0, 128, 192, COL_BG);
    rows_reset();
    set_msg("DIGITE E ENTER");
    scopy(reply_buf,
          "OLA, SOU ELIZA. QUAL O PROBLEMA?");
    queue_reply(reply_buf);
    prev_input = read_input();
    draw_field();
}

static void play_frame(int input)
{
    /* resposta da ELIZA entra linha a
     * linha; digitacao trava ate acabar */
    if (pending_n > pending_i) {
        pending_timer--;
        if (pending_timer <= 0) {
            push_line(pending_buf[pending_i],
                      pending_col[pending_i]);
            pending_i++;
            pending_timer = reveal_interval();
            sfx_ok();
            if (pending_i >= pending_n) {
                digs_no++;
                if (end_pending) {
                    draw_field();
                    finish_session();
                    return;
                }
                if (!control_joystick_mode
                    && shots_no == 0)
                    set_msg("DIGITE E ENTER");
            }
            draw_field();
        }
        prev_input = input;
        return;
    }
    if (control_joystick_mode) {
        int edge;
        edge = input & ~prev_input;
        prev_input = input;
        if (edge & MOVE_DOWN) {
            sel_no++;
            if (sel_no > 15) sel_no = 0;
            sfx_ok();
            draw_field();
        } else if (edge & MOVE_UP) {
            sel_no--;
            if (sel_no < 0) sel_no = 15;
            sfx_ok();
            draw_field();
        } else if (edge & MOVE_RIGHT) {
            sel_no += 4;
            if (sel_no > 15) sel_no -= 16;
            sfx_ok();
            draw_field();
        } else if (edge & MOVE_LEFT) {
            sel_no -= 4;
            if (sel_no < 0) sel_no += 16;
            sfx_ok();
            draw_field();
        } else if (edge & MOVE_FIRE) {
            bottle_no++;
            send_message(phrases[sel_no]);
        }
        return;
    }
    prev_input = input;
    if (!ev_char)
        return;
    if (ev_char == '[') {
        char text[49];
        scopy(text, input_buf);
        input_len = 0;
        input_buf[0] = 0;
        if (text[0])
            send_message(text);
        else
            draw_field();
    } else if (ev_char == ']') {
        if (input_len > 0) {
            input_len--;
            input_buf[input_len] = 0;
            bonks_no++;
            sfx_ok();
            draw_field();
        }
    } else if (ev_char == '\\') {
        if (input_len > 0 && input_len < 48
            && input_buf[input_len - 1] != ' ') {
            input_buf[input_len] = ' ';
            input_len++;
            input_buf[input_len] = 0;
            draw_field();
        }
    } else if ((ev_char >= 'A' && ev_char <= 'Z')
               || (ev_char >= '0' && ev_char <= '9')
               || ev_char == '.' || ev_char == ','
               || ev_char == ';' || ev_char == ':'
               || ev_char == '-' || ev_char == '/') {
        if (input_len < 48) {
            input_buf[input_len] = ev_char;
            input_len++;
            input_buf[input_len] = 0;
            draw_field();
        }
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
    int i;
    round_no = 11100;
    games = 0;
    hi_score = 0;
    frame_no = 0;
    lives = 16;
    level_no = 1;
    tone_opt = 0;
    long_opt = 0;
    spd_opt = 1;
    goal_no = 6;
    themes_no = 0;
    mood_no = 0;
    sel_no = 0;
    input_len = 0;
    input_buf[0] = 0;
    reply_buf[0] = 0;
    last_cat = -1;
    pending_n = 0;
    pending_i = 0;
    for (i = 0; i < 6; i++) {
        lines_buf[i][0] = 0;
        lines_col[i] = C_TXT;
    }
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
                tone_opt++;
                if (tone_opt > 2) tone_opt = 0;
                draw_title_status();
            } else if (ev_char == 'Z') {
                long_opt = long_opt ? 0 : 1;
                goal_no = long_opt ? 9 : 6;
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
        } else if (game_state == 2) {
            play_frame(input);
        }
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0)
                ay_tone(0, 0, 0);
        }
        frame_wait();
    }
    return 0;
}
