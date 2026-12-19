/*
 * VOLCANIC DUNGEON MC-1000 - conversao para o CCE MC-1000
 * --------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Volcanic
 * Dungeon (Carnell Software, Roy Carnell e Stuart A.
 * Galloway, Sinclair ZX81/ZX Spectrum/Dragon, 1983),
 * sequencia do Black Crystal e segundo jogo da trilogia
 * Third Continent: o Cavaleiro da Joia Estrela desce a
 * masmorra vulcanica atras da bruxa Magra para resgatar
 * a princesa elfa Edora do caixao de vidro. Regras das
 * descricoes: labirinto de salas e tuneis, salas de fogo
 * mortais, fontes que repoem a agua, pontes sobre
 * abismos, monstros errantes, pontos de vida e agua que
 * caem a cada acao e so sobem matando monstros/bebendo,
 * cada monstro so cai com a arma e a defesa certas (erro
 * e morte), ate 12 objetos, anel magico que indica a
 * forca de Magra, Magra conjurando ondas de criaturas e
 * largando a Joia Estrela, Lagrimas do Dragao apagando a
 * chama do caixao, Joia abrindo o caixao por 100 pontos
 * de vida e fuga com a princesa gastando agua em dobro.
 * Nenhuma ROM foi baixada e nenhum codigo, texto, desenho
 * ou som do original foi copiado: mapa, textos, desenhos
 * e sons sao originais, em portugues, para o MC-1000.
 * Adaptacoes declaradas no README (24 salas em vez de
 * 300+, teclas unicas, encontros fixos + errantes
 * periodicos, itens nao quebram, tabela de monstros na
 * ajuda).
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 18 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias anteriores: modo de jogo (-subtype=gaming,
 * TLOAD, pagina reinicializada, placar espelhado, IRQ da
 * ROM nao encadeada, tick proprio de 368 Hz), matriz pelo
 * AY-3-8910 com reg7 reescrito a cada varredura. Tres
 * versoes: CG6 colorida (128x192, CSS=0, $80=$98), fiel
 * RG6/HGR (-DMONO, 256x192, preto sobre branco, $80=$9E)
 * e blocos SG6 (-DSG6, 64x48, $80=$60; A/S global;
 * EMU1000 nao renderiza SG6). Limite 16 KB: BSS < $4000.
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
 * Masmorra original de 24 salas (6x4) recriando as regras
 * publicas: HP e agua caem a cada acao, fontes repoem a
 * agua, matar repoe HP, fogo/abismo matam, cada monstro
 * exige arma+defesa certas, 12 objetos no maximo, anel
 * indica Magra, ondas antes de Magra, Lagrimas apagam a
 * chama, Joia abre o caixao por 100 HP, fuga com Edora
 * gasta agua em dobro ate a entrada. */
#define NROOMS 24
#define NITEMS 16
/* estados: 0 titulo 2 jogo 3 ajuda 5 vitoria 6 combate 7 morte */
int game_state;
int room, prev_room, moves, score, hi_score, wins;
int hp, water, carried, sel_idx, msg, dead_reason;
int monster, combat_phase, attack_item, wave, wander;
int since_enc, princess, flame, coffin_open, kills;
int item_loc[NITEMS];
int inv[12];
static unsigned char mon_alive[NROOMS];
static unsigned char visited[NROOMS];

/* saidas: N=1 E=2 S=4 W=8 */
static const unsigned char exits_[NROOMS] = {
    6,14,8,6,14,12,
    7,15,14,10,15,13,
    7,15,15,14,15,13,
    3,11,11,11,11,9
};
/* tipo: 0 normal 1 fonte 2 fogo 3 abismo 4 ponte
 *       5 Edora 6 entrada 7 Magra */
static const unsigned char room_type[NROOMS] = {
    0,0,2,0,0,5,
    1,0,0,3,4,0,
    0,0,0,1,0,0,
    6,0,2,0,0,7
};
/* monstro fixo: 0 nenhum 1 goblin 2 lobos 3 vampiro
 * 4 aparicao 5 hidra 6 gorgona 7 dragao 8 Magra */
