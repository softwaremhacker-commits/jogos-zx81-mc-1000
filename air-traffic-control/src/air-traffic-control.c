/*
 * AIR TRAFFIC CONTROL ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ----------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: os
 * catalogos registram Air Traffic Controll (grafia do
 * catalogo), Hama Systems, 1984, ZX81 16K, e anuncio de
 * 1982 (Your Computer, fev/1982) de pacote ZX81 16K com
 * AIR TRAFFIC CONTROL: tela de radar animada de aeroporto
 * movimentado, trazer os avioes para pousar. Nao confundir
 * com Heathrow Air Traffic Control (Hewson, ZX Spectrum)
 * nem com o Air Traffic Control da Mikro-Gen (Spectrum).
 * Regras recriadas: radar, avioes entram pelas bordas, o
 * controlador escolhe um aviao, da rumo e altitude, pousa
 * na pista vindo do oeste em altitude 1, evita colisao na
 * mesma altitude, intruso incontrolavel e falta de
 * combustivel; 6 niveis de trafego. Recriacao original,
 * escrita do zero em C (z88dk, alvo +mc1000). Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do original
 * foi copiado (o som e adaptacao: o ZX81 nao tinha).
 * Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 37 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so as celulas dos
 * avioes sao redesenhadas), quem comeca escolhe
 * teclado/joystick (Q e o baixo do joystick 1). Tres
 * versoes do mesmo fonte: CG6 colorida (principal,
 * 128x192, 4 cores CSS=0, porta $80=$98), fiel
 * monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48 elementos,
 * $80=$60, letras de bloco; A/S global, sem misturar
 * texto com blocos; EMU1000 nao renderiza SG6). Limite
 * duro 16 KB: BSS abaixo de $4000. Sem soma de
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

static void blip(int period);
/* ---------------- o jogo ----------------------------------------
 * Air Traffic Control (ZX81 16K): catalogos publicos
 * registram Air Traffic Controll, Hama Systems, 1984,
 * ZX81 16K, e anuncio de 1982 de pacote ZX81 16K com
 * "tela de radar animada de aeroporto movimentado; voce
 * deve trazer os avioes para pousar". Recriacao: radar,
 * avioes entram pelas bordas, o controlador escolhe um
 * aviao e da rumo e altitude, pousa na pista vindo do
 * oeste em altitude 1, evita colisoes na mesma altitude,
 * intrusos incontrolaveis e falta de combustivel. */
#define MW 16
#define MH 20
#define OY 16
#define MAXP 8
#define RUN_Y 10
static const int dir_dx[4] = {0,-1,0,1};
static const int dir_dy[4] = {-1,0,1,0};
int game_state;         /* 0 titulo 1 ajuda 2 jogo 3 fim */
int score, hi_score, level, lives, landed, lost, crashes;
int selected, spawn_timer, spawn_count;
int plane_active[MAXP], plane_x[MAXP], plane_y[MAXP];
int plane_dir[MAXP], plane_alt[MAXP], plane_fuel[MAXP];
int plane_wait[MAXP], plane_speed[MAXP], plane_rogue[MAXP];
int paused, frame_no, games;
static int hud_dirty, sound_timer, msg_code, msg_drawn, msg_timer;
static int prev_x[MAXP], prev_y[MAXP], prev_active[MAXP];
static int cmd_cool, prev_fire, warn_cool, select_latch;
static unsigned int rng_state;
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
static unsigned char alt_color(int i){
#ifdef MONO
 return 0;
#else
 if(plane_rogue[i])return 3;
 if(plane_alt[i]==1)return 0;
 if(plane_alt[i]==2)return 1;
 return 3;
#endif
}
static int is_runway(int cx,int cy){
 return cy==RUN_Y&&cx>=6&&cx<=9;}
static void draw_cell(int cx,int cy){int x,y;
 if(cx<0||cx>=MW||cy<0||cy>=MH)return;
 x=cx*8;y=OY+cy*8;
#ifdef SG6
 rect_el(cx*4,4+cy*2,4,2,C_BG);
 if(is_runway(cx,cy)){rect_el(cx*4,4+cy*2,4,2,1);
  rect_el(cx*4+1,4+cy*2,2,1,4);return;}
 if(cy==RUN_Y&&cx>=3&&cx<=5){rect_el(cx*4+1,5+cy*2,2,1,1);return;}
 if(cx%4==0&&cy%4==0)rect_el(cx*4,4+cy*2,1,1,2);
#else
 rect(x,y,8,8,C_BG);
 if(is_runway(cx,cy)){rect(x,y,8,8,C_WALL);
  rect(x+1,y+3,6,2,C_BG);return;}
 if(cy==RUN_Y&&cx>=3&&cx<=5){rect(x+2,y+3,4,2,C_FIELD);return;}
 if(cx%4==0&&cy%4==0)rect(x,y,1,1,C_FIELD);
#endif
}
static void draw_board(void){int cx,cy;
 for(cy=0;cy<MH;cy++)for(cx=0;cx<MW;cx++)draw_cell(cx,cy);}
