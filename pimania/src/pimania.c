/*
 * PIMANIA MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Pimania
 * (Automata, Sinclair ZX81, 1982; depois Spectrum/BBC/
 * Dragon): aventura de humor em que o buscador atravessa
 * o Portao de Pi, anda pelo mundo do PiMan com direcoes
 * pelo relogio (1 a 12), visita 21 locais, carrega ate 5
 * objetos, atende aos humores do PiMan (fome, medo e
 * tedio) com presentes, passa pela Porta Verde e pelo
 * Portao Final atras do relogio de sol dourado.
 * Nenhuma ROM foi baixada e nenhum codigo, texto, desenho
 * ou som do original foi copiado: mapa, descricoes,
 * objetos, enigmas, desenhos e sons sao originais, em
 * portugues, feitos para o MC-1000. Adaptacoes declaradas
 * no README (teclas no lugar do parser de frases, codigo
 * final 3-1-4, pontos).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 15 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-14: modo de jogo (-subtype=gaming,
 * TLOAD, pagina reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz pelo
 * AY-3-8910 com reg7 reescrito. Tres versoes: CG6 colorida
 * (128x192, CSS=0, $80=$98), fiel RG6/HGR (-DMONO,
 * 256x192, preto sobre branco, $80=$9E) e blocos SG6
 * (-DSG6, 64x48, $80=$60; A/S global; EMU1000 nao
 * renderiza SG6). Limite 16 KB: BSS < $4000.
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

#if defined(SG6)
#define C_BG      4
#define C_TXT     1
#define C_PEG     1
#define C_BASE    0
#define C_MARK    3
#elif defined(MONO)
#define C_BG      1
#define C_TXT     0
#define C_PEG     0
#define C_BASE    0
#define C_MARK    0
#define BG_BYTE   0xFF
#else
#define C_BG      2
#define C_TXT     1
#define C_PEG     1
#define C_BASE    0
#define C_MARK    3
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

static const int sfx_notes[5][8] = {
    {192,2,128,2,0,0,0,0},              /* ok */
    {500,4,0,0,0,0,0,0},                /* erro */
    {384,2,256,2,170,4,0,0},            /* encontro */
    {256,5,192,5,128,5,96,12},          /* vitoria */
    {128,6,192,6,384,14,764,8}          /* morte */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i], 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 4) {
        ay_noise(12, 8);
        beep(764, 9, 6);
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
 * Aventura original inspirada nas regras publicas: portao de
 * Pi, 21 locais ligados por direcoes de relogio (12 norte,
 * 3 leste, 6 sul, 9 oeste, diagonais 11/2/8/5), ate 5 objetos
 * carregados, PiMan em tres pontos com fome, medo e tedio
 * (nessa ordem), Porta Verde apos os tres presentes e Portao
 * Final com o codigo 3-1-4 guardando o relogio de sol. */
#define NROOMS 21
#define NITEMS 11
/* estados: 0 titulo 1 portao 2 jogo 3 ajuda 4 codigo 5 vitoria */
int game_state;
int room, moves, score, hi_score, wins;
int carried, gifts, mood, door_open, won;
int pending_hour, sel_idx, gate_step, code_val, msg;
int visited_count, wrong_gifts, help_from;
int item_loc[NITEMS];
int inv[5];
static unsigned char visited[NROOMS];

static const signed char room_x[NROOMS] = {
    2,2,2,3,4, 1,0,0,0,1, 2,3,4,4,3, 5,5,5,6,6,7
};
static const signed char room_y[NROOMS] = {
    2,1,0,1,1, 1,1,2,3,3, 3,3,3,2,2, 3,2,1,1,0,0
};
static const char *room_name[NROOMS] = {
    "ARENA", "CAMPO ABERTO", "COLINA ALTA", "MARGEM DO RIO",
    "PONTE VELHA", "BOSQUE", "CLAREIRA", "LAGO CALMO",
    "GRUTA FRESCA", "MERCADINHO", "PRACA CENTRAL",
    "TORRE DO SINO", "JARDIM", "MOINHO", "OBSERVATORIO",
    "AREIA QUENTE", "OASIS", "PORTA VERDE", "CORREDOR",
    "CAMARA DO SOL", "PORTAO FINAL"
};
static const char *room_desc[NROOMS] = {
    "CEU ESTRELADO", "VENTO NA GRAMA", "VE-SE LONGE",
    "AGUA CORRENTE", "TABUAS RANGEM", "SOMBRA E PINHOS",
    "FLORES DO CAMPO", "ESPELHO DE AGUA", "ECO SUAVE",
    "BARRACAS COLOR", "FONTE NO MEIO", "SINO SILENCIOSO",
    "CHEIRO DE ROSAS", "PAS GIRANDO", "LENTE P/ O CEU",
    "SOL FORTE", "PALMEIRAS", "PORTA ENORME",
    "PASSOS ECOAM", "LUZ DOURADA", "RELOGIO DE SOL"
};
static const char *item_name[NITEMS] = {
    "PAO DE QUEIJO", "SOPA QUENTE", "BOLO DE MILHO",
    "LANTERNA", "COBERTOR", "URSO DE PANO",
    "IOIO", "RADIO", "PIPA",
    "CHAVE FALSA", "PEDRA BRILHANTE"
};
/* categoria: 0 fome 1 medo 2 tedio 3 isca */
static const unsigned char item_cat[NITEMS] = {
    0,0,0, 1,1,1, 2,2,2, 3,3
};
static const signed char item_home[NITEMS] = {
    0,6,15, 7,8,13, 11,2,12, 10,3
};
static const char *item_short[NITEMS] = {
    "PAO", "SOPA", "BOLO", "LANTERNA", "COBERTOR", "URSO",
    "IOIO", "RADIO", "PIPA", "CHAVE FALSA", "PEDRA"
};
static const char *mood_name[4] = {
    "COM FOME", "COM MEDO", "ENTEDIADO", "CONTENTE"
};
static const char *msg_text[12] = {
    "QUE HORAS VAI?", "SEM SAIDA AI", "PEGOU!",
    "MOCHILA CHEIA", "NADA AQUI", "ELE RECUSOU",
    "PRESENTE ACEITO", "PORTA TRANCADA", "SOLTOU",
    "PIMAN AUSENTE", "CODIGO ERRADO", "NOVO +10"
};

static void mirror_score(void)
{
    int v = score / 10;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    v = hi_score / 10;
    if (v > 255) v = 255;
    if (v < 0) v = 0;
    *(volatile unsigned char *)0x0124 = (unsigned char)v;
}

static int piman_here(void)
{
    if (gifts == 0 && room == 4) return 1;
    if (gifts == 1 && room == 9) return 1;
    if (gifts == 2 && room == 14) return 1;
    return 0;
}

static int item_here(void)
{
    int i;
    for (i = 0; i < NITEMS; i++)
        if (item_loc[i] == room)
            return i;
    return -1;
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

/* linha de texto pequena: CG/RG y=4+i*10; SG6 so cabem 8 */
static void text_line(int i, const char *s)
{
#ifdef SG6
    if (i > 7) return;
    draw_small_centered(i * 6, s);
#else
    draw_small_centered(4 + i * 10, s);
#endif
}

/* desenho original do PiMan: simbolo pi com olhos */
static void draw_piman(int cx, int cy, unsigned char c)
{
    rect(cx - 14, cy - 18, 28, 5, c);
    rect(cx - 11, cy - 13, 5, 26, c);
    rect(cx + 6, cy - 13, 5, 26, c);
    rect(cx - 9, cy - 9, 2, 2, C_BG);
    rect(cx + 8, cy - 9, 2, 2, C_BG);
    rect(cx - 16, cy + 13, 9, 3, c);
    rect(cx + 7, cy + 13, 9, 3, c);
}

static void draw_status(void);
static void draw_scene(void)
{
    int i, it;
    clear_screen();
    text_line(0, room_name[room]);
    text_line(1, room_desc[room]);
    /* cenario: ceu, chao, decoracao por local */
#ifdef SG6
    rect(0, 188, 128, 4, C_BASE);
    if (piman_here()) {
        rect(52, 168, 24, 4, C_MARK);
        rect(54, 172, 4, 16, C_MARK);
        rect(70, 172, 4, 16, C_MARK);
    } else if (room == 17 || room == 20) {
        rect(52, 168, 24, 20, room == 17 ? 0 : C_MARK);
        rect(62, 180, 4, 4, C_TXT);
    } else {
        rect(20, 176, 8, 12, C_BASE);
        rect(96, 180, 12, 8, C_TXT);
    }
#else
    rect(0, 108, 128, 4, C_BASE);
    for (i = 0; i < 10; i++)
        plot((i * 37 + room * 11) % 128, 36 + (i * 13) % 30,
             C_TXT);
    rect(8, 84, 20, 24, C_BASE);          /* colina */
    rect(100, 92, 22, 16, C_BASE);
    if (room == 17) {                     /* porta verde */
        rect(48, 52, 32, 56, 0);
        rect(62, 52, 3, 56, C_TXT);
        rect(70, 80, 4, 4, C_TXT);
    } else if (room == 20) {              /* relogio de sol */
        rect(54, 88, 20, 20, C_MARK);
        rect(62, 66, 4, 24, C_TXT);
        rect(64, 66, 14, 3, C_TXT);
    } else if (piman_here()) {
        draw_piman(64, 78, C_MARK);
    } else {
        rect(60, 62, 8, 46, C_TXT);       /* marco do local */
        rect(50, 56, 28, 6, C_MARK);
    }
    it = item_here();
    if (it >= 0)
        rect(24, 96, 10, 8, C_MARK);      /* objeto no chao */
#endif
    draw_status();
}

static void draw_status(void)
{
    int it;
    char buf[40], num[10];
#ifdef SG6
    rect(0, 48, 128, 116, C_BG);
#else
    rect(0, 112, 128, 80, C_BG);
#endif
    /* saidas pelo relogio */
#ifdef SG6
    scopy(buf, "SAI");
#else
    scopy(buf, "SAIDAS");
#endif
    {
        static const unsigned char hours[8] = {12,2,3,5,6,8,9,11};
        static const signed char dx[8] = {0,1,1,1,0,-1,-1,-1};
        static const signed char dy[8] = {-1,-1,0,1,1,1,0,-1};
        int h, r;
        for (h = 0; h < 8; h++)
            for (r = 0; r < NROOMS; r++)
                if (room_x[r] == room_x[room] + dx[h]
                    && room_y[r] == room_y[room] + dy[h]) {
                    scat(buf, " ");
                    num_to_str(num, hours[h]); scat(buf, num);
                }
    }
#ifdef SG6
    text_line(2, buf);
#else
    text_line(11, buf);
#endif
    if (piman_here()) {
        scopy(buf, "PIMAN ");
        scat(buf, mood_name[mood]);
    } else if ((it = item_here()) >= 0) {
        scopy(buf, "AQUI: ");
#ifdef SG6
        scat(buf, item_short[it]);
#else
        scat(buf, item_name[it]);
#endif
    } else
        scopy(buf, "NADA A VISTA");
#ifdef SG6
    text_line(3, buf);
#else
    text_line(12, buf);
#endif
    if (carried > 0) {
        scopy(buf, "TEM: ");
#ifdef SG6
        scat(buf, item_short[inv[sel_idx]]);
#else
        scat(buf, item_name[inv[sel_idx]]);
#endif
        scat(buf, " ");
        num_to_str(num, carried); scat(buf, num);
        scat(buf, "/5");
    } else
        scopy(buf, "MOCHILA VAZIA");
#ifdef SG6
    text_line(4, buf);
#else
    text_line(13, buf);
#endif
#ifdef SG6
    scopy(buf, "H");
    num_to_str(num, pending_hour); scat(buf, num);
    scat(buf, " ");
    scat(buf, msg_text[msg]);
#else
    scopy(buf, msg_text[msg]);
    scat(buf, " H=");
    num_to_str(num, pending_hour); scat(buf, num);
#endif
#ifdef SG6
    text_line(5, buf);
#else
    text_line(14, buf);
#endif
#ifdef SG6
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " D");
    num_to_str(num, gifts); scat(buf, num);
    scat(buf, "/3 M");
    num_to_str(num, moves); scat(buf, num);
#else
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " DON ");
    num_to_str(num, gifts); scat(buf, num);
    scat(buf, "/3 MOV ");
    num_to_str(num, moves); scat(buf, num);
#endif
#ifdef SG6
    text_line(6, buf);
#else
    text_line(15, buf);
    text_line(16, "NUM+M ANDA T PEGA");
    text_line(17, "V ITEM G DA D SOLTA");
    text_line(18, "C CODIGO H AJUDA");
#endif
}

