/*
 * GOLF MC-1000 - conversao para o CCE MC-1000
 * -------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir de descricoes publicas do Golf do
 * Sinclair ZX81 (1981; tambem vendido como Fun Golf, R&R
 * Software): golfe visto de cima, buraco inteiro na tela
 * com fairway, green, rough, arvores, agua e bunkers,
 * 1 ou 2 jogadores alternando tacadas, rodada de 9 ou 18
 * buracos, sem escolha de tacos -- cada tacada pede a
 * direcao pelo relogio (0 a 12, com decimal; 12 para
 * cima, 3 para a direita) e a forca de 0 a 100. No rough
 * a bola nao vai tao longe; no green o putt usa o mesmo
 * procedimento. Nenhuma ROM foi baixada e nenhum codigo,
 * desenho ou som do original foi copiado; campo, regras
 * de penalidade e sons foram criados para o MC-1000 e
 * estao declarados no README.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 14 do conjunto ZX 81 - MC 1000. Motor no
 * padrao das sequencias 01-13: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz do teclado
 * direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura, desenho incremental. Tres versoes do mesmo
 * fonte: CG6 colorida (principal, 128x192, 4 cores CSS=0,
 * porta $80=$98), fiel monocromatica RG6/HGR (-DMONO,
 * 256x192, preto sobre branco, $80=$9E, como no ZX81) e
 * blocos SG6 (-DSG6, 64x48 elementos, $80=$60, letras de
 * bloco; A/S global, sem misturar texto com blocos;
 * EMU1000 nao renderiza SG6). Campo de 30x36 celulas nas
 * tres versoes; cabe nos 16 KB de fabrica: BSS abaixo de
 * $4000 (ver README). Sem soma de comparacoes booleanas
 * (o sccz80 miscompila esse padrao).
 */

#include <stdint.h>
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
#define C_FRAME   0
#define C_CURSOR  3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_FRAME   0
#define C_CURSOR  0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_FRAME   0
#define C_CURSOR  3
#define BG_BYTE   0xAA
#endif

/* ---------------- desenho basico ------------------------------- */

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

static void plot(int x, int y, unsigned char c)
{
    rect(x, y, 1, 1, c);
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

static void plot(int x, int y, unsigned char c)
{
    sg_plot_el(x >> 1, y >> 2, c);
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


/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

static const unsigned char font[44][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {0,2,0,2,0}, {1,1,2,4,4},
    {1,2,2,2,1}, {0,0,0,0,2}, {1,2,2,2,1}, {4,2,2,2,4},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-:?/.()";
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
static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col, px, py;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        py = y;
        for (r = 0; r < 5; r++) {
            px = x;
            for (col = 0; col < 3; col++) {
                if (g[r] & (4 >> col)) {
#ifdef SG6
                    sg_plot_el(px, py, c);
#elif defined(MONO)
                    rect_raw(px, py, scale, scale, c ? 3 : 0);
#else
                    rect_raw(px, py, scale, scale, c);
#endif
                }
                px += scale;
            }
            py += scale;
        }
        x += scale << 2;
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
                else
                    ev_char = "89:;,-./"[r];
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

/* Entrada do Golf: teclado Q/A/O/P ajusta direcao/forca e
 * espaco confirma (como ENTER); joystick direcoes ajustam
 * e fogo confirma. Digitos e '.' entram pelo ev_char
 * (direcao pelo relogio com decimal, forca 0-100), como
 * no original. Quem comeca pelo fogo joga de joystick;
 * as teclas numericas continuam valendo. */
static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
        return input;
    }
    if (y1 & 0x04) input |= MOVE_UP;       /* Q */
    if (y1 & 0x01) input |= MOVE_DOWN;     /* A */
    if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;    /* O */
    if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;   /* P */
    if (scan_line(0xEF) & 0x08) {                      /* espaco */
        input |= MOVE_FIRE;
        input_fire_key = 1;
    }
    return input;
}

/* ---------------- som pelo AY-3-8910 (nao bloqueante) -------- */

static int sfx_timer, sfx_kind, sfx_period;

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
    {
        int i;
        ay_write(7, AY_MIXER);
        for (i = 0; i < 3; i++)
            ay_tone(i, 0, 0);
        ay_noise(16, 0);
    }
    sfx_timer = 0;
}

/* 1 tacada 2 agua/fora 3 arvore 4 buraco 5 fim */
static void sfx_start(int kind)
{
    if (sfx_timer > 0 && sfx_kind == 2 && kind == 1)
        return;
    sfx_kind = kind;
    if (kind == 1) { sfx_timer = 6;  sfx_period = 140; }
    if (kind == 2) { sfx_timer = 18; sfx_period = 420; }
    if (kind == 3) { sfx_timer = 14; sfx_period = 300; }
    if (kind == 4) { sfx_timer = 30; sfx_period = 220; }
    if (kind == 5) { sfx_timer = 40; sfx_period = 180; }
}

static void sfx_tick(void)
{
    if (sfx_timer <= 0)
        return;
    sfx_timer--;
    if (sfx_timer <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
        return;
    }
    if (sfx_kind == 1)
        sfx_period += 45;
    else if (sfx_kind == 4)
        sfx_period -= 4;
    else
        sfx_period += 12;
    if (sfx_period < 60) sfx_period = 60;
    if (sfx_period > 900) sfx_period = 900;
    ay_tone(0, sfx_period, 11);
    if (sfx_kind == 2 || sfx_kind == 3)
        ay_noise(9, 12);
}

