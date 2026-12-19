/*
 * NIGHTMARE PARK MC-1000 - conversao para o CCE MC-1000
 * -----------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do classico do
 * Sinclair ZX81 Nightmare Park (1981): atravessar um parque
 * em labirinto do inicio [S] ao fim [F] movendo-se pelos
 * caminhos (norte/sul/leste/oeste); sair do caminho e cair
 * no abismo; pelo trajeto, encontros aleatorios disparam
 * minijogos - conta com cronometro, teste de memoria,
 * adivinhar numero, dados, portas (tigre atras de uma),
 * zumbis que se aproximam (teclas 1-8), granizo/dardos
 * caindo para desviar e o nome que o ogro mostra num
 * relance. Falhar num minijogo encerra a partida.
 * Nenhuma ROM foi baixada e nenhum codigo, texto, desenho
 * ou som do original foi copiado; mapa, nomes, textos em
 * portugues, desenhos e sons sao originais, feitos para o
 * hardware do MC-1000. Adaptacoes declaradas (ver README):
 * encontro a cada 6-11 passos (em vez de chance a cada
 * casa), dados como maior/menor e limites de tempo proprios.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 10 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-09: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, pagina de variaveis
 * reinicializada, placar espelhado, IRQ da ROM nao
 * encadeada, tick proprio de 368 Hz), matriz completa do
 * teclado direto pelo AY-3-8910 com reg7 reescrito a cada
 * varredura. Tres versoes do mesmo fonte: CG6 colorida
 * (principal, 128x192, 4 cores CSS=0, porta $80=$98),
 * fiel monocromatica RG6/HGR (-DMONO, 256x192, preto sobre
 * branco, $80=$9E) e blocos SG6 (-DSG6, 64x48 elementos,
 * $80=$60, letras de bloco; A/S global, sem misturar texto
 * com blocos; EMU1000 nao renderiza SG6).
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
 * Jogo de teclado (minijogos pedem digitos e letras).
 */

#include <stdint.h>
#include <arch/z80.h>

#if defined(SG6)
#define C_BG     4
#define C_TXT    1
#define C_HI     0
#define C_BAD    3
#define C_HEDGE  0
#define C_PATH   2
#define C_PLAYER 3
#define C_START  0
#define C_FINISH 1
#elif defined(MONO)
#define C_BG     1
#define C_TXT    0
#define C_HI     0
#define C_BAD    0
#define C_HEDGE  0
#define C_PATH   1
#define C_PLAYER 0
#define C_START  1
#define C_FINISH 0
#define BG_BYTE  0xFF
#else
#define C_BG     2
#define C_TXT    1
#define C_HI     0
#define C_BAD    3
#define C_HEDGE  0
#define C_PATH   1
#define C_PLAYER 3
#define C_START  0
#define C_FINISH 3
#define BG_BYTE  0xAA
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

/* ---------------- entrada: matriz completa pelo AY -------------
 * Linha r pelo latch ~(1<<r) no reg 14; leitura no reg 15, bit c
 * = coluna c (ativo em 0). Colunas: col0 @ABCDEFG, col1
 * HIJKLMNO, col2 PQRSTUVW, col3 XYZ[\]^_ ([ = ENTER, \ =
 * espaco, ] = DEL), col4 01234567, col5 89:;,-./ */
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

int control_joystick_mode;      /* nao usado: jogo de teclado */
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

/* IRQ propria de 368 Hz, sem encadear a da ROM */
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

/* ---------------- o parque --------------------------------------
 * Mapa original 15x11: # = cerca viva, . = caminho, S inicio,
 * F fim. Caminho minimo S->F de 64 passos (conferido por BFS);
 * todos os caminhos sao alcancaveis. */
#define MAP_W 15
#define MAP_H 11
static const char *map_rows[MAP_H] = {
    "S....#.........",
    "####.#.#######.",
    "...#.#.#.......",
    ".#.#.#.#.#####.",
    ".#...#.#.....#.",
    ".#######.###.#.",
    ".#.....#.#...#.",
    ".###.#.###.###.",
    ".....#.....#...",
    "############.##",
    "..............F"
};

/* minijogos: 0 conta 1 memoria 2 adivinha 3 dados 4 portas
 * 5 zumbis 6 granizo 7 ogro */
