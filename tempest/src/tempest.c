/*
 * TEMPEST ZX81 MC-1000 - conversao p/ CCE MC-1000
 * -------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas. A edicao
 * ZX81 foi CONFIRMADA: o Sinclair User n. 16 resenhou
 * Tempest da Mikro-Gen para o ZX81 16K (preco 3,95
 * libras): a nave fica no topo/borda da tela, uma horda
 * de invasores atravessa vindo da direita, e preciso
 * destrui-los sem ser atingido pelos misseis lancados
 * contra a nave nem pelos espinhos que ficam atras dos
 * spinners; o jogo e por setores e, destruidos todos
 * os alienigenas de um setor, a nave se move para a
 * direita e entra no setor seguinte; os niveis de jogo
 * vao de 1 (o mais dificil) a 5 (o mais facil).
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou
 * som do original foi copiado; faixas, desenhos e sons
 * sao originais, feitos para o MC-1000. Valores de
 * pontos, tanque que se divide, superzapper e tempos
 * exatos sao adaptacoes declaradas no README.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 25 do conjunto ZX 81 - MC 1000. Motor no
 * padrao da sequencia 24 (berzerk): modo de jogo do
 * MC-1000 (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental, quem comeca escolhe
 * teclado/joystick. Tres versoes do mesmo fonte: CG6
 * colorida (principal, 128x192, 4 cores CSS=0, porta
 * $80=$98), fiel monocromatica RG6/HGR (-DMONO, 256x192,
 * preto sobre branco, $80=$9E) e blocos SG6 (-DSG6,
 * 64x48 elementos, $80=$60, letras de bloco; A/S global,
 * sem misturar texto com blocos; EMU1000 nao renderiza
 * SG6). Limite duro 16 KB: BSS abaixo de $4000.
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

/* cores: CG6/SG6 CSS=0 0=verde 1=amarelo 2=azul 3=vermelho
 * (SG6 ainda 4=preto). MONO: 0=preto 1=branco logicos. */
#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_WALL    2
#define C_PLAYER  0
#define C_ROBOT   3
#define C_OTTO    1
#define C_SHOT    1
#define C_RSHOT   3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_WALL    0
#define C_PLAYER  0
#define C_ROBOT   0
#define C_OTTO    0
#define C_SHOT    0
#define C_RSHOT   0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_WALL    1
#define C_PLAYER  0
#define C_ROBOT   3
#define C_OTTO    1
#define C_SHOT    1
#define C_RSHOT   3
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

#define sfx_ok()      beep(192, 10, 2)
#define sfx_bad()     beep(500, 10, 4)
#define sfx_enc()     beep(256, 10, 3)
#define sfx_fanfare() beep(128, 10, 8)
static void sfx_doom(void)
{
    ay_noise(12, 8);
    beep(510, 9, 10);
    ay_noise(16, 0);
}

/* ---------------- o jogo ----------------------------------------
 * Oito faixas horizontais. A nave guarda a borda esquerda
 * (sobe/desce entre as faixas, avanca/recua um pouco) e
 * atira para a direita. Invasores atravessam vindos da
 * direita: o comum muda de faixa em direcao a nave (e, ao
 * alcancar a borda, persegue a nave ao longo dela), o
 * spinner deixa espinhos atras de si na faixa e o tanque
 * (do setor 3) se divide em dois invasores ao ser atingido.
 * Invasores lancam misseis para a esquerda; o tiro da nave
 * pode interceptar o missel. Destruidos todos os
 * alienigenas do setor, abre a janela de warp: ainda da
 * para mudar de faixa e atirar nos espinhos; depois a nave
 * atravessa para a direita e espinho na faixa mata (repete
 * o warp). Superzapper (Z) uma vez por setor limpa os
 * invasores ativos sem pontos. Dificuldade 1 (dificil) a
 * 5 (facil) escolhida no titulo. 3 vidas, vida extra a
 * cada 10000 pontos. Pontos: invasor 100, spinner 150,
 * tanque 100, missel interceptado 10, espinho 5, setor
 * limpo 250 + 50 por setor. */