static const unsigned char room_mon[NROOMS] = {
    0,4,0,6,0,0,
    0,1,0,0,0,3,
    0,2,0,2,0,7,
    0,0,0,0,5,8
};
static const char *room_name[NROOMS] = {
    "SALA DAS CINZAS", "CORREDOR FRIO", "FOGO", "TOCA GORGONA",
    "GALERIA ALTA", "EDORA",
    "FONTE", "GUARDA GOBLIN", "SALA DA TOCHA", "ABISMO",
    "PONTE", "CRIPTA",
    "DEPOSITO", "CANIL", "CAPELA", "FONTE FUNDA",
    "ARSENAL", "TOCA DRAGAO",
    "ENTRADA", "SALA PENTACULO", "FOGO", "BIBLIOTECA",
    "LAGO DA HIDRA", "MAGRA"
};
/* itens: 0 faca 1 espada 2 espada prata 3 porrete 4 lanca
 * 5 tocha 6 estaca 7 cajado 8 cruz 9 pentaculo 10 escudo
 * 11 saco magico 12 dentes hidra 13 cabeca gorgona
 * 14 lagrimas dragao 15 joia estrela */
static const char *item_name[NITEMS] = {
    "FACA", "ESPADA", "ESPADA PRATA", "PORRETE", "LANCA",
    "TOCHA", "ESTACA", "CAJADO", "CRUZ", "PENTACULO",
    "ESCUDO", "SACO MAGICO", "DENTES HIDRA", "CABECA GORGONA",
    "LAGRIMAS", "JOIA ESTRELA"
};
static const char *item_short[NITEMS] = {
    "FACA", "ESPADA", "PRATA", "PORRETE", "LANCA",
    "TOCHA", "ESTACA", "CAJADO", "CRUZ", "PENTAC",
    "ESCUDO", "SACO", "DENTES", "CABECA",
    "LAGRIMAS", "JOIA"
};
static const signed char item_home[NITEMS] = {
    -1,7,11,12,16, 8,0,21,14,19, 13,10,-2,-2, -2,-2
};
static const char *mon_name[9] = {
    "", "GOBLIN", "LOBOS", "VAMPIRO", "APARICAO",
    "HIDRA", "GORGONA", "DRAGAO", "MAGRA"
};
static const char *msg_text[16] = {
    "QUE FAZ?", "SEM SAIDA AI", "PEGOU!", "MOCHILA CHEIA",
    "NADA AQUI", "SOLTOU", "BEBEU AGUA", "MONSTRO MORTO",
    "FUGIU!", "CHAMA APAGADA", "CAIXAO ABERTO", "SEM LAGRIMAS",
    "SEM JOIA", "CALOR FORTE", "ABISMO PERTO", "ANEL QUEIMA"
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

static int has_item(int it)
{
    int i;
    for (i = 0; i < carried; i++)
        if (inv[i] == it)
            return 1;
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

static void remove_inv_at(int idx)
{
    int i;
    for (i = idx; i < carried - 1; i++)
        inv[i] = inv[i + 1];
    carried--;
    if (sel_idx >= carried && sel_idx > 0)
        sel_idx--;
}

static void consume_item(int it)
{
    int i;
    for (i = 0; i < carried; i++)
        if (inv[i] == it) {
            remove_inv_at(i);
            return;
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

static void text_line(int i, const char *s)
{
#ifdef SG6
    if (i > 7) return;
    draw_small_centered(i * 6, s);
#else
    draw_small_centered(4 + i * 10, s);
#endif
}

static int ring_dist(void)
{
    int dx = (room % 6) - 5, dy = (room / 6) - 3;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx + dy;
}

/* desenho original: sala de pedra, portas, cenario por tipo */
static void draw_room_art(void)
{
    int t = room_type[room];
#ifdef SG6
    rect(8, 180, 112, 8, C_BASE);
    if (monster)
        rect(52, 164, 24, 16, C_MARK);
    else if (t == 1)
        rect(44, 172, 40, 8, C_BASE);
    else if (t == 5)
        rect(44, 164, 40, 16, C_TXT);
    else if (t == 6)
        rect(52, 164, 24, 16, C_BASE);
    else
        rect(58, 168, 12, 12, C_TXT);
#else
    int i;
    rect(0, 24, 128, 4, C_BASE);          /* teto */
    rect(0, 104, 128, 4, C_BASE);         /* chao */
    rect(0, 24, 6, 84, C_BASE);
    rect(122, 24, 6, 84, C_BASE);
    for (i = 0; i < 8; i++)               /* pedras */
        plot((i * 29 + room * 7) % 120 + 4, 34 + (i * 17) % 60,
             C_TXT);
    if (exits_[room] & 1) rect(56, 24, 16, 14, C_BG);
    if (exits_[room] & 4) rect(56, 94, 16, 14, C_BG);
    if (exits_[room] & 8) rect(0, 58, 10, 20, C_BG);
    if (exits_[room] & 2) rect(118, 58, 10, 20, C_BG);
    if (monster) {
        unsigned char c = C_MARK;
        rect(50, 52, 28, 34, c);          /* corpo */
        rect(56, 38, 16, 14, c);          /* cabeca */
        rect(52, 30, 4, 10, c);           /* chifres */
        rect(72, 30, 4, 10, c);
        rect(59, 43, 3, 3, C_BG);         /* olhos */
        rect(66, 43, 3, 3, C_BG);
        rect(60, 62, 8, 3, C_BG);         /* boca */
        if (monster == 7) {               /* asas do dragao */
            rect(30, 44, 20, 6, c);
            rect(78, 44, 20, 6, c);
        }
        if (monster == 5) {               /* cabecas da hidra */
            rect(38, 34, 8, 8, c);
            rect(82, 34, 8, 8, c);
        }
        if (monster == 8)                 /* chapeu da Magra */
            rect(54, 22, 20, 4, C_TXT);
    } else if (t == 1) {                  /* fonte */
        rect(38, 92, 52, 12, 0);
        rect(60, 66, 8, 26, C_TXT);
        rect(52, 60, 24, 6, C_TXT);
    } else if (t == 5) {                  /* caixao de vidro */
        if (flame) {
            rect(36, 84, 8, 20, C_MARK);
            rect(84, 84, 8, 20, C_MARK);
            rect(44, 96, 40, 8, C_MARK);
        }
        rect(46, 62, 36, 34, C_TXT);
        rect(50, 66, 28, 26, C_BG);
        if (!coffin_open) {
            rect(60, 72, 8, 8, C_MARK);   /* Edora */
            rect(58, 80, 12, 10, C_MARK);
        }
    } else if (t == 6) {                  /* tunel de saida */
        rect(48, 44, 32, 60, 0);
        rect(56, 52, 16, 52, C_BG);
    } else if (t == 4) {                  /* ponte */
        rect(10, 88, 108, 6, C_TXT);
        rect(10, 94, 6, 14, C_BASE);
        rect(112, 94, 6, 14, C_BASE);
    } else if (t == 7) {                  /* trono da Magra */
        rect(52, 58, 24, 46, C_MARK);
        rect(58, 44, 12, 14, C_TXT);
    } else {
        rect(60, 70, 8, 34, C_TXT);       /* coluna */
        rect(52, 62, 24, 8, C_MARK);
    }
    if (!monster && item_here() >= 0)
        rect(24, 94, 12, 10, C_MARK);     /* objeto no chao */
#endif
}

static void draw_status(void);
static void draw_scene(void)
{
    clear_screen();
    text_line(0, room_name[room]);
    draw_room_art();
    draw_status();
}

static void draw_status(void)
{
    int it, d;
    char buf[44], num[10];
#ifdef SG6
    rect(0, 48, 128, 96, C_BG);
#else
    rect(0, 112, 128, 80, C_BG);
#endif
    scopy(buf, "HP ");
    num_to_str(num, hp); scat(buf, num);
    scat(buf, " AGUA ");
    num_to_str(num, water); scat(buf, num);
#ifdef SG6
    text_line(2, buf);
#else
    text_line(11, buf);
#endif
    if (monster) {
        scopy(buf, mon_name[monster]);
        scat(buf, combat_phase ? " DEFENDE?" : " ATACA?");
    } else {
#ifdef SG6
        scopy(buf, "SAI");
#else
        scopy(buf, "SAIDAS");
#endif
        if (exits_[room] & 1) scat(buf, " N");
        if (exits_[room] & 2) scat(buf, " E");
        if (exits_[room] & 4) scat(buf, " S");
        if (exits_[room] & 8) scat(buf, " W");
        d = ring_dist();
        scat(buf, d <= 2 ? " ANEL!" : d <= 4 ? " ANEL+" : " ANEL-");
    }
#ifdef SG6
    text_line(3, buf);
#else
    text_line(12, buf);
#endif
    if (monster) {
        scopy(buf, "COM: ");
        if (carried > 0) {
#ifdef SG6
            scat(buf, item_short[inv[sel_idx]]);
#else
            scat(buf, item_name[inv[sel_idx]]);
#endif
        } else
            scat(buf, "NADA");
    } else if ((it = item_here()) >= 0) {
        scopy(buf, "AQUI: ");
#ifdef SG6
        scat(buf, item_short[it]);
#else
        scat(buf, item_name[it]);
#endif
    } else if (princess)
        scopy(buf, "EDORA COM VOCE");
    else
        scopy(buf, msg_text[msg]);
#ifdef SG6
    text_line(4, buf);
#else
    text_line(13, buf);
#endif
    if (carried > 0) {
#ifdef SG6
        scopy(buf, "");
#else
        scopy(buf, "TEM: ");
#endif
#ifdef SG6
        scat(buf, item_short[inv[sel_idx]]);
#else
        scat(buf, item_name[inv[sel_idx]]);
#endif
        scat(buf, " ");
        num_to_str(num, carried); scat(buf, num);
        scat(buf, "/12");
    } else
        scopy(buf, "MOCHILA VAZIA");
#ifdef SG6
    text_line(5, buf);
#else
    text_line(14, buf);
#endif
#ifdef SG6
    scopy(buf, "P");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " M");
    num_to_str(num, moves); scat(buf, num);
#else
    scopy(buf, "PTS ");
    num_to_str(num, score); scat(buf, num);
    scat(buf, " MOV ");
    num_to_str(num, moves); scat(buf, num);
#endif
#ifdef SG6
    text_line(6, buf);
#else
    text_line(15, buf);
    if (monster)
        text_line(16, "V ESCOLHE M CONFIRMA");
    else
        text_line(16, "N S E W ANDA T PEGA");
    text_line(17, monster ? "E FOGE H AJUDA"
                          : "V ITEM D SOLTA U USA");
    text_line(18, "H AJUDA R RECOMECA");
#endif
}

static void draw_title(void)
{
    clear_screen();
    draw_line(0, "VOLCANIC", C_MARK);
    draw_line(1, "DUNGEON", C_MARK);
#ifndef SG6
    rect(24, 96, 80, 8, C_BASE);          /* vulcao */
    rect(36, 80, 56, 16, C_BASE);
    rect(48, 64, 32, 16, C_BASE);
    rect(58, 52, 12, 12, C_MARK);         /* lava */
    rect(61, 64, 6, 32, C_MARK);
    draw_small_centered(116, "SALVE EDORA DE MAGRA");
    draw_small_centered(128, "ZX81 1983 CARNELL");
    draw_small_centered(148, "H AJUDA M COMECA");
    draw_small_centered(160, "FOGO: JOYSTICK");
#else
    text_line(3, "SALVE EDORA");
    text_line(5, "H AJUDA M VAI");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
#ifndef SG6
    draw_small_centered(26, "N S E W ANDA T PEGA");
    draw_small_centered(36, "V ITEM D SOLTA U USA");
    draw_small_centered(46, "HP E AGUA CAEM SEMPRE");
    draw_small_centered(56, "FONTE REPOM AGUA");
    draw_small_centered(66, "MATAR REPOM HP");
    draw_small_centered(76, "FOGO E ABISMO MATAM");
    draw_small_centered(90, "GOBLIN: ARMA COMUM");
    draw_small_centered(100, "LOBOS: QUALQUER ARMA");
    draw_small_centered(110, "VAMPIRO ESTACA+CRUZ");
    draw_small_centered(120, "APARICAO CAJADO+PENTAC");
    draw_small_centered(130, "HIDRA ESPADA+TOCHA");
    draw_small_centered(140, "GORGONA PRATA+ESCUDO");
    draw_small_centered(150, "DRAGAO ARMA+ESCUDO");
    draw_small_centered(160, "MAGRA TOCHA+ESCUDO");
    draw_small_centered(174, "ERROU = MORTE. M VOLTA");
#else
    text_line(2, "HP AGUA CAEM");
    text_line(3, "FONTE=MATA=HP");
    text_line(4, "ERROU ARMA=MORTE");
    text_line(5, "M VOLTA");
#endif
}

static void draw_end(void)
{
    char buf[44], num[10];
    clear_screen();
    if (game_state == 5) {
        draw_line(0, "EDORA LIVRE!", C_MARK);
#ifndef SG6
        rect(52, 52, 24, 40, C_MARK);
        rect(58, 40, 12, 12, C_TXT);
        draw_small_centered(104, "AS SEMENTES VIVERAO");
#endif
    } else {
        draw_line(0, "MORREU", C_MARK);
        draw_line(1, dead_reason == 1 ? "NO FOGO" :
                     dead_reason == 2 ? "NO ABISMO" :
                     dead_reason == 3 ? "SEM AGUA" :
                     dead_reason == 4 ? "SEM FORCAS" :
                     "ARMA ERRADA", C_TXT);
    }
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

static void die(int reason)
{
    dead_reason = reason;
    game_state = 7;
    draw_end();
    sfx_doom();
}

static void setup_game(void)
{
    int i;
    room = 18;
    prev_room = 18;
    moves = 0;
    score = 0;
    hp = 300;
    water = 100;
    carried = 1;
    inv[0] = 0;                           /* faca */
    sel_idx = 0;
    msg = 0;
    monster = 0;
    combat_phase = 0;
    attack_item = -1;
    wave = 0;
    wander = 0;
    since_enc = 0;
    princess = 0;
    flame = 1;
    coffin_open = 0;
    kills = 0;
    dead_reason = 0;
    for (i = 0; i < NROOMS; i++) {
        mon_alive[i] = room_mon[i] ? 1 : 0;
        visited[i] = 0;
    }
    visited[room] = 1;
    for (i = 0; i < NITEMS; i++)
        item_loc[i] = item_home[i];
    item_loc[0] = -1;
    mirror_score();
    game_state = 2;
    draw_scene();
}

/* custo de cada acao: HP-2; andar tambem agua-2 (dobro
 * com a princesa). Retorna 0 se morreu de fraqueza/sede. */
static int pay_action(int walking)
{
    hp -= 2;
    if (walking)
        water -= princess ? 4 : 2;
    if (water <= 0) {
        water = 0;
        die(3);
        return 0;
    }
    if (hp <= 0) {
        hp = 0;
        die(4);
        return 0;
    }
    return 1;
}

static void start_combat(int mon)
{
    monster = mon;
    combat_phase = 0;
    attack_item = -1;
    game_state = 6;
    draw_scene();
    sfx_enc();
}

static void enter_room(void)
{
    int t = room_type[room];
    if (t == 2) { die(1); return; }
    if (t == 3) { die(2); return; }
    if (!visited[room]) {
        visited[room] = 1;
        score += 10;
    }
    if (princess && t == 6) {
        score += 500;
        if (hp > 0)
            score += hp;
        if (score > hi_score) hi_score = score;
        wins++;
        mirror_score();
        game_state = 5;
        draw_end();
        sfx_fanfare();
        return;
    }
    if (room_mon[room] && mon_alive[room]) {
        if (room_mon[room] == 8) {
            wave = 0;
            start_combat(1);              /* 1a onda: goblin */
        } else
            start_combat(room_mon[room]);
        return;
    }
    if (t == 1) {                         /* fonte repoe agua */
        water = 100;
        msg = 6;
        draw_scene();
        sfx_ok();
        return;
    }
    since_enc++;
    if (since_enc >= 8 && t == 0) {       /* errante periodico */
        since_enc = 0;
        wander = wander ? 0 : 1;
        start_combat(wander ? 1 : 2);
        return;
    }
    /* aviso de perigo vizinho */
    msg = 0;
    {
        int x = room % 6, y = room / 6, nb;
        if ((exits_[room] & 1) && y > 0) {
            nb = room - 6;
            if (room_type[nb] == 2) msg = 13;
            if (room_type[nb] == 3) msg = 14;
        }
        if ((exits_[room] & 2) && x < 5) {
            nb = room + 1;
            if (room_type[nb] == 2) msg = 13;
            if (room_type[nb] == 3) msg = 14;
        }
        if ((exits_[room] & 4) && y < 3) {
            nb = room + 6;
            if (room_type[nb] == 2) msg = 13;
            if (room_type[nb] == 3) msg = 14;
        }
        if ((exits_[room] & 8) && x > 0) {
            nb = room - 1;
            if (room_type[nb] == 2) msg = 13;
            if (room_type[nb] == 3) msg = 14;
        }
    }
    if (score > hi_score) hi_score = score;
    mirror_score();
    draw_scene();
    sfx_ok();
}

static void try_move(int dir)
{
    int dest;
    if (!(exits_[room] & dir)) {
        msg = 1;
        draw_scene();
        sfx_bad();
        return;
    }
    dest = room + (dir == 1 ? -6 : dir == 4 ? 6 :
                   dir == 2 ? 1 : -1);
    prev_room = room;
    room = dest;
    moves++;
    if (!pay_action(1))
        return;
    enter_room();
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
    if (carried >= 12) {
        msg = 3;
        draw_scene();
        sfx_bad();
        return;
    }
    if (!pay_action(0))
        return;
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
    int it;
    if (carried == 0) {
        msg = 4;
        draw_scene();
        sfx_bad();
        return;
    }
    it = inv[sel_idx];
    item_loc[it] = room;
    remove_inv_at(sel_idx);
    msg = 5;
    draw_scene();
    sfx_ok();
}

static void use_item(void)
{
    if (room_type[room] != 5 || coffin_open) {
        msg = 4;
        draw_scene();
        sfx_bad();
        return;
    }
    if (flame) {
        if (!has_item(14)) {
            msg = 11;
            draw_scene();
            sfx_bad();
            return;
        }
        consume_item(14);                 /* lagrimas apagam */
        flame = 0;
        score += 100;
        msg = 9;
    } else {
        if (!has_item(15)) {
            msg = 12;
            draw_scene();
            sfx_bad();
            return;
        }
        hp -= 100;                        /* joia abre: -100 HP */
        if (hp <= 0) {
            hp = 0;
            die(4);
            return;
        }
        coffin_open = 1;
        princess = 1;
        score += 200;
        msg = 10;
    }
    if (score > hi_score) hi_score = score;
    mirror_score();
    draw_scene();
    sfx_fanfare();
}

/* arma certa? (defesa conferida a parte) */
static int attack_ok(int mon, int atk)
{
    if (atk == 12) return 1;              /* dentes: exercito */
    if (atk == 13)                        /* cabeca: so vivos */
        return mon == 1 || mon == 2 || mon == 5 ||
               mon == 6 || mon == 7 || mon == 8;
    if (mon == 1)                         /* goblin */
        return atk == 0 || atk == 1 || atk == 2 ||
               atk == 3 || atk == 7;
    if (mon == 2)                         /* lobos */
        return atk == 0 || atk == 1 || atk == 2 ||
               atk == 3 || atk == 4 || atk == 7;
    if (mon == 3) return atk == 6;        /* vampiro: estaca */
    if (mon == 4) return atk == 7;        /* aparicao: cajado */
    if (mon == 5)                         /* hidra: espada+tocha */
        return atk == 1 && has_item(5);
    if (mon == 6) return atk == 2;        /* gorgona: prata */
    if (mon == 7)                         /* dragao */
        return atk == 4 || atk == 1;
    if (mon == 8) return atk == 5;        /* Magra: tocha */
    return 0;
}

static int defense_ok(int mon, int def)
{
    if (mon == 3) return def == 8;        /* cruz */
    if (mon == 4) return def == 9;        /* pentaculo */
    if (mon == 6) return def == 10;       /* escudo */
    if (mon == 7) return def == 10;
    if (mon == 8) return def == 10;
    return 1;                             /* demais: qualquer */
}

static void resolve_combat(int def_item)
{
    int mon = monster;
    if (!attack_ok(mon, attack_item)
        || !defense_ok(mon, def_item)) {
        monster = 0;
        die(5);                           /* erro e morte */
        return;
    }
    if (attack_item == 12 || attack_item == 13)
        consume_item(attack_item);        /* uso unico */
    kills++;
    hp += 50;
    if (hp > 400) hp = 400;
    score += mon == 8 ? 300 : mon == 7 ? 200 : 100;
    if (score > hi_score) hi_score = score;
    msg = 7;
    since_enc = 0;
    if (room_mon[room] == 8 && mon_alive[room]) {
        wave++;
        if (wave == 1) {                  /* 2a onda: lobos */
            mirror_score();
            start_combat(2);
            return;
        }
        if (wave == 2) {                  /* Magra em pessoa */
            mirror_score();
            start_combat(8);
            return;
        }
        mon_alive[room] = 0;
        item_loc[15] = room;              /* joia estrela */
    } else if (room_mon[room] == mon && mon_alive[room]) {
        mon_alive[room] = 0;
        if (mon == 5)
            item_loc[12] = room;          /* dentes da hidra */
        if (mon == 6 && has_item(11))
            item_loc[13] = room;          /* cabeca no saco */
        if (mon == 7)
            item_loc[14] = room;          /* lagrimas */
    }
    monster = 0;
    game_state = 2;
    if (room_type[room] == 1)
        water = 100;                      /* bebeu apos lutar */
    mirror_score();
    draw_scene();
    sfx_fanfare();
}

static void flee_combat(void)
{
    monster = 0;
    wave = 0;
    since_enc = 0;
    room = prev_room;
    moves++;
    if (!pay_action(1))
        return;
    game_state = 2;
    msg = 8;
    draw_scene();
    sfx_bad();
}

static void combat_confirm(void)
{
    if (carried == 0) {
        sfx_bad();
        return;
    }
    if (combat_phase == 0) {
        attack_item = inv[sel_idx];
        combat_phase = 1;
        draw_scene();
        sfx_ok();
    } else {
        combat_phase = 0;
        resolve_combat(inv[sel_idx]);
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
    room = 18;
    prev_room = 18;
    moves = 0;
    score = 0;
    hi_score = 0;
    wins = 0;
    hp = 300;
    water = 100;
    carried = 0;
    sel_idx = 0;
    msg = 0;
    monster = 0;
    combat_phase = 0;
    attack_item = -1;
    wave = 0;
    wander = 0;
    since_enc = 0;
    princess = 0;
    flame = 1;
    coffin_open = 0;
    kills = 0;
    dead_reason = 0;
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
                game_state = 3;
                draw_help();
            } else if (ev_char == 'M' || ev_char == '\\') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                if (carried > 0 || moves > 0) {
                    game_state = monster ? 6 : 2;
                    draw_scene();
                } else {
                    game_state = 0;
                    draw_title();
                }
            }
        } else if (game_state == 5 || game_state == 7) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\') {
                game_state = 0;
                carried = 0;
                moves = 0;
                draw_title();
            }
        } else if (game_state == 6) {     /* combate */
            if (control_joystick_mode) {
                if ((input & MOVE_RIGHT)
                    && !(prev_joy & MOVE_RIGHT)) {
                    if (carried > 0) {
                        sel_idx++;
                        if (sel_idx >= carried)
                            sel_idx = 0;
                    }
                    draw_scene();
                } else if ((input & MOVE_LEFT)
                           && !(prev_joy & MOVE_LEFT)) {
                    if (carried > 0) {
                        sel_idx--;
                        if (sel_idx < 0)
                            sel_idx = carried - 1;
                    }
                    draw_scene();
                }
                if ((input & MOVE_FIRE)
                    && !(prev_joy & MOVE_FIRE))
                    combat_confirm();
            }
            if (ev_char == 'V') {
                if (carried > 0) {
                    sel_idx++;
                    if (sel_idx >= carried)
                        sel_idx = 0;
                }
                draw_scene();
            } else if (ev_char == 'M' || ev_char == '\\') {
                if (!control_joystick_mode)
                    combat_confirm();
            } else if (ev_char == 'E')
                flee_combat();
            else if (ev_char == 'H') {
                game_state = 3;
                draw_help();
            }
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                if ((input & MOVE_UP) && !(prev_joy & MOVE_UP))
                    try_move(1);
                else if ((input & MOVE_DOWN)
                         && !(prev_joy & MOVE_DOWN))
                    try_move(4);
                else if ((input & MOVE_LEFT)
                         && !(prev_joy & MOVE_LEFT))
                    try_move(8);
                else if ((input & MOVE_RIGHT)
                         && !(prev_joy & MOVE_RIGHT))
                    try_move(2);
                else if ((input & MOVE_FIRE)
                         && !(prev_joy & MOVE_FIRE)) {
                    if (item_here() >= 0)
                        take_item();
                    else
                        use_item();
                }
            }
            if (ev_char == 'N')
                try_move(1);
            else if (ev_char == 'S')
                try_move(4);
            else if (ev_char == 'E')
                try_move(2);
            else if (ev_char == 'W')
                try_move(8);
            else if (ev_char == 'T')
                take_item();
            else if (ev_char == 'V') {
                if (carried > 0) {
                    sel_idx++;
                    if (sel_idx >= carried)
                        sel_idx = 0;
                }
                draw_scene();
            } else if (ev_char == 'D')
                drop_item();
            else if (ev_char == 'U')
                use_item();
            else if (ev_char == 'H') {
                game_state = 3;
                draw_help();
            } else if (ev_char == 'R')
                setup_game();
        }
        frame_wait();
    }
    return 0;
}