static void draw_plane(int i){int x,y,d;unsigned char c;
 if(!plane_active[i])return;
 x=plane_x[i]*8;y=OY+plane_y[i]*8;d=plane_dir[i];
 c=alt_color(i);
#ifdef SG6
 rect_el(plane_x[i]*4,4+plane_y[i]*2,4,2,C_BG);
 if(is_runway(plane_x[i],plane_y[i]))
  rect_el(plane_x[i]*4,4+plane_y[i]*2,4,2,1);
 rect_el(plane_x[i]*4+1,4+plane_y[i]*2,2,1,c);
 rect_el(plane_x[i]*4,5+plane_y[i]*2,4,1,c);
 if(i==selected)
  rect_el(plane_x[i]*4,4+plane_y[i]*2,1,2,1);
#else
 draw_cell(plane_x[i],plane_y[i]);
 if(d==3||d==1){rect(x+1,y+3,6,2,c);rect(x+3,y+1,2,6,c);}
 else{rect(x+3,y+1,2,6,c);rect(x+1,y+3,6,2,c);}
 if(d==3)rect(x+7,y+3,1,2,c);
 if(d==1)rect(x,y+3,1,2,c);
 if(d==0)rect(x+3,y,2,1,c);
 if(d==2)rect(x+3,y+7,2,1,c);
 /* altitude: 1 a 3 pontos no canto */
 rect(x,y,plane_alt[i],1,C_TXT);
 if(plane_rogue[i]){rect(x+1,y+1,1,1,C_TXT);
  rect(x+6,y+1,1,1,C_TXT);}
 rect(x+3,y+3,2,2,C_TXT);
 if(i==selected){
  rect(x,y,8,1,C_TXT);rect(x,y+7,8,1,C_TXT);
  rect(x,y,1,8,C_TXT);rect(x+7,y,1,8,C_TXT);}
#endif
 prev_x[i]=plane_x[i];prev_y[i]=plane_y[i];prev_active[i]=1;
}
static void refresh_planes(void){int i;
 for(i=0;i<MAXP;i++)
  if(prev_active[i])draw_cell(prev_x[i],prev_y[i]);
 for(i=0;i<MAXP;i++){prev_active[i]=0;draw_plane(i);}
}
static void draw_hud(void){char buf[40],num[10];int w;
#ifdef SG6
 rect_el(0,0,64,4,4);
 scopy(buf,"P");num_to_str(num,score);scat(buf,num);
 mini_text(1,0,buf,C_TXT);
 scopy(buf,"V");num_to_str(num,lives);scat(buf,num);
 mini_text(29,0,buf,C_TXT);
 scopy(buf,"N");num_to_str(num,level);scat(buf,num);
 mini_text(41,0,buf,C_TXT);
 if(selected>=0&&plane_active[selected]){
  buf[0]=(char)('A'+selected);
  buf[1]=(char)('0'+plane_alt[selected]);buf[2]=0;
  mini_text(53,0,buf,C_TXT);
  w=plane_fuel[selected]/2;if(w>60)w=60;if(w<0)w=0;
  rect_el(2,3,w,1,0);}
#else
 rect(0,0,128,15,C_BG);
 scopy(buf,"PTS ");num_to_str(num,score);scat(buf,num);
 draw_text_xy(2,1,buf,C_TXT,1);
 scopy(buf,"VIDAS ");num_to_str(num,lives);scat(buf,num);
 draw_text_xy(52,1,buf,C_TXT,1);
 scopy(buf,"NIVEL ");num_to_str(num,level);scat(buf,num);
 draw_text_xy(92,1,buf,C_TXT,1);
 if(selected>=0&&plane_active[selected]){
  scopy(buf,"AVIAO ");buf[6]=(char)('A'+selected);buf[7]=0;
  scat(buf," ALT");num_to_str(num,plane_alt[selected]);scat(buf,num);
  scat(buf," COMB ");num_to_str(num,plane_fuel[selected]);scat(buf,num);
  draw_text_xy(2,8,buf,C_TXT,1);}
 else draw_text_xy(2,8,"SEM AVIAO",C_TXT,1);
 scopy(buf,"POUSOS ");num_to_str(num,landed);scat(buf,num);
 draw_text_xy(88,8,buf,C_TXT,1);
#endif
 hud_dirty=0;}
