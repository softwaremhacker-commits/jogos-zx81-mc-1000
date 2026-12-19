/*
 * MAZOGS MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * das regras publicamente descritas do classico Mazogs (1982,
 * Don Priestley/Bug-Byte, Sinclair ZX81): um labirinto visto de
 * cima, com personagens grandes e janela de visao que rola sobre
 * um labirinto maior que a tela; buscar o tesouro no fundo do
 * labirinto e voltar com ele ate a entrada, desarmado, fugindo
 * dos Mazogs que perseguem o aventureiro pelos corredores.
 * Espadas escondidas em nichos nas paredes permitem matar um
 * Mazog (a espada quebra no golpe); prisioneiros presos nas
 * paredes, ao serem ouvidos, revelam o caminho com uma trilha
 * de pontos ate o tesouro - ou ate a saida, na volta. Carregando
 * o tesouro as maos ficam cheias: nada de espada na volta.
 * Nenhuma ROM foi baixada e nenhum codigo, desenho ou som do
 * original foi copiado: labirinto (gerado por algoritmo proprio
 * a cada nivel), sprites e sons sao originais, feitos para o
 * hardware do MC-1000. Sequencia 01 do conjunto ZX81 - MC 1000.
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * VERSAO FIEL-COLORIDA SG6: semigrafico 6 do MC6847, grade de
 * 64x48 blocos - exatamente a grade de blocos do ZX81 (32x24
 * celulas de 2x2) - com 4 cores do conjunto CSS=0 (verde/
 * amarelo/azul/vermelho) mais preto, porta 0x80 = 0x60
 * (A/G=0, A/S=1, INT/EXT=1, CSS=0). No MC-1000 de fabrica o
 * A/S e global na porta: a tela inteira e SG6, sem misturar
 * texto com blocos (a mistura e fiacao CoCo/Dragon); placar e
 * mensagens vao em letras de bloco, sem troca de porta no meio
 * do quadro. Cada celula de caractere (2x3 blocos) tem uma cor
 * so, entao as celulas do labirinto tem 4x3 blocos (duas
 * celulas de caractere lado a lado) e a janela mostra 16x12
 * celulas do labirinto de 32x17, rolando com o aventureiro.
 * Personagens grandes em blocos, como no original. O EMU1000
 * so renderiza SG4: esta versao foi testada em harness proprio
 * que decodifica o SG6; no EMU1000 ela aparece como SG4.
 *
 * Motor reaproveitado dos portes provados (Freeway/H.E.R.O./
 * Pitfall!/Canyon Climber MC-1000):
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD), pagina de variaveis 0x0100-0x01FF reinicializada
 *    na partida, placar espelhado em MC_SCOREA/MC_SCOREB e IRQ
 *    da ROM NAO encadeada; IRQ propria de 368 Hz so contando
 *    ticks, movimento compensado por dt.
 *  - Desenho incremental: a janela so e redesenhada quando algo
 *    muda (passo do aventureiro, passo dos Mazogs, interacao,
 *    trilha); HUD e mensagem so quando o valor muda. Nada de
 *    apagar e repintar a cena a cada quadro.
 *  - AY-3-8910 direto, reg7 reescrito a cada varredura da
 *    matriz. Joystick 1 em paralelo a linha Y1 (sobe=I,
 *    desce=Q, esquerda=Y, direita=1, fogo=9): quem comeca
 *    escolhe o modo - fogo = joystick (Q desce), M/espaco =
 *    teclado (Q sobe, A desce, O/P lados). Sem isso Q geraria
 *    sobe+desce e cancelaria.
 *  - Perseguicao e trilha por busca em largura (BFS) a partir
 *    do aventureiro: cada Mazog desce um passo pelo gradiente
 *    de distancia e a trilha segue o mesmo gradiente do alvo
 *    ate o aventureiro.
 *
 * Controles: direcao anda de celula em celula; encostar num
 * nicho de parede pega a espada ou ouve o prisioneiro.
 */

#include <stdint.h>
#include <string.h>
#include <arch/z80.h>

#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#define COL_GREEN   0
#define COL_YELLOW  1
#define COL_BLUE    2
#define COL_RED     3

#define HUD_H       14
#define VIEW_Y      14
#define BOT_Y       174
#define MW          32          /* labirinto: 32x17 celulas */
#define MH          17
#define NCELL       (MW * MH)
#define VW          16          /* janela SG6: 16x12 celulas */
#define VH          12
#define TILE_FLOOR  0
#define TILE_WALL   1
#define TILE_SWORD  2
#define TILE_PRIS   3
#define TILE_EXIT   4
#define NMAZOG      6
#define NSWORD      4
#define NPRIS       4
#define START_CX    1
#define START_CY    9
#define EXIT_CX     0
#define EXIT_CY     9

static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);


struct glyph { char ch; unsigned char rows[5]; };
static const struct glyph font[] = {
    {' ', {0,0,0,0,0}},
    {'0', {7,5,5,5,7}}, {'1', {2,6,2,2,7}}, {'2', {7,1,7,4,7}},
    {'3', {7,1,3,1,7}}, {'4', {5,5,7,1,1}}, {'5', {7,4,7,1,7}},
    {'6', {7,4,7,5,7}}, {'7', {7,1,2,2,2}}, {'8', {7,5,7,5,7}},
    {'9', {7,5,7,1,7}},
    {'A', {2,5,7,5,5}}, {'C', {3,4,4,4,3}},
    {'D', {6,5,5,5,6}}, {'E', {7,4,6,4,7}}, {'F', {7,4,6,4,4}},
    {'G', {3,4,5,5,3}}, {'H', {5,5,7,5,5}}, {'I', {7,2,2,2,7}},
    {'L', {4,4,4,4,7}},
    {'M', {5,7,7,5,5}}, {'N', {5,7,7,7,5}}, {'O', {2,5,5,5,2}},
    {'P', {6,5,6,4,4}}, {'Q', {2,5,5,6,3}}, {'R', {6,5,6,5,5}},
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'V', {5,5,5,5,2}}, {'Y', {5,5,2,2,2}}, {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}}, {'U', {5,5,5,5,7}},
    {'B', {6,5,6,5,6}}, {'J', {7,1,1,5,2}},
    {'Z', {7,1,2,4,7}},
    {0, {0,0,0,0,0}}
};

