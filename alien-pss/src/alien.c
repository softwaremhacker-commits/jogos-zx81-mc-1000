/*
 * ALIEN ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ----------------------------------------------------
 * CORRECAO/TROCA DECLARADA: o titulo pedido para a
 * sequencia 36, The Alien, nao teve edicao ZX81
 * confirmada em descricoes publicas: The Alien e titulo
 * de outras maquinas (Avalon Hill; UMI no VIC-20). O
 * jogo do ZX81 e Alien, Personal Software Services
 * (PSS), ZX81 16K, 1982, de P. Merriman, vendido no
 * pacote Space Pack. Descricoes publicas registram as
 * regras: tripulante na ponte, separada do porao de
 * carga por um campo de forca; o alien e as armas estao
 * no porao; 4 tripulantes (vidas); armas indicadas por
 * letras, com identidade sorteada (laser, sonica,
 * explosivos que atordoam, gerador de forca ineficaz,
 * macarico etc.); tiro a ate 2 casas; apos o uso a arma
 * cai a frente de quem atirou (sem espaco p/ cair, nao
 * atira) e bloqueia o alien; alien com 200 de energia,
 * dano conforme a arma; morto um tripulante, as armas
 * voltam aos lugares (identidades mantidas) e entra o
 * proximo. Recriacao original, escrita do zero em C
 * (z88dk, alvo +mc1000), a partir dessas regras
 * publicas. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado; nave,
 * desenhos e sons sao originais (o som e adaptacao: o
 * ZX81 nao tinha). Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 36 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so as celulas dos
 * personagens e das armas alteradas sao redesenhadas),
 * quem comeca escolhe teclado/joystick (Q e o baixo do
 * joystick 1). Tres versoes do mesmo fonte: CG6
 * colorida (principal, 128x192, 4 cores CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO,
 * 256x192, preto sobre branco, $80=$9E) e blocos SG6
 * (-DSG6, 64x48 elementos, $80=$60, letras de bloco;
 * A/S global, sem misturar texto com blocos; EMU1000
 * nao renderiza SG6). Limite duro 16 KB: BSS abaixo de
 * $4000. Sem soma de comparacoes booleanas (sccz80
 * miscompila).
 */
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_WALL    2
#define C_FIELD   0
#define C_PLAYER  1
#define C_ALIEN   3
#define C_WEAPON  1
#define C_EYE     4
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_FIELD   0
#define C_PLAYER  0
#define C_ALIEN   0
#define C_WEAPON  0
#define C_EYE     1
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_FIELD   0
#define C_PLAYER  1
#define C_ALIEN   3
#define C_WEAPON  1
#define C_EYE     2
#define BG_BYTE   0xAA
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

static void rect(int x, int y, int w, int h, unsigned char c)
{
    if (w <= 0 || h <= 0 || x < 0 || y < 0 || x >= 128 || y >= 192)
        return;
    if (x + w > 128) w = 128 - x;
    if (y + h > 192) h = 192 - y;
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
    ld      (hl), 0xAA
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
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01}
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

static void rect_el(int ex, int ey, int ew, int eh, unsigned char c)
{
    int i, j;
    if (ex == 0 && ew >= 64) {   /* fileira inteira: direto no byte */
        for (j = 0; j < eh; j++) {
            int yy = ey + j;
            unsigned char *p;
            unsigned char mask;
            if (yy < 0 || yy >= 48)
                continue;
            p = sg_target + sg_row_off[yy];
            mask = (yy % 3 == 0) ? 0x30 : (yy % 3 == 1) ? 0x0C : 0x03;
            for (i = 0; i < 32; i++) {
                if (c >= 4)
                    p[i] &= (unsigned char)~mask;
                else
                    p[i] = (unsigned char)((c << 6) | (p[i] & 0x3F) | mask);
            }
        }
        return;
    }
    for (j = 0; j < eh; j++)
        for (i = 0; i < ew; i++)
            sg_plot_el(ex + i, ey + j, c);
}

/* retangulo em coordenadas logicas 128x192 */
static void rect(int x, int y, int w, int h, unsigned char c)
{
    int ew = w >> 1, eh = h >> 2;
    if (ew < 1) ew = 1;
    if (eh < 1) eh = 1;
    rect_el(x >> 1, y >> 2, ew, eh, c);
}

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 511
    ld      (hl), 0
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
    if (value < 0) {
        dst[j++] = '-';
        value = -value;
    }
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