static const char *mini_name[8] = {
    "MATEMATICO", "MEMORIA", "ADIVINHE", "DADOS",
    "AS PORTAS", "ZUMBIS", "GRANIZO", "O OGRO"
};
static const char *ogre_names[8] = {
    "BRUNO", "ZECA", "MORGA", "TIBUR",
    "VELMA", "ORFEU", "GILDA", "RUFINO"
};

/* estados: 0 titulo 1 parque 2 minijogo 3 fim 4 ajuda 5 pausa */
int game_state;
int player_x, player_y;
int steps;
int encounters;
int mini_wins;
int score;
int hi_score;
int end_kind;           /* 1 saiu 2 abismo 3 falhou no minijogo */
int mini_kind;
int mini_phase;         /* 0 mostra 1 responde/joga */
int mini_answer;
int mini_secret;
int mini_timer;
int next_encounter;
int mini_force;         /* -1 aleatorio; testes forcamaqui */
int hail_lane;
int zombie_lane[3];
int zombie_dist[3];
int zombie_alive[3];
int hail_on[6];
int hail_col[6];
int hail_row[6];

static int mini_a, mini_b, mini_mul;
static int mini_tries;
static int mini_timer_max;
static int last_mini;
static int pause_timer;
static char seq_buf[7];
static char ans_buf[10];
static int ans_len;
static char msg_buf[20];
static unsigned int rng_state;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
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

static void update_score(void)
{
    score = mini_wins * 100 + steps;
    mirror_score();
}

/* ---------------- desenho do parque ---------------------------- */

static void draw_cell(int x, int y)
{
    char ch = map_rows[y][x];
    unsigned char base = C_PATH;
    if (ch == '#') base = C_HEDGE;
    if (ch == 'S') base = C_START;
    if (ch == 'F') base = C_FINISH;
#ifdef SG6
    rect_el(2 + x * 4, 6 + y * 3, 4, 3, base);
    if (ch == 'F')
        sg_plot_el(3 + x * 4, 7 + y * 3, C_BAD);
    if (x == player_x && y == player_y) {
        rect_el(3 + x * 4, 6 + y * 3, 2, 3, C_PLAYER);
        sg_plot_el(3 + x * 4, 7 + y * 3, C_TXT);
    }
#else
    rect(4 + x * 8, 22 + y * 12, 8, 12, base);
    if (ch == 'S' || ch == 'F')
        draw_text_xy(6 + x * 8, 25 + y * 12,
                     ch == 'S' ? "S" : "F",
                     ch == 'S' ? C_TXT : C_BG, 1);
    if (x == player_x && y == player_y) {
        rect(6 + x * 8, 24 + y * 12, 4, 8, C_PLAYER);
        plot(7 + x * 8, 26 + y * 12, C_TXT);
        plot(8 + x * 8, 26 + y * 12, C_TXT);
    }
#endif
}

static void draw_hud(void)
{
    char buf[20], n[8];
#ifdef SG6
    rect_el(0, 0, 64, 6, C_BG);
#else
    rect(0, 0, 128, 20, C_BG);
#endif
    scopy(buf, "PASSOS ");
    num_to_str(n, steps);
    scat(buf, n);
    draw_line(0, buf, C_TXT);
}

static void draw_park(void)
{
    int x, y;
    clear_screen();
    draw_hud();
    for (y = 0; y < MAP_H; y++)
        for (x = 0; x < MAP_W; x++)
            draw_cell(x, y);
#ifdef SG6
    draw_line(7, "Q/A/O/P MOVE", C_HI);
#else
    draw_text_xy(8, 160, "Q CIMA  A BAIXO", C_TXT, 1);
    draw_text_xy(8, 168, "O ESQ.  P DIREITA", C_TXT, 1);
    draw_text_xy(8, 178, "FORA DO CAMINHO: ABISMO!", C_BAD, 1);
#endif
}

/* ---------------- telas ---------------------------------------- */