/* ---- motor SG6: blocos 64x48, VRAM de 512 bytes em 0x8000 ----
 * Byte da celula de caractere (2x3 blocos): bits 7-6 cor do
 * conjunto CSS=0, bits 5-0 blocos acesos (bit0 = superior
 * esquerdo, em ordem de leitura). Fundo sempre preto. */
static const unsigned char block_row[48] = {
    0,0,0,1,1,1,2,2,2,3,3,3,4,4,4,5,5,5,6,6,6,7,7,7,
    8,8,8,9,9,9,10,10,10,11,11,11,12,12,12,13,13,13,14,14,14,15,15,15
};

static void plot_block(int bx, int by, unsigned char color);
#asm
_plot_block:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor
    ld (pb_color),a
    ld a,(ix+6)         ; by
    ld (pb_by),a
    ld a,(ix+8)         ; bx
    ld (pb_bx),a
    pop ix
    cp 64
    ret nc
    ld a,(pb_by)
    cp 48
    ret nc
    ld e,a
    ld d,0
    ld hl,pb_rows
    add hl,de
    ld a,(hl)
    ld (pb_row),a
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(pb_bx)
    srl a
    ld e,a
    ld d,0
    add hl,de
    push hl
    ld a,(pb_row)
    ld b,a
    sla a
    add a,b
    ld b,a
    ld a,(pb_by)
    sub b
    sla a
    ld b,a
    ld a,(pb_bx)
    and 1
    add a,b
    ld b,a
    ld a,1
    inc b
pb_shift:
    dec b
    jr z,pb_mask
    sla a
    jr pb_shift
pb_mask:
    ld b,a
    pop hl
    ld a,(pb_color)
    rrca
    rrca
    or b
    ld c,a
    ld a,(hl)
    and $3F
    or c
    ld (hl),a
    ret
pb_rows: db 0,0,0,1,1,1,2,2,2,3,3,3,4,4,4,5,5,5,6,6,6,7,7,7
         db 8,8,8,9,9,9,10,10,10,11,11,11,12,12,12,13,13,13,14,14,14,15,15,15
pb_bx: db 0
pb_by: db 0
pb_color: db 0
pb_row: db 0
#endasm

static void clear_blocks(int by0, int rows)
{
    unsigned char *p = (unsigned char *)(0x8000 + by0 * 32);
    int i;
    for (i = 0; i < rows * 32; i++)
        p[i] = 0;
}

static void draw_text(int x, int y, const char *s, unsigned char c, int scale)
{
    int r, col, dx, dy;
    const struct glyph *g;
    for (; *s; s++) {
        g = font;
        while (g->ch && g->ch != *s) g++;
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g->rows[r] & (4 >> col))
                    for (dy = 0; dy < scale; dy++)
                        for (dx = 0; dx < scale; dx++)
                            plot_block(x + col * scale + dx,
                                       y + r * scale + dy, c);
        x += 4 * scale;
    }
}

static int text_w(const char *s, int scale)
{
    int n = 0;
    while (s[n])
        n++;
    return n * 4 * scale - scale;
}

static void draw_text_c(int y, const char *s, unsigned char c, int scale)
{
    draw_text((64 - text_w(s, scale)) >> 1, y, s, c, scale);
}

static void draw_num(int x, int y, unsigned int value, int digits, unsigned char c)
{
    static const unsigned int pow10[5] = {10000, 1000, 100, 10, 1};
    char buf[6];
    int i, d;
    for (i = 0; i < digits; i++) {
        d = 0;
        while (value >= pow10[5 - digits + i]) {
            value -= pow10[5 - digits + i];
            d++;
        }
        buf[i] = (char)('0' + d);
    }
    buf[digits] = 0;
    draw_text(x, y, buf, c, 1);
}




#define AY_MIXER 0x5C
/* ---------------- entrada: matriz direta pelo AY ----------------
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-desce=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08 */
static unsigned char scan_line(unsigned char latch)
{
    z80_outp(0x20, 7);
    z80_outp(0x60, AY_MIXER);
    z80_outp(0x20, 14);
    z80_outp(0x60, latch);
    z80_outp(0x20, 15);
    return (unsigned char)~z80_inp(0x40);
}

signed char control_joystick_mode;
static signed char input_fire_joy;
static signed char input_fire_key;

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
    {
        static const unsigned char keys[4][3] = {
            {0x7F, 0x02, MOVE_LEFT},   /* O */
            {0xFE, 0x04, MOVE_RIGHT},  /* P */
            {0xDF, 0x02, MOVE_FIRE},   /* M */
            {0xEF, 0x08, MOVE_FIRE}    /* espaco */
        };
        int i;
        input_fire_key = 0;
        for (i = 0; i < 4; i++)
            if (scan_line(keys[i][0]) & keys[i][1]) {
                input |= keys[i][2];
                if (keys[i][2] == MOVE_FIRE)
                    input_fire_key = 1;
            }
    }
    if (input_fire_key) input |= MOVE_FIRE;
    return input;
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
        if (++guard > 20000U) {
            next_frame = ticks;
            break;
        }
    }
}




/* ---------------- som (AY-3-8910) ----------------
 * Canal A: efeitos. Ruido no canal C: golpe/morte.
 * Mixer 0x5C: IOA saida (bit6=1), IOB entrada (bit7=0), tom A
 * ligado, tons B/C desligados, ruido so no C. A varredura da
 * matriz reescreve este mesmo valor no reg7. */
static signed char sfx_frames;
static unsigned char sfx_kind; /*1 batida 2 espada 3 prisioneiro 4 golpe
                        5 morte 6 tesouro 7 fuga 8 passo*/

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
    sfx_frames = 0;
}

static void sound_off(void)
{
    ay_tone(0, 0, 0);
    ay_noise(16, 0);
    sfx_frames = 0;
}

static const unsigned char sfx_len[9] =
    {0, 6, 24, 36, 16, 44, 36, 64, 3};

static void sfx_start(int kind)
{
    sfx_kind = kind;
    sfx_frames = sfx_len[kind];
}

