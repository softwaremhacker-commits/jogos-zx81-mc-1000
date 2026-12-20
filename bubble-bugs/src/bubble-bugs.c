/*
 * BUBBLE BUGS ZX81 MC-1000 - conversao p/ CCE MC-1000
 * ---------------------------------------------------
 * Troca declarada: o titulo pedido para esta vaga da
 * sequencia 32 era W*H*B, mas ele nao e ZX81: as
 * descricoes publicas mostram W*H*B (Bob Smith /
 * Cronosoft, 2009, cubo 1x2 rolando ate a saida, no
 * espirito de Bloxorz) so para ZX Spectrum 48K, sem
 * edicao ZX81 confirmavel. O substituto e Bubble Bugs
 * (Romik Software, ZX81 16K, 1983), ainda nao convertido
 * e confirmado em descricoes publicas da epoca (resenha
 * da ZX Computing, jun/1984, e catalogos ZX81): a nave-
 * mae fica fixa no canto inferior esquerdo sob ataque
 * dos bubble bugs; o veiculo corre pela base da tela
 * atirando misseis para estourar as bolhas; os bugs
 * soltam bombas que danificam veiculo e nave-mae; bug
 * atingido se estilhaca e os estilhacos tambem ferem;
 * veiculo atingido recebe um veiculo de resgate da
 * nave-mae para reparos; cada missil consome 1 de
 * combustivel, o tanque leva 10 e e preciso voltar a
 * nave-mae para reabastecer (ou o resgate vem se secar);
 * velocidade de ataque de 1 (facil) a 10 (impossivel).
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir dessas regras publicas. Nenhuma ROM
 * foi baixada e nenhum codigo, desenho ou som do
 * original foi copiado; desenhos e sons sao originais,
 * feitos para o MC-1000. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 32 do conjunto ZX 81 - MC 1000. Motor no
 * padrao do conjunto: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental (so o que se move e
 * redesenhado), quem comeca escolhe teclado/joystick
 * (Q e o baixo do joystick 1). Tres versoes do mesmo
 * fonte: CG6 colorida (principal, 128x192, 4 cores
 * CSS=0, porta $80=$98), fiel monocromatica RG6/HGR
 * (-DMONO, 256x192, preto sobre branco, $80=$9E) e
 * blocos SG6 (-DSG6, 64x48 elementos, $80=$60, letras
 * de bloco; A/S global, sem misturar texto com blocos;
 * EMU1000 nao renderiza SG6). Limite duro 16 KB: BSS
 * abaixo de $4000. Sem soma de comparacoes booleanas
 * (sccz80 miscompila).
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
#define C_WALL    0
#define C_PLAYER  1
#define C_GHOST   3
#define C_DOT     1
#define C_LOOT    1
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_GHOST   0
#define C_DOT     0
#define C_FRUIT   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    0
#define C_PLAYER  1
#define C_GHOST   3
#define C_DOT     1
#define C_LOOT    1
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
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    if (y1 & 0x02) input |= MOVE_UP;      /* joystick sobe ou I */
    input_down_held = 0;
    if (y1 & 0x04) {                     /* Q / joystick desce */
        input |= MOVE_DOWN;
        input_down_held = 1;
    }
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M = pausa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {         /* espaco = pausa */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (!control_joystick_mode) {  /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;    /* 7 */
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;  /* 6 */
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
 * Bubble Bugs (Romik Software, ZX81 16K, 1983): nave-mae
 * fixa no canto inferior esquerdo, veiculo correndo pela
 * base atirando misseis nas bolhas; bombas e estilhacos
 * danificam veiculo e nave-mae; resgate repara; tanque
 * de 10, 1 por missil, reabastece na nave-mae; ataque
 * de 1 a 10. Adaptacoes de escala/ritmo no README. */
#define MAX_BUGS 6
#define MAX_BOMBS 5
#define MAX_DEBRIS 4
#define PLAYER_W 12
#define PLAYER_H 8
#define PLAYER_Y 166
#define BASE_X 2
#define BASE_Y 156
#define BASE_W 18
#define BASE_H 20
#define BUG_W 10
#define BUG_H 10

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 onda 5 vel. */
int diff_sel, difficulty;   /* velocidade de ataque 1..10 */
int wave, score, hi_score;
int px, py, fuel, damage, base_damage;
int bugs_left, kills, deaths, shots, rescues, refuels, games;
int bullet_active, bx, by;
int paused, frame_no, state_timer;
int bomb_timer, bug_timer, invuln, rescue_state, rescue_x;
int bug_x[MAX_BUGS], bug_y[MAX_BUGS], bug_on[MAX_BUGS];
int bug_vx[MAX_BUGS], bug_vy[MAX_BUGS];
int bomb_x[MAX_BOMBS], bomb_y[MAX_BOMBS], bomb_on[MAX_BOMBS];
int debris_x[MAX_DEBRIS], debris_y[MAX_DEBRIS];
int debris_vx[MAX_DEBRIS], debris_on[MAX_DEBRIS];
static int hud_dirty, sound_timer, msg_code, msg_drawn, msg_timer;
static int fire_cool;
static unsigned int rng_state;

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)score;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score)
        hi_score = score;
}