/* ---------------- o programa de desenho -------------------------
 * Tela de 38x30 celulas. Cada celula vale 0 (fundo) ou 1, 2
 * e 3 (as tres tintas). A tela corrente, a copia de desfazer
 * e as 10 memorias do original ficam empacotadas a 2 bits
 * por celula: 38*30/4 = 285 bytes cada, 3600 bytes no total,
 * para caber nos 16 KB. Caneta em tres modos: erguida (so
 * move), desenhando (D) e apagando (E); 0/espaco/fogo
 * alterna desenhando/erguida. Ferramentas desta conversao:
 * cor (C), pincel 1-3 (B), linha (L), retangulo (R), circulo
 * (K), preenchimento (F), inverter tintas (N), limpar (X
 * duas vezes) e desfazer (U). Guardar (S) e recuperar (G)
 * pedem em seguida o numero da memoria, de 0 a 9. */

/* ---------------- o jogo de golfe ------------------------------
 * Campo de 30x36 celulas visto de cima, buraco inteiro na
 * tela. Terrenos: 0 rough (mato), 1 fairway (pista),
 * 2 green, 3 bunker (areia), 4 agua, 5 arvore, 6 tee
 * (saida). Posicoes da bola e do buraco em 1/16 de celula.
 * Tacada: direcao pelo relogio em centesimos (0-1199; 0 = 12
 * horas, para cima; 300 = 3 horas, direita) e forca 0-100.
 * A distancia maxima da tacada e proporcional ao tamanho
 * do buraco (forca 100 da saida passa um pouco do green),
 * como no manual do Fun Golf; rough corta para 60%,
 * bunker para 40%, arvore para 50% e no green o putt tem
 * maximo proprio de 10 celulas. Forca 0 e swing de treino
 * (nao conta tacada). Agua e fora do campo: +1 de
 * penalidade e a bola volta ao ponto anterior. Arvore na
 * rolagem para a bola. Buraco cai se a bola terminar a
 * menos de 1 celula dele ou passar por cima dele ja
 * rolando devagar. Teto de 12 tacadas por buraco. */

#define FW 30
#define FH 36
#define T_ROUGH 0
#define T_FAIR  1
#define T_GREEN 2
#define T_SAND  3
#define T_WATER 4
#define T_TREE  5
#define T_TEE   6

/* estados: 0 titulo 1 jogando 2 ajuda 3 ajuda no jogo
 * 4 entre buracos 5 fim da rodada */
int game_state;
int players;              /* 1 ou 2 */
int holes_total;          /* 9 ou 18 */
int hole;                 /* buraco corrente, 1..18 */
int par;
int yards;
int total_par;
int current;              /* jogador da vez, 0 ou 1 */
int phase;                /* 0 direcao 1 forca 2 bola rolando */
int dir_hund;             /* 0..1199, centesimos */
int power;                /* 0..100 */
int ball_x[2];            /* 1/16 de celula */
int ball_y[2];
int strokes[2];
int total[2];
int done[2];
int pin_x, pin_y;         /* celula do buraco */
int tee_x, tee_y;
int shot_max;             /* alcance maximo, 1/16 de celula */
int terrain_ball;         /* terreno sob a bola da vez */
int last_event;           /* 0 nada 1 agua 2 fora 3 arvore
                             4 embocou 5 treino 6 teto */
int winner;               /* 0 empate 1 ou 2 jogador */
int busy;                 /* desenhando campo/HUD */
/* campo empacotado a 3 bits por celula (406 bytes) */
unsigned char course[(FW * FH * 3) / 8 + 2];

static unsigned int rng_state;
static unsigned int base_seed;
static int hole_len;       /* saida->buraco, 1/16 de celula */
static int entry_started;
static int entry_int;
static int entry_frac;     /* -1 sem decimal, 0-9 decimo */
static int entry_frac2;    /* -1 ou 0-9 centesimo */
static int entry_dot;
static int prev_input;
static int repeat_timer;
static int hud_dirty;
static int arrow_cx[3];
static int arrow_cy[3];
static int arrow_on;
static int drawn_cx[2];
static int drawn_cy[2];
static long anim_x, anim_y;       /* 1/256 de celula */
static long anim_step_x, anim_step_y;
static int anim_left;
static int anim_total;
static int anim_prev_x, anim_prev_y;
static int anim_stopped;

static const unsigned char sin_q[46] = {
    0,4,9,13,18,22,26,31,35,39,43,48,52,56,60,63,67,71,75,78,82,85,88,91,94,97,100,103,105,108,110,112,114,116,118,119,121,122,123,124,125,126,126,127,127,127
};

static int sin_deg(int a)
{
    a %= 360;
    if (a < 0)
        a += 360;
    if (a > 180)
        return -sin_deg(a - 180);
    if (a > 90)
        a = 180 - a;
    if (a & 1)
        return (sin_q[a >> 1] + sin_q[(a >> 1) + 1]) >> 1;
    return sin_q[a >> 1];
}

static int cos_deg(int a)
{
    return sin_deg(a + 90);
}

/* direcao em centesimos de hora -> graus (1200 = 360) */
static int dir_deg(void)
{
    return (dir_hund * 3 + 5) / 10;
}

static const unsigned char par_tab[18] = {
    4,3,5,4,4,3,5,4,4, 4,5,3,4,4,5,3,4,4
};