#define LANES 8
#define MAX_E 8
#define MAX_B 4
#define MAX_M 5
#define MAX_S 28
#define C_ENEMY C_ROBOT
#define C_SPIKE C_OTTO

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 fim 4 warp-espera
                     5 warp 6 mensagem de setor */
int level, skill, lives, score, hi_score;
int px, py;
int kills, deaths, completed, paused, shots_fired;
int aliens_total, aliens_to_spawn, aliens_active, aliens_left;
int spike_count, zap_used, warp_timer, grace_timer;
int spawn_timer, missile_timer, fire_cool, spawn_index;
int games, state_timer, frame_no, next_bonus_life;
unsigned char ex[MAX_E], ey[MAX_E], etype[MAX_E];
unsigned char ealive[MAX_E], ecool[MAX_E], edir[MAX_E];
unsigned char bx[MAX_B], by[MAX_B], bactive[MAX_B];
unsigned char mx[MAX_M], my[MAX_M], mactive[MAX_M];
unsigned char sx[MAX_S], sy[MAX_S], sactive[MAX_S];
static int hud_dirty, sound_timer, no_split;
static unsigned int rng_state;

#define lane_y(lane) (28 + (lane) * 20)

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
    mirror_score();
    hud_dirty = 1;
    if (score >= next_bonus_life) {
        next_bonus_life += 10000;
        if (lives < 6) {
            lives++;
            sfx_fanfare();
        }
    }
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

static void recount(void)
{
    int i, n = 0, s = 0;
    for (i = 0; i < MAX_E; i++)
        if (ealive[i])
            n++;
    aliens_active = n;
    aliens_left = aliens_to_spawn + n;
    for (i = 0; i < MAX_S; i++)
        if (sactive[i])
            s++;
    spike_count = s;
}

static void draw_hud(void)
{
    char buf[40], num[10];
    recount();
#ifdef SG6
#asm
    push bc
    push de
    push hl
    ld hl, 0x8000
    ld de, 0x8001
    ld bc, 31
    ld (hl), 0
    ldir
    pop hl
    pop de
    pop bc
#endasm
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    mini_text(1, 0, buf, C_TXT);
    scopy(buf, "S");
    num_to_str(num, level); scat(buf, num);
    mini_text(28, 0, buf, C_TXT);
    scopy(buf, "A");
    num_to_str(num, aliens_left); scat(buf, num);
    mini_text(40, 0, buf, C_TXT);
    scopy(buf, "V");
    num_to_str(num, lives); scat(buf, num);
    mini_text(52, 0, buf, C_TXT);
#else
    rect(0, 0, 128, 12, C_BG);
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_text_xy(2, 2, buf, C_TXT, 1);
    scopy(buf, "SET");
    num_to_str(num, level); scat(buf, num);
    draw_text_xy(54, 2, buf, C_TXT, 1);
    scopy(buf, "AL");
    num_to_str(num, aliens_left); scat(buf, num);
    draw_text_xy(82, 2, buf, C_TXT, 1);
    scopy(buf, "VD");
    num_to_str(num, lives); scat(buf, num);
    draw_text_xy(108, 2, buf, C_TXT, 1);
#endif
    hud_dirty = 0;
}

#ifndef SG6
/* sprites 7x11 em bitmap (desenho proprio) */
static const unsigned char spr_ship[11] =
    {0x08,0x0C,0x0E,0x5F,0x2F,0x1F,0x2F,0x5F,0x0E,0x0C,0x08};
static const unsigned char spr_flip[11] =
    {0x41,0x63,0x36,0x1C,0x08,0x1C,0x36,0x63,0x41,0,0};
static const unsigned char spr_spin[11] =
    {0x3E,0x41,0x5D,0x55,0x5D,0x41,0x3E,0x08,0x3E,0x41,0x3E};
static const unsigned char spr_tank[11] =
    {0x08,0x1C,0x3E,0x77,0x5D,0x77,0x7F,0x3E,0x1C,0x08,0};
static void draw_sprite7(int x, int y,
                         const unsigned char *body,
                         unsigned char bc)
{
    int r, c, start;
    for (r = 0; r < 11; r++) {
        start = -1;
        for (c = 0; c < 8; c++) {
            int on = c < 7 && (body[r] & (0x40 >> c));
            if (on && start < 0)
                start = c;
            if (!on && start >= 0) {
                rect(x - 3 + start, y - 5 + r,
                     c - start, 1, bc);
                start = -1;
            }
        }
    }
}
#endif