static void sfx_tick(int dt)
{
    if (sfx_frames <= 0)
        return;
    sfx_frames -= dt;
    if (sfx_frames <= 0) {
        ay_tone(0, 0, 0);
        ay_noise(16, 0);
    } else if (sfx_kind == 1) {
        ay_tone(0, 640, 9);                     /* batida na parede */
    } else if (sfx_kind == 2) {
        ay_tone(0, 150 - ((24 - sfx_frames) >> 2) * 15, 11);
    } else if (sfx_kind == 3) {
        ay_tone(0, 240 - ((36 - sfx_frames) >> 3) * 36, 10);
    } else if (sfx_kind == 4) {
        ay_tone(0, 320 + (16 - sfx_frames) * 30, 12);
        ay_noise(5, 9);                         /* golpe no Mazog */
    } else if (sfx_kind == 5) {
        ay_tone(0, 110 + (44 - sfx_frames) * 13, 12);
        ay_noise(9, 7);                         /* morte */
    } else if (sfx_kind == 6) {
        ay_tone(0, 191 - ((36 - sfx_frames) >> 3) * 30, 11);
    } else if (sfx_kind == 7) {
        ay_tone(0, 255 - ((64 - sfx_frames) >> 3) * 24, 11);
    } else {
        ay_tone(0, 420, 4);                     /* passo */
    }
}

/* ---------------- estado exposto (smoke test le pelo .map) ------- */
unsigned char hero_cx, hero_cy;
unsigned char level_no;
unsigned int score;
signed char lives;
unsigned char has_sword;
unsigned char carrying;
unsigned char mazogs_killed;
unsigned char prisoners_found;
unsigned char swords_found;
unsigned char deaths_count;
unsigned char wins_count;
unsigned char trail_on;
unsigned char trail_cells;
unsigned char treasure_cx, treasure_cy, treasure_on;
unsigned char mazog_cx[NMAZOG], mazog_cy[NMAZOG], mazog_on[NMAZOG];
unsigned char sword_cx[NSWORD], sword_cy[NSWORD];
unsigned char sword_fx[NSWORD], sword_fy[NSWORD];
unsigned char pris_cx[NPRIS], pris_cy[NPRIS];
unsigned char pris_fx[NPRIS], pris_fy[NPRIS];
unsigned char sword_count, pris_count, mazog_count;
unsigned char cam_cx, cam_cy;
signed char msg_id;
unsigned char maze[NCELL];

static unsigned int hi_score;
static signed char facing;
static unsigned char invuln;
static int frame_no;
static int rng_state;
static signed char hero_timer;
static signed char mazog_timer;
static unsigned char mazog_period;
static signed char interact_cooldown;
static int trail_timer;
static unsigned char view_dirty;
static unsigned char drawn_hero_cx, drawn_hero_cy;
static int drawn_mazog_sum;
static unsigned char drawn_treasure_on;
static unsigned char drawn_carrying;

/* Um byte por celula em maze[]: bits 0-2 tipo da celula,
 * bits 3-4 direcao para a celula-mae na busca em largura,
 * bit 5 visitada na busca, bit 6 ponto da trilha. Empacotar
 * tudo num byte e o que faz o labirinto caber nos 16 KB. */
#define CELL_PARENT 0x18
#define CELL_SEEN   0x20
#define CELL_TRAIL  0x40
static unsigned char queue_x[128];
static unsigned char queue_y[128];
static unsigned char bfs_far_x, bfs_far_y, bfs_far_d;

#define cell_idx(x, y) (((y) << 5) + (x))   /* MW = 32 */

static int walkable(int x, int y)
{
    unsigned char t;
    if (x < 0) return 0;
    if (y < 0) return 0;
    if (x >= MW) return 0;
    if (y >= MH) return 0;
    t = maze[cell_idx(x, y)] & 7;
    return t == TILE_FLOOR || t == TILE_EXIT;
}

static int rnd(int n)
{
    /* sem % : o resto inteiro do sccz80 chama a biblioteca de
     * ponto flutuante e custava segundos na geracao do labirinto */
    rng_state = rng_state * 25173 + 13849;
    return (((rng_state >> 8) & 0x7F) * n) >> 7;
}

static void add_score(int points)
{
    score = (unsigned int)((int)score + points);
    if (score > 60000U)
        score = 60000U;
}

static void mirror_score(void)
{
    unsigned int v;
    int c;
    v = score;
    c = 0;
    while (v >= 100 && c < 255) {
        v -= 100;
        c++;
    }
    *(volatile unsigned char *)0x0123 = (unsigned char)c;
    v = hi_score;
    c = 0;
    while (v >= 100 && c < 255) {
        v -= 100;
        c++;
    }
    *(volatile unsigned char *)0x0124 = (unsigned char)c;
}

/* busca em largura a partir de (sx,sy): marca visitadas e a
 * direcao para a celula-mae (gradiente de volta a origem);
 * bfs_far_* guarda a celula alcancavel mais distante */
static const signed char step_dx[4] = {1, -1, 0, 0};
static const signed char step_dy[4] = {0, 0, 1, -1};

static void bfs_from(int sx, int sy);
#asm
; busca em largura: marca CELL_SEEN e a direcao para a celula-mae
; em maze[]; _bfs_far_* = celula alcancavel mais distante.
; Fila circular de 128 em _queue_x/_queue_y.
_bfs_from:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+6)
    ld (bfs_sx),a
    ld a,(ix+4)
    ld (bfs_sy),a
    pop ix
    ld hl,_maze
    ld bc,544
bfs_clear:
    ld a,(hl)
    and $47
    ld (hl),a
    inc hl
    dec bc
    ld a,b
    or c
    jr nz,bfs_clear
    ld a,(bfs_sx)
    ld (_bfs_far_x),a
    ld a,(bfs_sy)
    ld (_bfs_far_y),a
    xor a
    ld (_bfs_far_d),a
    ld (bfs_head),a
    ld (bfs_tail),a
    ld (bfs_depth),a
    ld a,(bfs_sx)
    cp 32
    ret nc
    ld a,(bfs_sy)
    cp 17
    ret nc
    ld a,(bfs_sy)
    ld b,a
    ld a,(bfs_sx)
    ld c,a
    call bfs_ptr
    ld a,(hl)
    and 7
    jr z,bfs_root_ok
    cp 4
    ret nz
