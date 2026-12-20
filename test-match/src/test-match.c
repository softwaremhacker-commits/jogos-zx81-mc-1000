/*
 * TEST MATCH ZX81 MC-1000 - conversao p/ CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), do criquete de overs limitados: duas entradas,
 * 10 wickets, overs de 6 bolas, boundary/six, wide/no-ball,
 * alvo e vitoria por corridas ou wickets. PENDENCIA
 * declarada: a busca publica de confirmacao da edicao ZX81
 * de Test Match falhou nesta sessao (ferramenta de busca
 * indisponivel); nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som de qualquer original foi copiado -- regras
 * sao as publicas do esporte e o modelo probabilistico,
 * desenhos e sons sao originais. Confirmar a edicao ZX81
 * antes de publicar. Adaptacoes declaradas no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 20 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto
 * sobre branco, $80=$9E) e blocos SG6 (-DSG6, 64x48
 * elementos, $80=$60, letras de bloco; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
 * Sem soma de comparacoes booleanas (sccz80 miscompila).
 */
#include <stdint.h>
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
#define C_FIELD   0
#define C_PITCH   1
#define C_LINE    3
#define C_BALL    3
#define C_PLAYER  2
#define C_STUMP   3
#define C_CURSOR  3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_FIELD   1
#define C_PITCH   1
#define C_LINE    0
#define C_BALL    0
#define C_PLAYER  0
#define C_STUMP   0
#define C_CURSOR  0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_FIELD   0
#define C_PITCH   1
#define C_LINE    3
#define C_BALL    3
#define C_PLAYER  2
#define C_STUMP   3
#define C_CURSOR  3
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
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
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
    return row * 6 + 1;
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
    if (y1 & 0x04)                        /* Q = desce do joystick */
        input |= control_joystick_mode ? MOVE_DOWN : MOVE_UP;
    if (y1 & 0x01) input |= MOVE_DOWN;    /* A */
    if (y1 & 0x08) input |= MOVE_LEFT;    /* joystick esq ou Y */
    if (y1 & 0x10) input |= MOVE_RIGHT;   /* joystick dir ou 1 */
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    if (input_fire_joy) input |= MOVE_FIRE;
    input_fire_key = 0;
    if (!control_joystick_mode) {
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xDF) & 0x02) {                      /* M */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {                      /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    if (input_fire_key) input |= MOVE_FIRE;
    }
    if (!control_joystick_mode) {       /* 5 esq 6 baixo 7 cima 8 dir */
        if (scan_line(0xDF) & 0x10) input |= MOVE_LEFT;
        if (scan_line(0xBF) & 0x10) input |= MOVE_DOWN;
        if (scan_line(0x7F) & 0x10) input |= MOVE_UP;
        if (scan_line(0xFE) & 0x20) input |= MOVE_RIGHT;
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
 * Criquete de overs limitados, implementacao original a
 * partir das regras publicas do esporte: duas entradas
 * (innings), 11 jogadores por time, 10 wickets por entrada,
 * overs de 6 bolas legais, corridas 0/1/2/3, boundary de 4,
 * six de 6, wide/no-ball valendo 1 corrida extra sem contar
 * a bola, troca de strike em corrida impar e no fim do over,
 * alvo = total da 1a entrada + 1, vitoria por corridas ou
 * por wickets restantes, empate se os totais igualarem.
 * O jogador rebate na 1a entrada escolhendo a tacada de cada
 * bola (defesa/normal/ataque/alta: mais agressao, mais
 * boundary e mais risco de wicket; rebatedor do fim da ordem
 * e mais fraco) e defende o total na 2a escolhendo o
 * arremesso (rapida/swing/spin/yorker, cada um com efeito
 * proprio; yorker erra mais wide). A CPU rebate com
 * agressao conforme a taxa necessaria. Duracao escolhida no
 * titulo: 5, 10 ou 20 overs por entrada. Adaptacoes
 * declaradas no README (sem sorteio de moeda, sem
 * declaracao, sem LBW/run-out detalhados, modelo
 * probabilistico original). */
int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 intervalo 4 fim */
int overs_limit, innings_no, choice, paused;
int runs0, runs1, wkts0, wkts1, balls0, balls1;
int target, deliveries, last_code, last_runs;
int result_code, margin, striker_idx, nonstriker_idx;
int bat_runs_arr[11], bat_balls_arr[11];
static int next_in, message_code;
static unsigned int rng_state;

static const char *shot_names[4] = {
    "DEFESA", "NORMAL", "ATAQUE", "ALTA"
};
static const char *bowl_names[4] = {
    "RAPIDA", "SWING", "SPIN", "YORKER"
};
static const unsigned char shot_wick[4] = { 3, 6, 11, 18 };
/* limites acumulados de r (0..99) p/ 0,1,2,3,4 corridas;
 * acima do ultimo = six (defesa nao tem six) */
static const unsigned char shot_thresh[4][5] = {
    { 58, 90, 96, 97, 100 },
    { 44, 78, 87, 89, 98 },
    { 41, 69, 77, 79, 94 },
    { 46, 62, 67, 68, 82 }
};

static unsigned int rnd(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int cur_runs(void) { return innings_no == 1 ? runs0 : runs1; }
static int cur_wkts(void) { return innings_no == 1 ? wkts0 : wkts1; }
static int cur_balls(void) { return innings_no == 1 ? balls0 : balls1; }

static void add_runs(int n)
{
    if (innings_no == 1) runs0 += n; else runs1 += n;
}

static void mirror_score(void)
{
    int s = cur_runs();
    *(volatile unsigned char *)0x0123 = (unsigned char)s;
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((s >> 8) & 0xFF);
}

/* desenho pequeno centrado (letras de bloco no SG6) */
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
#endif

/* campo visto de cima: oval, pitch no meio, stumps nas duas
 * pontas, rebatedores, arremessador, defensores e a bola na
 * posicao do ultimo lance */
static void draw_field(void)
{
#ifdef SG6
    rect_el(4, 6, 56, 18, C_FIELD);
    rect_el(28, 8, 8, 15, C_PITCH);
    rect_el(30, 9, 4, 1, C_STUMP);
    rect_el(30, 21, 4, 1, C_STUMP);
    rect_el(28, 11, 8, 1, C_LINE);
    rect_el(28, 19, 8, 1, C_LINE);
    rect_el(31, 18, 2, 2, C_PLAYER);   /* rebatedor */
    rect_el(31, 10, 2, 2, C_PLAYER);   /* nao-rebatedor */
    rect_el(35, 12, 1, 2, C_PLAYER);   /* arremessador */
    rect_el(10, 10, 1, 1, C_PLAYER);
    rect_el(52, 10, 1, 1, C_PLAYER);
    rect_el(10, 21, 1, 1, C_PLAYER);
    rect_el(52, 21, 1, 1, C_PLAYER);
    rect_el(18, 15, 1, 1, C_PLAYER);
    rect_el(45, 15, 1, 1, C_PLAYER);
    if (last_code == 2) rect_el(5, 14, 2, 2, C_BALL);
    else if (last_code == 3) rect_el(58, 7, 2, 2, C_BALL);
    else if (last_code == 5) rect_el(38, 18, 2, 2, C_BALL);
    else if (last_code == 1) rect_el(20, 17, 2, 2, C_BALL);
    else rect_el(30, 17, 2, 2, C_BALL);
#else
    rect(6, 14, 116, 92, C_FIELD);
    rect(6, 14, 116, 2, C_LINE);
    rect(6, 104, 116, 2, C_LINE);
    rect(6, 14, 2, 92, C_LINE);
    rect(120, 14, 2, 92, C_LINE);
    rect(54, 18, 20, 84, C_PITCH);
    rect(54, 18, 2, 84, C_LINE);
    rect(72, 18, 2, 84, C_LINE);
    rect(54, 30, 20, 2, C_LINE);       /* crease de cima */
    rect(54, 88, 20, 2, C_LINE);       /* crease de baixo */
    rect(60, 22, 2, 6, C_STUMP);
    rect(64, 22, 2, 6, C_STUMP);
    rect(68, 22, 2, 6, C_STUMP);
    if (last_code == 4) {
        rect(58, 94, 6, 2, C_STUMP);   /* stumps derrubados */
        rect(66, 97, 6, 2, C_STUMP);
    } else {
        rect(60, 92, 2, 6, C_STUMP);
        rect(64, 92, 2, 6, C_STUMP);
        rect(68, 92, 2, 6, C_STUMP);
    }
    rect(60, 82, 6, 8, C_PLAYER);      /* rebatedor */
    rect(66, 82, 2, 10, C_LINE);       /* taco */
    rect(60, 32, 6, 8, C_PLAYER);      /* nao-rebatedor */
    rect(76, 36, 6, 8, C_PLAYER);      /* arremessador */
    rect(16, 24, 4, 4, C_PLAYER);
    rect(106, 24, 4, 4, C_PLAYER);
    rect(16, 94, 4, 4, C_PLAYER);
    rect(106, 94, 4, 4, C_PLAYER);
    rect(28, 56, 4, 4, C_PLAYER);
    rect(94, 56, 4, 4, C_PLAYER);
    rect(40, 34, 4, 4, C_PLAYER);
    rect(84, 82, 4, 4, C_PLAYER);
    if (last_code == 2) rect(10, 58, 4, 4, C_BALL);
    else if (last_code == 3) rect(112, 18, 4, 4, C_BALL);
    else if (last_code == 5) rect(78, 84, 4, 4, C_BALL);
    else if (last_code == 1) rect(34, 74, 4, 4, C_BALL);
    else rect(62, 76, 4, 4, C_BALL);
#endif
}

static const char *message_text(void)
{
    if (message_code == 1) return "SEM CORRIDA";
    if (message_code == 2) return "1 CORRIDA";
    if (message_code == 3) return "2 CORRIDAS";
    if (message_code == 4) return "3 CORRIDAS";
    if (message_code == 5) return "BOUNDARY! 4";
    if (message_code == 6) return "SIX! 6";
    if (message_code == 7) return "ELIMINADO!";
    if (message_code == 8) return "WIDE! +1";
    if (message_code == 9) return "NO-BALL! +1";
    return innings_no == 1 ? "SUA VEZ DE REBATER"
                           : "DEFENDA O TOTAL";
}

static void draw_menu(void)
{
    char buf[16];
    int i;
    for (i = 0; i < 4; i++) {
        const char *name = innings_no == 1 ? shot_names[i]
                                           : bowl_names[i];
        buf[0] = (i == choice) ? '+' : ' ';
        buf[1] = 0;
        scat(buf, name);
#ifdef SG6
        rect_el((i & 1) * 32, 35 + (i >> 1) * 6, 32, 5, C_BG);
        draw_text_xy((i & 1) * 32 + 1, 35 + (i >> 1) * 6,
                     buf, i == choice ? C_CURSOR : C_TXT, 1);
#else
        rect((i & 1) * 64 + 4, 140 + (i >> 1) * 16, 60, 12, C_BG);
        draw_text_xy((i & 1) * 64 + 8, 142 + (i >> 1) * 16,
                     buf, i == choice ? C_CURSOR : C_TXT, 1);
#endif
    }
}

static void draw_scene(void)
{
    char buf[40], num[10];
    clear_screen();
    /* placar: time que rebate, total/wickets, overs-bolas */
    scopy(buf, innings_no == 1 ? "VOCE " : "CPU ");
    num_to_str(num, cur_runs()); scat(buf, num);
    scat(buf, "/");
    num_to_str(num, cur_wkts()); scat(buf, num);
    scat(buf, " OV ");
    num_to_str(num, cur_balls() / 6); scat(buf, num);
    scat(buf, "-");
    num_to_str(num, cur_balls() % 6); scat(buf, num);
#ifdef SG6
    mini_text(1, 1, buf, C_TXT);
    if (innings_no == 2) {
        scopy(buf, "ALVO ");
        num_to_str(num, target); scat(buf, num);
        mini_text(40, 1, buf, C_TXT);
    }
#else
    draw_text_xy(2, 2, buf, C_TXT, 1);
    if (innings_no == 2) {
        scopy(buf, "ALVO ");
        num_to_str(num, target); scat(buf, num);
        draw_text_xy(126 - slen(buf) * 4, 2, buf, C_TXT, 1);
    }
#endif
    draw_field();
    /* par de rebatedores em campo */
    scopy(buf, "BAT ");
    num_to_str(num, striker_idx + 1); scat(buf, num);
    scat(buf, ":");
    num_to_str(num, bat_runs_arr[striker_idx]); scat(buf, num);
    scat(buf, "* BAT ");
    num_to_str(num, nonstriker_idx + 1); scat(buf, num);
    scat(buf, ":");
    num_to_str(num, bat_runs_arr[nonstriker_idx]); scat(buf, num);
#ifdef SG6
    scopy(buf, "BAT");
    num_to_str(num, striker_idx + 1); scat(buf, num);
    scat(buf, " ");
    num_to_str(num, bat_runs_arr[striker_idx]); scat(buf, num);
    scat(buf, " BAT");
    num_to_str(num, nonstriker_idx + 1); scat(buf, num);
    scat(buf, " ");
    num_to_str(num, bat_runs_arr[nonstriker_idx]); scat(buf, num);
    mini_text(4, 25, buf, C_TXT);
    draw_small_centered(29, message_text());
#else
    draw_small_centered(109, buf);
    draw_line(7, message_text(), C_TXT);
#endif
    draw_menu();
#ifndef SG6
    draw_small_centered(176, innings_no == 1
        ? "1-4 TACADA  M BOLA  ENTER PAUSA"
        : "1-4 ARREMESSO  M BOLA  ENTER PAUSA");
#endif
    mirror_score();
}

static void reset_pair(void)
{
    int i;
    for (i = 0; i < 11; i++) {
        bat_runs_arr[i] = 0;
        bat_balls_arr[i] = 0;
    }
    striker_idx = 0;
    nonstriker_idx = 1;
    next_in = 2;
}

static void start_match(void)
{
    innings_no = 1;
    runs0 = 0; runs1 = 0;
    wkts0 = 0; wkts1 = 0;
    balls0 = 0; balls1 = 0;
    target = 0;
    deliveries = 0;
    last_code = 0; last_runs = 0;
    result_code = 0; margin = 0;
    choice = 1;
    paused = 0;
    message_code = 0;
    reset_pair();
    game_state = 2;
    draw_scene();
}

static void finish_match(void)
{
    if (runs1 >= target) {
        result_code = 2;                /* CPU alcancou */
        margin = 10 - wkts1;
    } else if (runs1 == target - 1) {
        result_code = 3;
        margin = 0;
    } else {
        result_code = 1;                /* jogador defendeu */
        margin = (target - 1) - runs1;
    }
    game_state = 4;
    clear_screen();
    draw_field();
    draw_line(0, result_code == 1 ? "VOCE VENCEU!"
               : result_code == 2 ? "CPU VENCEU" : "EMPATE",
              C_TXT);
#ifdef SG6
    {
        char buf[40], num[10];
        scopy(buf, "VOCE ");
        num_to_str(num, runs0); scat(buf, num);
        scat(buf, "/");
        num_to_str(num, wkts0); scat(buf, num);
        draw_small_centered(30, buf);
        scopy(buf, "CPU ");
        num_to_str(num, runs1); scat(buf, num);
        scat(buf, "/");
        num_to_str(num, wkts1); scat(buf, num);
        draw_small_centered(36, buf);
        if (result_code == 1) {
            scopy(buf, "POR ");
            num_to_str(num, margin); scat(buf, num);
            scat(buf, " CORRIDAS");
            draw_small_centered(42, buf);
        } else if (result_code == 2) {
            scopy(buf, "POR ");
            num_to_str(num, margin); scat(buf, num);
            scat(buf, " WICKETS");
            draw_small_centered(42, buf);
        }
    }
#else
    {
        char buf[40], num[10];
        scopy(buf, "VOCE ");
        num_to_str(num, runs0); scat(buf, num);
        scat(buf, "/");
        num_to_str(num, wkts0); scat(buf, num);
        draw_line(8, buf, C_TXT);
        scopy(buf, "CPU ");
        num_to_str(num, runs1); scat(buf, num);
        scat(buf, "/");
        num_to_str(num, wkts1); scat(buf, num);
        draw_line(9, buf, C_TXT);
        if (result_code == 1) {
            scopy(buf, "POR ");
            num_to_str(num, margin); scat(buf, num);
            scat(buf, " CORRIDAS");
            draw_small_centered(168, buf);
        } else if (result_code == 2) {
            scopy(buf, "POR ");
            num_to_str(num, margin); scat(buf, num);
            scat(buf, " WICKETS");
            draw_small_centered(168, buf);
        }
        draw_small_centered(182, "M TITULO");
    }
#endif
    if (result_code == 1) sfx_fanfare();
    else if (result_code == 2) sfx_doom();
    else sfx_enc();
}

static void end_first_innings(void)
{
    target = runs0 + 1;
    game_state = 3;
    clear_screen();
    draw_field();
    draw_line(0, "FIM DA 1A", C_TXT);
    draw_line(1, "ENTRADA", C_TXT);
    {
        char buf[40], num[10];
        scopy(buf, "VOCE ");
        num_to_str(num, runs0); scat(buf, num);
        scat(buf, "/");
        num_to_str(num, wkts0); scat(buf, num);
#ifdef SG6
        draw_small_centered(30, buf);
        scopy(buf, "ALVO CPU ");
        num_to_str(num, target); scat(buf, num);
        draw_small_centered(36, buf);
        draw_small_centered(42, "M CONTINUA");
#else
        draw_line(8, buf, C_TXT);
        scopy(buf, "ALVO CPU ");
        num_to_str(num, target); scat(buf, num);
        draw_line(9, buf, C_TXT);
        draw_small_centered(176, "M CONTINUA");
#endif
    }
    sfx_enc();
}

static void start_second_innings(void)
{
    innings_no = 2;
    choice = 1;
    last_code = 0; last_runs = 0;
    message_code = 0;
    reset_pair();
    game_state = 2;
    draw_scene();
}

/* agressao da CPU ao rebater, pela taxa necessaria */
static int cpu_shot(void)
{
    int balls_left, need;
    if (innings_no == 1)
        return 1;
    balls_left = overs_limit * 6 - balls1;
    need = target - runs1;
    if (balls_left <= 0)
        return 3;
    if (need * 6 > balls_left * 12)
        return 3;
    if (need * 6 > balls_left * 8)
        return 2;
    if (need * 6 > balls_left * 5)
        return 1;
    return 0;
}

static void swap_strike(void)
{
    int t = striker_idx;
    striker_idx = nonstriker_idx;
    nonstriker_idx = t;
}

/* uma bola: tacada do jogador (1a entrada) ou arremesso do
 * jogador contra a tacada da CPU (2a entrada) */
static void bowl_ball(void)
{
    int shot, r, wick, t0adj, t3adj, extra_chance, runs;
    deliveries++;
    /* wide/no-ball: +1 corrida, bola nao conta */
    extra_chance = 4;
    if (innings_no == 2 && choice == 3)
        extra_chance = 9;               /* yorker erra mais */
    if ((int)(rnd() % 100) < extra_chance) {
        add_runs(1);
        last_code = 5;
        last_runs = 1;
        message_code = (rnd() & 1) ? 8 : 9;
        sfx_ok();
        if (innings_no == 2 && runs1 >= target) {
            finish_match();
            return;
        }
        draw_scene();
        return;
    }
    shot = (innings_no == 1) ? choice : cpu_shot();
    wick = shot_wick[shot] + striker_idx / 2;
    t0adj = 0;
    t3adj = 0;
    if (innings_no == 2) {
        if (choice == 0) {              /* rapida: mais dots */
            wick += 1;
            t0adj = 4;
        } else if (choice == 1) {       /* swing: wicket cedo */
            wick += (balls1 < overs_limit * 3) ? 3 : 1;
        } else if (choice == 2) {       /* spin: wicket, singles */
            wick += 2;
            t0adj = -6;
        } else {                        /* yorker: sem boundary */
            wick += 2;
            t3adj = 6;
        }
    }
    if (innings_no == 1) balls0++; else balls1++;
    bat_balls_arr[striker_idx]++;
    r = (int)(rnd() % 100);
    if (r < wick) {
        if (innings_no == 1) wkts0++; else wkts1++;
        last_code = 4;
        last_runs = 0;
        message_code = 7;
        if (cur_wkts() < 10) {
            striker_idx = next_in;
            next_in++;
        }
        if (innings_no == 1)
            sfx_doom();
        else
            sfx_fanfare();
    } else {
        if (r <= shot_thresh[shot][0] + t0adj) runs = 0;
        else if (r <= shot_thresh[shot][1]) runs = 1;
        else if (r <= shot_thresh[shot][2]) runs = 2;
        else if (r <= shot_thresh[shot][3] + t3adj) runs = 3;
        else if (r <= shot_thresh[shot][4]) runs = 4;
        else runs = 6;
        add_runs(runs);
        bat_runs_arr[striker_idx] += runs;
        last_runs = runs;
        if (runs == 0) { last_code = 0; message_code = 1; }
        else if (runs == 4) { last_code = 2; message_code = 5; }
        else if (runs == 6) { last_code = 3; message_code = 6; }
        else { last_code = 1; message_code = 1 + runs; }
        if (runs & 1)
            swap_strike();
        if (runs >= 4)
            sfx_enc();
        else
            sfx_ok();
    }
    /* fim de over: troca as pontas */
    if (cur_balls() % 6 == 0 && cur_wkts() < 10)
        swap_strike();
    /* fim da entrada/partida */
    if (innings_no == 2 && runs1 >= target) {
        finish_match();
        return;
    }
    if (cur_wkts() >= 10 || cur_balls() >= overs_limit * 6) {
        if (innings_no == 1)
            end_first_innings();
        else
            finish_match();
        return;
    }
    draw_scene();
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    last_code = 0;
    draw_field();
    draw_line(0, "TEST MATCH", C_TXT);
    scopy(buf, "OVERS: ");
    num_to_str(num, overs_limit); scat(buf, num);
#ifdef SG6
    draw_small_centered(30, "CRIQUETE ZX81");
    draw_small_centered(36, buf);
    draw_small_centered(42, "H AJUDA M/FOGO");
#else
    draw_line(8, "CRIQUETE", C_TXT);
    draw_small_centered(146, buf);
    draw_small_centered(158, "1:5  2:10  3:20 OVERS");
    draw_small_centered(172, "H AJUDA");
    draw_small_centered(184, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "REBATA 1A ENTRADA");
    draw_small_centered(18, "DEFENDA NA 2A");
    draw_small_centered(24, "1-4 ESCOLHE");
    draw_small_centered(30, "M/FOGO BOLA");
    draw_small_centered(36, "ENTER PAUSA 0 SAI");
    draw_small_centered(42, "M VOLTA");
#else
    draw_line(2, "REBATA NA 1A", C_TXT);
    draw_line(3, "ENTRADA E DEFENDA", C_TXT);
    draw_line(4, "O TOTAL NA 2A", C_TXT);
    draw_line(5, "TACADA: DEFESA A", C_TXT);
    draw_line(6, "ALTA, RISCO SOBE", C_TXT);
    draw_line(7, "ARREMESSO: RAPIDA", C_TXT);
    draw_line(8, "SWING SPIN YORKER", C_TXT);
    draw_line(9, "1-4 ESCOLHE M BOLA", C_TXT);
    draw_line(10, "ENTER PAUSA 0 SAI", C_TXT);
    draw_small_centered(182, "M OU FOGO VOLTA");
#endif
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
    int prev_fire = 0, prev_input = 0;
    overs_limit = 10;
    innings_no = 1;
    choice = 1;
    paused = 0;
    runs0 = 0; runs1 = 0;
    wkts0 = 0; wkts1 = 0;
    balls0 = 0; balls1 = 0;
    target = 0; deliveries = 0;
    last_code = 0; last_runs = 0;
    result_code = 0; margin = 0;
    message_code = 0;
    reset_pair();
    rng_state = 0xACE1U;
    game_state = 0;
    control_joystick_mode = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
    __asm__("\tdi\n");
    gaming_mode_init();
#if defined(SG6)
    z80_outp(0x80, 0x60);               /* SG6, CSS=0 */
#elif defined(MONO)
    z80_outp(0x80, 0x9E);               /* RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);               /* CG6, CSS=0 */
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
        int input, fire_held, fire_edge;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        fire_edge = fire_held && !prev_fire;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 1;
                draw_help();
            } else if (ev_char == '1') {
                overs_limit = 5;
                draw_title();
            } else if (ev_char == '2') {
                overs_limit = 10;
                draw_title();
            } else if (ev_char == '3') {
                overs_limit = 20;
                draw_title();
            } else if (ev_char == 'M' || ev_char == '\\') {
                control_joystick_mode = 0;
                start_match();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                start_match();
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if (ev_char == '9')
                    start_second_innings();
            } else if (ev_char == 'M' || ev_char == '\\') {
                start_second_innings();
            }
        } else if (game_state == 4) {
            if (control_joystick_mode) {
                if (ev_char == '9') {
                    game_state = 0;
                    draw_title();
                }
            } else if (ev_char == 'M' || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == '[' && !control_joystick_mode) {
                paused = paused ? 0 : 1;
                if (paused) {
#ifndef SG6
                    rect(34, 76, 60, 16, C_BG);
                    draw_small_centered(82, "PAUSA");
#else
                    rect_el(22, 14, 20, 6, C_BG);
                    draw_small_centered(15, "PAUSA");
#endif
                } else
                    draw_scene();
            } else if (ev_char == '0' && !control_joystick_mode) {
                game_state = 0;
                draw_title();
            } else if (!paused) {
                if (control_joystick_mode) {
                    int dirs = input & (MOVE_UP | MOVE_DOWN
                                        | MOVE_LEFT | MOVE_RIGHT);
                    int new_dirs = dirs & ~prev_input;
                    if (new_dirs & MOVE_RIGHT)
                        choice = (choice + 1) & 3;
                    else if (new_dirs & MOVE_LEFT)
                        choice = (choice + 3) & 3;
                    else if (new_dirs & MOVE_DOWN)
                        choice = (choice + 2) & 3;
                    else if (new_dirs & MOVE_UP)
                        choice = (choice + 2) & 3;
                    if (new_dirs)
                        draw_menu();
                    if (fire_edge)
                        bowl_ball();
                    prev_input = dirs;
                } else {
                    if (ev_char >= '1' && ev_char <= '4') {
                        choice = ev_char - '1';
                        draw_menu();
                    } else if (ev_char == 'O') {
                        choice = (choice + 3) & 3;
                        draw_menu();
                    } else if (ev_char == 'P') {
                        choice = (choice + 1) & 3;
                        draw_menu();
                    } else if (ev_char == 'M' || ev_char == '\\') {
                        bowl_ball();
                    }
                }
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
