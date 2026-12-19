/*
 * WUMPUS ADVENTURE MC-1000 - conversao para o CCE MC-1000
 * -------------------------------------------------------
 * TROCA DECLARADA: o titulo pedido, The Wrath of Magra
 * (Carnell, 1984), nao teve edicao ZX81 - as descricoes
 * publicas o mostram so para o ZX Spectrum 48K (tres
 * programas de 48K). O substituto e outro classico da
 * mesma Carnell no ZX81 16K (1982, depois no ZX
 * Compendium): Wumpus Adventure, cacada de 1 a 4
 * jogadores por cavernas com escolha de padrao (novato,
 * aleatorio, profissional), cacada ate a morte ou ate
 * matar uma quantidade de Wumpus, 5 flechas com mais
 * para coletar, goblins que amarram, morcegos que
 * carregam, pocos sem fundo, serpentes gigantes,
 * pantano e rastreio pelo cheiro e pelo grito.
 * Recriacao original em C (z88dk +mc1000): nenhuma ROM
 * baixada, nenhum codigo/texto/desenho/som copiado;
 * caverna de 20 salas com 3 tuneis (dodecaedro classico
 * do genero), textos em portugues, comandos digitados
 * (IR n, ATIRAR n n n, PEGAR, ESPERAR, OLHAR, AJUDA),
 * desenhos e sons originais. Adaptacoes no README.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 18 do conjunto ZX 81 - MC 1000. Modo de
 * jogo, IRQ propria, matriz pelo AY reg7 reescrito.
 * CG6 128x192 ($80=$98), RG6/HGR fiel (-DMONO,
 * $80=$9E), SG6 blocos 64x48 (-DSG6, $80=$60; A/S
 * global; EMU1000 nao renderiza SG6). BSS < $4000.
 * Sem soma de comparacoes booleanas (sccz80).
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
 * Cacada original nas regras publicas da edicao ZX81:
 * 1-4 cacadores em turnos, padrao de caverna novato /
 * aleatorio / profissional, alvo de abates ou cacada ate
 * a morte, 20 cavernas com 3 tuneis cada, 5 flechas
 * tortas (caminho de ate 5 cavernas, desvio aleatorio se
 * o tunel nao existe) com mais flechas para coletar,
 * Wumpus rastreado pelo cheiro (caverna vizinha) e pelo
 * grito (a duas cavernas), goblins que amarram por um
 * turno, morcegos que carregam para caverna ao acaso,
 * pocos sem fundo, serpentes gigantes, pantano que
 * rouba flecha e sujeira do Wumpus que deixa o cacador
 * cheirando a monstro (os outros sentem o cheiro e uma
 * flecha torta pode acertar o companheiro). Comandos
 * digitados em portugues: IR n, ATIRAR n..., PEGAR,
 * ESPERAR, OLHAR, AJUDA (abreviacoes de 1 letra valem).
 */
int game_state, nplayers, cave_type, target_kills;
int cur_player, turns, wumpus_room, msg, won, winner;
int score, hi_score, kills_total, cache_room, muck_room;
int n_pits, n_bats, n_goblins, n_serpents, n_swamps;
int joy_sel, joy_shoot, input_len, help_from;
int player_room[4], player_arrows[4], player_alive[4];
int player_kills[4], player_tied[4], player_smelly[4];
static signed char pit_room[3], bat_room[3], goblin_room[2];
static signed char serpent_room[2], swamp_room[2];
static signed char adj_cur[20][3];
static char input_buf[24];
static unsigned int rng_state;

