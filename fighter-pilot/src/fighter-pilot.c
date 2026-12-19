/*
 * FIGHTER PILOT MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Classico confirmado: Fighter Pilot (Digital Integration,
 * Sinclair ZX81 16K, 1982), primeiro programa da casa, de
 * David Marshall. Nas descricoes publicas (Sinclair User,
 * nov/1982): simulacao de voo so por instrumentos, sem
 * graficos - uma serie de caixas com leituras (rumo,
 * velocidade, altura, potencia); duas opcoes no inicio,
 * decolar, voar em volta e pousar na base, ou tentar
 * pousar na pista. Voo cego, so pelos instrumentos. A
 * versao famosa com graficos, combate e quatro bases e a
 * do ZX Spectrum (1983) e NAO e a convertida aqui.
 * Implementacao original a partir dessas descricoes:
 * nenhuma ROM foi baixada e nenhum codigo, desenho ou som
 * do original foi copiado; painel, valores, fisica
 * simplificada e sons foram criados para o MC-1000.
 * Adaptacoes declaradas: a CG6 ganha uma faixa de
 * horizonte colorida (a fiel RG6 mantem o painel de
 * caixas em preto sobre branco, como no ZX81); no
 * circuito ha um farol para contornar antes do pouso;
 * pontos e patente sao desta conversao.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 * Sequencia 14 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-13: modo de jogo (gaming/TLOAD, pagina
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz direto pelo
 * AY-3-8910 com reg7 reescrito, desenho incremental. Tres
 * versoes: CG6 colorida ($80=$98), fiel RG6/HGR (-DMONO,
 * $80=$9E) e blocos SG6 (-DSG6, $80=$60; A/S global, sem
 * misturar texto com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000. Sem soma de
 * comparacoes booleanas (sccz80 miscompila esse padrao).
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

/* bits de comando */
#define CT_THR_UP 1
#define CT_THR_DN 2
#define CT_BANK_L 4
#define CT_BANK_R 8
#define CT_PITCH_U 16
#define CT_PITCH_D 32
#define CT_FIRE   64

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_SKY     2
#define C_GND     0
#define C_WARN    3
#define C_FRAME   1
#define C_OK      0
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_SKY     1
#define C_GND     0
#define C_WARN    0
#define C_FRAME   0
#define C_OK      0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_SKY     2
#define C_GND     0
#define C_WARN    3
#define C_FRAME   1
#define C_OK      0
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

static const unsigned char font[53][5] = {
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
    {3,6,2,3,6}, {5,2,7,2,5}, {0,2,7,2,0}, {0,0,0,0,2},
    {0,0,0,2,4}, {7,1,3,0,2}, {1,1,2,4,4}, {5,1,2,4,5},
    {1,2,2,2,1}, {4,2,2,2,4}, {4,2,1,2,4}, {1,2,4,2,1},
    {0,7,0,7,0},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:$*+.,?/%()><=";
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
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col)) {
#ifdef SG6
                    sg_plot_el(x + col, y + r, c);
#else
                    rect(x + col * scale, y + r * scale,
                         scale, scale, c);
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
    ay_write(7, AY_MIXER);
    ay_tone(0, 0, 0);
    ay_tone(1, 0, 0);
    ay_tone(2, 0, 0);
    ay_noise(16, 0);
    sfx_timer = 0;
}

/* 1 tiro 2 explosao 3 impacto 4 missao 5 fim */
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

/* ---------------- controles -----------------------------------
 * Teclado: Q/A potencia, O/P banco, I/K nariz sobe/desce,
 * G trem de pouso, F flaps, M/espaco freio. Joystick 1:
 * esquerda/direita banco, para tras (baixo) nariz sobe,
 * para frente (cima) nariz desce, como manche; toque no
 * fogo avanca a potencia em degraus de 25% (100 volta a
 * 0); segurar o fogo no solo freia;
 * G/F continuam no teclado. Quem comeca escolhe o modo:
 * 1/2/M/espaco = teclado, fogo = joystick (a tecla 9
 * divide a linha do fogo). Matriz: Q=FD/04 A=FD/01
 * I=FD/02 O=7F/02 P=FE/04 K=F7/02 M=DF/02 espaco=EF/08. */