static void draw_ship_at(int x, int y)
{
#ifdef SG6
    rect_el((x >> 1) - 1, (y >> 2) - 1, 3, 3, C_PLAYER);
    sg_plot_el((x >> 1) + 2, y >> 2, C_PLAYER);
#else
    draw_sprite7(x, y, spr_ship, C_PLAYER);
#endif
}

static void draw_enemy_at(int i)
{
    int x = ex[i], y = ey[i];
#ifdef SG6
    if (etype[i] == 1) {
        rect_el((x >> 1) - 1, (y >> 2) - 1, 3, 3, C_SPIKE);
        sg_plot_el(x >> 1, y >> 2, C_BG);
    } else if (etype[i] == 2) {
        rect_el((x >> 1) - 2, (y >> 2) - 1, 4, 3, C_ENEMY);
        sg_plot_el(x >> 1, y >> 2, C_TXT);
    } else {
        sg_plot_el((x >> 1) - 2, (y >> 2) - 1, C_ENEMY);
        sg_plot_el((x >> 1) + 1, (y >> 2) - 1, C_ENEMY);
        rect_el((x >> 1) - 1, y >> 2, 2, 1, C_ENEMY);
        sg_plot_el((x >> 1) - 2, (y >> 2) + 1, C_ENEMY);
        sg_plot_el((x >> 1) + 1, (y >> 2) + 1, C_ENEMY);
    }
#else
    if (etype[i] == 1)
draw_sprite7(x, y, spr_spin, C_SPIKE);
    else if (etype[i] == 2)
draw_sprite7(x, y, spr_tank, C_ENEMY);
    else
draw_sprite7(x, y, spr_flip, C_ENEMY);
#endif
}

static void draw_spike_at(int i)
{
    int x = sx[i], y = sy[i];
#ifdef SG6
    rect_el(x >> 1, (y >> 2) - 1, 1, 3, C_SPIKE);
#else
    rect(x - 1, y - 6, 2, 13, C_SPIKE);
    rect(x - 3, y - 6, 2, 2, C_SPIKE);
    rect(x + 1, y + 4, 2, 2, C_SPIKE);
#endif
}

static void draw_lane_guides(int x0, int x1, int y0, int y1)
{
    int lane, x, gy;
    for (lane = 0; lane < LANES; lane++) {
        gy = lane_y(lane) + 9;
        if (gy < y0 || gy > y1)
            continue;
        for (x = 16; x < x1; x += 8)
            if (x + 4 > x0)
#ifdef SG6
            rect_el(x >> 1, gy >> 2, 2, 1, C_WALL);
#else
            rect(x, gy, 4, 1, C_WALL);
#endif
    }
}

static void draw_near(int x, int y, int skip_e)
{
    int i;
    for (i = 0; i < MAX_S; i++)
        if (sactive[i]
            && sx[i] - x > -12 && sx[i] - x < 12
            && sy[i] - y > -14 && sy[i] - y < 14)
            draw_spike_at(i);
    for (i = 0; i < MAX_E; i++)
        if (ealive[i] && i != skip_e
            && ex[i] - x > -12 && ex[i] - x < 12
            && ey[i] - y > -14 && ey[i] - y < 14)
            draw_enemy_at(i);
    if (px - x > -12 && px - x < 12
        && py - y > -14 && py - y < 14)
        draw_ship_at(px, py);
}

static void erase_area(int x, int y)
{
#ifdef SG6
    rect(x - 8, y - 8, 17, 17, C_BG);
    draw_lane_guides(x - 8, x + 9, y - 8, y + 9);
#else
    rect(x - 6, y - 7, 13, 15, C_BG);
    draw_lane_guides(x - 6, x + 7, y - 7, y + 8);
#endif
}

