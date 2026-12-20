/*
 * WOLFENSTEIN 3D ZX81 -> CCE MC-1000
 * -------------------------------------------------------
 * Edicao ZX81 confirmada em descricoes publicas: uma
 * demo/missao recente de Wolfenstein 3D para Sinclair
 * ZX81 com 16 KiB de RAM compativel com WRX e chip de
 * som AY externo (video "Wolfenstein 3D on a Sinclair
 * ZX81? We Made It Fit in 16K", descricao publica: nova
 * missao ZX81 inspirada no jogo da id Software, alvo
 * ZX81 16K WRX + AY, maquina de 1K nao roda; ZOMBOT
 * citado como shooter ZX81 anterior de nove niveis).
 * Regras do jogo de tiro em primeira pessoa conforme
 * descricoes publicas (manual e catalogos): fugir do
 * castelo andar a andar ate o elevador, guardas, SS,
 * oficiais e caes, portas e chaves de ouro/prata,
 * paredes secretas empurraveis, tesouros, comida e
 * kits de saude, municao comum (teto 99) e quatro
 * armas (faca, pistola, metralhadora e chaingun),
 * bonus de mortes/segredos/tesouro no fim do andar e
 * vida extra por pontos. Recriacao original em C
 * (z88dk, +mc1000) a partir dessas descricoes; nenhuma
 * ROM baixada, nenhum codigo, desenho, mapa ou texto
 * do original copiado - mapas, desenhos, textos e
 * sons sao proprios. Sem duplicata nos 232 slugs do
 * repositorio nem nas pastas da sequencia 59 ao
 * reservar esta.
 * Preparado por Marcelo Coelho Silva.
 *
 * Sequencia 59 do conjunto ZX 81 - MC 1000. Modo de
 * jogo (-subtype=gaming, TLOAD, pagina reinicializada,
 * placar espelhado, IRQ da ROM nao encadeada, tick
 * 368 Hz), matriz pelo AY com reg7 reescrito a cada
 * varredura, desenho incremental (vista so quando
 * posicao/direcao/inimigo/tiro mudam, HUD so quando
 * muda), quem comeca escolhe teclado/joystick (Q e o
 * baixo do joystick 1). CG6 128x192 $80=$98, fiel
 * RG6/HGR -DMONO $80=$9E, SG6 -DSG6 64x48 $80=$60
 * (A/S global, sem mistura texto+blocos; placar em
 * letras de bloco; EMU1000 nao renderiza SG6).
 * BSS < $4000. Sem soma de comparacoes booleanas.
 *
 * Adaptacoes: 3 andares de grade 16x12 com giro de
 * 90 graus e passo por toque, mira assistida, porta
 * abre andando contra ela, parede secreta desliza e
 * abre nicho, so chave de ouro, vida extra a cada
 * 5000 pontos. Detalhes no README.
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
#define C_FLOOR   2
#define C_PLAYER  1
#define C_LIFT    3
#define C_ITEM    0
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#elif defined(MONO)
#define C_BG      1
#define C_FLOOR   0
#define C_PLAYER  0
#define C_LIFT    0
#define C_ITEM    0
#define C_TXT     0
#define C_ACC     0
#define C_DANGER  0
#else
/* CG6: fundo azul, andares verdes, jogador amarelo,
 * elevadores vermelhos */
#define C_BG      2
#define C_FLOOR   0
#define C_PLAYER  1
#define C_LIFT    3
#define C_ITEM    1
#define C_TXT     1
#define C_ACC     0
#define C_DANGER  3
#endif
#if defined(SG6)
#define C_SOIL 3
#define C_CROP 0
#define C_RIPE 1
#define C_SKY 2
#elif defined(MONO)
#define C_SOIL 0
#define C_CROP 0
#define C_RIPE 0
#define C_SKY 1
#else
#define C_SOIL 3
#define C_CROP 0
#define C_RIPE 1
#define C_SKY 2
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

#ifdef MONO
#define RECT(x, y, w, h, c) rect_raw(x, y, w, h, (c) ? 3 : 0)
#else
#define RECT(x, y, w, h, c) rect_raw(x, y, w, h, c)
#endif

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
    ld      (hl), 0xAA  /* ceu azul CG6 */
    ldir
#endasm
#endif
}
#else /* SG6 */
/* preenchimento por byte (2 elementos x 3 linhas);
 * quem chama ja recorta para a tela 64x48 */
static void rect_el(int x, int y, int w, int h,
                    unsigned char c)
{
    int yy, bx, bx0, bx1, r3;
    unsigned char *row;
    unsigned char m, ml;
    if (w <= 0 || h <= 0)
        return;
    bx0 = x >> 1;
    bx1 = (x + w - 1) >> 1;
    r3 = y % 3;
    ml = (unsigned char)(0x20 >> (r3 + r3));
    row = (unsigned char *)0x8000 + ((y / 3) << 5);
    for (yy = y; yy < y + h; yy++) {
        for (bx = bx0; bx <= bx1; bx++) {
            m = 0;
            if (bx * 2 >= x && bx * 2 < x + w)
                m |= ml;
            if (bx * 2 + 1 >= x && bx * 2 + 1 < x + w)
                m |= ml >> 1;
            if (c >= 4)
                row[bx] &= (unsigned char)~m;
            else
                row[bx] = (unsigned char)
                    ((row[bx] & 0x3F) | (c << 6) | m);
        }
        ml >>= 2;
        if (++r3 == 3) {
            r3 = 0;
            ml = 0x20;
            row += 32;
        }
    }
}

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 511
    ld      (hl), 0x00  /* SG6: preto */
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
#ifndef SG6