bfs_root_ok:
    ld a,(hl)
    or $20
    ld (hl),a
    ld a,(bfs_sx)
    ld hl,_queue_x
    ld (hl),a
    ld a,(bfs_sy)
    ld hl,_queue_y
    ld (hl),a
    ld a,1
    ld (bfs_tail),a
    ld (bfs_level_end),a
bfs_loop:
    ld a,(bfs_head)
    ld b,a
    ld a,(bfs_tail)
    cp b
    ret z
    ld a,(bfs_level_end)
    cp b
    jr nz,bfs_pop
    ld a,(bfs_depth)
    inc a
    ld (bfs_depth),a
    ld a,(bfs_tail)
    ld (bfs_level_end),a
bfs_pop:
    ld a,(bfs_head)
    ld e,a
    ld d,0
    ld hl,_queue_x
    add hl,de
    ld a,(hl)
    ld (bfs_cx),a
    ld hl,_queue_y
    add hl,de
    ld a,(hl)
    ld (bfs_cy),a
    ld a,(bfs_head)
    inc a
    and 127
    ld (bfs_head),a
    xor a
    ld (bfs_i),a
bfs_neigh:
    ld a,(bfs_i)
    cp 4
    jr nc,bfs_loop
    ld e,a
    ld d,0
    ld hl,bfs_dx
    add hl,de
    ld a,(bfs_cx)
    add a,(hl)
    ld (bfs_nx),a
    cp 32
    jr nc,bfs_next
    ld hl,bfs_dy
    add hl,de
    ld a,(bfs_cy)
    add a,(hl)
    ld (bfs_ny),a
    cp 17
    jr nc,bfs_next
    ld a,(bfs_ny)
    ld b,a
    ld a,(bfs_nx)
    ld c,a
    call bfs_ptr
    ld a,(hl)
    bit 5,a
    jr nz,bfs_next
    and 7
    jr z,bfs_walk
    cp 4
    jr nz,bfs_next
bfs_walk:
    push hl
    ld a,(bfs_i)
    xor 1
    sla a
    sla a
    sla a
    or $20
    pop hl
    or (hl)
    ld (hl),a
    ld a,(bfs_tail)
    ld e,a
    ld d,0
    ld hl,_queue_x
    add hl,de
    ld a,(bfs_nx)
    ld (hl),a
    ld hl,_queue_y
    add hl,de
    ld a,(bfs_ny)
    ld (hl),a
    ld a,(bfs_tail)
    inc a
    and 127
    ld (bfs_tail),a
    ld a,(bfs_depth)
    inc a
    ld b,a
    ld a,(_bfs_far_d)
    cp b
    jr nc,bfs_next
    ld a,b
    ld (_bfs_far_d),a
    ld a,(bfs_nx)
    ld (_bfs_far_x),a
    ld a,(bfs_ny)
    ld (_bfs_far_y),a
bfs_next:
    ld a,(bfs_i)
    inc a
    ld (bfs_i),a
    jp bfs_neigh
; entrada b=y, c=x; saida hl=_maze+y*32+x (destroi de)
bfs_ptr:
    ld h,0
    ld l,b
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,_maze
    add hl,de
    ld e,c
    ld d,0
    add hl,de
    ret
bfs_dx: db 1,-1,0,0
bfs_dy: db 0,0,1,-1
bfs_sx: db 0
bfs_sy: db 0
bfs_cx: db 0
bfs_cy: db 0
bfs_nx: db 0
bfs_ny: db 0
bfs_i: db 0
bfs_head: db 0
bfs_tail: db 0
bfs_level_end: db 0
bfs_depth: db 0
#endasm

/* distancia de (x,y) ate a origem da ultima busca, seguindo as
 * celulas-mae, com teto em cap (para nao andar o labirinto todo) */
static int bfs_depth_capped(int x, int y, int cap)
{
    int d = 0, dir;
    while (d < cap) {
        if (!(maze[cell_idx(x, y)] & CELL_SEEN))
            return cap;
        dir = (maze[cell_idx(x, y)] & CELL_PARENT) >> 3;
        if (x == START_CX) {
            if (y == START_CY)
                return d;
        }
        x += step_dx[dir];
        y += step_dy[dir];
        d++;
    }
    return d;
}

/* ---------------- geracao do labirinto ----------------
 * Salas nas coordenadas impares, corredores escavados por
 * retrocesso iterativo (recursive backtracker). Tesouro na
 * celula alcancavel mais distante da entrada; espadas e
 * prisioneiros em paredes com corredor vizinho; Mazogs longe
 * da entrada. Semente muda a cada nivel/partida. */
static void place_mazogs(void)
{
    int i, tries, x, y, ok, j;
    mazog_count = 3 + level_no;
    if (mazog_count > NMAZOG)
        mazog_count = NMAZOG;
    for (i = 0; i < NMAZOG; i++)
        mazog_on[i] = 0;
    bfs_from(START_CX, START_CY);
    for (i = 0; i < mazog_count; i++) {
        for (tries = 0; tries < 150; tries++) {
            x = 15 + rnd(MW - 17);
            y = 1 + rnd(MH - 2);
            if (!walkable(x, y))
                continue;
            if (bfs_depth_capped(x, y, 20) < 20)
                continue;
            ok = 1;
            for (j = 0; j < i; j++) {
                int ddx = mazog_cx[j] - x;
                int ddy = mazog_cy[j] - y;
                if (ddx < 0) ddx = -ddx;
                if (ddy < 0) ddy = -ddy;
                if (ddx + ddy < 6)
                    ok = 0;
            }
            if (!ok)
                continue;
            mazog_cx[i] = x;
            mazog_cy[i] = y;
            mazog_on[i] = 1;
            break;
        }
    }
}

static int far_from_placed(int x, int y)
{
    int i, ddx, ddy;
    for (i = 0; i < sword_count; i++) {
        ddx = sword_cx[i] - x;
        ddy = sword_cy[i] - y;
        if (ddx < 0) ddx = -ddx;
        if (ddy < 0) ddy = -ddy;
        if (ddx + ddy < 5)
            return 0;
    }
    for (i = 0; i < pris_count; i++) {
        ddx = pris_cx[i] - x;
        ddy = pris_cy[i] - y;
        if (ddx < 0) ddx = -ddx;
        if (ddy < 0) ddy = -ddy;
        if (ddx + ddy < 5)
            return 0;
    }
    ddx = treasure_cx - x;
    ddy = treasure_cy - y;
    if (ddx < 0) ddx = -ddx;
    if (ddy < 0) ddy = -ddy;
    if (ddx + ddy < 3)
        return 0;
    return 1;
}