static void draw_entities(void)
{
    int i;
    for (i = 0; i < MAX_S; i++)
        if (sactive[i])
            draw_spike_at(i);
    for (i = 0; i < MAX_E; i++)
        if (ealive[i])
            draw_enemy_at(i);
    for (i = 0; i < MAX_B; i++)
        if (bactive[i])
            rect(bx[i] - 2, by[i] - 1, 5, 2, C_SHOT);
    for (i = 0; i < MAX_M; i++)
        if (mactive[i])
            rect(mx[i] - 2, my[i] - 1, 5, 2, C_RSHOT);
    draw_ship_at(px, py);
}

static void draw_scene(void)
{
    clear_screen();
    draw_lane_guides(0, 128, 0, 192);
    rect(4, 18, 2, 162, C_WALL);        /* borda da nave */
    draw_hud();
    draw_entities();
}

static void add_spike(int x, int y)
{
    int i;
    if (x < 20 || x > 122)
        return;
    for (i = 0; i < MAX_S; i++)
        if (sactive[i] && sy[i] == y
            && sx[i] - x > -8 && sx[i] - x < 8)
            return;
    for (i = 0; i < MAX_S; i++)
        if (!sactive[i]) {
            sactive[i] = 1;
            sx[i] = (unsigned char)x;
            sy[i] = (unsigned char)y;
            draw_spike_at(i);
            return;
        }
}

static void load_sector(void)
{
    int i, lane;
    aliens_total = 8 + level * 2;
    if (skill <= 2)
        aliens_total += 4;
    if (aliens_total > 26)
        aliens_total = 26;
    aliens_to_spawn = aliens_total;
    spawn_index = 0;
    spawn_timer = 25;
    missile_timer = 160;
    fire_cool = 0;
    zap_used = 0;
    warp_timer = 0;
    grace_timer = 40;
    frame_no = 0;
    paused = 0;
    px = 12;
    py = lane_y(3);
    for (i = 0; i < MAX_E; i++) ealive[i] = 0;
    for (i = 0; i < MAX_B; i++) bactive[i] = 0;
    for (i = 0; i < MAX_M; i++) mactive[i] = 0;
    for (i = 0; i < MAX_S; i++) sactive[i] = 0;
    hud_dirty = 1;
    recount();
    draw_scene();
    if (level >= 2) {           /* espinhos no fundo de algumas faixas */
        for (lane = 0; lane < LANES; lane++)
            if ((lane + level) % 3 == 0) {
                add_spike(112, lane_y(lane));
                if (level >= 4)
                    add_spike(100, lane_y(lane));
            }
    }
    recount();
}

static void setup_game(void)
{
    level = 1;
    lives = 3;
    score = 0;
    kills = 0;
    deaths = 0;
    completed = 0;
    shots_fired = 0;
    next_bonus_life = 10000;
    games++;
    rng_state = 0xACE1U + (unsigned int)ticks;
    game_state = 2;
    mirror_score();
    load_sector();
    sfx_enc();
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "TEMPEST", C_TXT);
    draw_line(1, "ZX81 SETORES", C_TXT);
#ifdef SG6
    draw_ship_at(24, 70);
    ex[0] = 64; ey[0] = 70; etype[0] = 0; draw_enemy_at(0);
    ex[1] = 96; ey[1] = 70; etype[1] = 1; draw_enemy_at(1);
    draw_small_centered(24, "ATIRE NA FAIXA");
    draw_small_centered(30, "ESPINHO MATA");
    scopy(buf, "NIVEL ");
    num_to_str(num, skill); scat(buf, num);
    scat(buf, " DE 1 A 5");
    draw_small_centered(36, buf);
    draw_small_centered(42, "H AJUDA M FOGO");