static void setup_game(void)
{
    int i;
    room = 0;
    moves = 0;
    score = 0;
    carried = 0;
    gifts = 0;
    mood = 0;
    door_open = 0;
    won = 0;
    pending_hour = 12;
    sel_idx = 0;
    code_val = 0;
    msg = 0;
    wrong_gifts = 0;
    visited_count = 1;
    for (i = 0; i < NROOMS; i++)
        visited[i] = 0;
    visited[0] = 1;
    for (i = 0; i < NITEMS; i++)
        item_loc[i] = item_home[i];
    mirror_score();
    game_state = 2;
    draw_scene();
}

static void draw_title(void)
{
    clear_screen();
    draw_line(0, "PIMANIA", C_MARK);
    draw_line(1, "ZX81 1982", C_TXT);
#ifndef SG6
    draw_piman(64, 84, C_MARK);
    draw_small_centered(122, "BUSQUE O RELOGIO");
    draw_small_centered(132, "DE SOL DOURADO");
    draw_small_centered(152, "H AJUDA M COMECA");
    draw_small_centered(164, "FOGO: JOYSTICK");
#else
    text_line(3, "RELOGIO DE SOL");
    text_line(5, "H AJUDA M COMECA");
#endif
}

static void draw_gate(void)
{
    clear_screen();
    draw_line(0, "PORTAO DE PI", C_MARK);
#ifndef SG6
    rect(44, 48, 40, 72, C_BASE);
    rect(62, 48, 4, 72, C_TXT);
    draw_small_centered(132, "DIGITE P I E M");
    draw_small_centered(144, "PARA ABRIR");
    if (gate_step == 1)
        draw_small_centered(160, "P...");
    else if (gate_step == 2)
        draw_small_centered(160, "P I...");
#else
    text_line(3, "DIGITE P I E M");
    if (gate_step == 1)
        text_line(5, "P...");
    else if (gate_step == 2)
        text_line(5, "P I...");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "ANDE PELO RELOGIO", C_TXT);
    draw_line(2, "12 N 3 L 6 S 9 O", C_TXT);
    draw_line(3, "NUMERO E M ANDA", C_TXT);
    draw_line(4, "T PEGA ATE 5 OBJ", C_TXT);
    draw_line(5, "PIMAN: FOME MEDO", C_TXT);
    draw_line(6, "TEDIO. V E G DA", C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#ifndef SG6
    draw_small_centered(140, "3 PRESENTES ABREM");
    draw_small_centered(150, "A PORTA VERDE");
    draw_small_centered(164, "NO FIM: C E 314 M");
#endif
}