static void draw_trees(void)
{
#ifdef SG6
    return;             /* sem espaco: blocos sobreporiam o texto */
#else
    int i;
    for (i = 0; i < 4; i++) {
        int x = 6 + i * 34;
        rect(x + 5, 143, 3, 15, C_HEDGE);
        rect(x, 138, 13, 6, C_HEDGE);
        rect(x + 2, 132, 9, 6, C_HEDGE);
        rect(x + 4, 127, 5, 5, C_HEDGE);
    }
    /* lua crescente */
    rect(108, 4, 10, 3, C_TXT);
    rect(105, 7, 13, 8, C_TXT);
    rect(108, 15, 10, 3, C_TXT);
    rect(112, 4, 10, 14, C_BG);
#endif
}

static void draw_title(void)
{
    clear_screen();
    draw_trees();
    draw_line(0, "NIGHTMARE", C_TXT);
    draw_line(1, "PARK", C_BAD);
    draw_line(2, "DE S A F", C_HI);
    draw_line(3, "SEM CAIR FORA", C_HI);
    draw_line(4, "MARCELO COELHO", C_TXT);
    draw_line(5, "OAB-ES 28266", C_TXT);
    draw_line(6, "ENTER COMECA", C_HI);
    draw_line(7, "H AJUDA", C_HI);
}

static void draw_help(void)
{
    clear_screen();
    draw_line(0, "AJUDA", C_TXT);
    draw_line(1, "Q/A/O/P MOVE", C_HI);
    draw_line(2, "SIGA O CAMINHO", C_HI);
    draw_line(3, "CERCA VIVA MATA", C_BAD);
    draw_line(4, "ENCONTROS: VENCA", C_TXT);
    draw_line(5, "O MINIJOGO OU", C_TXT);
    draw_line(6, "E FIM DE JOGO", C_BAD);
    draw_line(7, "ENTER VOLTA", C_HI);
}

static void draw_end(void)
{
    char buf[20], n[8];
    clear_screen();
    draw_trees();
    if (end_kind == 1) {
        draw_line(0, "VOCE SAIU!", C_HI);
        draw_line(1, "PARQUE VENCIDO", C_TXT);
    } else if (end_kind == 2) {
        draw_line(0, "ABISMO!", C_BAD);
        draw_line(1, "SAIU DO CAMINHO", C_TXT);
    } else {
        draw_line(0, "FIM DE JOGO", C_BAD);
        draw_line(1, mini_name[mini_kind], C_TXT);
        draw_line(2, "VENCEU VOCE", C_TXT);
    }
    scopy(buf, "PONTOS ");
    num_to_str(n, score);
    scat(buf, n);
    draw_line(3, buf, C_TXT);
    scopy(buf, "PASSOS ");
    num_to_str(n, steps);
    scat(buf, n);
    draw_line(4, buf, C_HI);
    scopy(buf, "MINIJOGOS ");
    num_to_str(n, mini_wins);
    scat(buf, n);
    draw_line(5, buf, C_HI);
    draw_line(7, "ENTER VOLTA", C_HI);
}

/* ---------------- minijogos ------------------------------------ */

static void draw_mini_header(const char *l1, const char *l2)
{
    clear_screen();
    draw_line(0, mini_name[mini_kind], C_BAD);
    draw_line(1, l1, C_TXT);
    draw_line(2, l2, C_HI);
}

static void draw_msg(void)
{
#ifdef SG6
    rect_el(0, 30, 64, 6, C_BG);
#else
    rect(0, line_y(5), 128, 12, C_BG);
#endif
    draw_line(5, msg_buf, C_TXT);
}

static void set_msg(const char *s)
{
    scopy(msg_buf, s);
    draw_msg();
}

static void draw_answer(void)
{
    char buf[14];
    int i;
    for (i = 0; i < ans_len; i++)
        buf[i] = ans_buf[i];
    buf[ans_len] = '_';
    buf[ans_len + 1] = 0;
#ifdef SG6
    rect_el(0, 36, 64, 6, C_BG);
#else
    rect(0, line_y(6), 128, 12, C_BG);
#endif
    draw_line(6, buf, C_TXT);
}

static void draw_timer_bar(void)
{
    int w = 0;
    if (mini_timer_max > 0)
        w = mini_timer * 100 / mini_timer_max;
    if (w < 0) w = 0;
    if (w > 100) w = 100;
    rect(14, 164, 100, 5, C_BG);
    if (w > 0)
        rect(14, 164, w, 5, C_BAD);
}

static void end_game(int kind);
static void mini_success(void);
static void mini_fail(void);

static int z_drawn_dist[3];
static int z_drawn_alive[3];