#else
    draw_lane_guides(0, 128, 40, 130);
    draw_ship_at(20, 88);
    rect(28, 87, 34, 2, C_SHOT);
    ex[0] = 76; ey[0] = 88; etype[0] = 0; draw_enemy_at(0);
    ex[1] = 104; ey[1] = 68; etype[1] = 1; draw_enemy_at(1);
    sx[0] = 116; sy[0] = 68; draw_spike_at(0);
    sx[1] = 104; sy[1] = 108; draw_spike_at(1);
    ex[2] = 88; ey[2] = 108; etype[2] = 2; draw_enemy_at(2);
    draw_small_centered(122, "INVASORES DA DIREITA");
    draw_small_centered(134, "ESPINHO ATRAS DO SPINNER");
    scopy(buf, "NIVEL ");
    num_to_str(num, skill); scat(buf, num);
    scat(buf, " 1 DIFICIL 5 FACIL");
    draw_small_centered(146, buf);
    scopy(buf, "RECORD ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_small_centered(158, buf);
    draw_small_centered(170, "H AJUDA");
    draw_small_centered(182, "M/ESPACO/FOGO COMECA");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifdef SG6
    draw_small_centered(12, "Q A SOBE DESCE");
    draw_small_centered(18, "M/FOGO ATIRA");
    draw_small_centered(24, "Z SUPERZAPPER");
    draw_small_centered(30, "LIMPE O SETOR");
    draw_small_centered(36, "FUJA DO ESPINHO");
    draw_small_centered(42, "M OU FOGO VOLTA");
#else
    draw_small_centered(40, "Q A SOBE DESCE O P MOVE");
    draw_small_centered(56, "M/ESPACO/FOGO ATIRA");
    draw_small_centered(72, "Z SUPERZAPPER 1/SETOR");
    draw_small_centered(88, "INVASOR 100 SPINNER 150");
    draw_small_centered(104, "TANQUE DIVIDE EM DOIS");
    draw_small_centered(120, "INTERCEPTAR MISSEL: 10");
    draw_small_centered(136, "SETOR LIMPO: WARP DIREITA");
    draw_small_centered(152, "ATIRE NOS ESPINHOS ANTES");
    draw_small_centered(172, "M OU FOGO VOLTA");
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
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    draw_num_line(2, "PONTOS ", score);
    scopy(buf, "SETOR ");
    num_to_str(num, level); scat(buf, num);
    scat(buf, " ABATES ");
    num_to_str(num, kills); scat(buf, num);
    draw_line(3, buf, C_TXT);
    draw_num_line(4, "RECORD ", hi_score);
    draw_line(6, "M OU FOGO VOLTA", C_TXT);
}

static void draw_sector_msg(void)
{
    clear_screen();
    draw_line(1, "SETOR LIMPO!", C_TXT);
    draw_num_line(3, "SETOR ", level);
    draw_num_line(4, "VIDAS ", lives);
    draw_num_line(5, "PONTOS ", score);
}

static void shot_sfx(int period)
{
    ay_tone(1, period, 8);
    sound_timer = 3;
}

static int free_enemy_slot(void)
{
    int i;
    for (i = 0; i < MAX_E; i++)
        if (!ealive[i])
            return i;
    return -1;
}

static void spawn_enemy(void)
{
    int i = free_enemy_slot();
    int lane, type = 0;
    if (i < 0 || aliens_to_spawn <= 0)
        return;
    lane = rnd() & 7;
    if (spawn_index % 5 == 4)
        type = 1;                       /* spinner */
    else if (level >= 3 && spawn_index % 7 == 6)
        type = 2;                       /* tanque */
    ealive[i] = 1;
    etype[i] = (unsigned char)type;
    ex[i] = 120;
    ey[i] = (unsigned char)lane_y(lane);
    ecool[i] = 80;
    edir[i] = 1;                        /* spinner: 1 = vindo */
    spawn_index++;
    aliens_to_spawn--;
    draw_enemy_at(i);
    hud_dirty = 1;
}

static void kill_enemy(int i, int award)
{
    int type = etype[i], x = ex[i], y = ey[i], j;
    if (!ealive[i])
        return;
    ealive[i] = 0;
    kills++;
    erase_area(x, y);
    draw_near(x, y, i);
    if (award) {
        if (type == 1)
            add_score(150);
        else
            add_score(100);
    }
    if (type == 2 && !no_split) {        /* tanque divide em dois */
        for (j = 0; j < 2; j++) {
            int s = free_enemy_slot();
            int nl = y + (j ? 20 : -20);
            if (s < 0)
                break;
            if (nl < 28) nl = 28;
            if (nl > 168) nl = 168;
            ealive[s] = 1;
            etype[s] = 0;
            ex[s] = (unsigned char)x;
            ey[s] = (unsigned char)nl;
            ecool[s] = 70;
            edir[s] = 1;
            draw_enemy_at(s);
        }
    }
    hud_dirty = 1;
    recount();
}