static void draw_code(void)
{
    char buf[24], num[10];
    clear_screen();
    draw_line(0, "CODIGO FINAL", C_MARK);
    scopy(buf, "COD ");
    num_to_str(num, code_val); scat(buf, num);
    draw_line(2, buf, C_TXT);
    draw_line(4, "DIGITOS E M", C_TXT);
    draw_line(5, "PI COMECA 3.14", C_TXT);
}

static void draw_win(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "ACHOU!", C_MARK);
    draw_line(1, "RELOGIO DE SOL", C_TXT);
#ifndef SG6
    rect(54, 62, 20, 20, C_MARK);
    rect(62, 40, 4, 24, C_TXT);
    draw_piman(28, 72, C_TXT);
#endif
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "MOV ");
    num_to_str(num, moves); scat(buf, num);
    scat(buf, " REC ");
    num_to_str(num, hi_score); scat(buf, num);
    draw_line(6, buf, C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
}

static void try_move(void)
{
    int dx = 0, dy = 0, r, dest = -1;
    if (pending_hour == 12) dy = -1;
    else if (pending_hour == 2 || pending_hour == 1) { dx = 1; dy = -1; }
    else if (pending_hour == 3) dx = 1;
    else if (pending_hour == 5 || pending_hour == 4) { dx = 1; dy = 1; }
    else if (pending_hour == 6) dy = 1;
    else if (pending_hour == 8 || pending_hour == 7) { dx = -1; dy = 1; }
    else if (pending_hour == 9) dx = -1;
    else if (pending_hour == 11 || pending_hour == 10) { dx = -1; dy = -1; }
    for (r = 0; r < NROOMS; r++)
        if (room_x[r] == room_x[room] + dx
            && room_y[r] == room_y[room] + dy)
            dest = r;
    moves++;
    if (dest < 0) {
        msg = 1;
        draw_scene();
        sfx_bad();
        return;
    }
    if (room == 17 && dest == 18 && gifts < 3) {
        msg = 7;
        draw_scene();
        sfx_bad();
        return;
    }
    if (dest == 18)
        door_open = 1;
    room = dest;
    if (!visited[room]) {
        visited[room] = 1;
        visited_count++;
        score += 10;
        msg = 11;
    } else
        msg = 0;
    if (score > hi_score) hi_score = score;
    mirror_score();
    draw_scene();
    sfx_ok();
}