static const char*msg_text(int code){
 if(code==1)return "POUSO SEGURO";
 if(code==2)return "COLISAO";
 if(code==3)return "AVIAO PERDIDO";
 if(code==4)return "SEM COMBUSTIVEL";
 if(code==5)return "INTRUSO NO RADAR";
 if(code==6)return "ALTO DEMAIS P/ POUSAR";
 if(code==7)return "PERIGO COLISAO";
 if(code==8)return "NIVEL SOBE";
 if(code==9)return "COMBUSTIVEL BAIXO";
 return "";}
static void draw_msg(void){if(msg_code==msg_drawn)return;
 msg_drawn=msg_code;
#ifdef SG6
 rect_el(0,45,64,3,4);
 if(msg_code)mini_centered(45,msg_text(msg_code));
#else
 rect(0,178,128,12,C_BG);
 if(msg_code)draw_small_centered(181,msg_text(msg_code));
#endif
}
static void set_msg(int code,int frames){
 msg_code=code;msg_timer=frames;}
static void draw_scene(void){clear_screen();draw_hud();
 draw_board();refresh_planes();msg_drawn=-1;draw_msg();}
static int active_count(void){int i,n=0;
 for(i=0;i<MAXP;i++)if(plane_active[i])n++;
 return n;}
static void ensure_selected(void){int i;
 if(selected>=0&&selected<MAXP&&plane_active[selected]
    &&!plane_rogue[selected])return;
 selected=-1;
 for(i=0;i<MAXP;i++)
  if(plane_active[i]&&!plane_rogue[i]){selected=i;break;}
 hud_dirty=1;}
static void select_step(int step){int i,k;
 for(k=1;k<=MAXP;k++){
  i=(selected+step*k)%MAXP;if(i<0)i+=MAXP;
  if(plane_active[i]&&!plane_rogue[i]){
   selected=i;hud_dirty=1;blip(128);return;}}
}
static void clear_planes(void){int i;
 for(i=0;i<MAXP;i++){plane_active[i]=0;plane_rogue[i]=0;
  prev_active[i]=0;plane_x[i]=0;plane_y[i]=0;}
 selected=-1;}
static int cell_busy(int cx,int cy){int i;
 for(i=0;i<MAXP;i++)
  if(plane_active[i]&&plane_x[i]==cx&&plane_y[i]==cy)return 1;
 return 0;}
static void spawn_plane(void){int i,side,rogue;
 for(i=0;i<MAXP;i++)if(!plane_active[i])break;
 if(i>=MAXP)return;
 rogue=(spawn_count>0&&spawn_count%7==6)?1:0;
 side=(int)(rnd()%4);
 if(side==0){plane_x[i]=0;plane_y[i]=(int)(rnd()%MH);plane_dir[i]=3;}
 else if(side==1){plane_x[i]=MW-1;plane_y[i]=(int)(rnd()%MH);plane_dir[i]=1;}
 else if(side==2){plane_x[i]=(int)(rnd()%MW);plane_y[i]=0;plane_dir[i]=2;}
 else{plane_x[i]=(int)(rnd()%MW);plane_y[i]=MH-1;plane_dir[i]=0;}
 if(cell_busy(plane_x[i],plane_y[i])){spawn_timer=30;return;}
 plane_active[i]=1;plane_rogue[i]=rogue;
 plane_alt[i]=1+(int)(rnd()%3);
 plane_fuel[i]=rogue?200:70+(int)(rnd()%30);
 plane_speed[i]=rogue?18:32-level*2-(int)(rnd()%6);
 if(plane_speed[i]<14)plane_speed[i]=14;
 plane_wait[i]=plane_speed[i];
 spawn_count++;
 if(rogue){set_msg(5,90);sfx_bad();}
 ensure_selected();hud_dirty=1;}