static void die_player(void)
{
    if (game_state != 2 && game_state != 4 && game_state != 5)
        return;
    deaths++;
    lives--;
    sfx_doom();
    if (lives <= 0) {
        game_state = 3;
        mirror_score();
        draw_end();
        return;
    }
    if (game_state == 4 || game_state == 5) {
        /* morreu no warp: repete o warp, espinhos ficam */
        px = 12;
        game_state = 4;
        warp_timer = 210;
        draw_scene();
        draw_small_centered(
#ifndef SG6
            178,
#else
            44,
#endif
            "WARP DE NOVO!");
        return;
    }
    game_state = 2;
    load_sector();                      /* mesmo setor de novo */
}

static void begin_warp(void)
{
    int i;
    for (i = 0; i < MAX_M; i++) mactive[i] = 0;
    for (i = 0; i < MAX_B; i++) bactive[i] = 0;
    game_state = 4;
    warp_timer = 210;
    draw_scene();
#ifdef SG6
    draw_small_centered(44, "WARP!");
#else
    draw_small_centered(178, "WARP! FUJA DO ESPINHO");
#endif
    sfx_enc();
}

static void fire_bullet(void)
{
    int i;
    if (fire_cool > 0)
        return;
    for (i = 0; i < MAX_B; i++)
        if (!bactive[i]) {
            bactive[i] = 1;
            bx[i] = (unsigned char)(px + 6);
            by[i] = (unsigned char)py;
            shots_fired++;
            fire_cool = 7;
            shot_sfx(80);
            rect(bx[i] - 2, by[i] - 1, 5, 2, C_SHOT);
            return;
        }
}

static void do_zap(void)
{
    int i, any = 0;
    if (zap_used)
        return;
    zap_used = 1;
    no_split = 1;
    for (i = 0; i < MAX_E; i++)
        if (ealive[i]) {
            kill_enemy(i, 0);
            any = 1;
        }
    no_split = 0;
    for (i = 0; i < MAX_M; i++)
        mactive[i] = 0;
    if (!any)
        return;
    ay_noise(8, 10);
    beep(60, 10, 4);
    ay_noise(16, 0);
    draw_scene();
    hud_dirty = 1;
}

static void move_ship(int input)
{
    int dx = 0, dy = 0, nx, ny, ox, oy;
    if (input & MOVE_LEFT) dx = -1;
    if (input & MOVE_RIGHT) dx = 1;
    if (input & MOVE_UP) dy = -2;
    if (input & MOVE_DOWN) dy = 2;
    if (dx == 0 && dy == 0)
        return;
    nx = px + dx;
    ny = py + dy;
    if (game_state == 2 || game_state == 4) {
        if (nx < 8) nx = 8;
        if (nx > 28) nx = 28;
    }
    if (ny < lane_y(0)) ny = lane_y(0);
    if (ny > lane_y(7)) ny = lane_y(7);
    if (nx == px && ny == py)
        return;
    ox = px; oy = py;
    px = nx; py = ny;
    erase_area(ox, oy);
    draw_near(ox, oy, -1);
    draw_ship_at(px, py);
}

