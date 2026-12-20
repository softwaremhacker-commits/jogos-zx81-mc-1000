/*
 * HANGMAN ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * SUBSTITUTO DECLARADO: o titulo pedido para esta vaga da
 * sequencia 19 era Zombies, mas a busca em descricoes
 * publicas nao estava disponivel nesta sessao (ferramenta
 * de busca falhou) e a edicao/regras do Zombies no ZX81
 * nao puderam ser confirmadas; conforme a instrucao da
 * sequencia, entrou outro classico do ZX81 ainda nao
 * convertido, o HANGMAN (jogo da forca, presente no
 * catalogo de software do Sinclair ZX81 desde os primeiros
 * pacotes de jogos da maquina), com as regras universais
 * do jogo: uma palavra secreta e sorteada, o jogador
 * chuta letras; letra certa aparece em todas as posicoes,
 * letra errada desenha uma parte do enforcado; completar
 * a palavra antes de fechar o desenho vence a rodada,
 * fechar o desenho perde. Recriacao 100% original: lista
 * de palavras, desenhos e sons criados para o MC-1000;
 * nenhuma ROM foi baixada e nenhum codigo ou arte do
 * original foi copiado. Adaptacoes declaradas no README:
 * palavras em ingles com categoria em portugues, 6 erros,
 * pontos, dica, pausa e suporte a joystick.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 19 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias anteriores: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental. Tres versoes do mesmo
 * fonte: CG6 colorida (principal, 128x192, 4 cores CSS=0,
 * porta $80=$98), fiel monocromatica RG6/HGR (-DMONO,
 * 256x192, preto sobre branco, $80=$9E) e blocos SG6
 * (-DSG6, 64x48 elementos, $80=$60, letras de bloco; A/S
 * global, sem misturar texto com blocos; EMU1000 nao
 * renderiza SG6). Limite duro 16 KB: BSS abaixo de $4000.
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
#define C_GALLOW  2
#define C_MAN     1
#define C_ROPE    3
#define C_CELL    2
#define C_GOOD    0
#define C_BAD     3
#define C_CURSOR  3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_GALLOW  0
#define C_MAN     0
#define C_ROPE    0
#define C_CELL    1
#define C_GOOD    0
#define C_BAD     1
#define C_CURSOR  0
#define BG_BYTE   0xFF
#else
#define C_BG      0
#define C_TXT     1
#define C_GALLOW  2
#define C_MAN     1
#define C_ROPE    3
#define C_CELL    2
#define C_GOOD    1
#define C_BAD     3
#define C_CURSOR  3
#define BG_BYTE   0x00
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
    ld      (hl), 0x00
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
 * Forca: palavra secreta em ingles (5 a 10 letras) com
 * categoria em portugues sempre visivel. Chute de letra
 * certa revela todas as ocorrencias (+10 pontos cada);
 * letra errada desenha uma das 6 partes do enforcado
 * (cabeca, tronco, braco E, braco D, perna E, perna D).
 * Completar a palavra vence a rodada (bonus 50 + 10 por
 * erro que sobrou); 6 erros perde e a palavra e revelada.
 * Letra repetida nao pune. Dica (espaco no teclado, celula
 * "?" no joystick) revela uma letra por 30 pontos, uma vez
 * por rodada. Rodadas sem fim, placar acumulado e recorde
 * da sessao. Teclado: digitar a letra. Joystick: cursor
 * sobre o alfabeto (9x3, com a celula da dica) e fogo
 * confirma. Quem comeca escolhe o dispositivo. */
#define NWORDS 44
#ifdef SG6
#define GRID_COLS 13
#else
#define GRID_COLS 9
#endif
#define MAXERR 6

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim da rodada */
int score, hi_score, round_no, wins, losses;
int errors, revealed, word_len, word_idx, cursor;
int guessed[26], word_chars[10];
int hint_used, paused, message_code, last_won, games;
static int prev_word, hud_dirty;
static unsigned int rng_state;