static int read_controls(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        if (y1 & 0x02) input |= CT_PITCH_D;  /* manche frente */
        if (y1 & 0x04) input |= CT_PITCH_U;  /* manche tras   */
        if (y1 & 0x08) input |= CT_BANK_L;
        if (y1 & 0x10) input |= CT_BANK_R;
        if (input_fire_joy) input |= CT_FIRE;
        return input;
    }
    if (y1 & 0x04) input |= CT_THR_UP;       /* Q */
    if (y1 & 0x01) input |= CT_THR_DN;       /* A */
    if (y1 & 0x02) input |= CT_PITCH_U;      /* I */
    if (scan_line(0xF7) & 0x02) input |= CT_PITCH_D;  /* K */
    if (scan_line(0x7F) & 0x02) input |= CT_BANK_L;   /* O */
    if (scan_line(0xFE) & 0x04) input |= CT_BANK_R;   /* P */
    if (scan_line(0xDF) & 0x02) {                     /* M */
        input |= CT_FIRE;
        input_fire_key = 1;
    }
    if (scan_line(0xEF) & 0x08) {                     /* espaco */
        input |= CT_FIRE;
        input_fire_key = 1;
    }
    return input;
}

/* ---------------- o jogo ----------------------------------------
 * Painel de instrumentos em caixas, como no ZX81: RUMO,
 * VEL (nos), ALT (pes), V/S (pes/min), POT (%), DIST ao
 * alvo (m), LAT (desvio lateral da pista, m) e COMB (%).
 * Modo 1 CIRCUITO: decolar rumo 000, subir a 1700 pes,
 * contornar o farol (DIST cai) e voltar para pousar.
 * Modo 2 POUSO: comeca na aproximacao, trem baixo.
 * Pista: eixo norte-sul, x=0, de y=-1000 a y=1000.
 * Toque valido: trem baixo, |LAT|<=45, dentro da pista,
 * rumo a 25 graus do 000, descida ate 950 pes/min,
 * velocidade 95-185 nos, banco ate 12 graus. Depois do
 * toque, frear ate parar. Valores desta conversao:
 * decolagem 100, farol 200, toque 100-550 conforme a
 * suavidade e o centro, sobra de combustivel x2. Nivel
 * seguinte: farol mais longe e vento lateral. */
#define RWY_X 45
#define RWY_Y0 (-1000)
#define RWY_Y1 1000

/* estados: 0 titulo 1 voo 2 ajuda 3 fim */
int game_state;
int mode, phase, score, hi_score, level;
int heading, speed, altitude, thrust, pitch, bank, vspeed;
int pos_x, pos_y, dist_base, dist_target, lateral;
int gear, flaps, fuel, airborne, stall, brake_on;
int result, crash_reason, landing_pts, flight_time;
int rem_x_cm, rem_y_cm;

static int frame_no, prev_fire, msg_timer, wind;
static int beacon_x, beacon_y, alt_acc, turn_acc, fuel_acc;
static int last_vspeed, panel_timer, over_wait_release;
static unsigned int last_tick;
static const char *msg_text;

/* seno/cosseno x100 a cada 10 graus */
static const signed char sin100[36] = {
    0,17,34,50,64,77,87,94,98,100,98,94,87,77,64,50,34,17,
    0,-17,-34,-50,-64,-77,-87,-94,-98,-100,-98,-94,-87,-77,
    -64,-50,-34,-17
};
static const signed char cos100[36] = {
    100,98,94,87,77,64,50,34,17,0,-17,-34,-50,-64,-77,-87,
    -94,-98,-100,-98,-94,-87,-77,-64,-50,-34,-17,0,17,34,50,
    64,77,87,94,98
};

static int iabs(int v) { return v < 0 ? -v : v; }

static int approx_dist(int dx, int dy)
{
    int ax = iabs(dx), ay = iabs(dy);
    if (ax > ay) return ax + ay / 2;
    return ay + ax / 2;
}