static void step_bullets(void)
{
    int i, s;
    for (s = 0; s < MAX_B; s++) {
        if (!bactive[s])
            continue;
        {
            erase_area(bx[s], by[s]);
            bx[s] = (unsigned char)(bx[s] + 4);
            if (bx[s] >= 126) {
                bactive[s] = 0;
                break;
            }
            for (i = 0; i < MAX_M; i++)
                if (mactive[i]
                    && bx[s] - mx[i] > -5 && bx[s] - mx[i] < 5
                    && by[s] - my[i] > -5 && by[s] - my[i] < 5) {
                    mactive[i] = 0;
                    bactive[s] = 0;
                    erase_area(mx[i], my[i]);
                    add_score(10);
                    shot_sfx(160);
                    break;
                }
            if (!bactive[s])
                break;
            for (i = 0; i < MAX_E; i++)
                if (ealive[i]
                    && bx[s] - ex[i] > -6 && bx[s] - ex[i] < 6
                    && by[s] - ey[i] > -7 && by[s] - ey[i] < 7) {
                    bactive[s] = 0;
                    kill_enemy(i, 1);
                    sfx_enc();
                    break;
                }
            if (!bactive[s])
                break;
            for (i = 0; i < MAX_S; i++)
                if (sactive[i]
                    && bx[s] - sx[i] > -4 && bx[s] - sx[i] < 4
                    && by[s] - sy[i] > -8 && by[s] - sy[i] < 8) {
                    sactive[i] = 0;
                    bactive[s] = 0;
                    erase_area(sx[i], sy[i]);
                    draw_near(sx[i], sy[i], -1);
                    add_score(5);
                    shot_sfx(240);
                    break;
                }
        }
        if (bactive[s])
            rect(bx[s] - 2, by[s] - 1, 5, 2, C_SHOT);
        draw_near(bx[s], by[s], -1);
    }
}

static int enemy_mask(int type)
{
    int m = 0;
    if (skill >= 3) m = 1;
    if (skill >= 5) m = 3;
    if (level >= 5 && m > 0) m >>= 1;
    if (type == 1 && m == 0) m = 1;
    if (type == 2) m = 3;
    return m;
}

static void step_enemies(void)
{
    int i, ox, oy, lane, target;
    if (grace_timer > 0)
        return;
    for (i = 0; i < MAX_E; i++) {
        if (!ealive[i])
            continue;
        if (ecool[i] > 0)
            ecool[i]--;
        if (etype[i] == 3) {            /* na borda: persegue */
            if ((frame_no & 1) == 0) {
                ox = ex[i]; oy = ey[i];
                if (py > ey[i]) ey[i]++;
                else if (py < ey[i]) ey[i]--;
                erase_area(ox, oy);
                draw_near(ox, oy, i);
                draw_enemy_at(i);
            }
            continue;
        }
        if (etype[i] == 0 && ecool[i] == 0
            && (level >= 2 || skill <= 3)) {
            /* muda de faixa em direcao a nave */
            lane = (ey[i] - 28) / 20;
            target = (py - 28) / 20;
            if (lane != target) {
                ox = ex[i]; oy = ey[i];
                lane += target > lane ? 1 : -1;
                ey[i] = (unsigned char)lane_y(lane);
                erase_area(ox, oy);
                draw_near(ox, oy, i);
                draw_enemy_at(i);
            }
            ecool[i] = 90;
        }
        if (((frame_no + i) & enemy_mask(etype[i])) != 0)
            continue;
        ox = ex[i]; oy = ey[i];
        if (etype[i] == 1 && edir[i] == 0) {
            ex[i]++;                    /* spinner recua */
            if (ex[i] >= 112)
                edir[i] = 1;
        } else {
            ex[i]--;
            if (etype[i] == 1) {
                if (ex[i] % 12 == 0)
                    add_spike(ex[i] + 8, ey[i]);
                if (ex[i] <= 44)
                    edir[i] = 0;
            }
        }
        erase_area(ox, oy);
        draw_near(ox, oy, i);
        if (ex[i] <= 18) {
            ex[i] = 18;
            etype[i] = 3;               /* alcancou a borda */
            shot_sfx(320);
        }
        draw_enemy_at(i);
    }
}

static void launch_missile(void)
{
    int s, tries, i;
    for (s = 0; s < MAX_M; s++)
        if (!mactive[s])
            break;
    if (s >= MAX_M)
        return;
    for (tries = 0; tries < MAX_E; tries++) {
        i = (rnd() & 7);
        if (ealive[i] && etype[i] != 3 && ex[i] > 44) {
            mactive[s] = 1;
            mx[s] = (unsigned char)(ex[i] - 6);
            my[s] = ey[i];
            shot_sfx(200);
            rect(mx[s] - 2, my[s] - 1, 5, 2, C_RSHOT);
            return;
        }
    }
}

