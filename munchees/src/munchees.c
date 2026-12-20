/*
 * MUNCHES ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ----------------------------------------------------
 * TROCA DECLARADA: o titulo pedido para a sequencia 35,
 * The Sorcerer, nao teve edicao ZX81 confirmada em
 * descricoes publicas (as buscas so encontram Sorcerer's
 * Castle e Sorcerer's Island, ja convertidos, e o
 * Sorcerer da Infocom, sem versao ZX81). O substituto e
 * Munchees, Quicksilva, ZX81 16K (1983), confirmado em
 * descricoes publicas: labirinto de pontos com 1 a 4
 * fantasmas a escolha, 3 Munchees, power pills, portas
 * laterais, fruta, Munchee extra, record e velocidade
 * crescente. Recriacao original, escrita do zero em C
 * (z88dk, alvo +mc1000), a partir dessas regras publicas.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou
 * som do original foi copiado; labirinto, desenhos e
 * sons sao originais (o som e adaptacao: o ZX81 nao
 * tinha). Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 35 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so as caixas dos
 * personagens sao restauradas/redesenhadas), quem comeca
 * escolhe teclado/joystick (Q e o baixo do joystick 1).
 * Tres versoes do mesmo fonte: CG6 colorida (principal,
 * 128x192, 4 cores CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48 elementos,
 * $80=$60, letras de bloco; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000. Sem soma de
 * comparacoes booleanas (sccz80 miscompila).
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
#define C_DOT     1
#define C_PLAYER  1
#define C_FRUIT   3
#define C_FRIGHT  2
#define C_EYE     4
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_DOT     0
#define C_PLAYER  0
#define C_FRUIT   0
#define C_FRIGHT  1
#define C_EYE     1
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_DOT     1
#define C_PLAYER  1
#define C_FRUIT   3
#define C_FRIGHT  0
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
    if (rows_now[4] & 0x02) {                         /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (rows_now[4] & 0x08) {         /* espaco */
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
 * Munchees (Quicksilva, ZX81 16K, 1983), substituto
 * declarado de The Sorcerer (sem edicao ZX81 confirmada;
 * ver README): labirinto de pontos com 1 a 4 fantasmas a
 * escolha do jogador, 3 Munchees (vidas), power pills que
 * invertem a caca por instantes, portas laterais
 * (tunel), fruta de bonus, Munchee extra por pontuacao,
 * record e velocidade crescente a cada labirinto limpo.
 * Labirinto, desenhos e sons originais desta conversao. */
#define MW 15
#define MH 19
#define OX 4
#define OY 16
#define TUNNEL_ROW 8
static const char *maze[MH] = {
    "###############",
    "#......#......#",
    "#.###.###.###.#",
    "#o#.........#o#",
    "#.##.##.##.##.#",
    "#....#...#....#",
    "###.#.....#.###",
    "#...#.....#...#",
    "....#.###.#....",
    "#...#.....#...#",
    "###.#.....#.###",
    "#....#...#....#",
    "#.##.##.##.##.#",
    "#o#.........#o#",
    "#.###.###.###.#",
    "#......#......#",
    "##.##..#..##.##",
    "#.............#",
    "###############"
};
/* direcoes: 0 cima, 1 esquerda, 2 baixo, 3 direita */
static const int dir_dx[4] = {0,-1,0,1};
static const int dir_dy[4] = {-1,0,1,0};
static const int ghost_home_x[4] = {5,9,5,9};
static const int ghost_home_y[4] = {7,7,9,9};
static const int scatter_x[4] = {1,13,1,13};
static const int scatter_y[4] = {1,1,17,17};
int game_state;
int level, score, hi_score, lives;
int px, py, pdir, pdesired;
int ghosts_sel, ghosts_active;
int ghost_x[4], ghost_y[4], ghost_dir[4];
int ghost_mode[4];              /* 0 espera, 1 caca, 2 olhos */
int ghost_delay[4];
int dots_left, dots_eaten, fright_timer, chain;
int fruit_active, fruit_timer, fruit_eaten, fruit_shown;
int deaths, ghosts_eaten, levels_cleared, bonus_life_given;
int paused, frame_no, state_timer, games;
static unsigned char dots[MH][MW];   /* 0 nada, 1 ponto, 2 pilula */
static int hud_dirty, sound_timer, msg_code, msg_drawn, msg_timer;
static int prev_px, prev_py, prev_gx[4], prev_gy[4];
static int mode_timer, scatter_mode, waka;
static unsigned int rng_state;
static void mirror_score(void){*(volatile unsigned char*)0x0123=(unsigned char)score;*(volatile unsigned char*)0x0124=(unsigned char)((score>>8)&0xFF);if(score>hi_score)hi_score=score;}
static void set_msg(int code,int frames);
static void add_score(int n){score+=n;if(score>32000)score=32000;mirror_score();hud_dirty=1;
 if(!bonus_life_given&&score>=10000){bonus_life_given=1;lives++;set_msg(5,120);}}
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
static int cell_x(int x){if(x>=OX)return (x-OX)>>3;
 return -1-((OX-1-x)>>3);}