static void mirror_score(void)
{
    int v = score / 10;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    v = hi_score / 10;
    if (v > 255) v = 255;
    *(volatile unsigned char *)0x0124 = (unsigned char)v;
}

/* ---------------- desenho -------------------------------------- */

#ifndef SG6
static void plot_px(int x, int y, unsigned char c)
{
    unsigned char *p = (unsigned char *)0x8000 + y * 32 + (x >> 2);
    unsigned char mask = (unsigned char)(3 << (6 - (x & 3) * 2));
    unsigned char pat;
#ifdef MONO
    pat = c ? 3 : 0;
#else
    pat = c & 3;
#endif
    *p = (unsigned char)((*p & ~mask) |
          (pat << (6 - (x & 3) * 2)));
}

static void draw_text_fast(int x, int y, const char *s,
                           unsigned char c)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col))
                    plot_px(x + col, y + r, c);
        x += 4;
    }
}
#endif

static void draw_text_logical(int x, int y, const char *s,
                              unsigned char c, int scale)
{
#ifdef SG6
    draw_text_xy(x >> 1, y >> 2, s, c, 1);
#else
    if (scale == 1)
        draw_text_fast(x, y, s, c);
    else {
        int r, col;
        const unsigned char *g;
        for (; *s; s++) {
            g = glyph_for(*s);
            for (r = 0; r < 5; r++)
                for (col = 0; col < 3; col++)
                    if (g[r] & (4 >> col)) {
                        plot_px(x + col * 2, y + r * 2, c);
                        plot_px(x + col * 2 + 1, y + r * 2, c);
                        plot_px(x + col * 2, y + r * 2 + 1, c);
                        plot_px(x + col * 2 + 1, y + r * 2 + 1, c);
                    }
            x += 8;
        }
    }
#endif
}

static void draw_horizon(void)
{
    int i, hy, gx, top, ahead, prox, cx, halfw, hdiff;
    /* ceu */
    rect(8, 26, 112, 48, C_SKY);
    /* nuvens derivando com o rumo */
    for (i = 0; i < 3; i++) {
        gx = 14 + ((i * 37 - heading / 4) % 100);
        if (gx < 10) gx += 100;
        rect(gx, 30 + (i % 3) * 5, 7, 2, C_TXT);
    }
    /* solo com inclinacao do banco e deslocamento do nariz */
    hy = 50 + pitch;
    if (hy < 34) hy = 34;
    if (hy > 68) hy = 68;
    for (i = 0; i < 7; i++) {
        gx = 8 + i * 16;
        top = hy - (bank * (gx - 56)) / 90;
        if (top < 27) top = 27;
        if (top < 74)
            rect(gx, top, 16, 74 - top, C_GND);
    }
    /* pista a frente quando alinhado com o eixo */
    hdiff = heading;
    if (hdiff > 180) hdiff -= 360;
    ahead = RWY_Y1 - pos_y;
    if (iabs(hdiff) < 60 && pos_y < RWY_Y1 && ahead > 0) {
        prox = (6500 - ahead) / 650;
        if (prox < 1) prox = 1;
        if (prox > 9) prox = 9;
        cx = 64 - pos_x / 18 - hdiff / 2;
        if (cx < 16) cx = 16;
        if (cx > 112) cx = 112;
        for (i = 0; i < 6; i++) {
            halfw = 2 + i * prox / 2;
            rect(cx - halfw, hy + 3 + i * 4, halfw * 2, 3, 1);
            if ((i & 1) == 0)
                rect(cx, hy + 3 + i * 4, 1, 3, C_WARN);
        }
    }
    /* simbolo do aviao no centro */
    rect(46, 49, 36, 2, C_WARN);
    rect(63, 43, 2, 14, C_WARN);
    rect(57, 55, 14, 2, C_WARN);
    /* moldura */
    rect(6, 24, 116, 2, C_FRAME);
    rect(6, 74, 116, 2, C_FRAME);
    rect(6, 24, 2, 52, C_FRAME);
    rect(120, 24, 2, 52, C_FRAME);
    if (msg_timer > 0 && msg_text) {
        int w = slen(msg_text) * 4 + 4;
        rect(64 - w / 2, 62, w, 9, C_BG);
        draw_text_logical(64 - w / 2 + 2, 64, msg_text,
                          C_TXT, 1);
    }
}