static const unsigned char font[41][5] = {
    {0,0,0,0,0}, {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7},
    {7,1,3,1,7}, {5,5,7,1,1}, {7,4,7,1,7}, {7,4,7,5,7},
    {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7}, {2,5,7,5,5},
    {6,5,6,5,6}, {3,4,4,4,3}, {6,5,5,5,6}, {7,4,6,4,7},
    {7,4,6,4,4}, {3,4,5,5,3}, {5,5,7,5,5}, {7,2,2,2,7},
    {7,1,1,5,2}, {5,5,6,5,5}, {4,4,4,4,7}, {5,7,7,5,5},
    {5,7,7,7,5}, {2,5,5,5,2}, {6,5,6,4,4}, {2,5,5,6,3},
    {6,5,6,5,5}, {3,4,2,1,6}, {7,2,2,2,2}, {5,5,5,5,7},
    {5,5,5,5,2}, {5,5,7,7,5}, {5,5,2,5,5}, {5,5,2,2,2},
    {7,1,2,4,7}, {0,0,7,0,0}, {2,2,2,0,2}, {4,2,1,2,4},
    {1,1,2,4,4},
};

static const unsigned char *glyph_for(char ch)
{
    int k;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (k = 0; k < 4; k++)
        if (ch == "-!/> "[k] && ch != ' ')
            return font[37 + k];
    return font[0];
}

static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++) {
            /* trechos horizontais do glifo */
            col = 0;
            while (col < 3) {
                if (g[r] & (4 >> col)) {
                    int start = col;
                    while (col < 3
                           && (g[r] & (4 >> col)))
                        col++;
                    RECT(x + start * scale,
                         y + r * scale,
                         (col - start) * scale,
                         scale, c);
                } else
                    col++;
            }
        }
        x += 4 * scale;
    }
}

#endif

#ifdef SG6
/* letras de bloco 3x3 proprias (placar/painel SG6;
 * amostrar a fonte 3x5 em 3 linhas ilegibiliza) */
static const unsigned char mini_font[41][3] = {
    {0,0,0}, {7,5,7}, {2,2,2}, {6,2,7}, {7,3,7},
    {5,7,1}, {7,6,6}, {3,7,7}, {7,1,1}, {7,7,5},
    {7,7,1}, {2,7,5}, {6,7,6}, {3,4,3}, {6,5,6},
    {7,6,7}, {7,6,4}, {3,7,3}, {5,7,5}, {2,2,2},
    {7,1,6}, {5,6,5}, {4,4,7}, {7,7,5}, {7,5,5},
    {7,5,7}, {7,7,4}, {7,5,3}, {7,7,5}, {3,2,6},
    {7,2,2}, {5,5,7}, {5,5,2}, {5,7,7}, {5,2,5},
    {5,2,2}, {7,1,7}, {0,7,0}, {2,2,0}, {4,2,4},
    {1,2,4},
};
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        const unsigned char *g;
        if (*s >= '0' && *s <= '9')
            g = mini_font[1 + *s - '0'];
        else if (*s >= 'A' && *s <= 'Z')
            g = mini_font[11 + *s - 'A'];
        else if (*s == '-') g = mini_font[37];
        else if (*s == '!') g = mini_font[38];
        else if (*s == '>') g = mini_font[39];
        else if (*s == '/') g = mini_font[40];
        else g = mini_font[0];
        for (r = 0; r < 3; r++) {
            col = 0;
            while (col < 3) {
                if (g[r] & (4 >> col)) {
                    int start = col;
                    while (col < 3 && (g[r] & (4 >> col)))
                        col++;
                    rect_el(x + start, y + r,
                            col - start, 1, c);
                } else
                    col++;
            }
        }
        x += 4;
    }
}
#endif

static void text_at(int pos, const char *s, unsigned char c)
{
    int x;
#ifdef SG6
    rect_el(0, pos, 64, 3, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    RECT(0, pos, 128, 16, C_BG);
    x = (128 - slen(s) * 8) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 2, s, c, 2);
#endif
}