static void take_item(void)
{
    int it = item_here();
    if (it < 0) {
        msg = 4;
        draw_scene();
        sfx_bad();
        return;
    }
    if (carried >= 5) {
        msg = 3;
        draw_scene();
        sfx_bad();
        return;
    }
    item_loc[it] = -1;
    inv[carried++] = it;
    sel_idx = carried - 1;
    score += 5;
    if (score > hi_score) hi_score = score;
    msg = 2;
    mirror_score();
    draw_scene();
    sfx_enc();
}

static void drop_item(void)
{
    int i, it;
    if (carried == 0) {
        msg = 4;
        draw_scene();
        sfx_bad();
        return;
    }
    it = inv[sel_idx];
    item_loc[it] = room;
    for (i = sel_idx; i < carried - 1; i++)
        inv[i] = inv[i + 1];
    carried--;
    if (sel_idx >= carried && sel_idx > 0)
        sel_idx--;
    msg = 8;
    draw_scene();
    sfx_ok();
}

static void give_item(void)
{
    int i, it;
    if (!piman_here()) {
        msg = 9;
        draw_scene();
        sfx_bad();
        return;
    }
    if (carried == 0) {
        msg = 4;
        draw_scene();
        sfx_bad();
        return;
    }
    it = inv[sel_idx];
    if (item_cat[it] != mood) {
        wrong_gifts++;
        score -= 20;
        if (score < 0) score = 0;
        msg = 5;
        mirror_score();
        draw_scene();
        sfx_bad();
        return;
    }
    item_loc[it] = -2;
    for (i = sel_idx; i < carried - 1; i++)
        inv[i] = inv[i + 1];
    carried--;
    if (sel_idx >= carried && sel_idx > 0)
        sel_idx--;
    gifts++;
    mood = gifts;
    score += 100;
    if (score > hi_score) hi_score = score;
    msg = 6;
    mirror_score();
    draw_scene();
    sfx_fanfare();
}