static const signed char adj_base[20][3] = {
    {2,5,8},{1,3,10},{2,4,12},{3,5,14},{1,4,6},
    {5,7,15},{6,8,17},{1,7,9},{8,10,18},{2,9,11},
    {10,12,19},{3,11,13},{12,14,20},{4,13,15},{6,14,16},
    {15,17,20},{7,16,18},{9,17,19},{11,18,20},{13,16,19}
};
static const char *cave_name[3] = {
    "NOVATO", "ALEATORIA", "PROFISSIONAL"
};
static const char *msg_text[26] = {
    "QUE FAZER?", "SEM TUNEL AI", "NAO ENTENDI",
    "ANDOU", "GOBLIN AMARROU!", "SOLTOU-SE!",
    "MORCEGO LEVOU!", "CAIU NO POCO!", "SERPENTE!",
    "WUMPUS COMEU!", "WUMPUS FUGIU!", "PANTANO -1 FL",
    "PISOU NA SUJEIRA", "FLECHAS: PEGAR", "PEGOU +2 FL",
    "NADA A PEGAR", "FLECHA PERDIDA", "ACERTOU WUMPUS!",
    "NOVO WUMPUS!", "FLECHA NO OUTRO",
    "FLECHA EM VOCE!", "ACERTOU CRIATURA", "ESPEROU",
    "SEM FLECHAS", "OLHOU EM VOLTA", "WUMPUS ACORDOU"
};

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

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

static int is_adjacent(int from, int to)
{
    int i;
    for (i = 0; i < 3; i++)
        if (adj_cur[from - 1][i] == to)
            return 1;
    return 0;
}

static int in_list(int room, signed char *list, int n)
{
    int i;
    for (i = 0; i < n; i++)
        if (list[i] == room)
            return 1;
    return 0;
}