static void panel_line(int row, const char *s, unsigned char c)
{
#ifdef SG6
    text_at(row * 4, s, c);
#else
    text_at(row * 16, s, c);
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
static unsigned int ev_prev; /* 10 teclas: nao cabe em byte */
static int ev_char;

static void poll_input(void)
{
    /* H M 9 T espaco ENTER Z X na matriz */
    static const unsigned char latch[8] =
        {0xFE, 0xDF, 0xFD, 0xEF, 0xEF, 0xF7, 0xFB, 0xFE};
    static const unsigned char mask[8] =
        {0x02, 0x02, 0x20, 0x04, 0x08, 0x08, 0x08, 0x08};
    static const char chars[8] =
        {'H', 'M', '9', 'T', '\\', '[', 'Z', 'X'};
    unsigned int cur = 0;
    int i;
    ev_char = 0;
    for (i = 0; i < 8; i++)
        if (scan_line(latch[i]) & mask[i]) {
            cur |= (unsigned int)(1 << i);
            if (!ev_char && !(ev_prev & (1 << i)))
                ev_char = chars[i];
        }
    ev_prev = cur;
}

static void input_reset(void)
{
    ev_prev = 0;
    ev_char = 0;
}

static int read_input(void)
{
    int input = 0;
    /* I/Q/Y/1/9 = sobe/desce(Q joy)/esq/dir/fogo */
    static const unsigned char ybit[5] =
        {0x02, 0x04, 0x08, 0x10, 0x20};
    static const unsigned char ymove[5] =
        {MOVE_UP, MOVE_DOWN, MOVE_LEFT, MOVE_RIGHT, MOVE_FIRE};
    unsigned char y1 = scan_line(0xFD);
    int j;
    for (j = 0; j < 5; j++)
        if (y1 & ybit[j])
            input |= ymove[j];
    input_fire_joy = (y1 & 0x20) != 0;
    input_fire_key = 0;
    if (!control_joystick_mode) {
        /* O P M A espaco */
        static const unsigned char latch[5] =
            {0x7F, 0xFE, 0xDF, 0xFD, 0xEF};
        static const unsigned char mask[5] =
            {0x02, 0x04, 0x02, 0x01, 0x08};
        static const unsigned char move[5] =
            {MOVE_LEFT, MOVE_RIGHT, MOVE_FIRE,
             MOVE_DOWN, MOVE_FIRE};
        int i;
        for (i = 0; i < 5; i++)
            if (scan_line(latch[i]) & mask[i]) {
                input |= move[i];
                if (move[i] == MOVE_FIRE)
                    input_fire_key = 1;
            }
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

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 11; i++)
        if (i != 7)
            ay_write((unsigned char)i, 0);
    ay_write(6, 16);
}

static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    int i, frames;
    if (kind == 4) {
        ay_write(6, 12);
        ay_write(10, 8);
    }
    ay_write(0, (unsigned char)(per[kind] & 0xFF));
    ay_write(1, (unsigned char)((per[kind] >> 8) & 0x0F));
    ay_write(8, 10);
    frames = kind == 3 ? 6 : 3;
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_write(8, 0);
    ay_write(10, 0);
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)

static void panel_lines(const char *const *ls, int n,
                        int row)
{
    int i;
    for (i = 0; i < n; i++)
        panel_line(row + i, ls[i],
                   (i & 1) ? C_ACC : C_TXT);
}

/* ---------------- o jogo ----------------------------------------
 * Wolfenstein 3D: tiro em primeira pessoa em labirinto
 * de grade 16x12, 3 andares. Vista por lancamento de
 * raios (32 colunas, distancia perpendicular, sem olho
 * de peixe), redesenhada so quando posicao, direcao,
 * inimigo ou tiro mudam; HUD so quando muda. Guardas,
 * SS, oficiais, caes e chefe no 3o andar atiram ou
 * avancam; portas, porta trancada com chave de ouro,
 * parede secreta, tesouros, municao, comida/kit,
 * faca/pistola/metralhadora/chaingun com municao comum
 * (teto 99), elevador encerra o andar com bonus de
 * mortes/tesouro/segredos. Mira assistida lateral. */

int game_state;   /* 0 titulo 1 ajuda 2 jogo 3 andar 4 fim */
int score, hi_score, games, frame_no;
int floor_no, health, ammo, lives, weapon;
int has_mg, has_cg, gold_key;
int px, py, pdir;              /* 0 N 1 L 2 S 3 O */
int kills, total_enemies, treasures, total_treasures;
int secrets, total_secrets, floor_bonus;
int shots, hits, damage_taken, end_reason; /* 1 vitoria 2 morte */
static int view_dirty, hud_dirty, msg_dirty, prev_input;
static int fire_cd, enemy_timer, gun_flash;
static int next_extra;
static unsigned int rng_state;
static char message[16];

#define MAP_W 16
#define MAP_H 12
#define MAX_EN 10
#define MAX_IT 16

static char tiles[MAP_W * MAP_H];
static unsigned char ex[MAX_EN], ey[MAX_EN], etype[MAX_EN];
static unsigned char ealive[MAX_EN], ealert[MAX_EN];
static int ehp[MAX_EN], n_enemies;
static unsigned char ix[MAX_IT], iy[MAX_IT], itype[MAX_IT];
static unsigned char ialive[MAX_IT];
static int n_items;
/* tipos de inimigo: 0 guarda 1 SS 2 oficial 3 cao 4 chefe */
/* tipos de item: 1 municao 2 kit 3 comida 4 tesouro100
 * 5 tesouro500 6 chave 7 metralhadora 8 chaingun 9 vida */