static int cell_y(int y){if(y>=OY)return (y-OY)>>3;
 return -1-((OY-1-y)>>3);}
static int aligned(int x,int y){return ((x-OX)&7)==0&&((y-OY)&7)==0;}
static int passable(int cx,int cy){
 if(cy==TUNNEL_ROW&&(cx<0||cx>=MW))return 1;
 if(cx<0||cx>=MW||cy<0||cy>=MH)return 0;
 return maze[cy][cx]!='#';}
static int can_go(int x,int y,int dir){
 return passable(cell_x(x)+dir_dx[dir],cell_y(y)+dir_dy[dir]);}
static void clip_rect(int x,int y,int w,int h,unsigned char c){
 if(x<0){w+=x;x=0;}
 if(y<0){h+=y;y=0;}
 if(x+w>128)w=128-x;
 if(y+h>192)h=192-y;
 if(w>0&&h>0)rect(x,y,w,h,c);}
static unsigned char ghost_color(int i){
#if defined(SG6)
 static const unsigned char gc[4]={3,0,1,3};
#elif defined(MONO)
 static const unsigned char gc[4]={0,0,0,0};
#else
 static const unsigned char gc[4]={3,0,1,3};
#endif
 if(fright_timer>0)return C_FRIGHT;
 return gc[i];}
static void draw_cell(int cx,int cy){int x,y;
 if(cx<0||cx>=MW||cy<0||cy>=MH)return;
 x=OX+cx*8;y=OY+cy*8;
#ifdef SG6
 if(maze[cy][cx]=='#'){rect_el(2+cx*4,4+cy*2,4,2,C_BG);
  rect_el(3+cx*4,4+cy*2,2,2,C_WALL);return;}
 rect_el(2+cx*4,4+cy*2,4,2,C_BG);
 if(dots[cy][cx]==1)rect_el(3+cx*4,4+cy*2,1,1,C_DOT);
 else if(dots[cy][cx]==2)rect_el(3+cx*4,4+cy*2,2,2,C_DOT);
#else
 if(maze[cy][cx]=='#'){rect(x,y,8,8,C_WALL);
  rect(x+2,y+2,4,4,C_BG);return;}
 rect(x,y,8,8,C_BG);
 if(dots[cy][cx]==1)rect(x+3,y+3,2,2,C_DOT);
 else if(dots[cy][cx]==2)rect(x+2,y+2,4,4,C_DOT);
#endif
}
static void draw_maze(void){int cx,cy;
 for(cy=0;cy<MH;cy++)for(cx=0;cx<MW;cx++)draw_cell(cx,cy);
#ifdef SG6
 rect_el(0,4,2,38,C_BG);rect_el(62,4,2,38,C_BG);
#else
 rect(0,OY,OX,152,C_BG);rect(124,OY,4,152,C_BG);
#endif
}
static void restore_box(int x,int y){int cx,cy,cx0,cx1,cy0,cy1;
 clip_rect(x,y,8,8,C_BG);
 cx0=cell_x(x);cx1=cell_x(x+7);cy0=cell_y(y);cy1=cell_y(y+7);
 for(cy=cy0;cy<=cy1;cy++)for(cx=cx0;cx<=cx1;cx++)draw_cell(cx,cy);}