static const char *field_label[8] = {
    "RUMO", "VEL", "ALT", "V/S", "POT", "DIST", "LAT", "COMB"
};

static void field_value(int i, char *buf)
{
    char num[10];
    if (i == 0) {
        scopy(buf, heading < 10 ? "00" : heading < 100 ? "0" : "");
        num_to_str(num, heading); scat(buf, num);
    } else if (i == 1) num_to_str(buf, speed);
    else if (i == 2) num_to_str(buf, altitude);
    else if (i == 3) num_to_str(buf, vspeed);
    else if (i == 4) {
        num_to_str(buf, thrust); scat(buf, "%");
    } else if (i == 5) num_to_str(buf, dist_target);
    else if (i == 6) num_to_str(buf, lateral);
    else {
        num_to_str(buf, fuel); scat(buf, "%");
    }
}

static char val_cache[11][24];
static int val_cache_ok;

static int str_diff(const char *a, const char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *a != *b;
}

#ifdef SG6
static void draw_values(void)
{
    int i;
    char buf[16], num[10], line[40];
    const char *warn;
    scopy(line, "PT ");
    num_to_str(num, score); scat(line, num);
    scat(line, " NIV");
    num_to_str(num, level); scat(line, num);
    scat(line, phase == 0 ? " DECOLE" :
               phase == 1 ? " FAROL" :
               phase == 2 ? " POUSE" : " FREIE");
    warn = (stall && (frame_no & 16)) ? " STALL" :
           fuel <= 0 ? " SEMCOMB" :
           brake_on ? " FREIO" : "";
    scat(line, warn);
    if (!val_cache_ok || str_diff(line, val_cache[8])) {
        rect(0, 0, 128, 20, C_BG);
        draw_text_xy(0, 1, line, C_TXT, 1);
        scopy(val_cache[8], line);
    }
    for (i = 0; i < 4; i++) {
        scopy(line, field_label[i * 2]);
        field_value(i * 2, buf); scat(line, buf);
        scat(line, " ");
        scat(line, i == 1 ? "VS" : field_label[i * 2 + 1]);
        field_value(i * 2 + 1, buf); scat(line, buf);
        if (val_cache_ok && !str_diff(line, val_cache[i]))
            continue;
        rect(0, 76 + i * 24, 128, 20, C_BG);
        draw_text_xy(0, 19 + i * 6, line, C_TXT, 1);
        scopy(val_cache[i], line);
    }
    scopy(line, gear ? "TREM BAIXO" : "TREM CIMA ");
    scat(line, " FLAP");
    num_to_str(num, flaps); scat(line, num);
    if (wind)
        scat(line, " VENTO");
    if (!val_cache_ok || str_diff(line, val_cache[10])) {
        rect(0, 168, 128, 20, C_BG);
        draw_text_xy(0, 42, line, C_TXT, 1);
        scopy(val_cache[10], line);
    }
    val_cache_ok = 1;
}
#else
static void draw_values(void)
{
    int i, x, y;
    char buf[16], num[10], line[40];
    const char *warn;
    /* topo: pontos, nivel, fase (so redesenha se mudou) */
    scopy(line, "PT ");
    num_to_str(num, score); scat(line, num);
    scat(line, " NIV");
    num_to_str(num, level); scat(line, num);
    scat(line, phase == 0 ? " DECOLAGEM" :
               phase == 1 ? " FAROL" :
               phase == 2 ? " POUSE" : " FREIE");
    if (!val_cache_ok || str_diff(line, val_cache[8])) {
        rect(0, 0, 84, 10, C_BG);
        draw_text_logical(4, 2, line, C_TXT, 1);
        scopy(val_cache[8], line);
    }
    warn = (stall && (frame_no & 16)) ? "STALL" :
           fuel <= 0 ? "SEM COMB" :
           brake_on ? "FREIO" : "";
    if (!val_cache_ok || str_diff(warn, val_cache[9])) {
        rect(84, 0, 44, 10, C_BG);
        if (warn[0])
            draw_text_logical(86, 2, warn, C_WARN, 1);
        scopy(val_cache[9], warn);
    }
    /* valores das caixas */
    for (i = 0; i < 8; i++) {
        field_value(i, buf);
        if (val_cache_ok && !str_diff(buf, val_cache[i]))
            continue;
        x = (i & 1) ? 65 : 6;
        y = 80 + (i >> 1) * 22;
        rect(x + 3, y + 8, 53, 11, C_BG);
        draw_text_logical(x + 4, y + 8, buf,
                          (i == 7 && fuel < 20) ? C_WARN : C_TXT,
                          2);
        scopy(val_cache[i], buf);
    }
    /* linha de estado embaixo */
    scopy(line, gear ? "TREM BAIXO" : "TREM CIMA ");
    scat(line, " FLAP");
    num_to_str(num, flaps); scat(line, num);
    if (wind)
        scat(line, " VENTO");
    if (control_joystick_mode)
        scat(line, " JOY");
    if (!val_cache_ok || str_diff(line, val_cache[10])) {
        rect(0, 170, 128, 10, C_BG);
        draw_text_logical(4, 172, line, C_TXT, 1);
        scopy(val_cache[10], line);
    }
    val_cache_ok = 1;
}
#endif