static const char *const maps[3] = {
    "################"
    "#....#.g..##LE##"
    "#.#..D..t..#.###"
    "#.#..#....#..PT#"
    "#.#..#.##.##.#a#"
    "#..d.#....#..###"
    "#.##.##.#.#.##.#"
    "#g...#..s.D.o..#"
    "#.#..#....#..h.#"
    "#.#..D..a.#.##.#"
    "#@#..#..k.#..m.#"
    "################",
    "################"
    "##EL##..g.#....#"
    "###.#..T..D..#.#"
    "#TP..#....#..#.#"
    "#a#.##.##.#..#.#"
    "###..#....#.d..#"
    "#.##.#.#.##.##.#"
    "#..o.D.o..#...g#"
    "#.hd.#....#..#.#"
    "#.##.#.a..D..#.#"
    "#.c..#.k..#..#@#"
    "################",
    "################"
    "#@#..#..k.#..u.#"
    "#.#..D..a.#.##.#"
    "#.#..#....#..h.#"
    "#o...#..s.D..d.#"
    "#.##.##.B.#.##.#"
    "#..d.#....#..###"
    "#.#..#.##.##.#a#"
    "#.#..#....#..PT#"
    "#.#..D..t..#.###"
    "#....#.g..##LE##"
    "################"
};
static const int start_dir[3] = {0, 0, 2};
static const int dir_x[4] = {0, 1, 0, -1};
static const int dir_y[4] = {-1, 0, 1, 0};
static const int en_hp[5] = {30, 80, 60, 20, 300};
static const int en_pts[5] = {100, 500, 400, 200, 1000};
static const int wep_dmg[4] = {35, 40, 28, 28};
static const int wep_cd[4] = {15, 12, 6, 3};
static const int en_chance[5] = {45, 50, 60, 0, 55};
static const int en_dmg[5] = {5, 8, 5, 8, 12};
static const int en_dmg_r[5] = {8, 10, 8, 8, 12};

static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}

static void sync_score(void)
{
    if (score > hi_score)
        hi_score = score;
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(score & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    hud_dirty = 1;
}

static void add_score(int pts)
{
    score += pts;
    if (score >= next_extra) {
        lives++;
        next_extra += 5000;
    }
    sync_score();
}

static void pair(char *buf, const char *label, int v)
{
    char num[10];
    scat(buf, label);
    num_to_str(num, v);
    scat(buf, num);
}

static void set_msg(const char *s)
{
    scopy(message, s);
    msg_dirty = 1;
}

/* caixa em grade logica 64x48, com recorte */
static void box(int x, int y, int w, int h, unsigned char c)
{
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > 64) w = 64 - x;
    if (y + h > 48) h = 48 - y;
    if (w <= 0 || h <= 0)
        return;
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    RECT(x * 2, y * 4, w * 2, h * 4, c);
#endif
}

/* celulas livres sao sempre '.' apos a leitura do
 * mapa; qualquer outro caractere e parede/porta */
#define TILE(x, y) tiles[(y) * MAP_W + (x)]

static int enemy_at(int x, int y)
{
    int i;
    for (i = 0; i < n_enemies; i++)
        if (ealive[i] && ex[i] == x && ey[i] == y)
            return i;
    return -1;
}

static void add_item(int x, int y, int type)
{
    int i;
    for (i = 0; i < MAX_IT; i++) {
        if (i < n_items && ialive[i])
            continue;
        if (i == n_items)
            n_items++;
        ix[i] = (unsigned char)x;
        iy[i] = (unsigned char)y;
        itype[i] = (unsigned char)type;
        ialive[i] = 1;
        return;
    }
}

/* linha de visada entre centros de celula */
static int los_clear(int x0, int y0, int x1, int y1)
{
    int i, cx, cy;
    for (i = 1; i < 16; i++) {
        cx = x0 + ((8 + (x1 - x0) * i) >> 4);
        cy = y0 + ((8 + (y1 - y0) * i) >> 4);
        if (cx == x1 && cy == y1)
            continue;
        if (TILE(cx, cy) != '.')
            return 0;
    }
    return 1;
}

static const char *const wep_names[4] = {
    "FACA", "PISTOL", "METRAL", "CHAING"
};
static const char *const dir_names[4] = {
    "NORTE", "LESTE", "SUL", "OESTE"
};