static void setup_game(void){
 score=0;level=1;lives=3;landed=0;lost=0;crashes=0;games++;
 rng_state=(unsigned int)(ticks+frame_no+0xACE1);
 clear_planes();frame_no=0;paused=0;cmd_cool=0;prev_fire=0;
 warn_cool=0;select_latch=0;msg_code=0;msg_timer=0;
 /* primeiro aviao fixo, na aproximacao da pista */
 plane_active[0]=1;plane_x[0]=0;plane_y[0]=RUN_Y;
 plane_dir[0]=3;plane_alt[0]=2;plane_fuel[0]=90;
 plane_speed[0]=26;plane_wait[0]=26;plane_rogue[0]=0;
 selected=0;spawn_count=1;spawn_timer=210;
 mirror_score();game_state=2;draw_scene();sfx_enc();}
static void draw_title(void){char buf[40],num[10];
 clear_planes();
 plane_active[0]=1;plane_x[0]=3;plane_y[0]=RUN_Y;
 plane_dir[0]=3;plane_alt[0]=1;plane_rogue[0]=0;
 plane_active[1]=1;plane_x[1]=11;plane_y[1]=4;
 plane_dir[1]=2;plane_alt[1]=3;plane_rogue[1]=1;
 selected=0;frame_no=0;
 clear_screen();draw_board();refresh_planes();
 draw_line(0,"AIR TRAFFIC",C_TXT);
 draw_line(1,"CONTROL",C_TXT);
#ifdef SG6
 draw_small_centered(16,"ZX81 16K");
 mini_centered(41,"M FOGO COMECA");
#else
 draw_small_centered(40,"ZX81 16K 1984");
 draw_small_centered(152,"POUSE NA PISTA");
 draw_small_centered(164,"M OU FOGO COMECA  H AJUDA");
 scopy(buf,"RECORD ");num_to_str(num,hi_score);scat(buf,num);
 draw_small_centered(180,buf);
#endif
 clear_planes();}
static void draw_help(void){clear_screen();
 draw_line(0,"AJUDA",C_TXT);
#ifdef SG6
 draw_small_centered(10,"RUMO NAS SETAS");
 draw_small_centered(17,"POUSE ALT 1");
 draw_small_centered(24,"PISTA DO OESTE");
 draw_small_centered(31,"EVITE COLISAO");
 draw_small_centered(38,"FOGO TROCA AVIAO");
 mini_centered(45,"M FOGO VOLTA");
#else
 draw_small_centered(36,"AVIOES ENTRAM NO RADAR");
 draw_small_centered(48,"DIRECAO DA O RUMO DO AVIAO");
 draw_small_centered(60,"FOGO+CIMA SOBE FOGO+BAIXO DESCE");
 draw_small_centered(72,"FOGO+ESQ/DIR OU FOGO TROCA");
 draw_small_centered(84,"POUSE NA PISTA VINDO DO OESTE");
 draw_small_centered(96,"EM ALTITUDE 1 (VERDE)");
 draw_small_centered(108,"MESMA ALTITUDE COLIDE");
 draw_small_centered(120,"INTRUSO VERMELHO NAO OBEDECE");
 draw_small_centered(132,"OLHE O COMBUSTIVEL");
 draw_small_centered(144,"5 6 7 8 RUMO  ENTER PAUSA");
 draw_small_centered(156,"T TITULO");
#endif
}
static void draw_num_line(int row,const char*label,int v){
 char buf[40],num[10];scopy(buf,label);
 num_to_str(num,v);scat(buf,num);draw_line(row,buf,C_TXT);}
static void draw_end(void){clear_screen();
 draw_line(0,"FIM DE JOGO",C_TXT);
 draw_num_line(2,"PONTOS ",score);
 draw_num_line(3,"POUSOS ",landed);
 draw_num_line(4,"PERDIDOS ",lost);
 draw_num_line(5,"COLISOES ",crashes);
 draw_num_line(6,"NIVEL ",level);
 draw_num_line(7,"RECORD ",hi_score);
#ifdef SG6
 draw_small_centered(44,"M FOGO VOLTA");
#else
 draw_small_centered(150,"M OU FOGO VOLTA");
#endif
}
static void blip(int period){ay_tone(1,period,7);sound_timer=2;}
static void game_over(void){game_state=3;mirror_score();
 draw_end();sfx_doom();}
static void lose_life(void){lives--;hud_dirty=1;
 ensure_selected();
 if(lives<=0)game_over();}
static void land_plane(int i){int bonus;
 plane_active[i]=0;landed++;
 bonus=100+plane_fuel[i]/2;add_score(bonus);
 set_msg(1,90);ensure_selected();
 if(landed%5==0&&level<6){level++;add_score(250);
  set_msg(8,120);}
 hud_dirty=1;sfx_ok();}