static unsigned int rnd(void)
{
    rng_state ^= rng_state << 7;
    rng_state ^= rng_state >> 9;
    rng_state ^= rng_state << 8;
    return rng_state;
}

static int clampi(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static int isqrt_long(long v)
{
    long r = 0;
    long bit = 1L << 30;
    while (bit > v)
        bit >>= 2;
    while (bit) {
        if (v >= r + bit) {
            v -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }
    return (int)r;
}

static int terrain_at_cell(int cx, int cy)
{
    int bit, byte;
    if (cx < 0 || cx >= FW || cy < 0 || cy >= FH)
        return -1;
    bit = (cy * FW + cx) * 3;
    byte = bit >> 3;
    return ((course[byte] | (course[byte + 1] << 8))
            >> (bit & 7)) & 7;
}

static void set_terrain(int cx, int cy, int t, int only_rough)
{
    if (cx < 0 || cx >= FW || cy < 0 || cy >= FH)
        return;
    int bit, byte, shift;
    unsigned int v;
    if (only_rough && terrain_at_cell(cx, cy) != T_ROUGH)
        return;
    bit = (cy * FW + cx) * 3;
    byte = bit >> 3;
    shift = bit & 7;
    v = course[byte] | (course[byte + 1] << 8);
    v = (v & ~(7U << shift)) | ((unsigned int)t << shift);
    course[byte] = (unsigned char)v;
    course[byte + 1] = (unsigned char)(v >> 8);
}

static void ellipse(int cx, int cy, int rx, int ry, int t,
                    int only_rough)
{
    int x, y;
    for (y = cy - ry; y <= cy + ry; y++)
        for (x = cx - rx; x <= cx + rx; x++) {
            int dx = x - cx;
            int dy = y - cy;
            if (dx * dx * ry * ry + dy * dy * rx * rx
                <= rx * rx * ry * ry)
                set_terrain(x, y, t, only_rough);
        }
}

/* ---------------- desenho do campo --------------------------- */

/* Celula de 4x4 pixels = 1 byte de VRAM por linha (CG6 e
 * RG6); escrita direta, sem rect, para o campo inteiro
 * desenhar rapido. Padroes por terreno, 4 linhas. */
#ifndef SG6
#ifdef MONO
static const unsigned char cell_pat[7][4] = {
    {0xFF,0xFF,0xFF,0xFF},  /* mato: ponto somado abaixo */
    {0xFF,0xFF,0xFF,0xFF},  /* pista */
    {0x3F,0xFF,0xFF,0xFC},  /* green */
    {0x0F,0x0F,0xF0,0xF0},  /* areia */
    {0xFF,0x00,0xFF,0x00},  /* agua */
    {0xC3,0x00,0x00,0xC3},  /* arvore */
    {0x00,0x3C,0x3C,0x00}   /* saida */
};
#else
static const unsigned char cell_pat[7][4] = {
    {0x00,0x00,0x00,0x00},  /* mato: xadrez somado abaixo */
    {0x00,0x00,0x00,0x00},  /* pista verde */
    {0x55,0x55,0x55,0x55},  /* green amarelo */
    {0x5F,0x5F,0xF5,0xF5},  /* areia vermelho/amarelo */
    {0xAA,0x00,0xAA,0xAA},  /* agua azul */
    {0x00,0x3C,0x3C,0x00},  /* arvore */
    {0x55,0x41,0x41,0x55}   /* saida */
};
#endif
#endif

static void draw_cell(int cx, int cy)
{
    int t = terrain_at_cell(cx, cy);
    if (t < 0)
        return;
#ifdef SG6
    {
        /* 2 elementos lado a lado; cor nos bits 7-6 da
         * celula de caractere (compartilhada com as linhas
         * vizinhas, como manda o A/S global) */
        static const unsigned char mask[3] = {0x30, 0x0C, 0x03};
        static const unsigned char col[7] = {0,1,3,3,2,0,1};
        unsigned char *addr = (unsigned char *)0x8000
            + ((11 + cy) / 3) * 32 + (2 + cx * 2) / 2;
        unsigned char m = mask[(11 + cy) % 3];
        unsigned char v = (unsigned char)(*addr & ~m);
        if (t == T_TREE)
            v |= (unsigned char)(m & 0x2A);   /* 1 elemento */
        else if (t == T_SAND)
            v |= (unsigned char)(m & 0x2A);
        else
            v |= m;
        *addr = (unsigned char)((v & 0x3F) | (col[t] << 6));
        if (cx == pin_x && cy == pin_y)
            *addr = (unsigned char)((*addr & ~m & 0x3F)
                                    | (m & 0x15) | (3 << 6));
    }
#else
    {
        unsigned char *addr = (unsigned char *)0x8000
            + (44 + cy * 4) * 32 + 1 + cx;
        int r;
        for (r = 0; r < 4; r++) {
            unsigned char v = cell_pat[t][r];
            if (t == T_ROUGH) {
#ifdef MONO
                if (((cx + cy) & 1) && r == 1)
                    v = 0xF3;
                if (!((cx + cy) & 1) && r == 2)
                    v = 0xCF;
#else
                if ((cx + cy) & 1) {
                    if (r < 2) v = 0xA0;
                } else {
                    if (r >= 2) v = 0x0A;
                }
#endif
            }
            addr[r * 32] = v;
        }
        if (cx == pin_x && cy == pin_y) {
#ifdef MONO
            addr[0] = 0x03;
            addr[32] = (unsigned char)(addr[32] & 0xCF);
            addr[64] = (unsigned char)(addr[64] & 0xCF);
            addr[96] = (unsigned char)((addr[96] & 0xCF) | 0x30);
#else
            addr[0] = (unsigned char)((addr[0] & 0xC0) | 0x3F);
            addr[32] = (unsigned char)((addr[32] & 0xCF) | 0x30);
            addr[64] = (unsigned char)((addr[64] & 0xCF) | 0x30);
            addr[96] = (unsigned char)((addr[96] & 0xCF) | 0x20);
#endif
        }
    }
#endif
}

static void draw_ball(int p)
{
    int cx = clampi(ball_x[p] >> 4, 0, FW - 1);
    int cy = clampi(ball_y[p] >> 4, 0, FH - 1);
#ifdef SG6
    rect_el(2 + cx * 2, 11 + cy, 2, 1, p == 0 ? 3 : 1);
#else
    {
        int x = 4 + cx * 4;
        int y = 44 + cy * 4;
#ifdef MONO
        if (p == 0) {
            rect(x + 1, y + 1, 2, 2, 0);
        } else {
            rect(x, y, 4, 4, 0);
            rect(x + 1, y + 1, 2, 2, 1);
        }
#else
        rect(x + 1, y + 1, 2, 2, p == 0 ? 3 : 1);
        if (p == 1)
            plot(x + 1, y + 1, 2);
#endif
    }
#endif
    drawn_cx[p] = cx;
    drawn_cy[p] = cy;
}

static void erase_balls(void)
{
    int p;
    for (p = 0; p < players; p++)
        if (!done[p] || p == current)
            draw_cell(drawn_cx[p], drawn_cy[p]);
}

static void draw_balls(void)
{
    int p;
    for (p = 0; p < players; p++)
        if (!done[p])
            draw_ball(p);
}

static void erase_arrow(void)
{
    int i;
    if (!arrow_on)
        return;
    for (i = 0; i < 3; i++)
        draw_cell(arrow_cx[i], arrow_cy[i]);
    arrow_on = 0;
    draw_balls();
}

static void draw_arrow(void)
{
    int i;
    erase_arrow();
    if (phase == 2 || done[current])
        return;
    for (i = 0; i < 3; i++) {
        int d = (i + 1) * 32;           /* 2,4,6 celulas x16 */
        int cx = (ball_x[current]
                  + sin_deg(dir_deg()) * d / 127) >> 4;
        int cy = (ball_y[current]
                  - cos_deg(dir_deg()) * d / 127) >> 4;
        arrow_cx[i] = clampi(cx, 0, FW - 1);
        arrow_cy[i] = clampi(cy, 0, FH - 1);
#ifdef SG6
        rect_el(2 + arrow_cx[i] * 2, 11 + arrow_cy[i], 1, 1, 3);
#else
        plot(4 + arrow_cx[i] * 4 + 1, 44 + arrow_cy[i] * 4 + 1,
             C_CURSOR);
        plot(4 + arrow_cx[i] * 4 + 2, 44 + arrow_cy[i] * 4 + 2,
             C_CURSOR);
#endif
    }
    arrow_on = 1;
    draw_balls();
}

static void draw_course_all(void)
{
    int x, y;
    busy = 1;
    clear_screen();
#ifdef SG6
    for (y = 0; y < FH; y++)
        for (x = 0; x < FW; x++)
            if (terrain_at_cell(x, y) == T_ROUGH
                || terrain_at_cell(x, y) == T_TREE)
                draw_cell(x, y);
    for (y = 0; y < FH; y++)
        for (x = 0; x < FW; x++)
            if (terrain_at_cell(x, y) != T_ROUGH
                && terrain_at_cell(x, y) != T_TREE)
                draw_cell(x, y);
#else
    for (y = 0; y < FH; y++)
        for (x = 0; x < FW; x++)
            draw_cell(x, y);
#endif
    arrow_on = 0;
    draw_balls();
    draw_arrow();
    hud_dirty = 1;
    busy = 0;
}

/* ---------------- HUD ---------------------------------------- */

static char hud_buf[30];

static void buf_reset(void)
{
    hud_buf[0] = 0;
}

static void buf_str(const char *s)
{
    int n = slen(hud_buf);
    int i;
    for (i = 0; s[i] && n < 28; i++)
        hud_buf[n++] = s[i];
    hud_buf[n] = 0;
}

static void buf_int(int v)
{
    char tmp[8];
    int n = 0;
    if (v < 0) {
        buf_str("-");
        v = -v;
    }
    if (v == 0)
        tmp[n++] = '0';
    while (v > 0) {
        tmp[n++] = (char)('0' + v % 10);
        v /= 10;
    }
    while (n > 0) {
        char one[2];
        one[0] = tmp[--n];
        one[1] = 0;
        buf_str(one);
    }
}

static const char *terrain_name(int t)
{
    if (t == T_FAIR) return "PISTA";
    if (t == T_GREEN) return "GREEN";
    if (t == T_SAND) return "AREIA";
    if (t == T_WATER) return "AGUA";
    if (t == T_TREE) return "ARVORE";
    if (t == T_TEE) return "SAIDA";
    return "MATO";
}

static void hud_line(int row)
{
#ifdef SG6
    rect_el(0, row * 6, 64, 5, 4);
    draw_text_xy(2, row * 6, hud_buf, C_TXT, 1);
#else
    rect(0, row * 10, 128, 9, C_BG);
    draw_text_xy(4, 2 + row * 10, hud_buf, C_TXT, 1);
#endif
}

static void compute_shot_max(void)
{
    int base = hole_len + hole_len * 15 / 100;
    terrain_ball = terrain_at_cell(ball_x[current] >> 4,
                                   ball_y[current] >> 4);
    if (terrain_ball == T_GREEN)
        shot_max = 10 * 16;
    else if (terrain_ball == T_ROUGH)
        shot_max = base * 3 / 5;
    else if (terrain_ball == T_SAND)
        shot_max = base * 2 / 5;
    else if (terrain_ball == T_TREE)
        shot_max = base / 2;
    else if (terrain_ball == T_WATER)
        shot_max = base * 2 / 5;
    else
        shot_max = base;
}

static void draw_hud(void)
{
    compute_shot_max();
    buf_reset();
    buf_str("B");
    buf_int(hole);
    buf_str(" PAR");
    buf_int(par);
#ifdef SG6
    buf_str(" ");
    buf_int(yards);
    buf_str("J");
#else
    buf_str(" ");
    buf_int(yards);
    buf_str("J ");
    buf_str(terrain_name(terrain_ball));
    buf_str(" TOT");
    buf_int(total[current]);
#endif
    hud_line(0);
    buf_reset();
    buf_str("J");
    buf_int(current + 1);
    buf_str("(");
    buf_int(strokes[current]);
    buf_str(") ");
    if (phase == 2) {
        buf_str("BOLA...");
    } else if (phase == 0) {
        buf_str("DIR ");
        if (entry_started) {
            buf_int(entry_int);
            if (entry_dot) {
                buf_str(".");
                if (entry_frac >= 0)
                    buf_int(entry_frac);
                if (entry_frac2 >= 0)
                    buf_int(entry_frac2);
            }
        } else {
            buf_int(dir_hund / 100);
            buf_str(".");
            if (dir_hund % 100 < 10)
                buf_str("0");
            buf_int(dir_hund % 100);
        }
    } else {
        buf_str("FORCA ");
        buf_int(power);
    }
    hud_line(1);
#ifndef SG6
    /* barra de forca no vao entre HUD e campo */
    rect(4, 24, 120, 8, C_BG);
    rect(4, 24, 120, 1, C_TXT);
    rect(4, 31, 120, 1, C_TXT);
    if (phase == 1)
        rect(5, 26, power * 118 / 100, 4, C_CURSOR);
#endif
    hud_dirty = 0;
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 = (unsigned char)total[0];
    *(volatile unsigned char *)0x0124 = (unsigned char)total[1];
}

/* ---------------- campo e partida ---------------------------- */

static void gen_hole(void)
{
    int x, y, i;
    int mid_x;
    rng_state = base_seed ^ (unsigned int)(hole * 7919 + 12345);
    if (rng_state == 0)
        rng_state = 999;
    for (i = 0; i < (int)sizeof(course); i++)
        course[i] = T_ROUGH;
    par = par_tab[hole - 1];
    if (par == 3) {
        yards = 150 + (int)(rnd() % 41);
        pin_y = 11;
        tee_y = 32;
    } else if (par == 5) {
        yards = 480 + (int)(rnd() % 61);
        pin_y = 2;
        tee_y = 34;
    } else {
        yards = 320 + (int)(rnd() % 101);
        pin_y = 5;
        tee_y = 33;
    }
    tee_x = 7 + (int)(rnd() % 16);
    pin_x = 6 + (int)(rnd() % 18);
    mid_x = clampi((tee_x + pin_x) / 2
                   + (int)(rnd() % 11) - 5, 4, FW - 5);
    /* fairway: caminho da saida ao green com uma curva */
    for (y = pin_y; y <= tee_y; y++) {
        int cx;
        if (y > (pin_y + tee_y) / 2)
            cx = mid_x + (tee_x - mid_x)
                 * (y - (pin_y + tee_y) / 2)
                 / (tee_y - (pin_y + tee_y) / 2);
        else
            cx = pin_x + (mid_x - pin_x)
                 * (y - pin_y)
                 / ((pin_y + tee_y) / 2 - pin_y);
        for (x = cx - 2; x <= cx + 2; x++)
            set_terrain(x, y, T_FAIR, 0);
    }
    ellipse(pin_x, pin_y, 4, 3, T_GREEN, 0);
    ellipse(tee_x, tee_y, 2, 1, T_TEE, 0);
    /* agua: lago ao lado da pista */
    {
        int side = (rnd() & 1) ? 1 : -1;
        int wx = clampi(mid_x + side * (5 + (int)(rnd() % 4)),
                        3, FW - 4);
        int wy = 13 + (int)(rnd() % 11);
        ellipse(wx, wy, 3, 2, T_WATER, 1);
    }
    /* bunkers: perto do green e na curva */
    {
        int side = (rnd() & 1) ? 1 : -1;
        ellipse(clampi(pin_x + side * 5, 2, FW - 3), pin_y + 3,
                2, 2, T_SAND, 1);
        ellipse(clampi(mid_x - side * 4, 2, FW - 3),
                (pin_y + tee_y) / 2, 2, 1, T_SAND, 1);
    }
    /* arvores no mato */
    for (i = 0; i < 70; i++) {
        x = (int)(rnd() % FW);
        y = (int)(rnd() % FH);
        if (x >= pin_x - 1 && x <= pin_x + 1
            && y >= pin_y - 1 && y <= pin_y + 1)
            continue;
        if (x >= tee_x - 1 && x <= tee_x + 1
            && y >= tee_y - 1 && y <= tee_y + 1)
            continue;
        set_terrain(x, y, T_TREE, 1);
    }
    set_terrain(pin_x, pin_y, T_GREEN, 0);
    {
        long dx = (long)(pin_x - tee_x) * 16;
        long dy = (long)(pin_y - tee_y) * 16;
        hole_len = isqrt_long(dx * dx + dy * dy);
    }
}

static void setup_hole(void)
{
    gen_hole();
    total_par += par;
    ball_x[0] = (tee_x - 1) * 16 + 8;
    ball_y[0] = tee_y * 16 + 8;
    ball_x[1] = (tee_x + 1) * 16 + 8;
    ball_y[1] = tee_y * 16 + 8;
    strokes[0] = 0;
    strokes[1] = 0;
    done[0] = 0;
    done[1] = players < 2;
    current = 0;
    phase = 0;
    dir_hund = 0;
    power = 50;
    entry_started = 0;
    entry_dot = 0;
    entry_frac = -1;
    entry_frac2 = -1;
    last_event = 0;
    drawn_cx[0] = tee_x - 1;
    drawn_cy[0] = tee_y;
    drawn_cx[1] = tee_x + 1;
    drawn_cy[1] = tee_y;
    game_state = 1;
    busy = 1;
    draw_course_all();
    draw_hud();
    busy = 0;
    mirror_score();
}

static void start_round(int p, int h)
{
    players = p;
    holes_total = h;
    hole = 1;
    total[0] = 0;
    total[1] = 0;
    total_par = 0;
    winner = 0;
    base_seed = (unsigned int)(ticks * 2654435761U >> 16)
                ^ 0x5A3C;
    if (base_seed == 0)
        base_seed = 4242;
    setup_hole();
}

/* ---------------- tacada ------------------------------------- */

static void finish_hole_if_done(void)
{
    int p;
    for (p = 0; p < players; p++)
        if (!done[p])
            return;
    if (hole >= holes_total) {
        if (players < 2 || total[0] < total[1])
            winner = 1;
        else if (total[1] < total[0])
            winner = 2;
        else
            winner = 0;
        game_state = 5;
        sfx_start(5);
    } else {
        game_state = 4;
    }
}

static void draw_lines(const char *const *lines, int n)
{
    int i;
    clear_screen();
    for (i = 0; i < n; i++)
        if (lines[i])
            draw_line(i, lines[i], C_TXT);
}

static void draw_title(void)
{
    static const char *const lines[] = {
        "GOLF", "ZX81 1981", 0, "1 OU 2 JOGAD",
        "9 OU 18 BURACOS", 0, "1:1J 9  2:2J 9",
        "3:1J 18 4:2J 18", "H AJUDA", "FOGO: 1J 9"
    };
    draw_lines(lines, 10);
}

static void draw_help(void)
{
    static const char *const lines[] = {
        "AJUDA", 0, "DIR 0 A 12", "RELOGIO: 12 CIMA",
        "3 DIR 6 BAIXO", "9 ESQUERDA", "FORCA 0 A 100",
        "0 TREINO", "MATO E AREIA", "ENCURTAM A BOLA",
        "AGUA PENALIZA", "ENTER CONFIRMA", "O P Q A AJUSTA",
        "M VOLTA"
    };
    draw_lines(lines, 14);
}

static void draw_between(void)
{
    clear_screen();
    buf_reset(); buf_str("BURACO "); buf_int(hole);
    buf_str(" PAR "); buf_int(par);
    draw_line(0, hud_buf, C_TXT);
    buf_reset(); buf_str("J1 "); buf_int(strokes[0]);
    if (players > 1) {
        buf_str("  J2 "); buf_int(strokes[1]);
    }
    draw_line(2, hud_buf, C_TXT);
    buf_reset(); buf_str("TOTAL J1 "); buf_int(total[0]);
    draw_line(3, hud_buf, C_TXT);
    buf_reset();
    if (players > 1) {
        buf_str("TOTAL J2 "); buf_int(total[1]);
    } else {
        buf_str("PAR ATE AQUI "); buf_int(total_par);
    }
    draw_line(4, hud_buf, C_TXT);
    draw_line(6, "ENTER PROXIMO", C_TXT);
}

static void draw_final(void)
{
    clear_screen();
    draw_line(0, "FIM DE JOGO", C_TXT);
    buf_reset(); buf_str("J1 "); buf_int(total[0]);
    draw_line(2, hud_buf, C_TXT);
    buf_reset();
    if (players > 1) {
        buf_str("J2 "); buf_int(total[1]);
    } else {
        buf_str("PAR "); buf_int(total_par);
    }
    draw_line(3, hud_buf, C_TXT);
    buf_reset();
    if (players > 1) {
        buf_str("PAR "); buf_int(total_par);
    } else {
        buf_str("DIF "); buf_int(total[0] - total_par);
    }
    draw_line(4, hud_buf, C_TXT);
    buf_reset();
    if (winner == 0)
        buf_str("EMPATE");
    else {
        buf_str("VENCE J"); buf_int(winner);
    }
    draw_line(6, hud_buf, C_TXT);
    draw_line(8, "1-4 NOVO JOGO", C_TXT);
}

static void next_turn(void)
{
    int other = 1 - current;
    if (players > 1 && !done[other])
        current = other;
    phase = 0;
    entry_started = 0;
    entry_dot = 0;
    entry_frac = -1;
    entry_frac2 = -1;
    finish_hole_if_done();
    if (game_state == 4)
        draw_between();
    else if (game_state == 5)
        draw_final();
    else {
        draw_arrow();
        hud_dirty = 1;
    }
    mirror_score();
}

static void resolve_shot(void)
{
    int cx = ball_x[current] >> 4;
    int cy = ball_y[current] >> 4;
    int t = terrain_at_cell(cx, cy);
    long dx = (long)ball_x[current] - (pin_x * 16 + 8);
    long dy = (long)ball_y[current] - (pin_y * 16 + 8);
    erase_arrow();
    if (anim_stopped == 1) {            /* agua na rolagem */
        strokes[current]++;
        ball_x[current] = anim_prev_x;
        ball_y[current] = anim_prev_y;
        last_event = 1;
        sfx_start(2);
    } else if (anim_stopped == 2) {     /* fora do campo */
        strokes[current]++;
        ball_x[current] = anim_prev_x;
        ball_y[current] = anim_prev_y;
        last_event = 2;
        sfx_start(2);
    } else if (dx * dx + dy * dy <= 16L * 16L) {
        done[current] = 1;
        total[current] += strokes[current];
        last_event = 4;
        sfx_start(4);
    } else if (t == T_WATER) {
        strokes[current]++;
        ball_x[current] = anim_prev_x;
        ball_y[current] = anim_prev_y;
        last_event = 1;
        sfx_start(2);
    } else {
        if (anim_stopped == 3) {
            last_event = 3;
            sfx_start(3);
        } else {
            last_event = 0;
        }
        if (strokes[current] >= 12) {
            done[current] = 1;
            total[current] += strokes[current];
            last_event = 6;
        }
    }
    if (!done[current] && strokes[current] >= 12
        && last_event != 6) {
        done[current] = 1;
        total[current] += strokes[current];
        last_event = 6;
    }
    erase_balls();
    draw_balls();
    next_turn();
}

static void start_shot(void)
{
    int dist;
    if (power == 0) {                   /* swing de treino */
        last_event = 5;
        sfx_start(1);
        phase = 0;
        entry_started = 0;
        entry_dot = 0;
        entry_frac = -1;
    entry_frac2 = -1;
        hud_dirty = 1;
        draw_arrow();
        return;
    }
    compute_shot_max();
    strokes[current]++;
    dist = (int)((long)power * shot_max / 100);
    if (dist < 4)
        dist = 4;
    anim_prev_x = ball_x[current];
    anim_prev_y = ball_y[current];
    anim_x = (long)ball_x[current] * 16;
    anim_y = (long)ball_y[current] * 16;
    anim_total = dist / 4;              /* passos de 1/4 celula */
    if (anim_total < 1)
        anim_total = 1;
    anim_left = anim_total;
    anim_step_x = (long)sin_deg(dir_deg()) * dist * 16
                  / (127L * anim_total);
    anim_step_y = -(long)cos_deg(dir_deg()) * dist * 16
                  / (127L * anim_total);
    anim_stopped = 0;
    phase = 2;
    erase_arrow();
    sfx_start(1);
    hud_dirty = 1;
}

static void anim_frame(void)
{
    int k;
    for (k = 0; k < 3 && anim_left > 0; k++) {
        long nx = anim_x + anim_step_x;
        long ny = anim_y + anim_step_y;
        int cx = (int)(nx >> 8);
        int cy = (int)(ny >> 8);
        int travelled = anim_total - anim_left + 1;
        int rolling = travelled * 10 >= anim_total * 7;
        int t;
        anim_left--;
        if (cx < 0 || cx >= FW || cy < 0 || cy >= FH) {
            anim_stopped = 2;
            anim_left = 0;
            break;
        }
        t = terrain_at_cell(cx, cy);
        if (rolling && t == T_WATER) {
            anim_x = nx;
            anim_y = ny;
            anim_stopped = 1;
            anim_left = 0;
            break;
        }
        if (rolling && t == T_TREE) {
            anim_stopped = 3;
            anim_left = 0;
            break;
        }
        anim_x = nx;
        anim_y = ny;
        /* passou por cima do buraco ja devagar: cai */
        if (rolling && anim_left <= 8) {
            long dx = (anim_x >> 4) - (pin_x * 16 + 8);
            long dy = (anim_y >> 4) - (pin_y * 16 + 8);
            if (dx * dx + dy * dy <= 12L * 12L) {
                ball_x[current] = pin_x * 16 + 8;
                ball_y[current] = pin_y * 16 + 8;
                anim_left = 0;
                erase_balls();
                draw_balls();
                resolve_shot();
                return;
            }
        }
    }
    ball_x[current] = (int)(anim_x >> 4);
    ball_y[current] = (int)(anim_y >> 4);
    erase_balls();
    draw_balls();
    if (anim_left <= 0)
        resolve_shot();
}

/* ---------------- entrada da tacada -------------------------- */

static void confirm_phase(void)
{
    if (phase == 0) {
        if (entry_started) {
            int d = entry_int * 100
                    + (entry_frac > 0 ? entry_frac * 10 : 0)
                    + (entry_frac2 > 0 ? entry_frac2 : 0);
            if (d > 1200) {
                sfx_start(3);
                return;
            }
            dir_hund = d % 1200;
        }
        phase = 1;
        entry_started = 0;
        entry_dot = 0;
        entry_frac = -1;
    entry_frac2 = -1;
        draw_arrow();
        hud_dirty = 1;
    } else if (phase == 1) {
        start_shot();
    }
}

static void handle_key(int ch)
{
    if (phase == 2)
        return;
    if (control_joystick_mode
        && ((ch >= '0' && ch <= '9') || ch == '.'))
        return;                 /* joystick: ajuste + fogo */
    if (ch == 'H') {
        game_state = 3;
        draw_help();
        return;
    }
    if (ch == 'T') {
        game_state = 0;
        draw_title();
        return;
    }
    if (ch == '[' || ch == '\\') {      /* ENTER / espaco */
        confirm_phase();
        return;
    }
    if (ch == ']') {                    /* DEL: limpa a entrada */
        entry_started = 0;
        entry_dot = 0;
        entry_frac = -1;
    entry_frac2 = -1;
        hud_dirty = 1;
        return;
    }
    if (phase == 0) {
        if (ch >= '0' && ch <= '9') {
            int d = ch - '0';
            if (entry_dot) {
                if (entry_frac < 0)
                    entry_frac = d;
                else if (entry_frac2 < 0)
                    entry_frac2 = d;
            } else if (!entry_started) {
                entry_started = 1;
                entry_int = d;
            } else if (entry_int < 10) {
                int v = entry_int * 10 + d;
                if (v <= 12)
                    entry_int = v;
            }
            hud_dirty = 1;
        } else if (ch == '.' && entry_started && !entry_dot) {
            entry_dot = 1;
            hud_dirty = 1;
        }
    } else if (phase == 1) {
        if (ch >= '0' && ch <= '9') {
            int d = ch - '0';
            if (!entry_started) {
                entry_started = 1;
                power = d;
            } else if (power * 10 + d <= 100) {
                power = power * 10 + d;
            }
            hud_dirty = 1;
        }
    }
}

static void adjust_input(int input)
{
    if (phase == 2)
        return;
    if (repeat_timer > 0) {
        repeat_timer--;
        if (!(input & (MOVE_UP | MOVE_DOWN
                       | MOVE_LEFT | MOVE_RIGHT)))
            repeat_timer = 0;
        else
            return;
    }
    if (!(input & (MOVE_UP | MOVE_DOWN
                   | MOVE_LEFT | MOVE_RIGHT)))
        return;
    repeat_timer = 5;
    entry_started = 0;
    entry_dot = 0;
    entry_frac = -1;
    entry_frac2 = -1;
    if (phase == 0) {
        if (input & MOVE_LEFT)
            dir_hund = (dir_hund + 1190) % 1200;
        if (input & MOVE_RIGHT)
            dir_hund = (dir_hund + 10) % 1200;
        if (input & MOVE_UP)
            dir_hund = (dir_hund + 1100) % 1200;
        if (input & MOVE_DOWN)
            dir_hund = (dir_hund + 100) % 1200;
        draw_arrow();
    } else {
        if (input & MOVE_LEFT)
            power = clampi(power - 1, 0, 100);
        if (input & MOVE_RIGHT)
            power = clampi(power + 1, 0, 100);
        if (input & MOVE_UP)
            power = clampi(power + 5, 0, 100);
        if (input & MOVE_DOWN)
            power = clampi(power - 5, 0, 100);
    }
    hud_dirty = 1;
}

/* ---------------- modo de jogo e partida --------------------- */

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
    game_state = 0;
    players = 1;
    holes_total = 9;
    hole = 1;
    current = 0;
    phase = 0;
    control_joystick_mode = 0;
    prev_input = 0;
    repeat_timer = 0;
    hud_dirty = 0;
    arrow_on = 0;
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
        int input, fire_edge, fire_any;
        static int prev_fire_any;
        poll_input();
        input = read_input();
        fire_any = input_fire_joy || (input & MOVE_FIRE);
        fire_edge = fire_any && !prev_fire_any;
        prev_fire_any = fire_any;
        if (game_state == 0 || game_state == 5) {
            if (ev_char == 'H' && game_state == 0) {
                game_state = 2;
                draw_help();
            } else if (ev_char >= '1' && ev_char <= '4') {
                control_joystick_mode = 0;
                if (ev_char == '1') start_round(1, 9);
                if (ev_char == '2') start_round(2, 9);
                if (ev_char == '3') start_round(1, 18);
                if (ev_char == '4') start_round(2, 18);
            } else if (ev_char == '0' && game_state == 5) {
                game_state = 0;
                draw_title();
            } else if (fire_edge && input_fire_joy
                       && game_state == 0) {
                control_joystick_mode = 1;
                start_round(1, 9);
            }
        } else if (game_state == 2) {
            if (fire_edge || ev_char == 'M' || ev_char == '0') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 3) {
            if (fire_edge || ev_char == 'M') {
                game_state = 1;
                draw_course_all();
                draw_hud();
            }
        } else if (game_state == 4) {
            if (fire_edge || ev_char == '[' || ev_char == '\\') {
                hole++;
                setup_hole();
            }
        } else if (game_state == 1) {
            if (phase == 2) {
                anim_frame();
            } else {
                if (ev_char)
                    handle_key(ev_char);
                if (game_state == 1 && phase != 2) {
                    adjust_input(input);
                    if (fire_edge && control_joystick_mode)
                        confirm_phase();
                }
            }
            if (game_state == 1 && phase != 2)
                compute_shot_max();
            if (game_state == 1 && hud_dirty)
                draw_hud();
            sfx_tick();
        }
        mirror_score();
        prev_input = input;
        frame_wait();
    }
    return 0;
}