static void draw_player_at(int x,int y,int dir){int open;
 open=(frame_no>>2)&1;
#ifdef SG6
 rect_el(x/2,y/4,3,2,C_PLAYER);
 if(open){
  if(dir==3)rect_el(x/2+2,y/4,1,1,C_BG);
  else if(dir==1)rect_el(x/2,y/4,1,1,C_BG);
  else if(dir==0)rect_el(x/2+1,y/4,1,1,C_BG);
  else rect_el(x/2+1,y/4+1,1,1,C_BG);}
#else
 clip_rect(x+1,y+1,6,6,C_PLAYER);
 clip_rect(x+2,y,4,1,C_PLAYER);
 clip_rect(x+2,y+7,4,1,C_PLAYER);
 if(open){
  if(dir==3){clip_rect(x+5,y+3,3,2,C_BG);clip_rect(x+7,y+2,1,4,C_BG);}
  else if(dir==1){clip_rect(x,y+3,3,2,C_BG);clip_rect(x,y+2,1,4,C_BG);}
  else if(dir==0){clip_rect(x+3,y,2,3,C_BG);clip_rect(x+2,y,4,1,C_BG);}
  else{clip_rect(x+3,y+5,2,3,C_BG);clip_rect(x+2,y+7,4,1,C_BG);}}
#endif
}
static void draw_ghost_at(int x,int y,unsigned char c,int eyes){
 unsigned char eye_c;
 eye_c=fright_timer>0?C_DOT:C_EYE;
#ifdef SG6
 if(!eyes){rect_el(x/2,y/4,3,1,c);
  rect_el(x/2,y/4+1,1,1,c);rect_el(x/2+2,y/4+1,1,1,c);}
 rect_el(x/2,y/4,1,1,eye_c);
 rect_el(x/2+2,y/4,1,1,eye_c);
#else
 if(!eyes){clip_rect(x+1,y+1,6,6,c);
  clip_rect(x+2,y,4,1,c);
  clip_rect(x+1,y+7,2,1,c);clip_rect(x+5,y+7,2,1,c);}
 clip_rect(x+2,y+2,2,2,eye_c);
 clip_rect(x+5,y+2,2,2,eye_c);
#endif
}
static void draw_fruit(void){int x,y;
 if(!fruit_active)return;
 x=OX+7*8;y=OY+11*8;
#ifdef SG6
 rect_el(x/2+1,y/4,2,2,C_FRUIT);
 rect_el(x/2+2,y/4,1,1,C_WALL);
#else
 clip_rect(x+2,y+3,4,4,C_FRUIT);
 clip_rect(x+3,y+1,2,2,C_WALL);
 clip_rect(x+3,y+4,1,1,C_TXT);
#endif
}
static void draw_entities(void){int i;
 draw_fruit();
 for(i=0;i<ghosts_active;i++)
  draw_ghost_at(ghost_x[i],ghost_y[i],ghost_color(i),
                ghost_mode[i]==2);
 draw_player_at(px,py,pdir);
 prev_px=px;prev_py=py;
 for(i=0;i<4;i++){prev_gx[i]=ghost_x[i];prev_gy[i]=ghost_y[i];}}
static void restore_entities(void){int i;
 restore_box(prev_px,prev_py);
 for(i=0;i<ghosts_active;i++)restore_box(prev_gx[i],prev_gy[i]);
 if(fruit_active)draw_cell(7,11);}
static void draw_hud(void){char buf[40],num[10];
#ifdef SG6
 rect_el(0,0,64,4,4);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);mini_text(1,0,buf,C_TXT);
 scopy(buf,"V");num_to_str(num,lives);scat(buf,num);mini_text(25,0,buf,C_TXT);
 scopy(buf,"N");num_to_str(num,level);scat(buf,num);mini_text(37,0,buf,C_TXT);
 scopy(buf,"F");num_to_str(num,ghosts_active);scat(buf,num);mini_text(49,0,buf,C_TXT);
 if(fright_timer>0)rect_el(1,3,fright_timer/8,1,C_TXT);
#else
 rect(0,0,128,15,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);draw_text_xy(2,1,buf,C_TXT,1);
 scopy(buf,"VIDAS ");num_to_str(num,lives);scat(buf,num);draw_text_xy(52,1,buf,C_TXT,1);
 scopy(buf,"NIVEL ");num_to_str(num,level);scat(buf,num);draw_text_xy(96,1,buf,C_TXT,1);
 scopy(buf,"FANT ");num_to_str(num,ghosts_active);scat(buf,num);
 scat(buf," RECORD ");num_to_str(num,hi_score);scat(buf,num);
 draw_text_xy(2,8,buf,C_TXT,1);
 if(fright_timer>0)rect(84,9,fright_timer/6,3,C_TXT);
#endif
 hud_dirty=0;}
static const char*msg_text(int code){
 if(code==1)return "PILULA! CACE-OS";
 if(code==2)return "FANTASMA COMIDO";
 if(code==3)return "FRUTA! BONUS";
 if(code==4)return "PEGARAM VOCE";
 if(code==5)return "MUNCHEE EXTRA";
 if(code==6)return "FRUTA APARECEU";
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,45,64,3,4);if(msg_code)mini_centered(45,msg_text(msg_code));
#else
 rect(0,172,128,12,C_BG);if(msg_code)draw_small_centered(175,msg_text(msg_code));