static void draw_zombies(void)
{
    int i;
    /* incremental: apaga so a posicao anterior de cada zumbi
     * (limpar a area toda derrubava o quadro no SG6) */
    for (i = 0; i < 3; i++) {
        if (z_drawn_alive[i])
            rect(6 + zombie_lane[i] * 14,
                 52 + (10 - z_drawn_dist[i]) * 6, 10, 10, C_BG);
        z_drawn_alive[i] = zombie_alive[i];
        z_drawn_dist[i] = zombie_dist[i];
    }
    for (i = 0; i < 8; i++) {
        char d[2];
        d[0] = (char)('1' + i);
        d[1] = 0;
#ifdef SG6
        draw_text_xy(3 + i * 7, 33, d, C_HI, 1);
#else
        draw_text_xy(10 + i * 14, 118, d, C_HI, 1);
#endif
    }
    for (i = 0; i < 3; i++) {
        int x, y;
        if (!zombie_alive[i])
            continue;
        x = 6 + zombie_lane[i] * 14;
        y = 52 + (10 - zombie_dist[i]) * 6;
        rect(x, y, 10, 10, C_BAD);
        plot(x + 2, y + 2, C_TXT);
        plot(x + 6, y + 2, C_TXT);
        rect(x + 2, y + 6, 6, 2, C_BG);
    }
}

static void draw_zombies_init(void)
{
    int i;
    rect(0, 50, 128, 78, C_BG);
    for (i = 0; i < 3; i++)
        z_drawn_alive[i] = 0;
    draw_zombies();
}

static int h_drawn_on[6];
static int h_drawn_col[6];
static int h_drawn_row[6];
static int h_drawn_lane;
static int h_drawn_valid;

static void draw_hail(void)
{
    int i;
    /* incremental, como os zumbis */
    if (h_drawn_valid) {
        for (i = 0; i < 6; i++)
            if (h_drawn_on[i])
                rect(8 + h_drawn_col[i] * 14,
                     52 + h_drawn_row[i] * 7, 7, 4, C_BG);
        rect(6 + h_drawn_lane * 14, 114, 10, 9, C_BG);
    }
    for (i = 0; i < 6; i++) {
        h_drawn_on[i] = hail_on[i];
        h_drawn_col[i] = hail_col[i];
        h_drawn_row[i] = hail_row[i];
        if (hail_on[i])
            rect(8 + hail_col[i] * 14, 52 + hail_row[i] * 7,
                 7, 4, C_TXT);
    }
    h_drawn_lane = hail_lane;
    h_drawn_valid = 1;
    rect(6 + hail_lane * 14, 114, 10, 9, C_PLAYER);
    plot(8 + hail_lane * 14, 116, C_TXT);
    plot(11 + hail_lane * 14, 116, C_TXT);
}

static void draw_hail_init(void)
{
    rect(0, 50, 128, 78, C_BG);
    h_drawn_valid = 0;
    draw_hail();
}

static void draw_doors(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        char d[2];
        int x = 14 + i * 38;
        rect(x, 58, 26, 52, C_HEDGE);
        rect(x + 3, 62, 20, 44, C_BG);
        plot(x + 19, 84, C_TXT);
        d[0] = (char)('1' + i);
        d[1] = 0;
#ifdef SG6
        draw_text_xy(9 + i * 19, 30, d, C_TXT, 1);
#else
        draw_text_xy(x + 10, 114, d, C_TXT, 2);
#endif
    }
}