static void submit_code(void)
{
    if (code_val == 314) {
        won = 1;
        wins++;
        score += 500;
        if (moves < 400)
            score += 400 - moves;
        if (score > hi_score) hi_score = score;
        mirror_score();
        game_state = 5;
        draw_win();
        sfx_fanfare();
    } else {
        msg = 10;
        code_val = 0;
        game_state = 2;
        draw_scene();
        sfx_bad();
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
    game_state = 0;
    room = 0;
    moves = 0;
    score = 0;
    hi_score = 0;
    wins = 0;
    carried = 0;
    gifts = 0;
    mood = 0;
    door_open = 0;
    won = 0;
    pending_hour = 12;
    sel_idx = 0;
    gate_step = 0;
    code_val = 0;
    msg = 0;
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
        int input, prev_joy;
        static int prev_input;
        poll_input();
        input = read_input();
        prev_joy = prev_input;
        prev_input = input;
        if (game_state == 0) {
            if (ev_char == 'H') {
                help_from = 0;
                game_state = 3;
                draw_help();
            } else if (ev_char == 'M' || ev_char == '\\') {
                control_joystick_mode = 0;
                gate_step = 0;
                game_state = 1;
                draw_gate();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                gate_step = 0;
                game_state = 1;
                draw_gate();
            }
        } else if (game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                if (help_from == 2) {
                    game_state = 2;
                    draw_scene();
                } else {
                    game_state = 0;
                    draw_title();
                }
            }
        } else if (game_state == 1) {
            if (control_joystick_mode
                && (input & MOVE_FIRE)
                && !(prev_joy & MOVE_FIRE)) {
                setup_game();
            } else if (ev_char == 'P' && gate_step == 0) {
                gate_step = 1;
                draw_gate();
                sfx_ok();
            } else if (ev_char == 'I' && gate_step == 1) {
                gate_step = 2;
                draw_gate();
                sfx_ok();
            } else if ((ev_char == 'M' || ev_char == '\\')
                       && gate_step == 2) {
                setup_game();
            } else if (ev_char != 0 && ev_char != '9') {
                gate_step = 0;
                draw_gate();
                sfx_bad();
            }
        } else if (game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 4) {
            if (ev_char >= '0' && ev_char <= '9'
                && !control_joystick_mode) {
                code_val = code_val * 10 + (ev_char - '0');
                if (code_val > 9999)
                    code_val = ev_char - '0';
                draw_code();
                sfx_ok();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || (control_joystick_mode
                           && (input & MOVE_FIRE)
                           && !(prev_joy & MOVE_FIRE)))
                submit_code();
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                int hour = 0;
                if (input & MOVE_UP) {
                    if (input & MOVE_LEFT) hour = 11;
                    else if (input & MOVE_RIGHT) hour = 2;
                    else hour = 12;
                } else if (input & MOVE_DOWN) {
                    if (input & MOVE_LEFT) hour = 8;
                    else if (input & MOVE_RIGHT) hour = 5;
                    else hour = 6;
                } else if (input & MOVE_LEFT) hour = 9;
                else if (input & MOVE_RIGHT) hour = 3;
                if (hour != 0 && hour != pending_hour) {
                    pending_hour = hour;
                    draw_status();
                }
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    try_move();
            }
            if (ev_char >= '0' && ev_char <= '9'
                && !control_joystick_mode) {
                int d = ev_char - '0';
                if (pending_hour == 1 && d >= 0 && d <= 2)
                    pending_hour = 10 + d;
                else if (d >= 1 && d <= 9)
                    pending_hour = d;
                draw_status();
            } else if (ev_char == 'M' || ev_char == '\\') {
                if (!control_joystick_mode)
                    try_move();
            } else if (ev_char == 'T')
                take_item();
            else if (ev_char == 'V') {
                if (carried > 0) {
                    sel_idx++;
                    if (sel_idx >= carried)
                        sel_idx = 0;
                }
                draw_status();
            } else if (ev_char == 'G')
                give_item();
            else if (ev_char == 'D')
                drop_item();
            else if (ev_char == 'C') {
                if (room == 20) {
                    code_val = 0;
                    game_state = 4;
                    draw_code();
                } else {
                    msg = 1;
                    draw_scene();
                    sfx_bad();
                }
            } else if (ev_char == 'H') {
                help_from = 2;
                game_state = 3;
                draw_help();
            } else if (ev_char == 'R')
                setup_game();
        }
        frame_wait();
    }
    return 0;
}