#endif
}
static void set_msg(int code,int frames){msg_code=code;msg_timer=frames;}
static void draw_scene(void){clear_screen();draw_hud();draw_maze();
 draw_entities();msg_drawn=-1;draw_msg();}
static void reset_positions(void){int i;
 px=OX+7*8;py=OY+17*8;pdir=1;pdesired=1;
 for(i=0;i<4;i++){ghost_x[i]=OX+ghost_home_x[i]*8;
  ghost_y[i]=OY+ghost_home_y[i]*8;
  ghost_dir[i]=0;ghost_mode[i]=0;ghost_delay[i]=i*75;}
 fright_timer=0;chain=0;fruit_active=0;fruit_timer=0;
 mode_timer=0;scatter_mode=0;hud_dirty=1;}
static void setup_level(int lv){int cx,cy;level=lv;
 dots_left=0;dots_eaten=0;fruit_shown=0;
 for(cy=0;cy<MH;cy++)for(cx=0;cx<MW;cx++){
  if(maze[cy][cx]=='.'){dots[cy][cx]=1;dots_left++;}
  else if(maze[cy][cx]=='o'){dots[cy][cx]=2;dots_left++;}
  else dots[cy][cx]=0;}
 reset_positions();frame_no=0;paused=0;msg_code=0;msg_timer=0;}
static void setup_game(void){score=0;lives=3;deaths=0;
 ghosts_eaten=0;levels_cleared=0;fruit_eaten=0;
 bonus_life_given=0;ghosts_active=ghosts_sel;games++;
 rng_state=(unsigned int)(ticks+frame_no+0xACE1);
 setup_level(1);mirror_score();game_state=2;draw_scene();sfx_enc();}
static void draw_title(void){char buf[40],num[10];int i;
 setup_level(1);ghosts_active=4;reset_positions();
 clear_screen();
 draw_line(0,"MUNCHES",C_TXT);
 for(i=0;i<4;i++)draw_ghost_at(14+i*24,64,ghost_color(i),0);
 draw_player_at(110,64,3);
 scopy(buf,"1-4 FANTASMAS:");num_to_str(num,ghosts_sel);scat(buf,num);
#ifdef SG6
 draw_small_centered(24,buf);
 draw_small_centered(31,"M OU FOGO COMECA");
 draw_small_centered(36,"H AJUDA");
 scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
 mini_centered(44,buf);
#else
 draw_small_centered(96,buf);
 draw_small_centered(112,"M OU FOGO COMECA");
 draw_small_centered(128,"H AJUDA");
 scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
 draw_small_centered(152,buf);
 draw_small_centered(168,"COMA TODOS OS PONTOS");
#endif
}
static void draw_help(void){clear_screen();draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(10,"COMA OS PONTOS");
 draw_small_centered(17,"FUJA FANTASMAS");
 draw_small_centered(24,"PILULA: CACE-OS");
 draw_small_centered(31,"PORTAS LATERAIS");
 draw_small_centered(38,"FRUTA E EXTRA");
 mini_centered(45,"M FOGO VOLTA");
#else
 draw_small_centered(36,"COMA TODOS OS PONTOS");
 draw_small_centered(48,"FUJA FANTASMAS");
 draw_small_centered(60,"1 A 4 FANTASMAS A ESCOLHA");
 draw_small_centered(72,"PILULA INVERTE A CACA");
 draw_small_centered(84,"PORTAS LATERAIS: TUNEL");
 draw_small_centered(96,"FRUTA VALE BONUS");
 draw_small_centered(108,"EXTRA AOS 10000 PONTOS");
 draw_small_centered(124,"5 6 7 8 MOVE  ENTER PAUSA");
 draw_small_centered(136,"T TITULO");
#endif
}
static void draw_num_line(int row,const char*label,int v){char buf[40],num[10];scopy(buf,label);num_to_str(num,v);scat(buf,num);draw_line(row,buf,C_TXT);}
static void draw_end(void){clear_screen();draw_line(0,"FIM DE JOGO",C_TXT);
 draw_num_line(2,"PONTOS ",score);draw_num_line(3,"NIVEL ",level);
 draw_num_line(4,"FANTASMAS ",ghosts_eaten);
 draw_num_line(5,"RECORD ",hi_score);
#ifdef SG6
 draw_small_centered(44,"M FOGO VOLTA");
#else
 draw_small_centered(150,"M OU FOGO VOLTA");
#endif
}
static void draw_level_msg(void){clear_screen();draw_line(1,"LABIRINTO LIMPO",C_TXT);
 draw_num_line(3,"PROXIMO NIVEL ",level);draw_num_line(4,"VIDAS ",lives);
 draw_num_line(5,"PONTOS ",score);}