static void draw_scene(void)
{
    int i, x, y;
    clear_screen();
    draw_horizon();
#ifdef SG6
    val_cache_ok = 0;
    draw_values();
    return;
#endif
    for (i = 0; i < 8; i++) {
        x = (i & 1) ? 65 : 6;
        y = 80 + (i >> 1) * 22;
        rect(x, y, 57, 2, C_FRAME);
        rect(x, y + 19, 57, 2, C_FRAME);
        rect(x, y, 2, 21, C_FRAME);
        rect(x + 55, y, 2, 21, C_FRAME);
        draw_text_logical(x + 4, y + 2, field_label[i],
                          C_TXT, 1);
    }
    val_cache_ok = 0;
    draw_values();
#ifndef SG6
    draw_text_logical(4, 183,
        control_joystick_mode ? "FOGO POTENCIA/FREIO G F" :
                                "Q/A POT I/K NARIZ G F",
        C_TXT, 1);
#endif
}

static void draw_plane_big(int cx, int cy)
{
    rect(cx - 34, cy, 68, 4, C_WARN);
    rect(cx - 3, cy - 16, 6, 34, C_WARN);
    rect(cx - 14, cy + 14, 28, 4, C_WARN);
    rect(cx - 34, cy - 6, 5, 8, C_TXT);
    rect(cx + 29, cy - 6, 5, 8, C_TXT);
    rect(cx - 2, cy - 22, 4, 7, C_TXT);
}