static void crash_pair(int i,int j){
 plane_active[i]=0;plane_active[j]=0;crashes++;
 set_msg(2,120);lose_life();
 if(game_state==2)sfx_doom();}
static void move_planes(void){int i,nx,ny;
 for(i=0;i<MAXP;i++){
  if(!plane_active[i])continue;
  if(--plane_wait[i]>0)continue;
  plane_wait[i]=plane_speed[i];
  if(!plane_rogue[i]){
   plane_fuel[i]--;hud_dirty=1;
   if(plane_fuel[i]==12){set_msg(9,90);sfx_bad();}
   if(plane_fuel[i]<=0){plane_active[i]=0;crashes++;
    set_msg(4,120);lose_life();
    if(game_state!=2)return;
    sfx_doom();
    continue;}}
  nx=plane_x[i]+dir_dx[plane_dir[i]];
  ny=plane_y[i]+dir_dy[plane_dir[i]];
  if(nx<0||nx>=MW||ny<0||ny>=MH){
   plane_active[i]=0;
   if(!plane_rogue[i]){lost++;set_msg(3,120);
    lose_life();if(game_state!=2)return;sfx_bad();}
   ensure_selected();continue;}
  plane_x[i]=nx;plane_y[i]=ny;
  if(!plane_rogue[i]&&is_runway(nx,ny)&&plane_dir[i]==3){
   if(plane_alt[i]==1){land_plane(i);continue;}
   set_msg(6,60);}
 }
 /* colisoes: mesma casa e mesma altitude */
 for(i=0;i<MAXP;i++){
  int j;
  if(!plane_active[i])continue;
  for(j=i+1;j<MAXP;j++){
   if(!plane_active[j])continue;
   if(plane_alt[i]!=plane_alt[j])continue;
   if(plane_x[i]==plane_x[j]&&plane_y[i]==plane_y[j]){
    crash_pair(i,j);
    if(game_state!=2)return;
    break;}
   if(warn_cool==0){
    int dx=plane_x[i]-plane_x[j];if(dx<0)dx=-dx;
    int dy=plane_y[i]-plane_y[j];if(dy<0)dy=-dy;
    if(dx+dy==1){set_msg(7,60);warn_cool=90;blip(300);}}
  }
 }
}
static void do_command(int input){int dir;
 dir=-1;
 if(input&MOVE_UP)dir=0;
 else if(input&MOVE_LEFT)dir=1;
 else if(input&MOVE_DOWN)dir=2;
 else if(input&MOVE_RIGHT)dir=3;
 if((input&MOVE_FIRE)&&!prev_fire&&dir<0)
  select_step(1);
 prev_fire=(input&MOVE_FIRE)?1:0;
 if(dir<0||!(input&MOVE_FIRE))select_latch=0;
 if(dir<0||cmd_cool>0)return;
 cmd_cool=8;
 ensure_selected();
 if(selected<0)return;
 if(input&MOVE_FIRE){
  if(dir==0){if(plane_alt[selected]<3)plane_alt[selected]++;
   blip(96);hud_dirty=1;}
  else if(dir==2){if(plane_alt[selected]>1)plane_alt[selected]--;
   blip(160);hud_dirty=1;}
  else if(!select_latch){select_latch=1;
   if(dir==3)select_step(1);else select_step(-1);}
 }else{
  plane_dir[selected]=dir;blip(128);hud_dirty=1;}
}
static void step_game(int input){
 frame_no++;
 if(sound_timer>0&&--sound_timer==0)ay_tone(1,0,0);
 if(msg_timer>0&&--msg_timer==0)msg_code=0;
 if(cmd_cool>0)cmd_cool--;
 if(warn_cool>0)warn_cool--;
 do_command(input);
 if(spawn_timer>0)spawn_timer--;
 if(spawn_timer==0){
  if(active_count()<2+level)spawn_plane();
  spawn_timer=250-level*25;
  if(spawn_timer<90)spawn_timer=90;}
 move_planes();
 if(game_state!=2)return;
 ensure_selected();
 refresh_planes();draw_msg();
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
 score=0;hi_score=0;level=1;lives=3;landed=0;lost=0;
 crashes=0;games=0;paused=0;frame_no=0;hud_dirty=0;
 sound_timer=0;msg_code=0;msg_drawn=-1;msg_timer=0;
 rng_state=0xACE1;cmd_cool=0;prev_fire=0;warn_cool=0;
 clear_planes();game_state=0;control_joystick_mode=0;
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