static void step_missiles(void)
{
    int s;
    for (s = 0; s < MAX_M; s++) {
        if (!mactive[s])
            continue;
        erase_area(mx[s], my[s]);
        mx[s] = (unsigned char)(mx[s] - 2);
        if (mx[s] <= 6) {
            mactive[s] = 0;
            draw_near(mx[s], my[s], -1);
            continue;
        }
        rect(mx[s] - 2, my[s] - 1, 5, 2, C_RSHOT);
        draw_near(mx[s], my[s], -1);
        if (mx[s] - px > -5 && mx[s] - px < 5
            && my[s] - py > -6 && my[s] - py < 6) {
            mactive[s] = 0;
            die_player();
            return;
        }
    }
}

static void check_ship_hits(void)
{
    int i;
    for (i = 0; i < MAX_E; i++)
        if (ealive[i]
            && px - ex[i] > -7 && px - ex[i] < 7
            && py - ey[i] > -8 && py - ey[i] < 8) {
            die_player();
            return;
        }
}

static void step_game(int input, int fire_held)
{
    int interval;
    frame_no++;
    if (grace_timer > 0)
        grace_timer--;
    if (fire_cool > 0)
        fire_cool--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    if (ev_char == 'Z')
        do_zap();
    move_ship(input);
    if (fire_held)
        fire_bullet();
    if (aliens_to_spawn > 0) {
        if (--spawn_timer <= 0) {
            spawn_enemy();
            interval = 80 - level * 4 - (5 - skill) * 8;
            if (interval < 30) interval = 30;
            spawn_timer = interval;
        }
    }
    if (--missile_timer <= 0) {
        launch_missile();
        interval = 170 - level * 6 - (5 - skill) * 18;
        if (interval < 65) interval = 65;
        missile_timer = interval + (rnd() & 31);
    }
    step_bullets();
    if (game_state != 2)
        return;
    step_enemies();
    step_missiles();
    if (game_state != 2)
        return;
    check_ship_hits();
    if (game_state != 2)
        return;
    recount();
    if (aliens_left == 0) {
        begin_warp();
        return;
    }
    if (hud_dirty)
        draw_hud();
}

static void step_warp_wait(int input, int fire_held)
{
    frame_no++;
    if (fire_cool > 0)
        fire_cool--;
    if (sound_timer > 0 && --sound_timer == 0)
        ay_tone(1, 0, 0);
    move_ship(input);
    if (fire_held)
        fire_bullet();
    step_bullets();
    recount();
    if (hud_dirty)
        draw_hud();
    if (--warp_timer <= 0) {
        game_state = 5;
        shot_sfx(120);
    }
}

static void step_warping(void)
{
    int i, ox;
    frame_no++;
    ox = px;
    px += 2;
    erase_area(ox, py);
    draw_near(ox, py, -1);
    draw_ship_at(px, py);
    for (i = 0; i < MAX_S; i++)
        if (sactive[i]
            && px - sx[i] > -4 && px - sx[i] < 4
            && py - sy[i] > -8 && py - sy[i] < 8) {
            die_player();               /* espinho no warp */
            return;
        }
    if (px >= 120) {
        completed++;
        add_score(250 + level * 50);
        level++;
        game_state = 6;
        state_timer = 55;
        draw_sector_msg();
        sfx_fanfare();
    }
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
    level = 1;
    skill = 5;
    lives = 3;
    score = 0;
    hi_score = 0;
    px = 20; py = 88;
    next_bonus_life = 10000;
    paused = 0;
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
        int input, fire_held;
        poll_input();
        input = read_input();
        fire_held = control_joystick_mode
            ? (input & MOVE_FIRE) != 0 : input_fire_key;
        if (game_state == 0) {
            if (ev_char >= '1' && ev_char <= '5') {
                skill = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'H') {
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
        } else if (game_state == 1 || game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 6) {
            if (--state_timer <= 0) {
                game_state = 2;
                load_sector();
            }
        } else if (game_state == 2 || game_state == 4
                   || game_state == 5) {
            if (ev_char == 'T') {
                game_state = 0;
                draw_title();
            } else if (ev_char == '[' && game_state != 5) {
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
                if (game_state == 2)
                    step_game(input, fire_held);
                else if (game_state == 4)
                    step_warp_wait(input, fire_held);
                else
                    step_warping();
            }
        }
        frame_wait();
    }
    return 0;
}