static void place_specials(void)
{
    int kind, tries, x, y, i, fx, fy, placed;
    sword_count = 0;
    pris_count = 0;
    for (kind = 0; kind < 2; kind++) {
        placed = 0;
        for (tries = 0; tries < 200; tries++) {
            if (placed >= NSWORD)
                break;
            x = 1 + rnd(MW - 2);
            y = 1 + rnd(MH - 2);
            if ((maze[cell_idx(x, y)] & 7) != TILE_WALL)
                continue;
            fx = -1;
            fy = -1;
            for (i = 0; i < 4; i++) {
                if (walkable(x + step_dx[i], y + step_dy[i])) {
                    if ((maze[cell_idx(x + step_dx[i],
                                       y + step_dy[i])] & 7)
                            == TILE_FLOOR) {
                        fx = x + step_dx[i];
                        fy = y + step_dy[i];
                    }
                }
            }
            if (fx < 0)
                continue;
            if (fx < 4) {               /* longe da entrada */
                if (fy > START_CY - 3) {
                    if (fy < START_CY + 3)
                        continue;
                }
            }
            if (!far_from_placed(x, y))
                continue;
            if (kind == 0) {
                maze[cell_idx(x, y)] = TILE_SWORD;
                sword_cx[sword_count] = x;
                sword_cy[sword_count] = y;
                sword_fx[sword_count] = fx;
                sword_fy[sword_count] = fy;
                sword_count++;
            } else {
                maze[cell_idx(x, y)] = TILE_PRIS;
                pris_cx[pris_count] = x;
                pris_cy[pris_count] = y;
                pris_fx[pris_count] = fx;
                pris_fy[pris_count] = fy;
                pris_count++;
            }
            placed++;
        }
    }
}

static void gen_maze(void)
{
    int i, sp, cx, cy, nx, ny, dir, start_dir, found;

    for (i = 0; i < NCELL; i++)
        maze[i] = TILE_WALL;
    trail_on = 0;
    trail_cells = 0;

    /* escava corredores a partir da sala da entrada */
    cx = START_CX;
    cy = START_CY;
    maze[cell_idx(cx, cy)] = TILE_FLOOR;
    sp = 0;
    queue_x[sp] = (unsigned char)cx;
    queue_y[sp] = (unsigned char)cy;
    sp++;
    while (sp > 0) {
        cx = queue_x[sp - 1];
        cy = queue_y[sp - 1];
        found = 0;
        start_dir = rnd(4);
        for (i = 0; i < 4; i++) {
            dir = (start_dir + i) & 3;
            nx = cx + step_dx[dir] * 2;
            ny = cy + step_dy[dir] * 2;
            if (nx < 1) continue;
            if (ny < 1) continue;
            if (nx >= MW - 1) continue;
            if (ny >= MH - 1) continue;
            if (maze[cell_idx(nx, ny)] != TILE_WALL)
                continue;
            maze[cell_idx((cx + nx) >> 1, (cy + ny) >> 1)] =
                TILE_FLOOR;
            maze[cell_idx(nx, ny)] = TILE_FLOOR;
            queue_x[sp] = (unsigned char)nx;
            queue_y[sp] = (unsigned char)ny;
            sp++;
            found = 1;
            break;
        }
        if (!found)
            sp--;
    }
    maze[cell_idx(EXIT_CX, EXIT_CY)] = TILE_EXIT;

    /* tesouro: celula mais distante da entrada */
    bfs_from(START_CX, START_CY);
    treasure_cx = bfs_far_x;
    treasure_cy = bfs_far_y;
    treasure_on = 1;

    place_specials();
    place_mazogs();

    hero_cx = START_CX;
    hero_cy = START_CY;
    facing = 1;
    has_sword = 0;
    carrying = 0;
    hero_timer = 0;
    mazog_timer = 40;                   /* respiro na entrada */
    mazog_period = 12 - level_no;
    if (mazog_period < 7)
        mazog_period = 7;
    interact_cooldown = 0;
    view_dirty = 1;
}

/* ---------------- HUD, mensagem e janela ---------------- */
static int hud_score;
static signed char hud_lives, hud_level, hud_status;

static void draw_hud(int force)
{
    int status;
    status = carrying ? 2 : (has_sword ? 1 : 0);
    if (force)
        hud_score = hud_lives = hud_level = hud_status = -1;
    if ((int)score == hud_score && lives == hud_lives
            && level_no == hud_level && status == hud_status)
        return;
    hud_score = (int)score;
    hud_lives = lives;
    hud_level = level_no;
    hud_status = status;
    clear_blocks(0, 2);
    draw_num(0, 0, score, 5, COL_YELLOW);
    draw_text(24, 0, "V", COL_YELLOW, 1);
    draw_num(28, 0, lives, 1, COL_YELLOW);
    draw_text(36, 0, "N", COL_YELLOW, 1);
    draw_num(40, 0, level_no, 2, COL_YELLOW);
    if (status == 2)
        draw_text(52, 0, "TES", COL_YELLOW, 1);
    else if (status == 1)
        draw_text(52, 0, "ESP", COL_YELLOW, 1);
    else
        draw_text(52, 0, "---", COL_YELLOW, 1);
    mirror_score();
}

static const char *msg_table[10] = {
    "ACHE O TESOURO",
    "VOLTE A ENTRADA!",
    "ESPADA!",
    "SIGA A TRILHA!",
    "MAZOG MORTO!",
    "MAOS CHEIAS!",
    "TESOURO! VOLTE!",
    "MAZOG TE PEGOU!",
    "ESCAPOU!",
    "JA TEM ESPADA"
};

static const char *msg_text(int id)
{
    if (id < 0) id = 0;
    if (id > 9) id = 0;
    return msg_table[id];
}

static void draw_msg(void)
{
    clear_blocks(14, 2);
    draw_text_c(42, msg_text(msg_id), COL_GREEN, 1);
}