static void start_mini(int kind)
{
    int i;
    char buf[20], n[8];
    mini_kind = kind;
    last_mini = kind;
    mini_phase = 1;
    ans_len = 0;
    msg_buf[0] = 0;
    game_state = 2;
    sfx_enc();
    if (kind == 0) {                    /* conta */
        mini_mul = (int)(rng() % 2);
        if (mini_mul) {
            mini_a = 3 + (int)(rng() % 10);
            mini_b = 3 + (int)(rng() % 8);
            mini_answer = mini_a * mini_b;
        } else {
            mini_a = 17 + (int)(rng() % 60);
            mini_b = 13 + (int)(rng() % 50);
            mini_answer = mini_a + mini_b;
        }
        mini_timer = mini_timer_max = 450;
        draw_mini_header("RESOLVA RAPIDO", "DIGITE E ENTER");
        scopy(buf, "");
        num_to_str(n, mini_a);
        scat(buf, n);
        scat(buf, mini_mul ? " X " : " + ");
        num_to_str(n, mini_b);
        scat(buf, n);
        scat(buf, " = ?");
        draw_line(3, buf, C_TXT);
        draw_answer();
    } else if (kind == 1) {             /* memoria */
        for (i = 0; i < 5; i++)
            seq_buf[i] = (char)('A' + (int)(rng() % 26));
        seq_buf[5] = 0;
        mini_phase = 0;
        mini_timer = mini_timer_max = 100;
        draw_mini_header("DECORE A SEQUENCIA", "5 LETRAS");
        draw_line(3, seq_buf, C_TXT);
    } else if (kind == 2) {             /* adivinha */
        mini_secret = 10 + (int)(rng() % 21);
        mini_answer = mini_secret;
        mini_tries = 5;
        mini_timer = mini_timer_max = 900;
        draw_mini_header("NUMERO DE 10 A 30", "5 TENTATIVAS");
        draw_answer();
    } else if (kind == 3) {             /* dados */
        mini_a = 1 + (int)(rng() % 6);
        mini_timer = mini_timer_max = 450;
        draw_mini_header("PROXIMO DADO SERA", "1 MENOR  2 MAIOR");
        scopy(buf, "DADO: ");
        num_to_str(n, mini_a);
        scat(buf, n);
        draw_line(3, buf, C_TXT);
    } else if (kind == 4) {             /* portas */
        mini_secret = (int)(rng() % 3);
        mini_answer = mini_secret + 1;
        mini_timer = mini_timer_max = 450;
        draw_mini_header("UM TIGRE ESPERA", "ESCOLHA 1 2 OU 3");
        draw_doors();
    } else if (kind == 5) {             /* zumbis */
        for (i = 0; i < 3; i++) {
            int lane, clash, j;
            do {
                clash = 0;
                lane = (int)(rng() % 8);
                for (j = 0; j < i; j++)
                    if (zombie_lane[j] == lane)
                        clash = 1;
            } while (clash);
            zombie_lane[i] = lane;
            zombie_dist[i] = 10;
            zombie_alive[i] = 1;
        }
        mini_timer = mini_timer_max = 0;
        draw_mini_header("ATEIRE NA TECLA", "DA FILEIRA 1-8");
        draw_zombies_init();
    } else if (kind == 6) {             /* granizo */
        hail_lane = 3;
        for (i = 0; i < 6; i++)
            hail_on[i] = 0;
        mini_timer = mini_timer_max = 270;
        draw_mini_header("DESVIE DO GRANIZO", "O ESQ.  P DIR.");
        draw_hail_init();
    } else {                            /* ogro */
        mini_secret = (int)(rng() % 8);
        scopy(seq_buf, ogre_names[mini_secret]);
        mini_phase = 0;
        mini_timer = mini_timer_max = 85;
        draw_mini_header("O OGRO DIZ O NOME", "DECORE E REPITA");
        draw_line(3, seq_buf, C_TXT);
    }
    draw_timer_bar();
}

static void mini_success(void)
{
    mini_wins++;
    update_score();
    game_state = 5;
    pause_timer = 55;
    clear_screen();
    draw_trees();
    draw_line(1, "PASSOU!", C_HI);
    draw_line(2, "SIGA PELO PARQUE", C_TXT);
    sfx_ok();
}

static void mini_fail(void)
{
    end_game(3);
}

static void end_game(int kind)
{
    end_kind = kind;
    if (kind == 1) {
        score = 1000 - steps * 5 + mini_wins * 100;
        if (score < 100)
            score = 100;
    } else {
        update_score();
    }
    if (score > hi_score)
        hi_score = score;
    mirror_score();
    game_state = 3;
    draw_end();
    if (kind == 1)
        sfx_fanfare();
    else
        sfx_doom();
}

static int ans_value(void)
{
    int i, v = 0;
    for (i = 0; i < ans_len; i++)
        if (ans_buf[i] >= '0' && ans_buf[i] <= '9')
            v = v * 10 + (ans_buf[i] - '0');
    return v;
}