static void blip(int period){ay_tone(1,period,7);sound_timer=2;}
static void game_over(void){game_state=3;mirror_score();draw_end();sfx_doom();}
static void level_cleared(void){levels_cleared++;add_score(500);
 level++;game_state=4;state_timer=50;draw_level_msg();sfx_fanfare();}
static int die(void){deaths++;lives--;hud_dirty=1;
 if(lives<=0){game_over();return 1;}
 set_msg(4,90);reset_positions();draw_scene();sfx_bad();return 1;}
static int fright_duration(void){int d=270-(level-1)*30;
 if(d<90)d=90;return d;}
static void eat_cell(void){int cx,cy,i;
 if(!aligned(px,py))return;
 cx=cell_x(px);cy=cell_y(py);
 if(cx<0||cx>=MW||cy<0||cy>=MH)return;
 if(fruit_active&&cx==7&&cy==11){fruit_active=0;fruit_eaten++;
  add_score(100+100*level>500?500:100+100*level);
  set_msg(3,90);blip(96);}
 if(dots[cy][cx]==0)return;
 if(dots[cy][cx]==2){dots[cy][cx]=0;dots_left--;dots_eaten++;
  add_score(50);fright_timer=fright_duration();chain=0;
  for(i=0;i<ghosts_active;i++)
   if(ghost_mode[i]==1)ghost_dir[i]^=2;
  set_msg(1,90);hud_dirty=1;sfx_enc();}
 else{dots[cy][cx]=0;dots_left--;dots_eaten++;add_score(10);
  waka=waka?0:1;blip(waka?170:130);}
 if((dots_eaten==40||dots_eaten==100)&&!fruit_active){
  fruit_active=1;fruit_timer=270;fruit_shown++;set_msg(6,90);}
 if(dots_left<=0)level_cleared();}
static void wrap_tunnel(int *x,int y){
 if(cell_y(y)!=TUNNEL_ROW)return;
 if(*x<OX-8)*x=OX+(MW-1)*8;
 else if(*x>OX+(MW-1)*8)*x=OX;}
static void move_player(int input){
 if(input&MOVE_UP)pdesired=0;
 else if(input&MOVE_LEFT)pdesired=1;
 else if(input&MOVE_DOWN)pdesired=2;
 else if(input&MOVE_RIGHT)pdesired=3;
 eat_cell();
 if(game_state!=2)return;
 if(aligned(px,py)){
  if(can_go(px,py,pdesired))pdir=pdesired;
  if(!can_go(px,py,pdir))return;
 }else if(pdesired==(pdir^2))pdir=pdesired;
 px+=dir_dx[pdir]*2;py+=dir_dy[pdir]*2;
 wrap_tunnel(&px,py);}
static void ghost_target(int i,int *tx,int *ty){
 int pcx=cell_x(px),pcy=cell_y(py);
 if(ghost_mode[i]==2){*tx=7;*ty=7;return;}
 if(scatter_mode){*tx=scatter_x[i];*ty=scatter_y[i];return;}
 if(i==0){*tx=pcx;*ty=pcy;}
 else if(i==1){*tx=pcx+dir_dx[pdir]*3;*ty=pcy+dir_dy[pdir]*3;}
 else if(i==2){*tx=pcx+dir_dy[pdir]*3;*ty=pcy+dir_dx[pdir]*3;}
 else{int dx=cell_x(ghost_x[i])-pcx,dy=cell_y(ghost_y[i])-pcy;
  if(dx*dx+dy*dy<36){*tx=scatter_x[i];*ty=scatter_y[i];}
  else{*tx=pcx;*ty=pcy;}}}