static const char *words[NWORDS] = {
    "ELEPHANT","GIRAFFE","PENGUIN","OCTOPUS","BUTTERFLY",
    "KANGAROO","DOLPHIN","TURTLE",
    "BANANA","CHEESE","PIZZA","CHOCOLATE","STRAWBERRY",
    "SANDWICH","POTATO","CARROT",
    "FOOTBALL","TENNIS","BOXING","SWIMMING","CYCLING",
    "FISHING",
    "MOUNTAIN","RAINBOW","THUNDER","VOLCANO","DESERT",
    "FOREST",
    "COMPUTER","BICYCLE","UMBRELLA","KEYBOARD","TELEPHONE",
    "CAMERA",
    "LIBRARY","CASTLE","HARBOR","VILLAGE","CAPITAL","MUSEUM",
    "GUITAR","PIANO","VIOLIN","TRUMPET"
};
static const char *cats[7] = {
    "ANIMAIS","COMIDAS","ESPORTE","NATUREZA","OBJETOS",
    "LUGARES","MUSICA"
};
static const unsigned char word_cat[NWORDS] = {
    0,0,0,0,0,0,0,0, 1,1,1,1,1,1,1,1, 2,2,2,2,2,2,
    3,3,3,3,3,3, 4,4,4,4,4,4, 5,5,5,5,5,5, 6,6,6,6
};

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