static void set_msg(int id)
{
    if (msg_id != id) {
        msg_id = id;
        draw_msg();
    }
}

/* Celula do labirinto em SG6: 4x3 blocos = duas celulas de
 * caractere lado a lado, um par de bytes por tipo. Cor nos
 * bits 7-6, blocos nos bits 5-0. */
static const unsigned char tile_bytes[6][2] = {
    {0x08, 0x04},       /* chao: pontos verdes no centro */
    {0xF7, 0xFF},       /* parede: tijolo vermelho */
    {0xF7, 0x75},       /* nicho da espada amarela */
    {0xF7, 0x77},       /* nicho do prisioneiro */
    {0x17, 0x2B},       /* arco verde da entrada */
    {0x68, 0x54}        /* trilha amarela no chao */
};
static const unsigned char spr_chest_b[2] = {0x5F, 0x6F};
static const unsigned char spr_hero_b[2] = {0x5E, 0x6D};
static const unsigned char spr_hero_carry_b[2] = {0x5F, 0x6F};
static const unsigned char spr_mazog_b[2] = {0x37, 0x3B};

static void draw_cell_bytes(int vx, int vy, const unsigned char *b)
{
    unsigned char *p =
        (unsigned char *)(0x8000 + (2 + vy) * 32 + vx * 2);
    p[0] = b[0];
    p[1] = b[1];
}

static void draw_tile(int vx, int vy, int cx, int cy)
{
    unsigned char t = maze[cell_idx(cx, cy)] & 7;
    if (t == TILE_FLOOR) {
        if (trail_on && (maze[cell_idx(cx, cy)] & CELL_TRAIL))
            draw_cell_bytes(vx, vy, tile_bytes[5]);
        else
            draw_cell_bytes(vx, vy, tile_bytes[0]);
    } else {
        draw_cell_bytes(vx, vy, tile_bytes[t]);
    }
}

static int mazog_sum(void)
{
    int i, s = 0;
    for (i = 0; i < NMAZOG; i++)
        if (mazog_on[i])
            s += mazog_cx[i] + mazog_cy[i] * 32 + 1000;
    return s;
}

static int in_view(int cx, int cy)
{
    if (cx < cam_cx) return 0;
    if (cx >= cam_cx + VW) return 0;
    if (cy < cam_cy) return 0;
    if (cy >= cam_cy + VH) return 0;
    return 1;
}

static void draw_view(void)
{
    int vx, vy, i;
    cam_cx = hero_cx - (VW >> 1);
    if (cam_cx < 0) cam_cx = 0;
    if (cam_cx > MW - VW) cam_cx = MW - VW;
    cam_cy = hero_cy - (VH >> 1);
    if (cam_cy < 0) cam_cy = 0;
    if (cam_cy > MH - VH) cam_cy = MH - VH;

    for (vy = 0; vy < VH; vy++) {
        unsigned char *p =
            (unsigned char *)(0x8000 + (2 + vy) * 32);
        for (vx = 0; vx < VW; vx++, p += 2) {
            int cx = cam_cx + vx;
            int cy = cam_cy + vy;
            unsigned char t = maze[cell_idx(cx, cy)] & 7;
            const unsigned char *b = tile_bytes[t];
            if (t == TILE_FLOOR && trail_on
                    && (maze[cell_idx(cx, cy)] & CELL_TRAIL))
                b = tile_bytes[5];
            p[0] = b[0];
            p[1] = b[1];
        }
    }

    if (treasure_on && in_view(treasure_cx, treasure_cy))
        draw_cell_bytes(treasure_cx - cam_cx, treasure_cy - cam_cy,
                        spr_chest_b);
    for (i = 0; i < NMAZOG; i++) {
        if (!mazog_on[i])
            continue;
        if (!in_view(mazog_cx[i], mazog_cy[i]))
            continue;
        draw_cell_bytes(mazog_cx[i] - cam_cx, mazog_cy[i] - cam_cy,
                        spr_mazog_b);
    }
    if (invuln <= 0 || ((frame_no >> 2) & 1) == 0)
        draw_cell_bytes(hero_cx - cam_cx, hero_cy - cam_cy,
                        carrying ? spr_hero_carry_b : spr_hero_b);
    drawn_hero_cx = hero_cx;
    drawn_hero_cy = hero_cy;
    drawn_mazog_sum = mazog_sum();
    drawn_treasure_on = treasure_on;
    drawn_carrying = carrying;
    view_dirty = 0;
}

/* ---------------- regras ---------------- */
static void reveal_trail(void)
{
    int i, cx, cy, dir, steps;
    for (i = 0; i < NCELL; i++)
        maze[i] &= (unsigned char)~CELL_TRAIL;
    trail_cells = 0;
    bfs_from(hero_cx, hero_cy);
    if (carrying) {
        cx = EXIT_CX;
        cy = EXIT_CY;
    } else {
        cx = treasure_cx;
        cy = treasure_cy;
    }
    if (!(maze[cell_idx(cx, cy)] & CELL_SEEN)) {
        trail_on = 0;
        return;
    }
    steps = 0;
    while (steps < NCELL) {
        if (cx == hero_cx) {
            if (cy == hero_cy)
                break;
        }
        maze[cell_idx(cx, cy)] |= CELL_TRAIL;
        trail_cells++;
        dir = (maze[cell_idx(cx, cy)] & CELL_PARENT) >> 3;
        cx += step_dx[dir];
        cy += step_dy[dir];
        steps++;
    }
    trail_on = 1;
    trail_timer = 900;                  /* trilha dura ~30 s */
    view_dirty = 1;
}

static void interact(int tx, int ty)
{
    unsigned char t = maze[cell_idx(tx, ty)] & 7;
    if (t == TILE_SWORD) {
        if (carrying) {
            set_msg(5);
            sfx_start(1);
        } else if (has_sword) {
            set_msg(9);
            sfx_start(1);
        } else {
            has_sword = 1;
            swords_found++;
            add_score(20);
            maze[cell_idx(tx, ty)] =
                (maze[cell_idx(tx, ty)] & 0x78) | TILE_WALL;
            set_msg(2);
            sfx_start(2);
            view_dirty = 1;
        }
    } else if (t == TILE_PRIS) {
        prisoners_found++;
        add_score(50);
        maze[cell_idx(tx, ty)] =
            (maze[cell_idx(tx, ty)] & 0x78) | TILE_WALL;
        reveal_trail();
        set_msg(3);
        sfx_start(3);
    }
}