static void mini_key(int ch)
{
    int i, v;
    char buf[20], n[8];
    if (mini_kind == 5) {               /* zumbis */
        if (ch >= '1' && ch <= '8') {
            for (i = 0; i < 3; i++)
                if (zombie_alive[i]
                    && zombie_lane[i] == ch - '1') {
                    zombie_alive[i] = 0;
                    sfx_ok();
                    draw_zombies();
                    v = 0;
                    for (i = 0; i < 3; i++)
                        if (zombie_alive[i])
                            v++;
                    if (v == 0)
                        mini_success();
                    return;
                }
            sfx_bad();
        }
        return;
    }
    if (mini_kind == 6) {               /* granizo */
        if (ch == 'O' && hail_lane > 0) {
            hail_lane--;
            draw_hail();
        } else if (ch == 'P' && hail_lane < 7) {
            hail_lane++;
            draw_hail();
        }
        return;
    }
    if (mini_phase == 0)
        return;
    if (mini_kind == 3) {               /* dados */
        if (ch == '1' || ch == '2') {
            mini_b = 1 + (int)(rng() % 6);
            scopy(buf, "SAIU ");
            num_to_str(n, mini_b);
            scat(buf, n);
            draw_line(4, buf, C_TXT);
            if (mini_b == mini_a) {
                set_msg("EMPATE! DE NOVO");
                mini_a = mini_b;
                sfx_bad();
            } else if ((ch == '2' && mini_b > mini_a)
                       || (ch == '1' && mini_b < mini_a)) {
                mini_success();
            } else {
                mini_fail();
            }
        }
        return;
    }
    if (mini_kind == 4) {               /* portas */
        if (ch >= '1' && ch <= '3') {
            if (ch - '1' == mini_secret)
                mini_fail();
            else
                mini_success();
        }
        return;
    }
    /* digitados: conta, memoria, adivinha, ogro */
    if (ch == ']') {
        if (ans_len > 0)
            ans_len--;
        draw_answer();
        return;
    }
    if (mini_kind == 1) {               /* memoria: 5 letras */
        if (ch >= 'A' && ch <= 'Z' && ans_len < 5) {
            ans_buf[ans_len++] = (char)ch;
            draw_answer();
            if (ans_len == 5) {
                v = 1;
                for (i = 0; i < 5; i++)
                    if (ans_buf[i] != seq_buf[i])
                        v = 0;
                if (v)
                    mini_success();
                else
                    mini_fail();
            }
        }
        return;
    }
    if (ch >= '0' && ch <= '9'
        && (mini_kind == 0 || mini_kind == 2)) {
        if (ans_len < 4) {
            ans_buf[ans_len++] = (char)ch;
            draw_answer();
        }
        return;
    }
    if (ch >= 'A' && ch <= 'Z' && mini_kind == 7) {
        if (ans_len < 8) {
            ans_buf[ans_len++] = (char)ch;
            draw_answer();
        }
        return;
    }
    if (ch != '[')
        return;
    if (ans_len == 0)
        return;
    if (mini_kind == 0) {
        if (ans_value() == mini_answer)
            mini_success();
        else
            mini_fail();
    } else if (mini_kind == 2) {
        v = ans_value();
        ans_len = 0;
        if (v == mini_secret) {
            mini_success();
            return;
        }
        mini_tries--;
        if (mini_tries <= 0) {
            mini_fail();
            return;
        }
        scopy(buf, v < mini_secret ? "MAIOR! RESTAM "
                                   : "MENOR! RESTAM ");
        num_to_str(n, mini_tries);
        scat(buf, n);
        set_msg(buf);
        sfx_bad();
        draw_answer();
    } else if (mini_kind == 7) {
        ans_buf[ans_len] = 0;
        v = 1;
        if (ans_len != slen(seq_buf))
            v = 0;
        else
            for (i = 0; i < ans_len; i++)
                if (ans_buf[i] != seq_buf[i])
                    v = 0;
        if (v)
            mini_success();
        else
            mini_fail();
    }
}