static void draw_hud(void)
{
    char buf[40], num[10];
#ifdef SG6
#asm
    push bc
    push de
    push hl
    ld hl, 0x8000
    ld de, 0x8001
    ld bc, 63
    ld (hl), 0
    ldir
    pop hl
    pop de
    pop bc
#endasm
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 1, buf, C_TXT);
    scopy(buf, "R");
    num_to_str(num, round_no); scat(buf, num);
    mini_text(26, 1, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, wins); scat(buf, num);
    scat(buf, "D");
    num_to_str(num, losses); scat(buf, num);
    mini_text(42, 1, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "ROD ");
    num_to_str(num, round_no); scat(buf, num);
    draw_text_xy(52, 2, buf, C_TXT, 1);
    scopy(buf, "V");
    num_to_str(num, wins); scat(buf, num);
    scat(buf, " D");
    num_to_str(num, losses); scat(buf, num);
    draw_text_xy(96, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

/* forca (estrutura) e enforcado, parte a parte */
static void draw_gallows(void)
{
#ifdef SG6
    rect_el(3, 30, 22, 1, C_GALLOW);       /* base */
    rect_el(6, 6, 1, 25, C_GALLOW);        /* poste */
    rect_el(6, 6, 14, 1, C_GALLOW);        /* viga */
    rect_el(6, 10, 4, 1, C_GALLOW);        /* escoras */
    rect_el(8, 8, 1, 1, C_GALLOW);
    rect_el(18, 7, 1, 4, C_ROPE);          /* corda */
#else
    rect(6, 116, 52, 3, C_GALLOW);
    rect(14, 26, 3, 92, C_GALLOW);
    rect(14, 26, 38, 3, C_GALLOW);
    rect(14, 40, 12, 2, C_GALLOW);
    rect(20, 34, 2, 6, C_GALLOW);
    rect(47, 29, 2, 15, C_ROPE);
#endif
}

static void draw_man_part(int part)
{
#ifdef SG6
    if (part == 1) {                        /* cabeca */
        rect_el(16, 11, 5, 1, C_MAN);
        rect_el(16, 15, 5, 1, C_MAN);
        rect_el(16, 12, 1, 3, C_MAN);
        rect_el(20, 12, 1, 3, C_MAN);
        sg_plot_el(17, 13, C_ROPE);
        sg_plot_el(19, 13, C_ROPE);
    } else if (part == 2) {                 /* tronco */
        rect_el(18, 16, 1, 8, C_MAN);
    } else if (part == 3) {                 /* braco E */
        sg_plot_el(17, 18, C_MAN);
        sg_plot_el(16, 19, C_MAN);
        sg_plot_el(15, 20, C_MAN);
    } else if (part == 4) {                 /* braco D */
        sg_plot_el(19, 18, C_MAN);
        sg_plot_el(20, 19, C_MAN);
        sg_plot_el(21, 20, C_MAN);
    } else if (part == 5) {                 /* perna E */
        sg_plot_el(17, 24, C_MAN);
        sg_plot_el(16, 26, C_MAN);
        sg_plot_el(15, 28, C_MAN);
    } else if (part == 6) {                 /* perna D */
        sg_plot_el(19, 24, C_MAN);
        sg_plot_el(20, 26, C_MAN);
        sg_plot_el(21, 28, C_MAN);
    }
#else
    if (part == 1) {                        /* cabeca */
        rect(42, 44, 12, 2, C_MAN);
        rect(42, 56, 12, 2, C_MAN);
        rect(42, 46, 2, 10, C_MAN);
        rect(52, 46, 2, 10, C_MAN);
        rect(45, 49, 2, 2, C_ROPE);
        rect(49, 49, 2, 2, C_ROPE);
        rect(46, 53, 4, 1, C_ROPE);
    } else if (part == 2) {                 /* tronco */
        rect(47, 58, 2, 26, C_MAN);
    } else if (part == 3) {                 /* braco E */
        rect(44, 63, 3, 2, C_MAN);
        rect(41, 66, 3, 2, C_MAN);
        rect(38, 69, 3, 2, C_MAN);
    } else if (part == 4) {                 /* braco D */
        rect(49, 63, 3, 2, C_MAN);
        rect(52, 66, 3, 2, C_MAN);
        rect(55, 69, 3, 2, C_MAN);
    } else if (part == 5) {                 /* perna E */
        rect(44, 84, 3, 2, C_MAN);
        rect(41, 89, 3, 2, C_MAN);
        rect(38, 94, 3, 2, C_MAN);
        rect(37, 96, 4, 2, C_MAN);
    } else if (part == 6) {                 /* perna D */
        rect(49, 84, 3, 2, C_MAN);
        rect(52, 89, 3, 2, C_MAN);
        rect(55, 94, 3, 2, C_MAN);
        rect(55, 96, 4, 2, C_MAN);
    }
#endif
}

static const char *message_text(void)
{
    if (message_code == 1) return "BOA!";
    if (message_code == 2) return "ERROU!";
    if (message_code == 3) return "REPETIDA";
    if (message_code == 4) return "DICA -30";
    if (message_code == 5) return "DICA USADA";
    return "ADIVINHE";
}

static void draw_info(void)
{
    char buf[40], num[10];
#ifdef SG6
    rect_el(28, 6, 36, 18, C_BG);
    draw_text_xy(30, 6, cats[word_cat[word_idx]], C_TXT, 1);
    scopy(buf, "ERROS ");
    num_to_str(num, errors); scat(buf, num);
    scat(buf, "/6");
    draw_text_xy(28, 13, buf, C_ROPE, 1);
    draw_text_xy(30, 19, message_text(), C_TXT, 1);
#else
    rect(62, 20, 66, 72, C_BG);
    draw_text_xy(64, 24, cats[word_cat[word_idx]], C_TXT, 1);
    scopy(buf, "ERROS ");
    num_to_str(num, errors); scat(buf, num);
    scat(buf, "/6");
    draw_text_xy(64, 38, buf, C_ROPE, 1);
    draw_text_xy(64, 52, message_text(), C_TXT, 1);
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_text_xy(64, 66, buf, C_TXT, 1);
#endif
}

static void draw_word(int reveal_all)
{
    int i, x0;
#ifdef SG6
    x0 = (64 - word_len * 5) / 2;
    rect_el(0, 31, 64, 7, C_BG);
    for (i = 0; i < word_len; i++) {
        int x = x0 + i * 5;
        char s[2];
        s[0] = (char)word_chars[i];
        s[1] = 0;
        if (reveal_all || guessed[word_chars[i] - 'A'])
            draw_text_xy(x, 31, s, C_TXT, 1);
        rect_el(x, 37, 3, 1, C_GALLOW);
    }
#else
    x0 = (128 - word_len * 11) / 2;
    rect(0, 120, 128, 14, C_BG);
    for (i = 0; i < word_len; i++) {
        int x = x0 + i * 11;
        char s[2];
        s[0] = (char)word_chars[i];
        s[1] = 0;
        if (reveal_all || guessed[word_chars[i] - 'A'])
            draw_text_xy(x + 1, 120, s, C_TXT, 2);
        rect(x, 132, 8, 2, C_TXT);
    }
#endif
}

/* celula do alfabeto: 0..25 letras, 26 = dica "?" */
static void draw_cell_letter(int idx)
{
    int col = idx % 9, row = idx / 9;
    char s[2];
    unsigned char bg, fg;
    s[0] = idx < 26 ? (char)('A' + idx) : '?';
    s[1] = 0;
    if (idx == 26) {
        bg = hint_used ? C_BAD : C_CELL;
        fg = C_TXT;
#ifdef MONO
        fg = hint_used ? C_TXT : C_TXT;
#endif
    } else if (!guessed[idx]) {
        bg = C_CELL;
        fg = C_TXT;
    } else if (guessed[idx] == 1) {
        bg = C_GOOD;
        fg = C_CELL;
#ifdef MONO
        fg = C_BG;
#endif
#ifdef SG6
        fg = C_TXT;
#endif
    } else {
        bg = C_BAD;
        fg = C_TXT;
    }
#ifdef SG6
    {
        /* SG6: uma cor por celula 2x3, entao fundo preto e a
         * cor vai na letra (azul livre, verde certa, vermelha
         * errada, amarela dica); grade 13x2, letra mini */
        int x = 5 + (idx % 13) * 4, y = 39 + (idx / 13) * 5;
        unsigned char lc = C_CELL;
        if (idx == 26)
            lc = hint_used ? C_BAD : C_TXT;
        else if (guessed[idx] == 1)
            lc = C_GOOD;
        else if (guessed[idx] == 2)
            lc = C_BAD;
        rect_el(x, y, 4, 3, C_BG);
        rect_el(x, y + 3, 3, 1, C_BG);
        mini_text(x, y, s, lc);
        if (control_joystick_mode && cursor == idx)
            rect_el(x, y + 3, 3, 1, C_CURSOR);
    }
#else
    {
        int x = 5 + col * 13, y = 138 + row * 18;
        rect(x, y, 12, 16, bg);
        draw_text_xy(x + 3, y + 3, s, fg, 2);
        if (idx < 26 && guessed[idx] == 2) {
            int k;
            for (k = 0; k < 5; k++)
                rect(x + 1 + k * 2, y + 12 - k * 2, 2, 2,
                     C_TXT);
        }
        if (control_joystick_mode && cursor == idx)
            rect(x, y + 15, 12, 1, C_CURSOR);
    }
#endif
}

static void draw_alphabet(void)
{
    int i;
    for (i = 0; i < 27; i++)
        draw_cell_letter(i);
}

static void draw_scene(void)
{
    int i;
    clear_screen();
    draw_hud();
    draw_gallows();
    for (i = 1; i <= errors; i++)
        draw_man_part(i);
    draw_info();
    draw_word(game_state == 3 && !last_won);
    draw_alphabet();
}

static void start_round(void)
{
    int i;
    do {
        word_idx = rnd() % NWORDS;
    } while (word_idx == prev_word);
    prev_word = word_idx;
    word_len = slen(words[word_idx]);
    for (i = 0; i < 10; i++)
        word_chars[i] = i < word_len ? words[word_idx][i] : 0;
    for (i = 0; i < 26; i++)
        guessed[i] = 0;
    errors = 0;
    revealed = 0;
    hint_used = 0;
    paused = 0;
    cursor = 13;
    message_code = 0;
    game_state = 2;
    draw_scene();
}

static void setup_game(void)
{
    score = 0;
    round_no = 1;
    wins = 0;
    losses = 0;
    games++;
    prev_word = -1;
    rng_state = 0xACE1U + (unsigned int)ticks;
    mirror_score();
    start_round();
    sfx_enc();
}

static void end_round(int won)
{
    last_won = won;
    game_state = 3;
    if (won) {
        wins++;
        score += 50 + 10 * (MAXERR - errors);
        mirror_score();
        draw_scene();
        sfx_fanfare();
    } else {
        losses++;
        mirror_score();
        draw_scene();
        sfx_doom();
    }
#ifdef SG6
    rect_el(10, 24, 44, 6, C_BG);
    draw_small_centered(24, won ? "VOCE VENCEU!" : "ENFORCADO!");
    draw_small_centered(19, "M/FOGO PROXIMA");
#else
    rect(14, 76, 100, 34, C_BG);
    draw_line(5, won ? "VOCE VENCEU!" : "ENFORCADO!", C_TXT);
    draw_small_centered(100, "M/ESPACO/FOGO PROXIMA");
#endif
    draw_hud();
}

static void guess_letter(int idx)
{
    int i, count = 0;
    if (game_state != 2 || idx < 0 || idx > 25)
        return;
    if (guessed[idx]) {
        message_code = 3;
        draw_info();
        sfx_bad();
        return;
    }
    for (i = 0; i < word_len; i++)
        if (word_chars[i] == 'A' + idx)
            count++;
    if (count > 0) {
        guessed[idx] = 1;
        revealed += count;
        score += 10 * count;
        message_code = 1;
        mirror_score();
        draw_cell_letter(idx);
        draw_word(0);
        draw_info();
        draw_hud();
        sfx_ok();
        if (revealed >= word_len)
            end_round(1);
    } else {
        guessed[idx] = 2;
        errors++;
        message_code = 2;
        draw_cell_letter(idx);
        draw_man_part(errors);
        draw_info();
        sfx_bad();
        if (errors >= MAXERR)
            end_round(0);
    }
}

static void use_hint(void)
{
    int i;
    if (game_state != 2)
        return;
    if (hint_used) {
        message_code = 5;
        draw_info();
        sfx_bad();
        return;
    }
    for (i = 0; i < word_len; i++)
        if (!guessed[word_chars[i] - 'A'])
            break;
    if (i >= word_len)
        return;
    hint_used = 1;
    score -= 30;
    if (score < 0)
        score = 0;
    message_code = 4;
    mirror_score();
    draw_cell_letter(26);
    /* revela sem os pontos da letra */
    {
        int idx = word_chars[i] - 'A';
        int j, count = 0;
        guessed[idx] = 1;
        for (j = 0; j < word_len; j++)
            if (word_chars[j] == 'A' + idx)
                count++;
        revealed += count;
        draw_cell_letter(idx);
        draw_word(0);
        draw_info();
        draw_hud();
        sfx_enc();
        if (revealed >= word_len)
            end_round(1);
    }
}

static void draw_title(void)
{
    char buf[40], num[10];
    int i;
    clear_screen();
    draw_line(0, "HANGMAN", C_TXT);
    errors = 6;
    draw_gallows();
    for (i = 1; i <= 6; i++)
        draw_man_part(i);
    errors = 0;
#ifdef SG6
    draw_text_xy(28, 8, "ZX81", C_TXT, 1);
    draw_text_xy(28, 15, "FORCA", C_TXT, 1);
    draw_small_centered(34, "H AJUDA");
    draw_small_centered(40, "M/FOGO COMECA");
#else
    draw_text_xy(66, 36, "ZX81", C_TXT, 2);
    draw_text_xy(66, 52, "FORCA", C_TXT, 2);
    draw_text_xy(66, 76, "ADIVINHE", C_TXT, 1);
    draw_text_xy(66, 86, "A PALAVRA", C_TXT, 1);
    draw_text_xy(66, 100, "6 ERROS", C_TXT, 1);
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(134, buf);
    draw_small_centered(150, "H AJUDA");
    draw_small_centered(168, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "CHUTE LETRAS");
    draw_small_centered(18, "6 ERROS PERDE");
    draw_small_centered(24, "ESPACO/? DICA");
    draw_small_centered(30, "ENTER PAUSA");
    draw_small_centered(36, "0 TITULO");
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_line(2, "CHUTE LETRAS DA", C_TXT);
    draw_line(3, "PALAVRA SECRETA", C_TXT);
    draw_line(4, "6 ERROS ENFORCAM", C_TXT);
    draw_line(5, "LETRA CERTA: +10", C_TXT);
    draw_line(6, "ESPACO: DICA -30", C_TXT);
    draw_line(7, "JOYSTICK: CURSOR", C_TXT);
    draw_line(8, "E FOGO CONFIRMA", C_TXT);
    draw_line(9, "ENTER PAUSA 0 SAI", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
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
    int prev_fire = 0, prev_input = 0, hold_frames = 0;
    score = 0; hi_score = 0; round_no = 1;
    wins = 0; losses = 0; errors = 0; revealed = 0;
    word_len = 0; word_idx = 0; cursor = 13;
    hint_used = 0; paused = 0; message_code = 0;
    last_won = 0; games = 0; prev_word = -1;
    hud_dirty = 0;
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
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 3) {
            if (control_joystick_mode) {
                if (ev_char == '9') {
                    round_no++;
                    start_round();
                }
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                round_no++;
                start_round();
            }
            if (ev_char == '0') {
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
                    rect_el(22, 24, 20, 6, C_BG);
                    draw_small_centered(24, "PAUSA");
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
                    int move = 0;
                    if (dirs == 0)
                        hold_frames = 0;
                    else
                        hold_frames++;
                    if (new_dirs)
                        move = new_dirs;
                    else if (hold_frames > 14
                             && (hold_frames & 7) == 0)
                        move = dirs;
                    if (move) {
                        int old = cursor;
                        if (move & MOVE_RIGHT)
                            cursor = cursor % GRID_COLS
                                == GRID_COLS - 1
                                ? cursor - (GRID_COLS - 1)
                                : cursor + 1;
                        else if (move & MOVE_LEFT)
                            cursor = cursor % GRID_COLS == 0
                                ? cursor + (GRID_COLS - 1)
                                : cursor - 1;
                        else if (move & MOVE_DOWN)
                            cursor = cursor + GRID_COLS > 26
                                ? cursor - GRID_COLS
                                : cursor + GRID_COLS;
                        else if (move & MOVE_UP)
                            cursor = cursor - GRID_COLS < 0
                                ? cursor + GRID_COLS
                                : cursor - GRID_COLS;
                        if (cursor > 26) cursor = 26;
                        if (cursor < 0) cursor = 0;
                        draw_cell_letter(old);
                        draw_cell_letter(cursor);
                    }
                    if (fire_edge) {
                        if (cursor == 26)
                            use_hint();
                        else
                            guess_letter(cursor);
                    }
                    prev_input = dirs;
                } else {
                    if (ev_char >= 'A' && ev_char <= 'Z')
                        guess_letter(ev_char - 'A');
                    else if (ev_char == '\\')
                        use_hint();
                }
            }
        }
        prev_fire = fire_held;
        frame_wait();
    }
    return 0;
}