static void add_score(int n)
{
    score += n;
    if (score > 32000)
        score = 32000;
    mirror_score();
    hud_dirty = 1;
}

static void draw_small_centered(int y, const char *s)
{
#ifdef SG6
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#else
    int x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, y, s, C_TXT, 1);
#endif
}

#ifdef SG6
static const unsigned char mini[36][3] = {
    {2,7,5},{6,7,6},{3,4,3},{6,5,6},{7,6,7},{7,6,4},{3,5,3},
    {5,7,5},{7,2,7},{1,1,6},{5,6,5},{4,4,7},{7,5,5},{6,5,5},
    {2,5,2},{6,7,4},{2,5,3},{6,7,5},{3,2,6},{7,2,2},{5,5,7},
    {5,5,2},{5,7,7},{5,2,5},{5,2,2},{7,2,7},
    {7,5,7},{2,2,2},{6,2,7},{6,3,6},{5,7,1},
    {7,6,3},{3,7,7},{7,1,2},{7,7,7},{7,7,6}
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g = 0;
        if (*s >= 'A' && *s <= 'Z') g = mini[*s - 'A'];
        if (*s >= '0' && *s <= '9') g = mini[26 + *s - '0'];
        if (g)
            for (r = 0; r < 3; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col))
                        sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
static void mini_centered(int y, const char *s)
{
    int x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, y, s, C_TXT);
}
#endif

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect_el(0, 0, 64, 4, C_BG);
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 1, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, difficulty); scat(buf, num);
    mini_text(30, 1, buf, C_TXT);
    scopy(buf, "C");
    num_to_str(num, fuel); scat(buf, num);
    mini_text(42, 1, buf, C_TXT);
    scopy(buf, "D");
    num_to_str(num, damage); scat(buf, num);
    mini_text(54, 1, buf, C_TXT);