static int hazard_at(int room)
{
    if (room == wumpus_room) return 1;
    if (in_list(room, pit_room, n_pits)) return 1;
    if (in_list(room, bat_room, n_bats)) return 1;
    if (in_list(room, goblin_room, n_goblins)) return 1;
    if (in_list(room, serpent_room, n_serpents)) return 1;
    if (in_list(room, swamp_room, n_swamps)) return 1;
    return 0;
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

static void draw_prompt(void)
{
    char buf[28];
    int i;
#ifdef SG6
    rect(0, 144, 128, 24, C_BG);
#else
    rect(0, 168, 128, 12, C_BG);
#endif
    scopy(buf, "> ");
    for (i = 0; i < input_len && i < 18; i++) {
        int n = slen(buf);
        buf[n] = input_buf[i];
        buf[n + 1] = 0;
    }
    scat(buf, "_");
#ifdef SG6
    draw_small_centered(36, buf);
#else
    draw_small_centered(170, buf);
#endif
}

static int warn_flags(void)
{
    /* bits: 1 cheiro 2 grito 4 poco 8 morcego 16 goblin
     * 32 serpente 64 pantano 128 flechas */
    int room = player_room[cur_player];
    int f = 0, i, j, r2;
    for (i = 0; i < 3; i++) {
        int r = adj_cur[room - 1][i];
        if (r == wumpus_room || r == muck_room)
            f |= 1;
        for (j = 0; j < nplayers; j++)
            if (j != cur_player && player_alive[j]
                && player_smelly[j] > 0
                && player_room[j] == r)
                f |= 1;
        if (in_list(r, pit_room, n_pits)) f |= 4;
        if (in_list(r, bat_room, n_bats)) f |= 8;
        if (in_list(r, goblin_room, n_goblins)) f |= 16;
        if (in_list(r, serpent_room, n_serpents)) f |= 32;
        if (in_list(r, swamp_room, n_swamps)) f |= 64;
        for (j = 0; j < 3; j++) {
            r2 = adj_cur[r - 1][j];
            if (r2 == wumpus_room && r2 != room)
                f |= 2;
        }
    }
    if (room == cache_room) f |= 128;
    return f;
}

static void draw_monster(int cx, int cy, unsigned char c)
{
    rect(cx - 20, cy - 16, 40, 28, c);        /* cabeca */
    rect(cx - 13, cy - 8, 6, 6, C_BG);        /* olhos */
    rect(cx + 7, cy - 8, 6, 6, C_BG);
    rect(cx - 11, cy - 6, 2, 2, c);
    rect(cx + 9, cy - 6, 2, 2, c);
    rect(cx - 14, cy + 4, 28, 4, C_BG);       /* boca */
    rect(cx - 12, cy + 8, 4, 7, C_TXT);       /* presas */
    rect(cx + 8, cy + 8, 4, 7, C_TXT);
}

static void draw_scene(void)
{
    char buf[40], num[10];
    int i, f, line;
    clear_screen();
    scopy(buf, "J");
    num_to_str(num, cur_player + 1); scat(buf, num);
    scat(buf, " CAVERNA ");
    num_to_str(num, player_room[cur_player]); scat(buf, num);
#ifdef SG6
    text_line(0, buf);
#else
    scat(buf, "  ");
    scat(buf, cave_name[cave_type]);
    text_line(0, buf);
#endif
    scopy(buf, "TUNEIS");
    for (i = 0; i < 3; i++) {
        scat(buf, " ");
        num_to_str(num, adj_cur[player_room[cur_player] - 1][i]);
        scat(buf, num);
        if (control_joystick_mode && i == joy_sel)
            scat(buf, "*");
    }
    text_line(1, buf);
#ifndef SG6
    /* caverna: estalactites, tres tuneis, cacador */
    for (i = 0; i < 8; i++) {
        rect(6 + i * 16, 24, 6, 10 + (i % 3) * 6, C_BASE);
    }
    rect(0, 104, 128, 4, C_BASE);
    for (i = 0; i < 3; i++) {
        int x = 10 + i * 42;
        rect(x, 64, 30, 40, C_BASE);
        rect(x + 5, 70, 20, 34, C_BG);
        num_to_str(num, adj_cur[player_room[cur_player] - 1][i]);
        draw_text_xy(x + 12, 108, num, C_TXT, 1);
        if (control_joystick_mode && i == joy_sel)
            rect(x, 60, 30, 3, C_MARK);
    }
    f = warn_flags();
    if (f & 3) {                              /* olhos no escuro */
        rect(56, 44, 5, 5, C_MARK);
        rect(68, 44, 5, 5, C_MARK);
    }
    rect(60, 84, 8, 14, C_TXT);               /* cacador */
    rect(56, 78, 16, 4, C_MARK);              /* chapeu */
    rect(62, 74, 5, 5, C_TXT);
    rect(68, 86, 12, 3, C_MARK);              /* arco */
    line = 12;
#else
    f = warn_flags();
    line = 2;
    rect(0, 188, 128, 4, C_BASE);
#endif
    /* avisos */
    {
        static const char *warn_text[8] = {
            "CHEIRO FORTE!", "GRITO LONGE", "CORRENTE AR",
            "ASAS BATENDO", "RISADA BAIXA", "SILVO FINO",
            "CHEIRO LAMA", "FLECHAS AQUI"
        };
        int shown = 0;
        for (i = 0; i < 8; i++) {
            if (f & (1 << i)) {
#ifdef SG6
                if (shown >= 2) break;
#else
                if (shown >= 3) break;
#endif
                text_line(line + shown, warn_text[i]);
                shown++;
            }
        }
        if (shown == 0)
            text_line(line, "SEM SINAIS");
    }
#ifdef SG6
    text_line(4, msg_text[msg]);
#else
    text_line(15, msg_text[msg]);
#endif
    scopy(buf, "FLECHAS ");
    num_to_str(num, player_arrows[cur_player]); scat(buf, num);
    scat(buf, " ABATES ");
    num_to_str(num, player_kills[cur_player]); scat(buf, num);
#ifdef SG6
    /* encurta p/ blocos */
    scopy(buf, "FL");
    num_to_str(num, player_arrows[cur_player]); scat(buf, num);
    scat(buf, " AB");
    num_to_str(num, player_kills[cur_player]); scat(buf, num);
    scat(buf, " T");
    num_to_str(num, turns); scat(buf, num);
    text_line(5, buf);
#else
    scat(buf, " TURNOS ");
    num_to_str(num, turns); scat(buf, num);
    text_line(16, buf);
    if (control_joystick_mode)
        text_line(18, joy_shoot ? "ATIRAR: FOGO"
                                : "ANDAR: FOGO");
    else
        text_line(18, "IR/ATIRAR/PEGAR");
#endif
    draw_prompt();
}

static void draw_title(void)
{
    char buf[40], num[10];
    clear_screen();
    draw_line(0, "WUMPUS", C_MARK);
    draw_line(1, "ADVENTURE", C_TXT);
#ifndef SG6
    draw_monster(64, 78, C_MARK);
    draw_small_centered(116, "ZX81 1982");
    scopy(buf, "JOGADORES: ");
    num_to_str(num, nplayers); scat(buf, num);
    draw_small_centered(130, buf);
    scopy(buf, "C CAVERNA ");
    scat(buf, cave_name[cave_type]);
    draw_small_centered(140, buf);
    if (target_kills == 0)
        scopy(buf, "A ALVO: MORTE");
    else {
        scopy(buf, "A ALVO ");
        num_to_str(num, target_kills); scat(buf, num);
        scat(buf, " ABATE");
    }
    draw_small_centered(150, buf);
    draw_small_centered(164, "M COMECA H AJUDA");
    draw_small_centered(174, "FOGO: JOYSTICK");
#else
    text_line(3, "ZX81 1982");
    scopy(buf, "JOGADORES ");
    num_to_str(num, nplayers); scat(buf, num);
    text_line(4, buf);
    text_line(5, cave_name[cave_type]);
    text_line(6, "M COMECA H AJUDA");
    text_line(7, "1-4 C A OPCAO");
#endif
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "20 CAVERNAS", C_TXT);
    draw_line(2, "IR N ANDA", C_TXT);
    draw_line(3, "ATIRAR N N N", C_TXT);
    draw_line(4, "PEGAR ESPERAR", C_TXT);
    draw_line(5, "CHEIRO PERTO", C_TXT);
    draw_line(6, "GRITO LONGE", C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
#ifndef SG6
    draw_small_centered(156, "GOBLIN AMARRA 1 TURNO");
    draw_small_centered(170, "POCO E SERPENTE MATAM");
#endif
}

static void draw_end(void)
{
    char buf[40], num[10];
    clear_screen();
    if (won) {
        scopy(buf, "VITORIA J");
        num_to_str(num, winner); scat(buf, num);
        draw_line(0, buf, C_MARK);
    } else
        draw_line(0, "FIM DA CACADA", C_MARK);
#ifndef SG6
    draw_monster(64, 76, won ? C_BASE : C_MARK);
#endif
    scopy(buf, "ABATES ");
    num_to_str(num, kills_total); scat(buf, num);
    draw_line(5, buf, C_TXT);
    scopy(buf, "TURNOS ");
    num_to_str(num, turns); scat(buf, num);
    scat(buf, " PTS ");
    num_to_str(num, score); scat(buf, num);
    draw_line(6, buf, C_TXT);
    draw_line(7, "M VOLTA", C_TXT);
}

static void setup_game(void)
{
    int i, j, rooms[19], tmp;
    turns = 0;
    score = 0;
    kills_total = 0;
    won = 0;
    winner = 0;
    cur_player = 0;
    msg = 0;
    joy_sel = 0;
    joy_shoot = 0;
    input_len = 0;
    input_buf[0] = 0;
    for (i = 0; i < 4; i++) {
        player_room[i] = 1;
        player_arrows[i] = 5;
        player_alive[i] = i < nplayers ? 1 : 0;
        player_kills[i] = 0;
        player_tied[i] = 0;
        player_smelly[i] = 0;
    }
    if (cave_type == 0) {
        rng_state = 0x1234U;
        for (i = 0; i < 20; i++)
            for (j = 0; j < 3; j++)
                adj_cur[i][j] = adj_base[i][j];
        n_pits = 2; n_bats = 2; n_goblins = 1;
        n_serpents = 1; n_swamps = 1;
        wumpus_room = 12;
        pit_room[0] = 9; pit_room[1] = 20;
        bat_room[0] = 6; bat_room[1] = 18;
        goblin_room[0] = 10;
        serpent_room[0] = 17;
        swamp_room[0] = 15;
        cache_room = 4;
        muck_room = 11;
    } else {
        int perm[20];
        rng_state = (unsigned int)ticks | 1U;
        for (i = 0; i < 20; i++)
            perm[i] = i;
        for (i = 19; i > 0; i--) {
            j = rnd(i + 1);
            tmp = perm[i]; perm[i] = perm[j]; perm[j] = tmp;
        }
        for (i = 0; i < 20; i++)
            for (j = 0; j < 3; j++)
                adj_cur[perm[i]][j] =
                    perm[adj_base[i][j] - 1] + 1;
        if (cave_type == 2) {
            n_pits = 3; n_bats = 3; n_goblins = 2;
            n_serpents = 2; n_swamps = 2;
        } else {
            n_pits = 2; n_bats = 2; n_goblins = 1;
            n_serpents = 1; n_swamps = 1;
        }
        for (i = 0; i < 19; i++)
            rooms[i] = i + 2;
        for (i = 18; i > 0; i--) {
            j = rnd(i + 1);
            tmp = rooms[i]; rooms[i] = rooms[j]; rooms[j] = tmp;
        }
        i = 0;
        wumpus_room = rooms[i++];
        for (j = 0; j < n_pits; j++) pit_room[j] = rooms[i++];
        for (j = 0; j < n_bats; j++) bat_room[j] = rooms[i++];
        for (j = 0; j < n_goblins; j++) goblin_room[j] = rooms[i++];
        for (j = 0; j < n_serpents; j++)
            serpent_room[j] = rooms[i++];
        for (j = 0; j < n_swamps; j++) swamp_room[j] = rooms[i++];
        cache_room = rooms[i++];
        muck_room = adj_cur[wumpus_room - 1][0];
    }
    mirror_score();
    game_state = 2;
    draw_scene();
}

static int any_alive(void)
{
    int i;
    for (i = 0; i < nplayers; i++)
        if (player_alive[i])
            return 1;
    return 0;
}

static void finish_game(int did_win, int who)
{
    int i, best = -1;
    won = did_win;
    winner = who;
    if (!did_win) {
        winner = 0;
        for (i = 0; i < nplayers; i++)
            if (player_kills[i] > best) {
                best = player_kills[i];
                if (best > 0)
                    winner = i + 1;
            }
    }
    if (score > hi_score) hi_score = score;
    mirror_score();
    game_state = 5;
    draw_end();
    if (did_win)
        sfx_fanfare();
    else
        sfx_doom();
}

static void end_turn(void)
{
    int guard = 0;
    if (game_state != 2)
        return;
    if (!any_alive()) {
        finish_game(0, 0);
        return;
    }
    /* sem flechas e sem reserva: cacada perdida */
    if (cache_room < 0) {
        int i, armed = 0;
        for (i = 0; i < nplayers; i++)
            if (player_alive[i] && player_arrows[i] > 0)
                armed = 1;
        if (!armed) {
            finish_game(0, 0);
            return;
        }
    }
    if (player_smelly[cur_player] > 0)
        player_smelly[cur_player]--;
    do {
        cur_player++;
        if (cur_player >= nplayers)
            cur_player = 0;
        guard++;
    } while (!player_alive[cur_player] && guard < 8);
    joy_sel = 0;
    input_len = 0;
    input_buf[0] = 0;
    draw_scene();
}

static void kill_player(int who, int death_msg)
{
    player_alive[who] = 0;
    msg = death_msg;
}

static void wake_wumpus(void)
{
    int limit = cave_type == 2 ? 90 : 75;
    if (rnd(100) < limit) {
        int dest = adj_cur[wumpus_room - 1][rnd(3)];
        muck_room = wumpus_room;
        wumpus_room = dest;
        msg = 25;
        /* pode cair em cima de um cacador */
        {
            int i;
            for (i = 0; i < nplayers; i++)
                if (player_alive[i] && player_room[i] == dest)
                    kill_player(i, 9);
        }
    }
}

static void spawn_wumpus(void)
{
    int tries, room, i, ok;
    for (tries = 0; tries < 60; tries++) {
        room = rnd(20) + 1;
        ok = 1;
        if (hazard_at(room))
            ok = 0;
        for (i = 0; i < nplayers; i++)
            if (player_alive[i] && player_room[i] == room)
                ok = 0;
        if (ok) {
            muck_room = adj_cur[room - 1][0];
            wumpus_room = room;
            if (cache_room < 0) {
                int r2 = adj_cur[room - 1][1];
                if (!hazard_at(r2))
                    cache_room = r2;
            }
            return;
        }
    }
    wumpus_room = 20;
}

static void resolve_room(void)
{
    int chain, carried = 0;
    for (chain = 0; chain < 4; chain++) {
        int room = player_room[cur_player];
        if (room == wumpus_room) {
            int old = wumpus_room;
            wake_wumpus();
            if (wumpus_room == old || !player_alive[cur_player]) {
                if (player_alive[cur_player])
                    kill_player(cur_player, 9);
                return;
            }
            msg = 10;                 /* fugiu */
            return;
        }
        if (in_list(room, pit_room, n_pits)) {
            kill_player(cur_player, 7);
            return;
        }
        if (in_list(room, serpent_room, n_serpents)) {
            kill_player(cur_player, 8);
            return;
        }
        if (in_list(room, bat_room, n_bats)) {
            carried = 1;
            msg = 6;
            player_room[cur_player] = rnd(20) + 1;
            continue;
        }
        if (in_list(room, goblin_room, n_goblins)) {
            int i;
            player_tied[cur_player] = 1;
            msg = 4;
            for (i = 0; i < n_goblins; i++)
                if (goblin_room[i] == room) {
                    int k, start = rnd(3);
                    for (k = 0; k < 3; k++) {
                        int dest =
                            adj_cur[room - 1][(start + k) % 3];
                        if (dest != muck_room
                            && dest != wumpus_room
                            && !in_list(dest, pit_room, n_pits)) {
                            goblin_room[i] = dest;
                            break;
                        }
                    }
                }
            return;
        }
        if (in_list(room, swamp_room, n_swamps)) {
            if (player_arrows[cur_player] > 0)
                player_arrows[cur_player]--;
            player_smelly[cur_player] = 2;
            msg = 11;
            return;
        }
        if (room == muck_room) {
            player_smelly[cur_player] = 3;
            msg = 12;
            return;
        }
        if (room == cache_room) {
            msg = carried ? 6 : 13;
            return;
        }
        msg = carried ? 6 : 3;
        return;
    }
    msg = 6;
}

static void do_move(int dest)
{
    if (dest < 1 || dest > 20
        || !is_adjacent(player_room[cur_player], dest)) {
        msg = 1;
        draw_scene();
        sfx_bad();
        return;
    }
    turns++;
    player_room[cur_player] = dest;
    resolve_room();
    if (!player_alive[cur_player])
        sfx_doom();
    else if (msg == 4 || msg == 6 || msg == 10)
        sfx_enc();
    else
        sfx_ok();
    end_turn();
}

static void do_shoot(int *path, int len)
{
    int arrow, i, j;
    if (player_arrows[cur_player] <= 0) {
        msg = 23;
        draw_scene();
        sfx_bad();
        return;
    }
    if (len < 1) {
        msg = 2;
        draw_scene();
        sfx_bad();
        return;
    }
    turns++;
    player_arrows[cur_player]--;
    arrow = player_room[cur_player];
    msg = 16;
    for (i = 0; i < len; i++) {
        if (path[i] >= 1 && path[i] <= 20
            && is_adjacent(arrow, path[i]))
            arrow = path[i];
        else
            arrow = adj_cur[arrow - 1][rnd(3)];
        if (arrow == wumpus_room) {
            player_kills[cur_player]++;
            kills_total++;
            score += 500;
            if (score > hi_score) hi_score = score;
            mirror_score();
            msg = 17;
            if (target_kills > 0
                && player_kills[cur_player] >= target_kills) {
                draw_scene();
                finish_game(1, cur_player + 1);
                return;
            }
            wumpus_room = -1;
            spawn_wumpus();
            msg = 18;
            sfx_fanfare();
            end_turn();
            return;
        }
        for (j = 0; j < nplayers; j++) {
            if (player_alive[j] && player_room[j] == arrow) {
                kill_player(j, j == cur_player ? 20 : 19);
                sfx_doom();
                end_turn();
                return;
            }
        }
        for (j = 0; j < n_goblins; j++)
            if (goblin_room[j] == arrow) {
                goblin_room[j] = -1;
                score += 50;
                msg = 21;
                mirror_score();
                sfx_enc();
                end_turn();
                return;
            }
        for (j = 0; j < n_serpents; j++)
            if (serpent_room[j] == arrow) {
                serpent_room[j] = -1;
                score += 50;
                msg = 21;
                mirror_score();
                sfx_enc();
                end_turn();
                return;
            }
    }
    wake_wumpus();
    if (msg == 16)
        sfx_bad();
    else
        sfx_enc();
    end_turn();
}

static void do_take(void)
{
    turns++;
    if (player_room[cur_player] == cache_room) {
        player_arrows[cur_player] += 2;
        cache_room = -1;
        msg = 14;
        sfx_enc();
    } else {
        msg = 15;
        sfx_bad();
    }
    end_turn();
}

static int starts_with(const char *s, const char *prefix)
{
    int i;
    for (i = 0; prefix[i]; i++)
        if (s[i] != prefix[i])
            return 0;
    return 1;
}

static void execute_command(void)
{
    char word[12];
    int nums[5], nnums = 0, i = 0, w = 0;
    input_buf[input_len] = 0;
    while (input_buf[i] == ' ')
        i++;
    while (input_buf[i] && input_buf[i] != ' ' && w < 11)
        word[w++] = input_buf[i++];
    word[w] = 0;
    while (input_buf[i] && nnums < 5) {
        if (input_buf[i] >= '0' && input_buf[i] <= '9') {
            int v = 0;
            while (input_buf[i] >= '0' && input_buf[i] <= '9') {
                v = v * 10 + (input_buf[i] - '0');
                i++;
            }
            nums[nnums++] = v;
        } else
            i++;
    }
    input_len = 0;
    input_buf[0] = 0;
    if (player_tied[cur_player]) {
        player_tied[cur_player] = 0;
        turns++;
        msg = 5;
        sfx_ok();
        end_turn();
        return;
    }
    if (word[0] >= '0' && word[0] <= '9') {
        /* so o numero: andar para essa caverna */
        int v = 0;
        for (i = 0; word[i]; i++)
            v = v * 10 + (word[i] - '0');
        do_move(v);
    } else if (starts_with(word, "ATIRAR")
               || (word[0] == 'A' && word[1] == 0)) {
        do_shoot(nums, nnums);
    } else if (starts_with(word, "IR")
               || (word[0] == 'I' && word[1] == 0)) {
        if (nnums >= 1)
            do_move(nums[0]);
        else {
            msg = 1;
            draw_scene();
            sfx_bad();
        }
    } else if (starts_with(word, "PEGAR")
               || (word[0] == 'P' && word[1] == 0)) {
        do_take();
    } else if (starts_with(word, "ESPERAR")
               || (word[0] == 'E' && word[1] == 0)) {
        turns++;
        msg = 22;
        sfx_ok();
        end_turn();
    } else if (starts_with(word, "OLHAR")
               || (word[0] == 'O' && word[1] == 0)) {
        msg = 24;
        draw_scene();
        sfx_ok();
    } else if (starts_with(word, "AJUDA")
               || (word[0] == 'H' && word[1] == 0)) {
        help_from = 2;
        game_state = 3;
        draw_help();
    } else {
        msg = 2;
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
    nplayers = 1;
    cave_type = 0;
    target_kills = 1;
    cur_player = 0;
    turns = 0;
    wumpus_room = 12;
    msg = 0;
    won = 0;
    winner = 0;
    score = 0;
    hi_score = 0;
    kills_total = 0;
    cache_room = 4;
    muck_room = 11;
    n_pits = 2; n_bats = 2; n_goblins = 1;
    n_serpents = 1; n_swamps = 1;
    joy_sel = 0;
    joy_shoot = 0;
    input_len = 0;
    input_buf[0] = 0;
    help_from = 0;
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
            if (ev_char >= '1' && ev_char <= '4') {
                nplayers = ev_char - '0';
                draw_title();
                sfx_ok();
            } else if (ev_char == 'C') {
                cave_type++;
                if (cave_type > 2) cave_type = 0;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'A') {
                target_kills++;
                if (target_kills > 3) target_kills = 0;
                draw_title();
                sfx_ok();
            } else if (ev_char == 'H') {
                help_from = 0;
                game_state = 3;
                draw_help();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 3) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                if (help_from == 2) {
                    game_state = 2;
                    draw_scene();
                } else {
                    game_state = 0;
                    draw_title();
                }
            }
        } else if (game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                game_state = 0;
                draw_title();
            }
        } else if (game_state == 2) {
            if (control_joystick_mode) {
                int edge = input & ~prev_joy;
                if (edge & MOVE_LEFT) {
                    joy_sel--;
                    if (joy_sel < 0) joy_sel = 2;
                    draw_scene();
                } else if (edge & MOVE_RIGHT) {
                    joy_sel++;
                    if (joy_sel > 2) joy_sel = 0;
                    draw_scene();
                } else if (edge & MOVE_UP) {
                    joy_shoot = 1;
                    draw_scene();
                } else if (edge & MOVE_DOWN) {
                    joy_shoot = 0;
                    draw_scene();
                } else if (edge & MOVE_FIRE) {
                    int dest = adj_cur[
                        player_room[cur_player] - 1][joy_sel];
                    if (player_tied[cur_player]) {
                        player_tied[cur_player] = 0;
                        turns++;
                        msg = 5;
                        end_turn();
                    } else if (joy_shoot) {
                        int path[1];
                        path[0] = dest;
                        do_shoot(path, 1);
                    } else
                        do_move(dest);
                }
            } else if (ev_char == '[') {
                if (input_len > 0)
                    execute_command();
            } else if (ev_char == ']') {
                if (input_len > 0) {
                    input_len--;
                    input_buf[input_len] = 0;
                    draw_prompt();
                }
            } else if (ev_char == '\\') {
                if (input_len < 20 && input_len > 0
                    && input_buf[input_len - 1] != ' ') {
                    input_buf[input_len++] = ' ';
                    input_buf[input_len] = 0;
                    draw_prompt();
                }
            } else if ((ev_char >= 'A' && ev_char <= 'Z')
                       || (ev_char >= '0' && ev_char <= '9')) {
                if (input_len < 20) {
                    input_buf[input_len++] = (char)ev_char;
                    input_buf[input_len] = 0;
                    draw_prompt();
                }
            }
        }
        frame_wait();
    }
    return 0;
}