static const unsigned char font[43][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,5,5,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {0,2,0,2,0},
    {0,2,7,2,0}, {7,1,3,0,2}, {1,1,2,4,4},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:+?/";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

/* texto em coordenadas nativas: pixels (CG6/RG6, scale 1 ou 2)
 * ou elementos (SG6, glifo 3x5, avanco 4). Linhas de ate 15
 * caracteres cabem nas tres versoes. */
#ifndef SG6
/* pixel direto na VRAM em assembly (o rect por pixel, e
 * depois o plot em C com shifts variaveis, deixavam a
 * folha lenta demais: segundos por redesenho) */
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)         ; x
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a              ; shift = 6-2*(x&3)
    ld a,(ix+4)         ; c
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
    ld b,a              ; mascara invertida
    ld l,(ix+6)         ; y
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
    const unsigned char *g;
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (col == 0 ? 4 : col == 1 ? 2 : 1)) {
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

static int line_y(int row)
{
#ifdef SG6
    return row * 6;
#else
    return 6 + row * 16;
#endif
}

static void draw_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 1);
#else
    int x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, line_y(row), s, c, 2);
#endif
}

/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas de evento:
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
static int input_fire_key;
int input_down_held;
static unsigned char rows_now[8];
static unsigned char rows_prev[8];
static int ev_char;

static void poll_input(void)
{
    int r, c;
    for (r = 0; r < 8; r++)
        rows_now[r] = scan_line((unsigned char)~(1 << r));
    ev_char = 0;
    for (c = 0; c < 6 && !ev_char; c++)
        for (r = 0; r < 8; r++)
            if ((rows_now[r] & (1 << c))
                && !(rows_prev[r] & (1 << c))) {
                if (c < 4)
                    ev_char = '@' + c * 8 + r;
                else if (c == 4)
                    ev_char = '0' + r;
                else if (r < 2)
                    ev_char = '8' + r;
                break;
            }
    for (r = 0; r < 8; r++)
        rows_prev[r] = rows_now[r];
}

static void input_reset(void)
{
    int r;
    for (r = 0; r < 8; r++) {
        rows_now[r] = 0;
        rows_prev[r] = 0;
    }
    ev_char = 0;
}