static void try_step(int dx, int dy)
{
    int nx = hero_cx + dx;
    int ny = hero_cy + dy;
    unsigned char t;
    if (dx != 0)
        facing = dx;
    if (nx < 0) nx = 0;
    if (ny < 0) ny = 0;
    if (nx >= MW) nx = MW - 1;
    if (ny >= MH) ny = MH - 1;
    t = maze[cell_idx(nx, ny)] & 7;
    if (t == TILE_FLOOR || t == TILE_EXIT) {
        hero_cx = nx;
        hero_cy = ny;
        sfx_start(8);
        view_dirty = 1;
    } else if (t == TILE_SWORD || t == TILE_PRIS) {
        if (interact_cooldown <= 0) {
            interact(nx, ny);
            interact_cooldown = 15;
        }
    } else {
        if (interact_cooldown <= 0) {
            sfx_start(1);
            interact_cooldown = 10;
        }
    }
}

/* devolve: 0 normal, 1 morreu, 2 escapou com o tesouro */
static int check_events(void)
{
    int i;
    if (treasure_on && hero_cx == treasure_cx
            && hero_cy == treasure_cy) {
        treasure_on = 0;
        carrying = 1;
        has_sword = 0;                  /* maos cheias */
        add_score(500);
        trail_on = 0;
        trail_cells = 0;
        set_msg(6);
        sfx_start(6);
        view_dirty = 1;
    }
    if (carrying && hero_cx == EXIT_CX && hero_cy == EXIT_CY)
        return 2;
    for (i = 0; i < NMAZOG; i++) {
        if (!mazog_on[i])
            continue;
        if (mazog_cx[i] != hero_cx || mazog_cy[i] != hero_cy)
            continue;
        if (has_sword) {
            mazog_on[i] = 0;
            has_sword = 0;              /* a espada quebra */
            mazogs_killed++;
            add_score(200);
            set_msg(4);
            sfx_start(4);
            view_dirty = 1;
        } else if (invuln <= 0) {
            return 1;
        }
    }
    return 0;
}

static void mazog_step(void)
{
    int i, dir, nx, ny;
    bfs_from(hero_cx, hero_cy);
    for (i = 0; i < NMAZOG; i++) {
        if (!mazog_on[i])
            continue;
        if (mazog_cx[i] == hero_cx) {
            if (mazog_cy[i] == hero_cy)
                continue;
        }
        if (!(maze[cell_idx(mazog_cx[i], mazog_cy[i])] & CELL_SEEN))
            continue;
        dir = (maze[cell_idx(mazog_cx[i], mazog_cy[i])]
               & CELL_PARENT) >> 3;
        nx = mazog_cx[i] + step_dx[dir];
        ny = mazog_cy[i] + step_dy[dir];
        if ((maze[cell_idx(nx, ny)] & 7) == TILE_EXIT)
            continue;               /* Mazog nao sai do labirinto */
        mazog_cx[i] = nx;
        mazog_cy[i] = ny;
        view_dirty = 1;
    }
}

static void wait_frames(int n)
{
    int i;
    for (i = 0; i < n; i++) {
        sfx_tick(1);
        frame_wait();
        frame_no++;
    }
    sound_off();
}

static void refresh_screen(void)
{
    draw_hud(1);
    set_msg(0);
    draw_view();
}

/* joga uma partida; devolve quando acabam as vidas */
static void play_game(void)
{
    score = 0;
    lives = 3;
    level_no = 1;
    mazogs_killed = 0;
    prisoners_found = 0;
    swords_found = 0;
    deaths_count = 0;
    wins_count = 0;
    rng_state = (int)ticks | 1;
    invuln = 0;
    msg_id = -1;
    gen_maze();
    refresh_screen();

    while (lives > 0) {
        int input, dt, result = 0;
        int dx = 0, dy = 0;
        unsigned int now = ticks;
        static unsigned int last_ticks;
        dt = 0;
        while (now - last_ticks >= 12U) {
            last_ticks += 12U;
            dt++;
        }
        if (dt < 1) dt = 1;
        if (dt > 3) dt = 3;
        frame_no++;

        input = read_input();
        if (input & MOVE_LEFT) dx = -1;
        if (input & MOVE_RIGHT) dx = 1;
        if (input & MOVE_UP) dy = -1;
        if (input & MOVE_DOWN) dy = 1;
        if (dx != 0)
            dy = 0;                     /* horizontal tem prioridade */

        if (hero_timer > 0)
            hero_timer -= dt;
        if (dx != 0 || dy != 0) {
            if (hero_timer <= 0) {
                try_step(dx, dy);
                hero_timer = 5;         /* ~6 celulas por segundo */
            }
        } else {
            hero_timer = 0;
        }

        if (mazog_timer > 0)
            mazog_timer -= dt;
        if (mazog_timer <= 0) {
            mazog_step();
            mazog_timer = mazog_period;
        }

        if (interact_cooldown > 0)
            interact_cooldown -= dt;
        if (invuln > 0) {
            invuln -= dt;
            if ((frame_no & 3) == 0)
                view_dirty = 1;         /* piscada */
        }
        if (trail_on) {
            trail_timer -= dt;
            if (trail_timer <= 0) {
                trail_on = 0;
                trail_cells = 0;
                view_dirty = 1;
            }
        }

        result = check_events();

        if (result == 2) {              /* escapou com o tesouro */
            wins_count++;
            add_score(1000);
            set_msg(8);
            sfx_start(7);
            draw_view();
            draw_hud(0);
            wait_frames(70);
            level_no++;
            gen_maze();
            invuln = 60;
            refresh_screen();
            continue;
        }
        if (result == 1) {              /* um Mazog pegou */
            lives--;
            deaths_count++;
            set_msg(7);
            sfx_start(5);
            draw_view();
            draw_hud(0);
            wait_frames(45);
            if (lives <= 0)
                return;
            hero_cx = START_CX;
            hero_cy = START_CY;
            carrying = 0;
            has_sword = 0;
            treasure_on = 1;            /* tesouro volta ao fundo */
            trail_on = 0;
            trail_cells = 0;
            invuln = 90;
            place_mazogs();
            mazog_timer = 40;
            view_dirty = 1;
            refresh_screen();
            continue;
        }

        /* redesenha so o que mudou (inclusive pokes externos) */
        if (hero_cx != drawn_hero_cx) view_dirty = 1;
        if (hero_cy != drawn_hero_cy) view_dirty = 1;
        if (mazog_sum() != drawn_mazog_sum) view_dirty = 1;
        if (treasure_on != drawn_treasure_on) view_dirty = 1;
        if (carrying != drawn_carrying) view_dirty = 1;
        if (view_dirty)
            draw_view();
        draw_hud(0);
        sfx_tick(dt);
        frame_wait();
    }
}