static void move_ghost(int i){int opts[4],n=0,d,best,bestd,tx,ty,cx,cy;
 if(ghost_mode[i]==0){if(ghost_delay[i]>0)ghost_delay[i]--;
  else ghost_mode[i]=1;
  return;}
 if(ghost_mode[i]==2&&aligned(ghost_x[i],ghost_y[i])
    &&cell_x(ghost_x[i])==7&&cell_y(ghost_y[i])==7){
  ghost_mode[i]=1;ghost_dir[i]=0;return;}
 if(fright_timer>0&&ghost_mode[i]==1&&(frame_no&1)==0)return;
 if(ghost_mode[i]==1&&fright_timer==0){
  /* velocidade crescente: nivel 1 pula 1 de 4 quadros,
   * nivel 2 pula 1 de 8, do nivel 3 em diante nao pula */
  if(level==1&&(frame_no&3)==0)return;
  if(level==2&&(frame_no&7)==0)return;}
 if(aligned(ghost_x[i],ghost_y[i])){
  cx=cell_x(ghost_x[i]);cy=cell_y(ghost_y[i]);
  for(d=0;d<4;d++){
   if(d==(ghost_dir[i]^2))continue;
   if(passable(cx+dir_dx[d],cy+dir_dy[d]))opts[n++]=d;}
  if(n==0){ghost_dir[i]^=2;}
  else if(fright_timer>0&&ghost_mode[i]==1){
   ghost_dir[i]=opts[rnd()%n];}
  else{ghost_target(i,&tx,&ty);best=opts[0];bestd=32000;
   for(d=0;d<n;d++){int nx=cx+dir_dx[opts[d]]-tx;
    int ny=cy+dir_dy[opts[d]]-ty;int dist=nx*nx+ny*ny;
    if(dist<bestd){bestd=dist;best=opts[d];}}
   ghost_dir[i]=best;}}
 ghost_x[i]+=dir_dx[ghost_dir[i]]*2;
 ghost_y[i]+=dir_dy[ghost_dir[i]]*2;
 wrap_tunnel(&ghost_x[i],ghost_y[i]);}
static int check_collisions(void){int i,dx,dy;
 for(i=0;i<ghosts_active;i++){
  if(ghost_mode[i]!=1)continue;
  dx=ghost_x[i]-px;if(dx<0)dx=-dx;
  dy=ghost_y[i]-py;if(dy<0)dy=-dy;
  if(dx<6&&dy<6){
   if(fright_timer>0){chain++;if(chain>4)chain=4;
    ghosts_eaten++;ghost_mode[i]=2;
    add_score(100<<chain);set_msg(2,90);sfx_ok();}
   else return die();}}
 return 0;}
static void step_game(int input){int i;
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 if(fright_timer>0){fright_timer--;if((fright_timer&7)==0)hud_dirty=1;}
 if(fruit_active&&--fruit_timer<=0){fruit_active=0;
  restore_box(OX+7*8,OY+11*8);}
 if(++mode_timer>=300){mode_timer=0;scatter_mode=scatter_mode?0:1;}
 restore_entities();
 move_player(input);
 if(game_state!=2)return;
 for(i=0;i<ghosts_active;i++)move_ghost(i);
 if(check_collisions())return;
 draw_entities();draw_msg();
 if(hud_dirty&&(frame_no&3)==0)draw_hud();}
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
int main(void){int i;
 level=1;score=0;hi_score=0;lives=3;ghosts_sel=4;ghosts_active=4;
 deaths=0;ghosts_eaten=0;levels_cleared=0;fruit_eaten=0;
 bonus_life_given=0;games=0;paused=0;frame_no=0;state_timer=0;
 hud_dirty=0;sound_timer=0;msg_code=0;msg_drawn=-1;msg_timer=0;
 mode_timer=0;scatter_mode=0;waka=0;rng_state=0xACE1;
 fright_timer=0;chain=0;fruit_active=0;fruit_timer=0;
 setup_level(1);game_state=0;control_joystick_mode=0;
 for(i=0;i<4;i++){prev_gx[i]=ghost_x[i];prev_gy[i]=ghost_y[i];}
 prev_px=px;prev_py=py;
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
   if(ev_char>='1'&&ev_char<='4'){ghosts_sel=ev_char-'0';draw_title();}
   else if(ev_char=='G'){ghosts_sel=ghosts_sel%4+1;draw_title();}
   else if(ev_char=='H'){game_state=1;draw_help();}
   else if(ev_char=='M'||ev_char=='\\'||ev_char=='['){control_joystick_mode=0;setup_game();}
   else if(ev_char=='9'){control_joystick_mode=1;setup_game();}
  }else if(game_state==1){
   if(ev_char=='M'||ev_char=='\\'||ev_char=='9'){game_state=0;draw_title();}
  }else if(game_state==3){
   if(back){game_state=0;draw_title();}
  }else if(game_state==4){
   if(--state_timer<=0){setup_level(level);game_state=2;draw_scene();}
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