static void hud_line(int sg_pos, int pos, const char *s,
                     unsigned char c)
{
#ifdef SG6
    (void)pos;
    text_at(sg_pos, s, c);
#else
    int x;
    (void)sg_pos;
    RECT(0, pos, 128, 8, C_BG);
    x = (128 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    draw_text_xy(x, pos + 1, s, c, 1);
#endif
}

static void draw_hud(void)
{
    char buf[34];
    int n;
    buf[0] = 0;
    pair(buf, "ANDAR", floor_no);
    pair(buf, " PT", score);
    pair(buf, " V", lives);
    scat(buf, " ");
    n = slen(buf);
    buf[n] = "NLSO"[pdir];
    buf[n + 1] = 0;
    hud_line(0, 0, buf, C_TXT);
    buf[0] = 0;
    if (gold_key)
        scat(buf, "*");
    pair(buf, "S", health);
    pair(buf, " M", ammo);
    scat(buf, " ");
    scat(buf, wep_names[weapon]);
    hud_line(40, 160, buf, C_ACC);
    hud_dirty = 0;
}

static void draw_msg(void)
{
    hud_line(44, 172, message, C_TXT);
    msg_dirty = 0;
}

static void draw_enemy_sprite(int i, int f, int l)
{
    int h, w, cx, x, y0, h2, h4, w3;
    unsigned char torso;
    h = 30 / f;
    if (etype[i] == 3)
        h = h * 2 / 3;
    if (etype[i] == 4)
        h += 4;
    if (h > 32) h = 32;
    if (h < 4) h = 4;
    w = h * 2 / 3;
    if (w < 3) w = 3;
    cx = 32 + l * 32 / f;
    x = cx - w / 2;
    y0 = 38 - h;
    h2 = h / 2; h4 = h / 4; w3 = w / 3;
    torso = 2;
    if (etype[i] == 2)
        torso = C_TXT;
    if (etype[i] == 1 || etype[i] == 4)
        torso = 2;                      /* azul */
#ifdef MONO
    torso = C_TXT;
#endif
    box(x, y0 + h4, w, h2, torso);              /* tronco */
    box(x + w / 4, y0, w / 2, h4, C_TXT);       /* cabeca */
    box(x, y0 + h - h4, w3, h4, 2);             /* pernas */
    box(x + w - w3, y0 + h - h4, w3, h4, 2);
    if (etype[i] != 3)
        box(cx, y0 + h / 3, w / 2, 1, C_DANGER);  /* arma */
    else
        box(x + w / 4, y0 + h / 5, w / 2, 1, C_DANGER);
}

static void draw_item_sprite(int i, int f, int l)
{
    int h, cx, y0;
    unsigned char c;
    h = 8 / f;
    if (h < 2) h = 2;
    if (h > 8) h = 8;
    cx = 32 + l * 32 / f;
    y0 = 38 - h;
    c = itype[i] == 2 ? C_DANGER : C_TXT;
    if (itype[i] == 1)
        c = C_ACC;
    box(cx - h / 2, y0, h, h, c);
    if (itype[i] == 2)
        box(cx, y0, 1, h, C_TXT);       /* cruz do kit */
}

static void draw_gun(void)
{
    /* x y w h cor: faca, depois arma de fogo */
    static const unsigned char gb[8][5] = {
        {36,34,2,4,C_TXT}, {34,32,2,2,C_TXT},
        {32,30,2,2,C_TXT}, {38,37,3,1,C_DANGER},
        {30,33,5,5,C_BG}, {31,29,3,4,C_TXT},
        {29,31,7,2,C_DANGER}, {29,26,7,3,C_TXT}
    };
    int i, n;
    if (weapon == 0) {
        i = 0; n = 4;
    } else {
        i = 4; n = weapon >= 2 ? 7 : 6;
        if (gun_flash)
            n = 8;
    }
    for (; i < n; i++)
        box(gb[i][0], gb[i][1], gb[i][2], gb[i][3], gb[i][4]);
}

static void draw_view(void)
{
    int col, s, cx, cy, pcx, pcy, side, h, y0, x, X, Y;
    int fx, fy, rx, ry, incx, incy;
    int i, f, l, pass, is_en, n, sx, sy, dx, dy;
    char t;
    unsigned char wc;
    fx = dir_x[pdir]; fy = dir_y[pdir];
    rx = dir_x[(pdir + 1) & 3]; ry = dir_y[(pdir + 1) & 3];
    /* 16 colunas de 4: vista rapida no Z80 */
    for (col = 0; col < 16; col++) {
        incx = fx * 16 + rx * (col * 2 - 16);
        incy = fy * 16 + ry * (col * 2 - 16);
        X = (px << 8) + 128;
        Y = (py << 8) + 128;
        pcx = px; pcy = py; side = 0; t = '#';
        for (s = 1; s <= 176; s++) {
            X += incx; Y += incy;
            cx = X >> 8; cy = Y >> 8;
            if (cx != pcx)
                side = 0;
            else if (cy != pcy)
                side = 1;
            pcx = cx; pcy = cy;
            t = TILE(cx, cy);
            if (t != '.')
                break;
        }
        if (s > 176) s = 176;
        h = 512 / s;
        if (h > 32) h = 32;
        if (h < 3) h = 3;
        y0 = 6 + (32 - h) / 2;
        x = col * 4;
        box(x, 6, 4, y0 - 6, C_SKY);           /* teto */
#ifdef MONO
        box(x, y0 + h, 4, 38 - y0 - h, C_BG);  /* chao */
        wc = side ? C_BG : C_TXT;
#else
        box(x, y0 + h, 4, 38 - y0 - h, C_ACC); /* chao */
        wc = side ? C_TXT : C_DANGER;
#endif
        box(x, y0, 4, h, wc);                  /* parede */
#ifdef MONO
        if (side)
            box(x, y0, 1, h, C_TXT);           /* quina */
#endif
        if (h >= 10)
            box(x, y0 + h / 2, 4, 1,
                 side ? C_DANGER : C_TXT);      /* faixa */
        if (t != '#' && h >= 8) {               /* porta */
            box(x, y0 + 2, 4, h - 4,
                 t == 'L' ? C_DANGER : C_ACC);
            box(x, y0 + h / 2, 4, 1, C_TXT);
        }
    }
#ifdef MONO
    box(0, 35, 64, 1, C_TXT);          /* linhas do chao */
    box(0, 37, 64, 1, C_TXT);
#endif
    /* itens e inimigos, do longe para o perto */
    for (pass = 8; pass >= 1; pass--) {
        for (is_en = 0; is_en < 2; is_en++) {
            n = is_en ? n_enemies : n_items;
            for (i = 0; i < n; i++) {
                if (is_en ? !ealive[i] : !ialive[i])
                    continue;
                sx = is_en ? ex[i] : ix[i];
                sy = is_en ? ey[i] : iy[i];
                dx = sx - px; dy = sy - py;
                if (pdir == 0) { f = -dy; l = dx; }
                else if (pdir == 1) { f = dx; l = dy; }
                else if (pdir == 2) { f = dy; l = -dx; }
                else { f = -dx; l = -dy; }
                if (f != pass || l > f || l < -f)
                    continue;
                if (!los_clear(px, py, sx, sy))
                    continue;
                if (is_en)
                    draw_enemy_sprite(i, f, l);
                else
                    draw_item_sprite(i, f, l);
            }
        }
    }
    draw_gun();
    view_dirty = 0;
}

static void draw_scene(void)
{
    clear_screen();
    draw_hud();
    draw_msg();
    draw_view();
}

static void draw_title(void)
{
    static const char *const ls[10] = {
        "WOLFENSTEIN 3D", "FUJA DO CASTELO", "3 ANDARES",
        "ACHE A CHAVE", "ELEVADOR FIM", "H AJUDA",
        "M TECLADO 9 JOY", "PREPARADO POR",
        "MARCELO COELHO", "SILVA ZX81 DEMO"
    };
    clear_screen();
    panel_lines(ls, 10, 1);
    game_state = 0;
}

static void draw_help(void)
{
    static const char *const ls[8] = {
        "AJUDA", "O P VIRAR", "I A ANDAR", "M ATIRAR",
        "Z X ARMA", "PORTA ABRE",
        "SEGREDO", "M VOLTA"
    };
    clear_screen();
    panel_lines(ls, 8, 1);
    game_state = 1;
}

static void stat_line(int row, const char *label,
                      int v, int total)
{
    char buf[28];
    buf[0] = 0;
    pair(buf, label, v);
    if (total >= 0) {
        scat(buf, "/");
        pair(buf, "", total);
    }
    panel_line(row, buf, C_TXT);
}

static void draw_floor_clear(void)
{
    clear_screen();
    panel_line(1, "ANDAR LIMPO", C_ACC);
    stat_line(2, "MORTES ", kills, total_enemies);
    stat_line(3, "TESOURO ", treasures, total_treasures);
    stat_line(4, "SEGREDOS ", secrets, total_secrets);
    stat_line(5, "BONUS ", floor_bonus, -1);
    stat_line(6, "PONTOS ", score, -1);
    panel_line(7, "M CONTINUA", C_TXT);
    game_state = 3;
}

static void draw_game_over(void)
{
    clear_screen();
    panel_line(1, end_reason == 1 ? "VOCE FUGIU" : "FIM DE JOGO",
               end_reason == 1 ? C_ACC : C_DANGER);
    stat_line(3, "PONTOS ", score, -1);
    stat_line(4, "RECORDE ", hi_score, -1);
    stat_line(5, "ANDAR ", floor_no, -1);
    panel_line(7, "M VOLTA", C_TXT);
    game_state = 4;
}

static void setup_floor(void)
{
    int i, x, y, k;
    char c;
    const char *m;
    n_enemies = n_items = kills = treasures = secrets = 0;
    total_enemies = total_treasures = total_secrets = 0;
    gold_key = 0;
    m = maps[floor_no - 1];
    for (i = 0; i < MAP_W * MAP_H; i++) {
        x = i & 15;
        y = i >> 4;
        c = m[i];
        tiles[i] = c;
        if (c == '@') {
            px = x; py = y;
            tiles[i] = '.';
            continue;
        }
        if (c == 'P') {
            total_secrets++;
            continue;
        }
        for (k = 0; k < 14; k++)
            if (c == "gsodBahftTkmcu"[k])
                break;
        if (k < 5) {
            if (n_enemies < MAX_EN) {
                ex[n_enemies] = (unsigned char)x;
                ey[n_enemies] = (unsigned char)y;
                etype[n_enemies] = (unsigned char)k;
                ehp[n_enemies] = en_hp[k];
                ealive[n_enemies] = 1;
                ealert[n_enemies] = 0;
                n_enemies++;
                total_enemies++;
            }
            tiles[i] = '.';
            continue;
        }
        if (k < 14) {
            add_item(x, y, k - 4);
            if (k == 8 || k == 9)
                total_treasures++;
            tiles[i] = '.';
        }
    }
    pdir = start_dir[floor_no - 1];
    fire_cd = enemy_timer = gun_flash = 0;
    prev_input = 31;
    set_msg("FUJA");
    draw_scene();
    game_state = 2;
}

static void setup_game(void)
{
    score = has_mg = has_cg = shots = hits = 0;
    damage_taken = end_reason = 0;
    lives = 3;
    health = 100;
    ammo = 8;
    weapon = 1;
    floor_no = 1;
    next_extra = 5000;
    games++;
    rng_state = (unsigned int)(frame_no * 97 + 13579);
    sync_score();
    setup_floor();
}

static void floor_clear(void)
{
    floor_bonus = 0;
    if (kills >= total_enemies) floor_bonus += 500;
    if (treasures >= total_treasures) floor_bonus += 500;
    if (secrets >= total_secrets) floor_bonus += 500;
    add_score(floor_bonus);
    sfx_fanfare();
    draw_floor_clear();
}

static void next_floor(void)
{
    if (floor_no >= 3) {
        end_reason = 1;
        draw_game_over();
        return;
    }
    floor_no++;
    setup_floor();
}

static void player_die(void)
{
    lives--;
    sfx_boom();
    if (lives <= 0) {
        end_reason = 2;
        draw_game_over();
        return;
    }
    health = 100;
    ammo = 8;
    weapon = 1;
    has_mg = 0;
    has_cg = 0;
    setup_floor();
    set_msg("OUTRA VIDA");
    hud_dirty = 1;
}

static void hurt_player(int dmg)
{
    health -= dmg;
    damage_taken += dmg;
    hud_dirty = 1;
    set_msg("ATINGIDO");
    sfx_bad();
    if (health <= 0) {
        health = 0;
        player_die();
    }
}

static const char *const item_msg[10] = {
    "", "MUNICAO +8", "KIT +25", "COMIDA +10", "TESOURO",
    "TESOURO", "CHAVE", "METRALHA",
    "CHAINGUN", "VIDA +"
};

static void pickup_check(void)
{
    int i, t;
    for (i = 0; i < n_items; i++) {
        if (!ialive[i] || ix[i] != px || iy[i] != py)
            continue;
        t = itype[i];
        if (t == 1) {
            if (ammo >= 99) return;
            ammo += 8;
        } else if (t == 2 || t == 3) {
            if (health >= 100) return;
            health += t == 2 ? 25 : 10;
            if (health > 100) health = 100;
        } else if (t == 4 || t == 5) {
            treasures++;
            add_score(t == 4 ? 100 : 500);
        } else if (t == 6) {
            gold_key = 1;
        } else if (t == 7 || t == 8) {
            if (t == 7) { has_mg = 1; weapon = 2; }
            else { has_cg = 1; weapon = 3; }
            ammo += 12;
        } else {
            lives++;
            health = 100;
            ammo += 25;
        }
        if (ammo > 99) ammo = 99;
        ialive[i] = 0;
        set_msg(item_msg[t]);
        sfx_flag();
        hud_dirty = 1;
        return;
    }
}

static void refuse(const char *s)
{
    set_msg(s);
    sfx_bad();
}

static void try_move(int dx, int dy)
{
    int nx, ny;
    char t;
    nx = px + dx;
    ny = py + dy;
    t = TILE(nx, ny);
    if (t == 'E') {
        floor_clear();
        return;
    }
    if (t == 'P') {
        tiles[ny * MAP_W + nx] = '.';
        secrets++;
        set_msg("SEGREDO");
        sfx_fanfare();
        view_dirty = 1;
        hud_dirty = 1;
        return;
    }
    if (t == 'L' && !gold_key) {
        refuse("SEM CHAVE");
        return;
    }
    if (t == '#') {
        set_msg("PAREDE");
        return;
    }
    if (t == 'D' || t == 'L') {
        tiles[ny * MAP_W + nx] = '.';
        set_msg(t == 'L' ? "CHAVE ABRIU" : "PORTA");
        sfx_ok();
    }
    if (enemy_at(nx, ny) >= 0) {
        set_msg("INIMIGO");
        return;
    }
    px = nx;
    py = ny;
    view_dirty = 1;
    pickup_check();
}

static void shoot(void)
{
    int i, f, l, best, best_f, dmg, fx, fy, rx, ry;
    if (weapon > 0 && ammo <= 0) {
        refuse("SEM MUNICAO");
        fire_cd = 12;
        return;
    }
    shots++;
    if (weapon > 0)
        ammo--;
    gun_flash = 2;
    fire_cd = wep_cd[weapon];
    if (weapon > 0)
        sfx_boom();
    else
        sfx_ok();
    fx = dir_x[pdir]; fy = dir_y[pdir];
    rx = dir_x[(pdir + 1) & 3]; ry = dir_y[(pdir + 1) & 3];
    best = -1;
    best_f = 99;
    for (i = 0; i < n_enemies; i++) {
        if (!ealive[i]) continue;
        f = (ex[i] - px) * fx + (ey[i] - py) * fy;
        l = (ex[i] - px) * rx + (ey[i] - py) * ry;
        if (f <= 0 || f >= best_f) continue;
        if (weapon == 0 && (f != 1 || l != 0)) continue;
        if (l * 2 > f || l * 2 < -f) continue;
        if (!los_clear(px, py, ex[i], ey[i])) continue;
        best = i;
        best_f = f;
    }
    /* tiro alerta quem esta perto */
    for (i = 0; i < n_enemies; i++) {
        int dx, dy;
        dx = ex[i] - px;
        if (dx < 0) dx = -dx;
        dy = ey[i] - py;
        if (dy < 0) dy = -dy;
        if (ealive[i] && dx <= 4 && dy <= 4)
            ealert[i] = 1;
    }
    view_dirty = 1;
    hud_dirty = 1;
    if (best < 0) {
        set_msg(weapon == 0 ? "FACA NO AR" : "ERROU");
        return;
    }
    hits++;
    dmg = wep_dmg[weapon];
    dmg += rnd(11) - 5;
    ehp[best] -= dmg;
    ealert[best] = 1;
    if (ehp[best] > 0) {
        set_msg("ACERTOU");
        return;
    }
    ealive[best] = 0;
    kills++;
    add_score(en_pts[etype[best]]);
    set_msg(etype[best] == 4 ? "CHEFE CAIU" : "CAIU");
    if (etype[best] == 0 || etype[best] == 2)
        add_item(ex[best], ey[best], 1);
    else if (etype[best] == 1)
        add_item(ex[best], ey[best], has_mg ? 1 : 7);
    else if (etype[best] == 4)
        add_item(ex[best], ey[best], 2);
}

static int enemy_try(int i, int nx, int ny)
{
    if (nx == px && ny == py)
        return 0;
    if (TILE(nx, ny) != '.')
        return 0;
    if (enemy_at(nx, ny) >= 0)
        return 0;
    ex[i] = (unsigned char)nx;
    ey[i] = (unsigned char)ny;
    {
        int f, l;
        f = (nx - px) * dir_x[pdir]
            + (ny - py) * dir_y[pdir];
        l = (nx - px) * dir_x[(pdir + 1) & 3]
            + (ny - py) * dir_y[(pdir + 1) & 3];
        if (f > 0 && l <= f && l >= -f)
            view_dirty = 1;
    }
    return 1;
}

static void enemy_step(int i)
{
    int dx, dy, sx, sy, adx, ady;
    dx = px - ex[i];
    dy = py - ey[i];
    sx = dx > 0 ? 1 : -1;
    sy = dy > 0 ? 1 : -1;
    adx = dx < 0 ? -dx : dx;
    ady = dy < 0 ? -dy : dy;
    if (adx >= ady && dx != 0) {
        if (enemy_try(i, ex[i] + sx, ey[i]))
            return;
        if (dy != 0)
            enemy_try(i, ex[i], ey[i] + sy);
    } else if (dy != 0) {
        if (enemy_try(i, ex[i], ey[i] + sy))
            return;
        if (dx != 0)
            enemy_try(i, ex[i] + sx, ey[i]);
    }
}

static void enemies_act(void)
{
    int i, dx, dy, dist, seen;
    for (i = 0; i < n_enemies; i++) {
        if (!ealive[i] || game_state != 2)
            continue;
        dx = px - ex[i];
        if (dx < 0) dx = -dx;
        dy = py - ey[i];
        if (dy < 0) dy = -dy;
        dist = dx + dy;
        seen = los_clear(ex[i], ey[i], px, py);
        if (seen && dist <= 7)
            ealert[i] = 1;
        if (!ealert[i])
            continue;
        if (dist <= 1) {
            hurt_player(en_dmg[etype[i]]
                        + rnd(en_dmg_r[etype[i]]));
            continue;
        }
        if (etype[i] == 3) {            /* cao avanca */
            enemy_step(i);
            enemy_step(i);
            continue;
        }
        if (seen && dist <= 7) {
            if (rnd(100) < en_chance[etype[i]])
                hurt_player(en_dmg[etype[i]]
                            + rnd(en_dmg_r[etype[i]]));
            else {
                set_msg("TIRO");
                sfx_boom();
            }
            if (etype[i] == 4 || etype[i] == 2)
                enemy_step(i);
        } else {
            enemy_step(i);
        }
    }
}

static void cycle_weapon(int step)
{
    int tries;
    for (tries = 0; tries < 4; tries++) {
        weapon = (weapon + step) & 3;
        if (weapon <= 1) break;
        if (weapon == 2 && has_mg) break;
        if (weapon == 3 && has_cg) break;
    }
    set_msg(wep_names[weapon]);
    view_dirty = 1;
    hud_dirty = 1;
    sfx_ok();
}

static void update_game(int input)
{
    int pressed;
    pressed = input & ~prev_input;
    prev_input = input;
    if (fire_cd > 0)
        fire_cd--;
    if (gun_flash > 0 && --gun_flash == 0)
        view_dirty = 1;
    if (ev_char == 'Z')
        cycle_weapon(-1);
    else if (ev_char == 'X')
        cycle_weapon(1);
    else if (pressed & MOVE_LEFT) {
        pdir = (pdir + 3) & 3;
        view_dirty = 1;
        hud_dirty = 1;
    } else if (pressed & MOVE_RIGHT) {
        pdir = (pdir + 1) & 3;
        view_dirty = 1;
        hud_dirty = 1;
    } else if (pressed & MOVE_UP) {
        try_move(dir_x[pdir], dir_y[pdir]);
    } else if (pressed & MOVE_DOWN) {
        try_move(-dir_x[pdir], -dir_y[pdir]);
    }
    if (game_state != 2)
        return;
    /* faca/pistola semiautomaticas; metralhadora e
     * chaingun disparam segurando o fogo */
    if (fire_cd == 0 && ((pressed & MOVE_FIRE)
        || (weapon >= 2 && (input & MOVE_FIRE))))
        shoot();
    enemy_timer++;
    if (enemy_timer >= 36) {
        enemy_timer = 0;
        enemies_act();
        if (game_state != 2)
            return;
    }
    if (view_dirty)
        draw_view();
    if (hud_dirty)
        draw_hud();
    if (msg_dirty)
        draw_msg();
}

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
    volatile unsigned char *page =
        (volatile unsigned char *)0x0100;
    memset((void *)page, 0xFF, 256);
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    memset((void *)MC_RECORD, 0, 16);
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
    floor_no = 1;
    health = 100;
    ammo = 8;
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
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help();
            } else if (ev_char == 'M' || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state != 2) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == '\\' || ev_char == '[') {
                if (game_state == 3)
                    next_floor();
                else
                    draw_title();
            }
        } else if (game_state == 2) {
            if (ev_char == 'T') {
                draw_title();
            } else {
                update_game(input);
            }
        }
        frame_wait();
    }
    return 0;
}