static int read_input(void)
{
    /* usa a foto da matriz que poll_input acabou de varrer
     * (reg7 reescrito a cada linha da varredura) */
    int input = 0;
    unsigned char y1 = rows_now[1];
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    input_down_held = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) {
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {  /* teclado: 5 esq 6 baixo 7 cima 8 dir (cursor) */
        if (rows_now[5] & 0x10) input |= MOVE_LEFT;   /* 5 */
        if (rows_now[6] & 0x10) {                     /* 6 */
            input |= MOVE_DOWN;
            input_down_held = 1;
        }
        if (rows_now[7] & 0x10) input |= MOVE_UP;     /* 7 */
        if (rows_now[0] & 0x20) input |= MOVE_RIGHT;  /* 8 */
    }
    if (rows_now[5] & 0x02) {                         /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (rows_now[4] & 0x08) {         /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (rows_now[6] & 0x01) {         /* F, como no original */
        input |= MOVE_FIRE;
        input_fire_key = 1;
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
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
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

/* periodos guardados pela metade (x2 no beep) */
static const unsigned char sfx_notes[5][8] = {
    {96,2,64,2,0,0,0,0},                /* ok */
    {250,4,0,0,0,0,0,0},                /* erro */
    {192,2,128,2,85,4,0,0},             /* encontro */
    {128,5,96,5,64,5,48,12},            /* vitoria */
    {64,6,96,6,192,14,255,8}            /* morte */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i] * 2, 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 4) {
        ay_noise(12, 8);
        beep(510, 9, 6);
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_enc()     sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_doom()    sfx(4)

/* ---------------- o jogo ----------------------------------------
 * Alien (PSS, ZX81 16K, 1982), substituto declarado de
 * The Alien (sem edicao ZX81 confirmada; ver README):
 * 4 tripulantes entram um a um no porao de carga, alem
 * do campo de forca, pegam armas de letra com identidade
 * sorteada e atiram no alien (200 de energia) a ate 2
 * casas; a arma usada cai a frente e bloqueia o alien;
 * morto um tripulante, armas voltam aos lugares com as
 * identidades mantidas e o dano ja feito permanece. */
#define MW 15
#define MH 19
#define OX 4
#define OY 16
#define NWEAP 8
static const char *ship[MH] = {
    "###############",
    "#..|....#.....#",
    "#..|.#..#..#..#",
    "#..|.#.....#..#",
    "#..|..###.##..#",
    "#..|......#...#",
    "#..|..#...#.#.#",
    "#..|..#.......#",
    "#..|..#.####..#",
    "#......#......#",
    "#..|..#..#....#",
    "#..|.....#.#..#",
    "#..|.###.....##",
    "#..|....#..#..#",
    "#..|.#..#.....#",
    "#..|.#....###.#",
    "#..|......#...#",
    "#..|..........#",
    "###############"
};
/* direcoes: 0 cima, 1 esquerda, 2 baixo, 3 direita */
static const int dir_dx[4] = {0,-1,0,1};
static const int dir_dy[4] = {-1,0,1,0};
static const int weap_home_x[NWEAP] = {5,13,5,12,5,13,5,12};
static const int weap_home_y[NWEAP] = {1,1,5,7,11,13,15,17};
/* tipos: 0 laser 1 sonica 2 explosivo 3 macarico
 * 4 eletrico 5 rede 6 gerador 7 acido */
static const int weap_damage[NWEAP] = {60,40,18,30,25,10,0,35};
static const int weap_stun[NWEAP] = {0,0,90,0,45,150,0,0};
static const char *weap_name[NWEAP] = {
    "LASER","SONICA","EXPLOSIVO","MACARICO",
    "ELETRICO","REDE","GERADOR","ACIDO"
};
int game_state;         /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, crew, alien_hp, won;
int px, py, pdir;       /* celulas */
int alien_x, alien_y, alien_wait, alien_stun;
int carried;            /* indice da arma ou -1 */
int weapon_x[NWEAP], weapon_y[NWEAP];
int weapon_type[NWEAP], weapon_known[NWEAP];
int shots, hits, deaths, games, pickups;
int paused, frame_no;
static int hud_dirty, sound_timer, msg_code, msg_drawn, msg_timer;
static int prev_px, prev_py, prev_ax, prev_ay;
static int move_cool, fire_cool;
static unsigned int rng_state;
static int bfs_dist[MH][MW];
static unsigned char bfs_qx[MH*MW], bfs_qy[MH*MW];
static void mirror_score(void){*(volatile unsigned char*)0x0123=(unsigned char)score;*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);if(score>hi_score)hi_score=score;}
static void add_score(int n){score+=n;if(score>32000)score=32000;mirror_score();hud_dirty=1;}
static void draw_small_centered(int y,const char*s){
#ifdef SG6
 int x=(64-slen(s)*4)/2; if(x<0)x=0; draw_text_xy(x,y,s,C_TXT,1);
#else
 int x=(128-slen(s)*4)/2; if(x<0)x=0; draw_text_xy(x,y,s,C_TXT,1);
#endif
}
#ifdef SG6
static const unsigned char mini[36][3]={{2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},{5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},{2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},{5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},{7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},{7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}};
static void mini_text(int x,int y,const char*s,unsigned char c){int r,col;for(;*s;s++){const unsigned char*g=0;if(*s>='A'&&*s<='Z')g=mini[*s-'A'];if(*s>='0'&&*s<='9')g=mini[26+*s-'0'];if(g)for(r=0;r<3;r++)for(col=0;col<3;col++)if(g[r]&(4>>col))sg_plot_el(x+col,y+r,c);x+=4;}}
static void mini_centered(int y,const char*s){int x=(64-slen(s)*4)/2;if(x<0)x=0;mini_text(x,y,s,C_TXT);}
#endif
static unsigned int rnd(void){rng_state^=rng_state<<7;rng_state^=rng_state>>9;rng_state^=rng_state<<8;return rng_state;}
static int weapon_at(int cx,int cy){int i;
 for(i=0;i<NWEAP;i++)
  if(weapon_x[i]==cx&&weapon_y[i]==cy)return i;
 return -1;}
static int player_passable(int cx,int cy){
 if(cx<0||cx>=MW||cy<0||cy>=MH)return 0;
 return ship[cy][cx]!='#';}
static int alien_passable(int cx,int cy){
 if(cx<0||cx>=MW||cy<0||cy>=MH)return 0;
 if(ship[cy][cx]=='#'||ship[cy][cx]=='|')return 0;
 if(cx==3)return 0;              /* campo de forca e a porta */
 if(weapon_at(cx,cy)>=0)return 0;
 return 1;}
static void clip_rect(int x,int y,int w,int h,unsigned char c){
 if(x<0){w+=x;x=0;}
 if(y<0){h+=y;y=0;}
 if(x+w>128)w=128-x;
 if(y+h>192)h=192-y;
 if(w>0&&h>0)rect(x,y,w,h,c);}
static void draw_cell(int cx,int cy){int x,y,wi;char buf[2];
 if(cx<0||cx>=MW||cy<0||cy>=MH)return;
 x=OX+cx*8;y=OY+cy*8;
#ifdef SG6
 if(ship[cy][cx]=='#'){rect_el(2+cx*4,4+cy*2,4,2,C_BG);
  rect_el(3+cx*4,4+cy*2,2,2,C_WALL);return;}
 rect_el(2+cx*4,4+cy*2,4,2,C_BG);
 if(ship[cy][cx]=='|'){rect_el(3+cx*4,4+cy*2,1,2,C_FIELD);return;}
 if(cx==3&&cy==9){rect_el(3+cx*4,4+cy*2,1,2,C_FIELD);
  rect_el(3+cx*4,5+cy*2,1,1,C_BG);return;}
 wi=weapon_at(cx,cy);
 if(wi>=0){buf[0]=(char)('A'+wi);buf[1]=0;
  mini_text(2+cx*4,4+cy*2,buf,C_WEAPON);}
#else
 if(ship[cy][cx]=='#'){rect(x,y,8,8,C_WALL);
  rect(x+2,y+2,4,4,C_BG);return;}
 rect(x,y,8,8,C_BG);
 if(ship[cy][cx]=='|'){rect(x+3,y,2,8,C_FIELD);
  rect(x+1,y+3,6,1,C_FIELD);return;}
 if(cx==3&&cy==9){rect(x+3,y,2,2,C_FIELD);
  rect(x+3,y+6,2,2,C_FIELD);return;}
 wi=weapon_at(cx,cy);
 if(wi>=0){buf[0]=(char)('A'+wi);buf[1]=0;
  draw_text_xy(x+2,y+1,buf,C_WEAPON,1);
  rect(x+1,y+7,6,1,C_WEAPON);}
#endif
}
static void draw_ship(void){int cx,cy;
 for(cy=0;cy<MH;cy++)for(cx=0;cx<MW;cx++)draw_cell(cx,cy);}
static void draw_player_at(int cx,int cy,int dir){int x,y;
 x=OX+cx*8;y=OY+cy*8;
#ifdef SG6
 rect_el(2+cx*4,4+cy*2,3,2,C_PLAYER);
 rect_el(3+cx*4,4+cy*2,1,1,C_BG);
#else
 clip_rect(x+2,y+1,4,3,C_PLAYER);
 clip_rect(x+3,y+2,2,1,C_BG);
 clip_rect(x+1,y+4,6,3,C_PLAYER);
 if(dir==3)clip_rect(x+6,y+4,2,1,C_PLAYER);
 else if(dir==1)clip_rect(x,y+4,2,1,C_PLAYER);
 else if(dir==0)clip_rect(x+3,y,2,1,C_PLAYER);
 else clip_rect(x+3,y+7,2,1,C_PLAYER);
#endif
}
static void draw_alien_at(int cx,int cy){int x,y;
 x=OX+cx*8;y=OY+cy*8;
#ifdef SG6
 rect_el(2+cx*4,4+cy*2,3,2,C_ALIEN);
 rect_el(2+cx*4,4+cy*2,1,1,C_EYE);
 rect_el(4+cx*4,4+cy*2,1,1,C_EYE);
#else
 clip_rect(x+1,y+1,6,5,C_ALIEN);
 clip_rect(x+2,y,4,1,C_ALIEN);
 clip_rect(x+2,y+2,1,2,C_EYE);
 clip_rect(x+5,y+2,1,2,C_EYE);
 clip_rect(x+3,y+5,2,1,C_EYE);
 clip_rect(x,y+6,2,2,C_ALIEN);
 clip_rect(x+6,y+6,2,2,C_ALIEN);
#endif
}
static void draw_entities(void){
 draw_alien_at(alien_x,alien_y);
 draw_player_at(px,py,pdir);
 prev_px=px;prev_py=py;prev_ax=alien_x;prev_ay=alien_y;}
static void refresh_entities(void){
 draw_cell(prev_px,prev_py);
 draw_cell(prev_ax,prev_ay);
 draw_entities();}
static void draw_hud(void){char buf[40],num[10];int i,w;
#ifdef SG6
 rect_el(0,0,64,4,4);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);
 mini_text(1,0,buf,C_TXT);
 scopy(buf,"T");num_to_str(num,crew);scat(buf,num);
 mini_text(25,0,buf,C_TXT);
 scopy(buf,"A");num_to_str(num,alien_hp);scat(buf,num);
 mini_text(37,0,buf,C_TXT);
 if(carried>=0){buf[0]=(char)('A'+carried);buf[1]=0;
  mini_text(57,0,buf,C_TXT);}
 w=alien_hp*60/200;if(w<0)w=0;if(w>60)w=60;
 rect_el(2,3,w,1,C_ALIEN);
#else
 rect(0,0,128,15,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);
 draw_text_xy(2,1,buf,C_TXT,1);
 scopy(buf,"TRIP ");num_to_str(num,crew);scat(buf,num);
 draw_text_xy(52,1,buf,C_TXT,1);
 scopy(buf,"ALIEN ");num_to_str(num,alien_hp);scat(buf,num);
 draw_text_xy(88,1,buf,C_TXT,1);
 scopy(buf,"ARMA ");
 if(carried>=0){i=slen(buf);buf[i]=(char)('A'+carried);
  buf[i+1]=' ';buf[i+2]=0;scat(buf,weap_name[weapon_type[carried]]);}
 else scat(buf,"-");
 draw_text_xy(2,8,buf,C_TXT,1);
 w=alien_hp*40/200;if(w<0)w=0;if(w>40)w=40;
 rect(84,9,w,3,C_ALIEN);
#endif
 hud_dirty=0;}
static const char*msg_text(int code){
 if(code==1)return "SEM ARMA";
 if(code==2)return "SEM ESPACO";
 if(code==3)return "ACERTOU O ALIEN";
 if(code==4)return "ARMA INEFICAZ";
 if(code==5)return "ALIEN ATORDOADO";
 if(code==6)return "TRIPULANTE MORTO";
 if(code==7)return "ALIEN MORTO";
 if(code==8)return "TIRO NO VAZIO";
 if(code>=10&&code<10+NWEAP)return weap_name[code-10];
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;
 msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,45,64,3,4);
 if(msg_code)mini_centered(45,msg_text(msg_code));
#else
 rect(0,172,128,12,C_BG);
 if(msg_code)draw_small_centered(175,msg_text(msg_code));
#endif
}
static void set_msg(int code,int frames){
 msg_code=code;msg_timer=frames;}
static void draw_scene(void){clear_screen();draw_hud();
 draw_ship();draw_entities();msg_drawn=-1;draw_msg();}
static void reset_crew(void){int i;
 px=1;py=9;pdir=3;carried=-1;
 alien_x=12;alien_y=9;alien_wait=45;alien_stun=0;
 move_cool=0;fire_cool=0;
 for(i=0;i<NWEAP;i++){weapon_x[i]=weap_home_x[i];
  weapon_y[i]=weap_home_y[i];}
 hud_dirty=1;}
static void setup_game(void){int i,j,t;
 score=0;crew=4;alien_hp=200;won=0;deaths=0;
 shots=0;hits=0;pickups=0;games++;
 rng_state=(unsigned int)(ticks+frame_no+0xACE1);
 for(i=0;i<NWEAP;i++){weapon_type[i]=i;weapon_known[i]=0;}
 for(i=NWEAP-1;i>0;i--){j=(int)(rnd()%(i+1));
  t=weapon_type[i];weapon_type[i]=weapon_type[j];
  weapon_type[j]=t;}
 reset_crew();frame_no=0;paused=0;
 msg_code=0;msg_timer=0;mirror_score();
 game_state=2;draw_scene();sfx_enc();}
static void draw_title(void){char buf[40],num[10];
 reset_crew();alien_hp=200;crew=4;
 clear_screen();
 draw_line(0,"ALIEN",C_TXT);
#ifdef SG6
 draw_alien_at(7,4);draw_player_at(4,4,3);
 draw_small_centered(18,"PSS ZX81 1982");
 draw_small_centered(25,"M FOGO COMECA");
 draw_small_centered(32,"H AJUDA");
 scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
 mini_centered(44,buf);
#else
 draw_alien_at(9,4);draw_player_at(5,4,3);
 draw_small_centered(72,"PSS ZX81 1982");
 draw_small_centered(88,"4 TRIPULANTES");
 draw_small_centered(100,"ARMAS DE LETRA");
 draw_small_centered(116,"M OU FOGO COMECA");
 draw_small_centered(128,"H AJUDA");
 scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
 draw_small_centered(152,buf);
 draw_small_centered(168,"MATE O ALIEN");
#endif
}
static void draw_help(void){clear_screen();
 draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(10,"ENTRE NO PORAO");
 draw_small_centered(17,"PEGUE A ARMA");
 draw_small_centered(24,"ATIRE 2 CASAS");
 draw_small_centered(31,"ARMA CAI FRENTE");
 draw_small_centered(38,"4 TRIPULANTES");
 mini_centered(45,"M FOGO VOLTA");
#else
 draw_small_centered(36,"CRUZE O CAMPO DE FORCA");
 draw_small_centered(48,"PEGUE UMA ARMA DE LETRA");
 draw_small_centered(60,"A IDENTIDADE E SORTEADA");
 draw_small_centered(72,"FOGO+DIRECAO ATIRA ATE");
 draw_small_centered(84,"2 CASAS DE DISTANCIA");
 draw_small_centered(96,"A ARMA USADA CAI A FRENTE");
 draw_small_centered(108,"E BLOQUEIA O ALIEN");
 draw_small_centered(120,"ALIEN TEM 200 DE ENERGIA");
 draw_small_centered(132,"5 6 7 8 MOVE  ENTER PAUSA");
 draw_small_centered(144,"T TITULO");
#endif
}
static void draw_num_line(int row,const char*label,int v){
 char buf[40],num[10];scopy(buf,label);
 num_to_str(num,v);scat(buf,num);draw_line(row,buf,C_TXT);}
static void draw_end(void){clear_screen();
 if(won)draw_line(0,"ALIEN MORTO",C_TXT);
 else draw_line(0,"FIM DE JOGO",C_TXT);
 draw_num_line(2,"PONTOS ",score);
 draw_num_line(3,"TRIPULANTES ",crew);
 draw_num_line(4,"TIROS ",shots);
 draw_num_line(5,"ACERTOS ",hits);
 draw_num_line(6,"RECORD ",hi_score);
#ifdef SG6
 draw_small_centered(44,"M FOGO VOLTA");
#else
 draw_small_centered(150,"M OU FOGO VOLTA");
#endif
}
static void blip(int period){ay_tone(1,period,7);sound_timer=2;}
static void game_over(void){game_state=3;mirror_score();
 draw_end();if(won)sfx_fanfare();else sfx_doom();}
static void crew_dies(void){deaths++;crew--;hud_dirty=1;
 if(crew<=0){game_over();return;}
 set_msg(6,120);reset_crew();draw_scene();sfx_bad();}
static void alien_dies(void){won=1;
 add_score(500+250*crew);set_msg(7,120);game_over();}
static void pickup_or_swap(int wi){
 if(carried>=0){weapon_x[carried]=px;weapon_y[carried]=py;}
 carried=wi;weapon_x[wi]=-1;weapon_y[wi]=-1;
 weapon_known[wi]=1;pickups++;hud_dirty=1;
 set_msg(10+weapon_type[wi],90);blip(96);}
static void move_player(int dir){int nx,ny,wi;
 pdir=dir;nx=px+dir_dx[dir];ny=py+dir_dy[dir];
 if(!player_passable(nx,ny)){blip(220);return;}
 px=nx;py=ny;
 if(px==alien_x&&py==alien_y){refresh_entities();
  crew_dies();return;}
 wi=weapon_at(px,py);
 if(wi>=0)pickup_or_swap(wi);}
static void shoot(int dir){int d,cx,cy,drop_x,drop_y,found;
 int wi,type,dmg;
 pdir=dir;
 if(carried<0){set_msg(1,60);sfx_bad();return;}
 /* onde a arma cai: 1 casa a frente livre, senao 2
  * (atras do alien colado); sem espaco, nao atira */
 drop_x=-1;drop_y=-1;
 for(d=1;d<=2;d++){cx=px+dir_dx[dir]*d;cy=py+dir_dy[dir]*d;
  if(player_passable(cx,cy)&&weapon_at(cx,cy)<0
     &&!(cx==alien_x&&cy==alien_y)
     &&ship[cy][cx]!='|'&&cx!=3){
   drop_x=cx;drop_y=cy;break;}}
 if(drop_x<0){set_msg(2,60);sfx_bad();return;}
 wi=carried;type=weapon_type[wi];carried=-1;
 weapon_x[wi]=drop_x;weapon_y[wi]=drop_y;
 shots++;hud_dirty=1;fire_cool=20;
 found=0;
 for(d=1;d<=2;d++){cx=px+dir_dx[dir]*d;cy=py+dir_dy[dir]*d;
  if(!player_passable(cx,cy)||ship[cy][cx]=='|')break;
  if(cx==alien_x&&cy==alien_y){found=1;break;}
  if(weapon_at(cx,cy)>=0&&!(cx==drop_x&&cy==drop_y))break;}
 draw_cell(drop_x,drop_y);
 if(found){hits++;dmg=weap_damage[type];
  alien_hp-=dmg;add_score(dmg);
  if(weap_stun[type]>0)alien_stun=weap_stun[type];
  if(alien_hp<=0){alien_hp=0;refresh_entities();
   alien_dies();return;}
  if(dmg==0)set_msg(4,90);
  else if(weap_stun[type]>0)set_msg(5,90);
  else set_msg(3,90);
  sfx_ok();}
 else{set_msg(8,60);blip(160);}
 hud_dirty=1;}
static int alien_interval(void){
 if(alien_hp>150)return 16;
 if(alien_hp>100)return 13;
 if(alien_hp>50)return 10;
 return 8;}
static void move_alien(void){int cx,cy,d,tx,ty,head,tail;
 int best,bestd,nx,ny;
 if(alien_stun>0){alien_stun--;return;}
 if(alien_wait>0){alien_wait--;return;}
 alien_wait=alien_interval();
 tx=px;ty=py;
 if(px<4){tx=4;ty=9;}    /* ponte: espera na porta */
 for(cy=0;cy<MH;cy++)for(cx=0;cx<MW;cx++)
  bfs_dist[cy][cx]=-1;
 head=0;tail=0;
 bfs_dist[ty][tx]=0;
 bfs_qx[tail]=(unsigned char)tx;
 bfs_qy[tail]=(unsigned char)ty;tail++;
 while(head<tail){cx=bfs_qx[head];cy=bfs_qy[head];head++;
  for(d=0;d<4;d++){nx=cx+dir_dx[d];ny=cy+dir_dy[d];
   if(nx<0||nx>=MW||ny<0||ny>=MH)continue;
   if(bfs_dist[ny][nx]>=0)continue;
   if(!alien_passable(nx,ny)
      &&!(nx==alien_x&&ny==alien_y))continue;
   bfs_dist[ny][nx]=bfs_dist[cy][cx]+1;
   bfs_qx[tail]=(unsigned char)nx;
   bfs_qy[tail]=(unsigned char)ny;tail++;}}
 best=-1;bestd=32000;
 for(d=0;d<4;d++){nx=alien_x+dir_dx[d];
  ny=alien_y+dir_dy[d];
  if(nx==px&&ny==py){alien_x=nx;alien_y=ny;
   refresh_entities();crew_dies();return;}
  if(!alien_passable(nx,ny))continue;
  if(bfs_dist[ny][nx]>=0&&bfs_dist[ny][nx]<bestd){
   bestd=bfs_dist[ny][nx];best=d;}}
 if(best>=0){alien_x+=dir_dx[best];
  alien_y+=dir_dy[best];}}
static void step_game(int input){int dir;
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 if(move_cool>0)move_cool--;
 if(fire_cool>0)fire_cool--;
 dir=-1;
 if(input&MOVE_UP)dir=0;
 else if(input&MOVE_LEFT)dir=1;
 else if(input&MOVE_DOWN)dir=2;
 else if(input&MOVE_RIGHT)dir=3;
 if(dir>=0){
  if(input&MOVE_FIRE){if(fire_cool==0)shoot(dir);}
  else if(move_cool==0){move_player(dir);move_cool=5;}}
 if(game_state!=2)return;
 move_alien();
 if(game_state!=2)return;
 refresh_entities();draw_msg();
 if(hud_dirty)draw_hud();}
#define MC_PLAY ((volatile unsigned char*)0x0104)
#define MC_PLAYMX ((volatile unsigned char*)0x0105)
#define MC_HEAD ((volatile unsigned char*)0x0106)
#define MC_RCRDPT ((volatile unsigned int*)0x0109)
#define MC_RECORD ((volatile unsigned char*)0x010B)
#define MC_JOB ((volatile unsigned char*)0x0120)
#define MC_SCOREA ((volatile unsigned char*)0x0123)
#define MC_SCOREB ((volatile unsigned char*)0x0124)
#define MC_JOBM ((volatile unsigned char*)0x0130)
#define MC_DSNAM ((volatile unsigned int*)0x0163)
#define MC_DENAM ((volatile unsigned int*)0x0165)
static void gaming_mode_init(void){int i;
 volatile unsigned char*page=(volatile unsigned char*)0x0100;
 for(i=0;i<256;i++)page[i]=0xFF;
 *MC_PLAY=0x01;*MC_PLAYMX=0x01;*MC_HEAD=0x00;*MC_RCRDPT=0x010B;
 for(i=0;i<16;i++)MC_RECORD[i]=0;
 *MC_JOB=0xC9;*MC_SCOREA=0;*MC_SCOREB=0;*MC_JOBM=0xC9;
 page[0x39]=0;page[0x42]=0;page[0x4B]=0;page[0x5E]=0;
 *MC_DSNAM=0x8000;*MC_DENAM=0x8200;}
int main(void){
 score=0;hi_score=0;crew=4;alien_hp=200;won=0;
 deaths=0;shots=0;hits=0;pickups=0;games=0;
 paused=0;frame_no=0;hud_dirty=0;sound_timer=0;
 msg_code=0;msg_drawn=-1;msg_timer=0;rng_state=0xACE1;
 carried=-1;alien_stun=0;move_cool=0;fire_cool=0;
 reset_crew();game_state=0;control_joystick_mode=0;
 prev_px=px;prev_py=py;prev_ax=alien_x;prev_ay=alien_y;
#ifdef SG6
 sg_target=(unsigned char*)0x8000;
#endif
 __asm__("\tdi\n");gaming_mode_init();
#if defined(SG6)
 z80_outp(0x80,0x60);
#elif defined(MONO)
 z80_outp(0x80,0x9E);
#else
 z80_outp(0x80,0x98);
#endif
 ay_init();
 *(unsigned char*)0x0038=0xC3;
 *(unsigned int*)0x0039=(unsigned int)tick_isr;
 ticks=0;next_frame=0;input_reset();
 __asm__("\tei\n");draw_title();
 for(;;){int input,back;
  poll_input();input=read_input();
  back=control_joystick_mode?ev_char=='9':ev_char=='M'||ev_char=='\\';
  if(game_state==0){
   if(ev_char=='H'){game_state=1;draw_help();}
   else if(ev_char=='M'||ev_char=='\\'||ev_char=='['){
    control_joystick_mode=0;setup_game();}
   else if(ev_char=='9'){control_joystick_mode=1;setup_game();}
  }else if(game_state==1){
   if(ev_char=='M'||ev_char=='\\'||ev_char=='9'){
    game_state=0;draw_title();}
  }else if(game_state==3){
   if(back){game_state=0;draw_title();}
  }else if(game_state==2){
   if(ev_char=='T'){game_state=0;draw_title();}
   else if(ev_char=='['){paused=paused?0:1;
    if(paused){
#ifndef SG6
     draw_small_centered(88,"PAUSA");
#else
     mini_text(24,22,"PAUSA",C_TXT);
#endif
    }else draw_scene();
   }else if(!paused)step_game(input);
  }
  frame_wait();}
 return 0;}