static int mini_frame_count;
static void mini_update(void)
{
    int i;
    mini_frame_count++;
    if (mini_kind == 5) {               /* zumbis avancam */
        if (mini_frame_count % 26 == 0) {
            for (i = 0; i < 3; i++)
                if (zombie_alive[i]) {
                    zombie_dist[i]--;
                    if (zombie_dist[i] <= 0) {
                        mini_fail();
                        return;
                    }
                }
            draw_zombies();
        }
        return;
    }
    if (mini_timer > 0) {
        mini_timer--;
        if (mini_frame_count % 6 == 0)
            draw_timer_bar();
    }
    if (mini_kind == 6) {               /* granizo */
        if (mini_frame_count % 18 == 0) {
            for (i = 0; i < 6; i++)
                if (!hail_on[i]) {
                    hail_on[i] = 1;
                    hail_col[i] = (int)(rng() % 8);
                    hail_row[i] = 0;
                    break;
                }
        }
        if (mini_frame_count % 6 == 0) {
            for (i = 0; i < 6; i++)
                if (hail_on[i]) {
                    hail_row[i]++;
                    if (hail_row[i] >= 8) {
                        if (hail_col[i] == hail_lane) {
                            mini_fail();
                            return;
                        }
                        hail_on[i] = 0;
                    }
                }
            draw_hail();
        }
        if (mini_timer <= 0)
            mini_success();
        return;
    }
    if (mini_timer > 0)
        return;
    if (mini_phase == 0) {              /* esconde e pede */
        mini_phase = 1;
        ans_len = 0;
        mini_timer = mini_timer_max = 450;
        rect(0, 50, 128, 78, C_BG);
        set_msg(mini_kind == 1 ? "DIGITE AS 5 LETRAS"
                               : "DIGITE O NOME");
        draw_answer();
        draw_timer_bar();
        return;
    }
    mini_fail();                        /* tempo esgotado */
}

/* ---------------- partida -------------------------------------- */

static void new_game(void)
{
    player_x = 0;
    player_y = 0;
    steps = 0;
    encounters = 0;
    mini_wins = 0;
    end_kind = 0;
    last_mini = -1;
    mini_force = -1;
    rng_state = (unsigned int)(ticks * 977U + 24681U);
    next_encounter = 6 + (int)(rng() % 5);
    update_score();
    game_state = 1;
    draw_park();
}

static void move_player(int dx, int dy)
{
    int nx = player_x + dx, ny = player_y + dy;
    int old_x = player_x, old_y = player_y;
    if (nx < 0 || nx >= MAP_W || ny < 0 || ny >= MAP_H
        || map_rows[ny][nx] == '#') {
        end_game(2);                    /* caiu no abismo */
        return;
    }
    player_x = nx;
    player_y = ny;
    steps++;
    update_score();
    draw_cell(old_x, old_y);
    draw_cell(player_x, player_y);
    draw_hud();
    beep(220, 6, 1);
    if (map_rows[ny][nx] == 'F') {
        end_game(1);
        return;
    }
    if (steps >= next_encounter) {
        int kind;
        encounters++;
        next_encounter = steps + 6 + (int)(rng() % 6);
        if (mini_force >= 0) {
            kind = mini_force;
            mini_force = -1;
        } else {
            do {
                kind = (int)(rng() % 8);
            } while (kind == last_mini);
        }
        start_mini(kind);
    }
}

static void handle_key(int ch)
{
    if (game_state == 0) {
        if (ch == '[' || ch == '\\')
            new_game();
        else if (ch == 'H') {
            game_state = 4;
            draw_help();
        }
        return;
    }
    if (game_state == 4) {
        if (ch == '[' || ch == '\\' || ch == 'X') {
            game_state = 0;
            draw_title();
        }
        return;
    }
    if (game_state == 3) {
        if (ch == '[' || ch == '\\') {
            game_state = 0;
            draw_title();
        }
        return;
    }
    if (game_state == 1) {
        if (ch == 'Q') move_player(0, -1);
        else if (ch == 'A') move_player(0, 1);
        else if (ch == 'O') move_player(-1, 0);
        else if (ch == 'P') move_player(1, 0);
        return;
    }
    if (game_state == 2)
        mini_key(ch);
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
    game_state = 0;
    mini_force = -1;
    player_x = 0;
    player_y = 0;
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
        poll_input();
        if (ev_char)
            handle_key(ev_char);
        if (game_state == 2)
            mini_update();
        else if (game_state == 5) {
            if (--pause_timer <= 0) {
                game_state = 1;
                draw_park();
            }
        }
        frame_wait();
    }
    return 0;
}