static void draw_title(void)
{
    clear_screen();
    draw_plane_big(64, 28);
    draw_line(3, "FIGHTER PILOT", C_TXT);
    draw_line(4, "ZX81 1982", C_TXT);
    draw_line(6, "VOO POR", C_TXT);
    draw_line(7, "INSTRUMENTOS", C_TXT);
    draw_line(9, "1 CIRCUITO", C_TXT);
    draw_line(10, "2 POUSO H AJUDA", C_TXT);
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(2, "Q A POTENCIA", C_TXT);
    draw_line(3, "O P BANCO", C_TXT);
    draw_line(4, "I K NARIZ", C_TXT);
    draw_line(5, "G TREM F FLAP", C_TXT);
    draw_line(6, "M ESPACO FREIO", C_TXT);
    draw_line(7, "DECOLE SUBA", C_TXT);
    draw_line(8, "CONTORNE O FAROL", C_TXT);
    draw_line(9, "POUSE SUAVE", C_TXT);
    draw_line(10, "NA PISTA RUMO 0", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
}

static const char *crash_text(int r)
{
    if (r == 1) return "SEM TREM";
    if (r == 2) return "FORA DA PISTA";
    if (r == 3) return "RUMO ERRADO";
    if (r == 4) return "DESCIDA FORTE";
    if (r == 5) return "VELOCIDADE";
    if (r == 6) return "BANCO ALTO";
    return "FIM DA PISTA";
}

static void draw_over(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_plane_big(64, 26);
    if (result)
        draw_line(4, "POUSO OK!", C_TXT);
    else {
        draw_line(4, "ACIDENTE", C_WARN);
        draw_line(5, crash_text(crash_reason), C_TXT);
    }
    scopy(buf, "PONTOS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(7, buf, C_TXT);
    scopy(buf, "RECORDE ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(8, buf, C_TXT);
    draw_line(9, score >= 800 ? "PATENTE ACE" :
                 score >= 500 ? "PATENTE PILOTO" :
                                "PATENTE CADETE", C_TXT);
    draw_line(11, "M OU FOGO VOLTA", C_TXT);
}

/* ---------------- partida --------------------------------------- */

static void show_msg(const char *s)
{
    msg_text = s;
    msg_timer = 90;
}

static void new_game(int m)
{
    mode = m;
    score = 0;
    result = 0;
    crash_reason = 0;
    landing_pts = 0;
    flight_time = 0;
    heading = 0;
    pitch = 0;
    bank = 0;
    vspeed = 0;
    last_vspeed = 0;
    gear = 1;
    flaps = 1;
    stall = 0;
    brake_on = 0;
    prev_fire = 1;
    alt_acc = 0;
    turn_acc = 0;
    fuel_acc = 0;
    msg_timer = 0;
    last_tick = ticks;
    panel_timer = 0;
    wind = (level - 1) * 7;             /* cm/quadro p/ leste */
    beacon_x = 2400 + level * 300;
    beacon_y = 2400 + level * 300;
    if (m == 1) {
        phase = 0;
        speed = 0;
        thrust = 0;
        altitude = 0;
        airborne = 0;
        fuel = 100;
        pos_x = 0;
        pos_y = -800;
    } else {
        phase = 2;
        speed = 165;
        thrust = 52;
        pitch = -4;
        altitude = 1250;
        airborne = 1;
        fuel = 80;
        pos_x = 0;
        pos_y = -5200;
    }
    rem_x_cm = 0;
    rem_y_cm = 0;
    lateral = pos_x;
    dist_base = approx_dist(pos_x, pos_y);
    dist_target = phase == 1 ?
        approx_dist(beacon_x - pos_x, beacon_y - pos_y) :
        dist_base;
    game_state = 1;
    val_cache_ok = 0;
    mirror_score();
    draw_scene();
}

static void finish(int ok, int reason)
{
    result = ok;
    crash_reason = reason;
    if (ok) {
        score += fuel * 2;
        if (level < 9) level++;
        sfx_start(4);
    } else {
        level = 1;
        sfx_start(2);
    }
    ay_tone(1, 0, 0);
    over_wait_release = 1;  /* freio segurado nao volta sozinho */
    if (score > hi_score) hi_score = score;
    mirror_score();
    game_state = 3;
    draw_over();
}

static void touchdown(void)
{
    int hdiff = heading;
    if (hdiff > 180) hdiff -= 360;
    altitude = 0;
    if (!gear) { finish(0, 1); return; }
    if (iabs(pos_x) > RWY_X || pos_y < RWY_Y0 ||
        pos_y > RWY_Y1) { finish(0, 2); return; }
    if (iabs(hdiff) > 25) { finish(0, 3); return; }
    if (last_vspeed < -950) { finish(0, 4); return; }
    if (speed > 185 || speed < 95) { finish(0, 5); return; }
    if (iabs(bank) > 12) { finish(0, 6); return; }
    airborne = 0;
    phase = 3;
    pitch = 0;
    bank = 0;
    vspeed = 0;
    landing_pts = 300 + (950 + last_vspeed) / 4
                - iabs(pos_x) * 2 - iabs(speed - 145);
    if (landing_pts < 100) landing_pts = 100;
    if (landing_pts > 550) landing_pts = 550;
    score += landing_pts;
    mirror_score();
    sfx_start(3);
    show_msg("TOQUE! FREIE");
    draw_scene();
}

static void update_step(int input)
{
    int target, diff, step, idx, stall_speed, fire_edge;
    frame_no++;
    flight_time++;
    sfx_tick();
    fire_edge = (input & CT_FIRE) && !prev_fire;
    prev_fire = (input & CT_FIRE) != 0;
    /* comandos */
    if (fuel <= 0)
        thrust = 0;
    else if (control_joystick_mode) {
        if (fire_edge) {
            thrust += 25;
            if (thrust > 100) thrust = 0;
            sfx_start(1);
        }
    } else {
        if (input & CT_THR_UP) thrust += 2;
        if (input & CT_THR_DN) thrust -= 2;
        if (thrust > 100) thrust = 100;
        if (thrust < 0) thrust = 0;
    }
    if (input & CT_BANK_L) bank--;
    else if (input & CT_BANK_R) bank++;
    else if ((frame_no & 1) == 0) {
        if (bank > 0) bank--;
        else if (bank < 0) bank++;
    }
    if (bank > 30) bank = 30;
    if (bank < -30) bank = -30;
    if (input & CT_PITCH_U) pitch++;
    else if (input & CT_PITCH_D) pitch--;
    /* nariz segura o trim ate o piloto mexer */
    if (pitch > 18) pitch = 18;
    if (pitch < -18) pitch = -18;
    brake_on = 0;
    if (!airborne && (input & CT_FIRE))
        brake_on = 1;                   /* segurar fogo freia */
    /* velocidade */
    target = thrust * 3 - flaps * 12 - (gear ? 8 : 0);
    if (airborne)
        target -= pitch * 4;
    else if (pitch > 0)
        target -= pitch * 3;
    if (target < 0) target = 0;
    diff = target - speed;
    step = diff / 24;
    if (step == 0 && diff != 0)
        step = diff > 0 ? 1 : -1;
    speed += step;
    if (brake_on && speed > 0) {
        speed -= 3;
        if (speed < 0) speed = 0;
    }
    if (speed > 320) speed = 320;
    if (speed < 0) speed = 0;
    /* rumo: banco vira no ar, leme no solo */
    if (airborne)
        turn_acc += bank;
    else if (speed > 20)
        turn_acc += bank * 2;
    while (turn_acc >= 60) { heading++; turn_acc -= 60; }
    while (turn_acc <= -60) { heading--; turn_acc += 60; }
    if (heading >= 360) heading -= 360;
    if (heading < 0) heading += 360;
    /* vertical */
    stall_speed = 118 - flaps * 9;
    stall = airborne && speed < stall_speed;
    if (airborne) {
        vspeed = pitch * speed;
        if (stall) vspeed -= 900;
        if (vspeed > 3000) vspeed = 3000;
        if (vspeed < -3000) vspeed = -3000;
        last_vspeed = vspeed;
        alt_acc += vspeed;
        while (alt_acc >= 1800) { altitude++; alt_acc -= 1800; }
        while (alt_acc <= -1800) { altitude--; alt_acc += 1800; }
        if (altitude > 12000) altitude = 12000;
    } else {
        vspeed = 0;
        if (speed > 128 && pitch >= 4) {
            altitude += (pitch - 3) / 3 + 1;
            if (altitude > 2) {
                airborne = 1;
                if (phase == 0) {
                    phase = 1;
                    score += 100;
                    mirror_score();
                    sfx_start(4);
                    show_msg("NO AR! FAROL");
                }
            }
        } else
            altitude = 0;
    }
    /* posicao: cm por quadro com resto, sem divisao longa */
    idx = ((heading + 5) / 10) % 36;
    rem_x_cm += sin100[idx] * speed / 59;
    rem_y_cm += cos100[idx] * speed / 59;
    if (airborne)
        rem_x_cm += wind;
    while (rem_x_cm >= 100) { pos_x++; rem_x_cm -= 100; }
    while (rem_x_cm <= -100) { pos_x--; rem_x_cm += 100; }
    while (rem_y_cm >= 100) { pos_y++; rem_y_cm -= 100; }
    while (rem_y_cm <= -100) { pos_y--; rem_y_cm += 100; }
    if (pos_x > 25000) pos_x = 25000;
    if (pos_x < -25000) pos_x = -25000;
    if (pos_y > 25000) pos_y = 25000;
    if (pos_y < -25000) pos_y = -25000;
    lateral = pos_x;
    dist_base = approx_dist(pos_x, pos_y);
    dist_target = phase == 1 ?
        approx_dist(beacon_x - pos_x, beacon_y - pos_y) :
        dist_base;
    /* combustivel e ronco do motor */
    fuel_acc += thrust;
    if (fuel_acc > 3000) {
        fuel_acc -= 3000;
        if (fuel > 0) fuel--;
    }
    if ((frame_no % 10) == 0) {
        if (thrust > 0)
            ay_tone(1, 420 - thrust * 3, 4);
        else
            ay_tone(1, 0, 0);
    }
    /* objetivos e fim */
    if (phase == 1 && altitude >= 1700 && dist_target < 800) {
        phase = 2;
        score += 200;
        mirror_score();
        sfx_start(4);
        show_msg("FAROL OK! POUSE");
    }
    if (airborne && altitude <= 0) {
        touchdown();
        if (game_state != 1) return;
    }
    if (!airborne && phase == 0 && pos_y > 1150 && speed > 60) {
        finish(0, 7);
        return;
    }
    if (phase == 3 && speed < 5) {
        finish(1, 0);
        return;
    }
    if (msg_timer > 0) msg_timer--;
}

/* Fisica a 30 Hz por subpassos medidos nos ticks, mesmo
 * se o desenho do painel levar mais que um quadro. */
static void update_game(void)
{
    int reps, r, elapsed;
    elapsed = (int)(ticks - last_tick);
    reps = elapsed / 12;
    if (reps < 1) reps = 1;
    if (reps > 24) reps = 24;
    last_tick += (unsigned int)(reps * 12);
    if (elapsed > 400)
        last_tick = ticks;
    for (r = 0; r < reps; r++) {
        if (game_state != 1)
            break;
        poll_input();
        if (ev_char == 'G' && airborne) {
            gear = !gear;
            sfx_start(1);
        } else if (ev_char == 'F') {
            flaps++;
            if (flaps > 2) flaps = 0;
            sfx_start(1);
        }
        update_step(read_controls());
    }
    if (game_state == 1) {
        draw_horizon();
        panel_timer++;
        if (panel_timer >= 2) {
            panel_timer = 0;
            draw_values();
        }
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
    hi_score = 0;
    score = 0;
    level = 1;
    mode = 1;
    phase = 0;
    game_state = 0;
    control_joystick_mode = 0;
    prev_fire = 0;
    frame_no = 0;
    panel_timer = 0;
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
        int input, fire_any, fire_edge;
        static int prev_any;
        if (game_state != 1) {
            poll_input();
            input = read_controls();
        } else
            input = 0;
        fire_any = input_fire_key || input_fire_joy;
        fire_edge = fire_any && !prev_any;
        prev_any = fire_any;
        if (game_state == 0) {
            if (ev_char == 'H') {
                game_state = 2;
                draw_help();
            } else if (ev_char == '1' || ev_char == 'M' ||
                       ev_char == '\\') {
                control_joystick_mode = 0;
                new_game(1);
            } else if (ev_char == '2') {
                control_joystick_mode = 0;
                new_game(2);
            } else if (fire_edge && input_fire_joy) {
                control_joystick_mode = 1;
                new_game(1);
            }
        } else if (game_state == 2) {
            if (fire_edge || ev_char == 'M') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 1) {
            update_game();
        } else if (game_state == 3) {
            if (over_wait_release) {
                if (!fire_any)
                    over_wait_release = 0;
            } else if (fire_edge || ev_char == 'M') {
                game_state = 0;
                draw_title();
            }
        }
        frame_wait();
    }
    return 0;
}