/* ---------------- titulo e fim de jogo -------------------------- */
static void draw_border(void)
{
    int i;
    for (i = 0; i < 64; i++) {
        plot_block(i, 0, COL_RED);
        plot_block(i, 47, COL_RED);
    }
    for (i = 0; i < 48; i++) {
        plot_block(0, i, COL_RED);
        plot_block(63, i, COL_RED);
    }
}

static void draw_sprite_big(int bx, int by, const unsigned char *b)
{
    int half, bit, dx, dy;
    for (half = 0; half < 2; half++)
        for (bit = 0; bit < 6; bit++)
            if (b[half] & (1 << bit))
                for (dy = 0; dy < 2; dy++)
                    for (dx = 0; dx < 2; dx++)
                        plot_block(bx + (half * 2 + (bit & 1)) * 2 + dx,
                                   by + (bit >> 1) * 2 + dy,
                                   (unsigned char)(b[half] >> 6));
}

static void draw_title(void)
{
    level_no = 1;
    score = 0;
    lives = 3;
    rng_state = 12345;
    invuln = 0;
    msg_id = -1;
    gen_maze();
    clear_blocks(0, 16);
    draw_border();
    draw_text_c(3, "MAZOGS", COL_YELLOW, 2);
    draw_text_c(15, "MC-1000 SG6", COL_GREEN, 1);
    draw_sprite_big(14, 22, spr_hero_b);
    draw_sprite_big(28, 22, spr_chest_b);
    draw_sprite_big(42, 22, spr_mazog_b);
    draw_text_c(29, "ACHE O TESOURO", COL_GREEN, 1);
    draw_text_c(34, "VOLTE DESARMADO", COL_GREEN, 1);
    draw_text_c(39, "FUJA DOS MAZOGS", COL_YELLOW, 1);
}

static void title_screen(void)
{
    int input, prev = 0xFFFF;
    draw_title();
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE)) {
                control_joystick_mode =
                    input_fire_joy && !input_fire_key;
                return;
            }
        }
        prev = input;
        frame_wait();
        frame_no++;
        if ((frame_no & 15) == 0) {
            clear_blocks(15, 1);
            if ((frame_no >> 4) & 1)
                draw_text_c(45, "M TECLADO FOGO JOY",
                            COL_YELLOW, 1);
            draw_border();
        }
    }
}

static void game_over_screen(void)
{
    int input, prev = 0xFFFF;
    clear_blocks(0, 16);
    draw_border();
    draw_text_c(6, "FIM DE JOGO", COL_YELLOW, 1);
    draw_text(8, 14, "PONTOS", COL_GREEN, 1);
    draw_num(36, 14, score, 5, COL_YELLOW);
    draw_text(8, 21, "FUGAS", COL_GREEN, 1);
    draw_num(36, 21, wins_count, 2, COL_YELLOW);
    draw_text(8, 28, "RECORDE", COL_GREEN, 1);
    draw_num(40, 28, hi_score, 5, COL_YELLOW);
    if (score >= hi_score && score > 0)
        draw_text_c(35, "NOVO RECORDE!", COL_RED, 1);
    draw_text_c(42, "FOGO VOLTA", COL_GREEN, 1);
    for (;;) {
        input = read_input();
        if (input & MOVE_FIRE) {
            if (!(prev & MOVE_FIRE))
                return;
        }
        prev = input;
        frame_wait();
        frame_no++;
    }
}

/* ---------------- modo de jogo e partida ---------------- */

#define MC_PLAY    ((volatile unsigned char *)0x0104)
#define MC_PLAYMX  ((volatile unsigned char *)0x0105)
#define MC_HEAD    ((volatile unsigned char *)0x0106)
#define MC_RCRDPT  ((volatile unsigned int *)0x0109)
#define MC_RECORD  ((volatile unsigned char *)0x010B)
#define MC_KEY0    ((volatile unsigned char *)0x011B)
#define MC_JOB     ((volatile unsigned char *)0x0120)
#define MC_SCOREA  ((volatile unsigned char *)0x0123)
#define MC_SCOREB  ((volatile unsigned char *)0x0124)
#define MC_SHAPE0  ((volatile unsigned char *)0x0125)
#define MC_JOBM    ((volatile unsigned char *)0x0130)
#define MC_DSNAM   ((volatile unsigned int *)0x0163)
#define MC_DENAM   ((volatile unsigned int *)0x0165)

static void gaming_mode_init(void)
{
    int i;
    volatile unsigned char *page = (volatile unsigned char *)0x0100;
    for (i = 0; i < 256; i++)
        page[i] = 0xFF;             /* musica/shape/etc. desligados */
    *MC_PLAY = 0x01;
    *MC_PLAYMX = 0x01;
    *MC_HEAD = 0x00;
    *MC_RCRDPT = 0x010B;
    for (i = 0; i < 16; i++) {
        MC_RECORD[i] = 0;
        if (i < 4)
            MC_KEY0[i] = 0xFF;
    }
    *MC_JOB = 0xC9;                 /* RET */
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
    *MC_SHAPE0 = 0xFF;
    *MC_JOBM = 0xC9;                /* RET */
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
    __asm__("\tdi\n");
    gaming_mode_init();
    z80_outp(0x80, 0x60);           /* MC6847 SG6: A/G=0 A/S=1 INT/EXT=1 CSS=0 */
    ay_init();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    __asm__("\tei\n");
    for (;;) {
        title_screen();
        play_game();
        if (score > hi_score)
            hi_score = score;
        mirror_score();
        game_over_screen();
    }
    return 0;
}