#else
    rect(0, 0, 128, 14, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "VEL ");
    num_to_str(num, difficulty); scat(buf, num);
    draw_text_xy(62, 2, buf, C_TXT, 1);
    scopy(buf, "ONDA ");
    num_to_str(num, wave); scat(buf, num);
    draw_text_xy(92, 2, buf, C_TXT, 1);
    scopy(buf, "COMB ");
    num_to_str(num, fuel); scat(buf, num);
    scat(buf, "/10");
    draw_text_xy(2, 9, buf, C_TXT, 1);
    scopy(buf, "DANO ");
    num_to_str(num, damage); scat(buf, num);
    scat(buf, "/6");
    draw_text_xy(52, 9, buf, C_TXT, 1);
    scopy(buf, "MAE ");
    num_to_str(num, base_damage); scat(buf, num);
    scat(buf, "/6");
    draw_text_xy(92, 9, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

/* ---------------- desenho -------------------------------------- */

static void draw_bug(int i)
{
    int x = bug_x[i], y = bug_y[i];
#ifdef SG6
    rect(x, y, BUG_W, BUG_H, (i & 1) ? C_GHOST : C_WALL);
#else
    unsigned char c = (i & 1) ? C_GHOST : C_WALL;
    rect(x + 2, y, 6, 2, c);                 /* bolha */
    rect(x, y + 2, 2, 6, c);
    rect(x + 8, y + 2, 2, 6, c);
    rect(x + 2, y + 8, 6, 2, c);
    rect(x + 4, y + 4, 2, 2, C_TXT);         /* olho do bug */
    rect(x + 1, y + 10, 2, 2, c);            /* patas */
    rect(x + 7, y + 10, 2, 2, c);
#endif
}

static void erase_bug(int i)
{
    rect(bug_x[i], bug_y[i], BUG_W, BUG_H + 2, C_BG);
}

static void draw_bugs(void)
{
    int i;
    for (i = 0; i < MAX_BUGS; i++)
        if (bug_on[i])
            draw_bug(i);
}

static void draw_base(void)
{
#ifdef SG6
    rect(BASE_X, BASE_Y, BASE_W, BASE_H, C_WALL);
#else
    rect(BASE_X + 6, BASE_Y, 6, 4, C_WALL);        /* cupula */
    rect(BASE_X + 8, BASE_Y + 1, 2, 2, C_TXT);
    rect(BASE_X, BASE_Y + 4, BASE_W, 12, C_WALL);  /* casco */
    rect(BASE_X + 2, BASE_Y + 7, 3, 3, C_BG);      /* janelas */
    rect(BASE_X + 8, BASE_Y + 7, 3, 3, C_BG);
    rect(BASE_X + 13, BASE_Y + 7, 3, 3, C_BG);
    rect(BASE_X, BASE_Y + 16, BASE_W, 4, C_GHOST); /* pe */
    if (base_damage > 0)
        rect(BASE_X + 3, BASE_Y + 5, base_damage * 2, 2, C_GHOST);
#endif
}

static void draw_player(void)
{
#ifdef SG6
    rect(px, py, PLAYER_W, PLAYER_H, C_PLAYER);
#else
    rect(px + 5, py, 2, 3, C_PLAYER);              /* canhao */
    rect(px + 3, py + 3, 6, 2, C_PLAYER);
    rect(px, py + 5, PLAYER_W, 3, C_PLAYER);       /* esteiras */
    rect(px + 1, py + 6, 2, 1, C_BG);
    rect(px + 9, py + 6, 2, 1, C_BG);
    if (damage > 0)
        rect(px + 2, py + 3, damage, 1, C_GHOST);
#endif
}

static void draw_rescue(void)
{
    if (rescue_state == 0)
        return;
#ifdef SG6
    rect(rescue_x, PLAYER_Y, 8, 6, C_TXT);
#else
    rect(rescue_x + 2, PLAYER_Y, 4, 2, C_TXT);     /* cruz de resgate */
    rect(rescue_x, PLAYER_Y + 2, 8, 4, C_TXT);
    rect(rescue_x + 3, PLAYER_Y + 2, 2, 4, C_GHOST);
    rect(rescue_x + 1, PLAYER_Y + 3, 6, 2, C_GHOST);
#endif
}

static void erase_rescue_at(int x)
{
    rect(x, PLAYER_Y, 8, 6, C_BG);
}

static void draw_bullet(void)
{
    if (bullet_active)
        rect(bx, by, 2, 6, C_TXT);
}

static void draw_bombs(void)
{
    int i;
    for (i = 0; i < MAX_BOMBS; i++)
        if (bomb_on[i])
            rect(bomb_x[i], bomb_y[i], 2, 6, C_GHOST);
    for (i = 0; i < MAX_DEBRIS; i++)
        if (debris_on[i])
            rect(debris_x[i], debris_y[i], 2, 2, C_GHOST);
}

static const char *msg_text(int code)
{
    if (code == 1) return "RESGATE A CAMINHO";
    if (code == 2) return "TANQUE CHEIO";
    if (code == 3) return "SEM COMBUSTIVEL!";
    if (code == 4) return "REPARADO";
    if (code == 5) return "ULTIMA BOLHA!";
    return "";
}

static void draw_msg(void)
{
    if (msg_code == msg_drawn)
        return;
    msg_drawn = msg_code;
#ifdef SG6
    rect_el(0, 44, 64, 4, C_BG);
    if (msg_code)
        mini_centered(44, msg_text(msg_code));
#else
    rect(0, 182, 128, 10, C_BG);
    if (msg_code)
        draw_small_centered(184, msg_text(msg_code));
#endif
}

static void set_msg(int code, int frames)
{
    msg_code = code;
    msg_timer = frames;
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
#ifndef SG6
    rect(0, 16, 128, 1, C_TXT);
    rect(0, 176, 128, 2, C_WALL);            /* chao */
#endif
    draw_bugs();
    draw_bombs();
    draw_bullet();
    draw_base();
    draw_player();
    draw_rescue();
    msg_drawn = -1;
    draw_msg();
}

/* ---------------- ondas e partida ------------------------------- */

static void clear_shots(void)
{
    int i;
    bullet_active = 0;
    for (i = 0; i < MAX_BOMBS; i++)
        bomb_on[i] = 0;
    for (i = 0; i < MAX_DEBRIS; i++)
        debris_on[i] = 0;
}

static void setup_wave(int w)
{
    int i, n;
    wave = w;
    n = 3 + w;
    if (n > MAX_BUGS)
        n = MAX_BUGS;
    for (i = 0; i < MAX_BUGS; i++) {
        bug_on[i] = i < n ? 1 : 0;
        bug_x[i] = 14 + i * 18;
        bug_y[i] = 28 + (i & 1) * 22;
        bug_vx[i] = (w & 1) ? 2 : -2;
        bug_vy[i] = (i & 1) ? 1 : -1;
    }
    bugs_left = n;
    bug_timer = 6;
    bomb_timer = 50;
    clear_shots();
    fire_cool = 25;   /* confirmar segurando nao atira */
    rescue_state = 0;
    rescue_x = 20;
    invuln = 30;
    frame_no = 0;
    paused = 0;
    msg_code = 0;
    msg_timer = 0;
    hud_dirty = 1;
}

static void setup_game(int speed)
{
    difficulty = speed;
    score = 0;
    fuel = 10;
    damage = 0;
    base_damage = 0;
    kills = 0; deaths = 0; shots = 0; rescues = 0; refuels = 0;
    px = 58; py = PLAYER_Y;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks
              + (unsigned int)games * 977U;
    setup_wave(1);
    mirror_score();
    game_state = 2;
    draw_scene();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    difficulty = diff_sel;
    wave = 1;
    damage = 0; base_damage = 0; fuel = 10;
    for (i = 0; i < MAX_BUGS; i++) {
        bug_on[i] = i < 4 ? 1 : 0;
        bug_x[i] = 18 + i * 26;
        bug_y[i] = 52 + (i & 1) * 24;
        bug_vx[i] = 2; bug_vy[i] = 1;
    }
    bugs_left = 4;
    clear_shots();
    rescue_state = 0;
    px = 70; py = PLAYER_Y;
    clear_screen();
#ifdef SG6
    draw_small_centered(0, "BUBBLE BUGS");
#else
    draw_line(0, "BUBBLE BUGS", C_TXT);
#endif
    draw_bugs();
#ifndef SG6
    rect(0, 176, 128, 2, C_WALL);
#endif
    draw_base();
    draw_player();
#ifdef SG6
    mini_centered(34, "M FOGO H AJUDA");
#else
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(132, buf);
    draw_small_centered(144, "M OU FOGO COMECA  H AJUDA");
#endif
}

static void draw_diff(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "VELOCIDADE", C_TXT);
    scopy(buf, "> ");
    num_to_str(num, diff_sel); scat(buf, num);
    scat(buf, " <");
    draw_line(2, buf, C_TXT);
    draw_line(4, "1 FACIL A 10", C_WALL);
#ifdef SG6
    draw_small_centered(36, "ESQ DIR MUDA");
    draw_small_centered(43, "M FOGO CONFIRMA");
#else
    draw_small_centered(110, "ESQUERDA DIREITA MUDA");
    draw_small_centered(126, "M OU FOGO CONFIRMA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "ESTOURE BOLHAS");
    draw_small_centered(19, "10 DE COMBUSTIVEL");
    draw_small_centered(26, "VOLTE A NAVE MAE");
    draw_small_centered(33, "RESGATE REPARA");
    draw_small_centered(40, "M FOGO VOLTA");
#else
    draw_small_centered(40, "ESTOURE OS BUBBLE BUGS");
    draw_small_centered(54, "BOMBAS E ESTILHACOS FEREM");
    draw_small_centered(68, "VEICULO E NAVE MAE");
    draw_small_centered(82, "TANQUE 10: 1 POR MISSIL");
    draw_small_centered(96, "VOLTE A MAE P/ ABASTECER");
    draw_small_centered(110, "RESGATE REPARA O VEICULO");
    draw_small_centered(126, "5 8 MOVE  M ATIRA");
    draw_small_centered(140, "ENTER PAUSA  T TITULO");
#endif
}

static void draw_num_line(int row, const char *label, int v)
{
    char buf[40], num[10];
    scopy(buf, label);
    num_to_str(num, v); scat(buf, num);
    draw_line(row, buf, C_TXT);
}

static void draw_end(void)
{
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    draw_num_line(3, "ESTOURADOS ", kills);
    draw_num_line(4, "ONDA ", wave);
    draw_num_line(5, "RECORD ", hi_score);
#ifdef SG6
    draw_small_centered(44, "M FOGO VOLTA");
#else
    draw_small_centered(150, "M OU FOGO VOLTA");
#endif
}

static void draw_wave_msg(void)
{
    clear_screen();
    draw_line(1, "ONDA LIMPA!", C_TXT);
    draw_num_line(3, "PROXIMA ONDA ", wave);
    draw_num_line(4, "COMBUSTIVEL ", fuel);
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static void game_over(void)
{
    deaths++;
    game_state = 3;
    mirror_score();
    draw_end();
    sfx_doom();
}

static void wave_cleared(void)
{
    add_score(100 * wave);
    wave++;
    game_state = 4;
    state_timer = 50;
    draw_wave_msg();
    sfx_fanfare();
}

static int overlap(int x1, int y1, int w1, int h1,
                   int x2, int y2, int w2, int h2)
{
    if (x1 + w1 <= x2 || x2 + w2 <= x1)
        return 0;
    if (y1 + h1 <= y2 || y2 + h2 <= y1)
        return 0;
    return 1;
}

static void dispatch_rescue(void)
{
    if (rescue_state != 0)
        return;
    rescue_state = 1;
    rescue_x = 20;
    rescues++;
    set_msg(1, 90);
}

/* dano no veiculo: resgate vem reparar 1 dos 2 pontos;
 * 6 pontos destroem o veiculo e encerram a partida */
static int hit_player(void)
{
    if (invuln > 0 || rescue_state != 0)
        return 0;
    damage += 2;
    hud_dirty = 1;
    if (damage >= 6) {
        game_over();
        return 1;
    }
    invuln = 90;
    dispatch_rescue();
    draw_player();
    sfx_bad();
    return 0;
}

static int hit_base(void)
{
    base_damage++;
    hud_dirty = 1;
    draw_base();
    if (base_damage >= 6) {
        game_over();
        return 1;
    }
    sfx_bad();
    return 0;
}

/* ---------------- passo do jogo --------------------------------- */

static void spawn_bomb(void)
{
    int i, k, slot = -1;
    for (i = 0; i < MAX_BOMBS; i++)
        if (!bomb_on[i]) {
            slot = i;
            break;
        }
    if (slot < 0)
        return;
    k = (int)(rnd() % MAX_BUGS);
    for (i = 0; i < MAX_BUGS; i++) {
        int j = (k + i) % MAX_BUGS;
        if (bug_on[j]) {
            bomb_on[slot] = 1;
            bomb_x[slot] = bug_x[j] + 4;
            bomb_y[slot] = bug_y[j] + BUG_H + 2;
            rect(bomb_x[slot], bomb_y[slot], 2, 6, C_GHOST);
            return;
        }
    }
}

static void spawn_debris(int x, int y)
{
    int i, made = 0;
    for (i = 0; i < MAX_DEBRIS && made < 2; i++)
        if (!debris_on[i]) {
            debris_on[i] = 1;
            debris_x[i] = x + 2 + made * 5;
            debris_y[i] = y + 6;
            debris_vx[i] = made ? 1 : -1;
            rect(debris_x[i], debris_y[i], 2, 2, C_GHOST);
            made++;
        }
}

static void step_game(int input, int fire_held)
{
    int dx = 0, ox, i;
    frame_no++;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (fire_cool > 0) fire_cool--;
    if (invuln > 0) invuln--;
    if (msg_timer > 0 && --msg_timer == 0 && msg_code != 5)
        msg_code = 0;

    /* resgate: vem da nave-mae, repara/abastece e volta */
    if (rescue_state == 1) {
        ox = rescue_x;
        if (rescue_x < px - 9)
            rescue_x += 2;
        else if (rescue_x > px - 9)
            rescue_x -= 2;
        erase_rescue_at(ox);
        draw_base();
        draw_player();
        draw_rescue();
        if (rescue_x >= px - 10 && rescue_x <= px - 8) {
            if (damage > 0)
                damage--;
            if (fuel == 0)
                fuel = 5;
            hud_dirty = 1;
            set_msg(4, 60);
            rescue_state = 2;
            sfx_ok();
        }
    } else if (rescue_state == 2) {
        ox = rescue_x;
        rescue_x -= 2;
        erase_rescue_at(ox);
        draw_base();
        draw_player();
        if (rescue_x <= 20) {
            rescue_state = 0;
            erase_rescue_at(rescue_x);
            draw_base();
            draw_player();
        } else
            draw_rescue();
    }

    /* veiculo corre pela base; encostar na mae abastece */
    if (rescue_state == 0) {
        if (input & MOVE_LEFT) dx = -2;
        if (input & MOVE_RIGHT) dx = 2;
        if (dx != 0) {
            ox = px;
            px += dx;
            if (px < 20) px = 20;
            if (px > 128 - PLAYER_W - 2)
                px = 128 - PLAYER_W - 2;
            if (px != ox) {
                rect(ox, py, PLAYER_W, PLAYER_H, C_BG);
                draw_bombs();
                draw_bullet();
                draw_base();
                draw_player();
            }
        }
        if (px <= 22 && fuel < 10) {
            fuel = 10;
            refuels++;
            hud_dirty = 1;
            set_msg(2, 60);
            sfx_ok();
        }
        if (fuel == 0 && px > 22) {
            set_msg(3, 90);
            dispatch_rescue();
        }
    }

    /* missil: 1 de combustivel por tiro */
    if (fire_held && rescue_state == 0 && !bullet_active
        && fire_cool <= 0 && fuel > 0) {
        fuel--;
        hud_dirty = 1;
        bullet_active = 1;
        bx = px + 5;
        by = py - 6;
        fire_cool = 10;
        shots++;
        shot_sfx(160);
        draw_bullet();
        if (fuel == 0 && px > 22)
            set_msg(3, 90);
    }
    if (bullet_active) {
        rect(bx, by, 2, 6, C_BG);
        by -= 7;
        if (by < 18) {
            bullet_active = 0;
        } else {
            int hit = -1;
            for (i = 0; i < MAX_BUGS; i++)
                if (bug_on[i]
                    && overlap(bx, by, 2, 6,
                               bug_x[i], bug_y[i],
                               BUG_W, BUG_H + 2)) {
                    hit = i;
                    break;
                }
            if (hit >= 0) {
                bullet_active = 0;
                bug_on[hit] = 0;
                bugs_left--;
                kills++;
                erase_bug(hit);
                spawn_debris(bug_x[hit], bug_y[hit]);
                add_score(50);
                ay_noise(14, 7);
                shot_sfx(320);
                if (bugs_left <= 0) {
                    wave_cleared();
                    return;
                }
                if (bugs_left == 1)
                    set_msg(5, 9999);
            } else
                draw_bullet();
        }
    }

    /* bombas dos bugs */
    if (--bomb_timer <= 0) {
        int interval = 78 - difficulty * 5 - wave * 3;
        if (interval < 18)
            interval = 18;
        bomb_timer = interval;
        spawn_bomb();
    }
    for (i = 0; i < MAX_BOMBS; i++) {
        if (!bomb_on[i])
            continue;
        rect(bomb_x[i], bomb_y[i], 2, 6, C_BG);
        bomb_y[i] += 3;
        if (bomb_y[i] > 170) {
            bomb_on[i] = 0;
            continue;
        }
        if (overlap(bomb_x[i], bomb_y[i], 2, 6,
                    px, py, PLAYER_W, PLAYER_H)) {
            bomb_on[i] = 0;
            if (hit_player())
                return;
            continue;
        }
        if (overlap(bomb_x[i], bomb_y[i], 2, 6,
                    BASE_X, BASE_Y, BASE_W, BASE_H)) {
            bomb_on[i] = 0;
            if (hit_base())
                return;
            continue;
        }
        rect(bomb_x[i], bomb_y[i], 2, 6, C_GHOST);
    }

    /* estilhacos das bolhas estouradas */
    for (i = 0; i < MAX_DEBRIS; i++) {
        if (!debris_on[i])
            continue;
        rect(debris_x[i], debris_y[i], 2, 2, C_BG);
        debris_x[i] += debris_vx[i];
        debris_y[i] += 3;
        if (debris_y[i] > 172 || debris_x[i] < 0
            || debris_x[i] > 126) {
            debris_on[i] = 0;
            continue;
        }
        if (overlap(debris_x[i], debris_y[i], 2, 2,
                    px, py, PLAYER_W, PLAYER_H)) {
            debris_on[i] = 0;
            if (hit_player())
                return;
            continue;
        }
        if (overlap(debris_x[i], debris_y[i], 2, 2,
                    BASE_X, BASE_Y, BASE_W, BASE_H)) {
            debris_on[i] = 0;
            if (hit_base())
                return;
            continue;
        }
        rect(debris_x[i], debris_y[i], 2, 2, C_GHOST);
    }

    /* bolhas flutuando: ritmo pela velocidade escolhida */
    if (--bug_timer <= 0) {
        int period = 10 - difficulty;
        if (period < 2)
            period = 2;
        period -= wave - 1;
        if (period < 2)
            period = 2;
        bug_timer = period;
        for (i = 0; i < MAX_BUGS; i++) {
            if (!bug_on[i])
                continue;
            erase_bug(i);
            bug_x[i] += bug_vx[i];
            bug_y[i] += bug_vy[i];
            if (bug_x[i] < 4 || bug_x[i] > 128 - BUG_W - 4)
                bug_vx[i] = -bug_vx[i];
            if (bug_x[i] < 4) bug_x[i] = 4;
            if (bug_x[i] > 128 - BUG_W - 4)
                bug_x[i] = 128 - BUG_W - 4;
            if (bug_y[i] < 22 || bug_y[i] > 104)
                bug_vy[i] = -bug_vy[i];
            if (bug_y[i] < 22) bug_y[i] = 22;
            if (bug_y[i] > 104) bug_y[i] = 104;
        }
        draw_bugs();
        draw_bombs();
        draw_bullet();
    }

    draw_msg();
    if (hud_dirty)
        draw_hud();
}

/* ---------------- modo de jogo e partida ------------------------ */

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
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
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
    diff_sel = 1; difficulty = 1;
    wave = 1; score = 0; hi_score = 0;
    px = 70; py = PLAYER_Y; fuel = 10;
    damage = 0; base_damage = 0; bugs_left = 4;
    kills = 0; deaths = 0; shots = 0; rescues = 0; refuels = 0;
    bullet_active = 0; bx = 0; by = 0;
    paused = 0; frame_no = 0; state_timer = 0;
    bomb_timer = 50; bug_timer = 6; invuln = 0;
    rescue_state = 0; rescue_x = 20; games = 0;
    for (i = 0; i < MAX_BUGS; i++) {
        bug_x[i] = 0; bug_y[i] = 0; bug_on[i] = 0;
        bug_vx[i] = 2; bug_vy[i] = 1;
    }
    for (i = 0; i < MAX_BOMBS; i++) {
        bomb_x[i] = 0; bomb_y[i] = 0; bomb_on[i] = 0;
    }
    for (i = 0; i < MAX_DEBRIS; i++) {
        debris_x[i] = 0; debris_y[i] = 0;
        debris_vx[i] = 1; debris_on[i] = 0;
    }
    hud_dirty = 0; sound_timer = 0; msg_code = 0;
    msg_drawn = -1; msg_timer = 0; fire_cool = 0;
    rng_state = 0xACE1U;
    game_state = 0;
    control_joystick_mode = 0;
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
    draw_title();
    for (;;) {
        int input, fire_held, confirm, back;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? input_fire_joy : input_fire_key;
        confirm = control_joystick_mode
            ? ev_char == '9'
            : ev_char == 'M' || ev_char == '\\'
              || ev_char == '[';
        back = control_joystick_mode
            ? ev_char == '9'
            : ev_char == 'M' || ev_char == '\\';
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                diff_sel = 1;
                game_state = 5;
                draw_diff();
                sfx_ok();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                diff_sel = 1;
                game_state = 5;
                draw_diff();
                sfx_ok();
            }
        } else if (game_state == 5) {
            if (ev_char == '5' || ev_char == 'O'
                || ev_char == 'Y' || ev_char == '7'
                || ev_char == 'I') {
                if (diff_sel > 1)
                    diff_sel--;
                draw_diff();
                sfx_ok();
            } else if (ev_char == '8' || ev_char == 'P'
                       || ev_char == '1' || ev_char == '6'
                       || ev_char == 'Q') {
                if (diff_sel < 10)
                    diff_sel++;
                draw_diff();
                sfx_ok();
            } else if (confirm) {
                setup_game(diff_sel);
            }
        } else if (game_state == 1 || game_state == 3) {
            if (back) {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 4) {
            if (--state_timer <= 0) {
                setup_wave(wave);
                game_state = 2;
                draw_scene();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                game_state = 0;
                draw_title();
            } else if (ev_char == '[') {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    draw_small_centered(88, "PAUSA");
#else
                    mini_text(24, 22, "PAUSA", C_TXT);
#endif
                } else
                    draw_scene();
            } else if (!paused) {
                step_game(input, fire_held);
            }
        }
        frame_wait();
    }
    return 0;
}
