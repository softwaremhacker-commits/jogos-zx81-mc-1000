/*
 * SORCERER'S ISLAND (ZX81) MC-1000 - conversao p/ CCE MC-1000
 * ------------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Sorcerer's
 * Island da Psion para o Sinclair ZX81 (cassete Fantasy
 * Games, 1981, lado B; 16K; o jogo maior, depois do
 * Perilous Swamp do lado A): naufrago numa ilha, o jogador
 * deve escapar dela. Ha um mapa detalhado que pode ser
 * chamado a qualquer momento, um vocabulario de cerca de
 * dez palavras, os arredores mostrados a cada turno,
 * monstros, tesouros e outros perigos pelo caminho, e
 * personagens como o Rei dos Ano~es e o Grande Feiticeiro,
 * que podem ajudar na fuga -- ou ser adversarios
 * formidaveis se maltratados; tambem o Galrog. Itens
 * achados importam (os nomes dao pistas do uso), da para
 * viajar sobre a agua com a ajuda certa e, ao achar a
 * Porta Dourada Ornamentada, a saida esta perto.
 * Nenhuma ROM foi baixada e nenhum codigo, texto, desenho
 * ou som original foi copiado; textos em portugues,
 * desenhos, valores numericos e sons sao originais.
 * Adaptacoes declaradas no README (mapa 11x11 sempre
 * visivel, M mostra a legenda, vocabulario em teclas,
 * cadeia de objetivos proprios).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 12 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-11: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, origem 0x0100, entrada 0x0200,
 * pagina de variaveis reinicializada, placar espelhado,
 * IRQ da ROM nao encadeada, tick proprio de 368 Hz),
 * matriz completa do teclado direto pelo AY-3-8910 com
 * reg7 reescrito a cada varredura (entrada digitada).
 * Duas versoes do mesmo fonte, grade logica 128x192: CG6
 * colorida (principal, 128x192, 4 cores CSS=0, porta
 * 0x80 = 0x98; terra verde, agua azul) e fiel
 * monocromatica RG6/HGR (-DVIDEO_RG6=1, 256x192, preto
 * sobre branco, porta 0x80 = 0x9E, CSS=1), como no ZX81,
 * com a agua preta. SG6 nao usado: jogo de mapa, painel e
 * texto digitado (arredores, nomes, quantidades de
 * luta/suborno/oferta e mensagens nao cabem em letras de
 * bloco de 16 colunas junto do mapa 11x11).
 * Limite duro 16 KB: BSS abaixo de $4000 (ver README).
 */

#include <stdint.h>
#include <arch/z80.h>

#ifndef VIDEO_RG6
#define VIDEO_RG6 0
#endif
#if VIDEO_RG6
#define MONO 1
#endif

#if defined(MONO)
/* RG6 fiel: fundo branco, tinta preta, brejo preto */
#define C_BG     1
#define C_TXT    0
#define C_HI     0
#define C_BAD    0
#define C_PANEL  0
#define C_LAND    1
#define C_WATER  0
#define C_MARK   0
#define BG_BYTE  0xFF
#else
/* CG6 CSS=0: 0 verde, 1 amarelo, 2 azul, 3 vermelho */
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     2
#define C_TXT    1
#define C_HI     0
#define C_BAD    3
#define C_PANEL  3
#define C_LAND    0
#define C_WATER  2
#define C_MARK   1
#define BG_BYTE  0xAA
#endif

/* ---------------- desenho basico (grade logica 128x192) -------- */

static void rect_raw(int x, int y, int w, int h, unsigned char c);
#asm
_rect_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor 0..3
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
    ld (rect_pat),a     ; padrao cor*0x55
    ld a,(ix+6)         ; h
    ld (rect_h),a
    ld a,(ix+8)         ; w
    or a
    jp z,rect_done
    ld b,a
    ld a,(ix+12)        ; x
    ld c,a
    add a,b
    dec a               ; x+w-1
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
    ld l,(ix+10)        ; y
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
    if (w <= 0 || h <= 0)
        return;
#ifdef MONO
    rect_raw(x, y, w, h, c ? 3 : 0);
#else
    rect_raw(x, y, w, h, c);
#endif
}

static void clear_screen(void)
{
#ifdef MONO
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 6143
    ld      (hl), 0xFF
    ldir
#endasm
#else
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 6143
    ld      (hl), 0xAA
    ldir
#endasm
#endif
}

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

/* ---------------- fonte 3x5 (desenho proprio do conjunto) ------ */

static const unsigned char font[54][5] = {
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
    {0,7,0,7,0}, {2,2,0,0,0},
};

static const unsigned char *glyph_for(char ch)
{
    static const char punct[] = "-!:$*+.,?/%()><='";
    int i;
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    for (i = 0; punct[i]; i++)
        if (punct[i] == ch)
            return font[37 + i];
    return font[0];
}

static void draw_char_raw(int x, int y, const unsigned char *g,
                          unsigned char c);
#asm
_draw_char_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor mapeada 0..3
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
    ld (dc_pat),a
    ld l,(ix+6)         ; glifo
    ld h,(ix+7)
    ld (dc_glyph),hl
    ld a,(ix+10)        ; x
    ld c,a
    srl a
    srl a
    ld (dc_bx),a
    ld a,c
    and 3
    add a,a
    ld (dc_shift),a     ; 2*off
    ld l,(ix+8)         ; y
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(dc_bx)
    ld e,a
    ld d,0
    add hl,de
    ld (dc_ptr),hl
    ld a,5
    ld (dc_rows),a
dc_row:
    ld hl,(dc_glyph)
    ld a,(hl)
    inc hl
    ld (dc_glyph),hl
    or a
    jr z,dc_next
    ; expande 3 bits para 6 (cada pixel vira 2 bits)
    ld b,a
    ld c,0
    bit 2,b
    jr z,dc_e1
    ld a,c
    or $30
    ld c,a
dc_e1:
    bit 1,b
    jr z,dc_e2
    ld a,c
    or $0C
    ld c,a
dc_e2:
    bit 0,b
    jr z,dc_e3
    ld a,c
    or $03
    ld c,a
dc_e3:
    ; mascara de 16 bits = exp << (10 - 2*off)
    ld h,0
    ld l,c
    ld a,10
    ld b,a
    ld a,(dc_shift)
    ld e,a
    ld a,b
    sub e
    ld b,a
dc_shl:
    dec b
    jp m,dc_shlok
    add hl,hl
    jr dc_shl
dc_shlok:
    ld (dc_mask),hl
    ld hl,(dc_ptr)
    ld a,(dc_mask+1)
    or a
    jr z,dc_lo
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(dc_pat)
    and c
    or b
    ld (hl),a
dc_lo:
    ld a,(dc_mask)
    or a
    jr z,dc_next
    inc hl
    ld c,a
    cpl
    and (hl)
    ld b,a
    ld a,(dc_pat)
    and c
    or b
    ld (hl),a
dc_next:
    ld hl,(dc_ptr)
    ld de,32
    add hl,de
    ld (dc_ptr),hl
    ld a,(dc_rows)
    dec a
    ld (dc_rows),a
    jr nz,dc_row
    pop ix
    ret
dc_pat: db 0
dc_bx: db 0
dc_shift: db 0
dc_rows: db 0
dc_glyph: dw 0
dc_ptr: dw 0
dc_mask: dw 0
#endasm

static void draw_text(int x, int y, const char *s, unsigned char c)
{
#ifdef MONO
    unsigned char mc = c ? 3 : 0;
#else
    unsigned char mc = c;
#endif
    for (; *s; s++) {
        if (x >= 0 && x < 126)
            draw_char_raw(x, y, glyph_for(*s), mc);
        x += 4;
    }
}

static void draw_text_big_c(int y, const char *s, unsigned char c)
{
    int r, col, x = (128 - (slen(s) * 8 - 2)) / 2;
    const unsigned char *g;
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (g[r] & (4 >> col))
                    rect(x + col * 2, y + r * 2, 2, 2, c);
        x += 8;
    }
}

static void txt2(int y, const char *s, unsigned char c)
{
    draw_text(2, y, s, c);
}

static void draw_text_c(int y, const char *s, unsigned char c)
{
    draw_text((128 - (slen(s) * 4 - 1)) / 2, y, s, c);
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

static int draw_num(int x, int y, int value, unsigned char c)
{
    char buf[8];
    num_to_str(buf, value);
    draw_text(x, y, buf, c);
    return slen(buf) * 4;
}

/* ---------------- entrada: matriz completa pelo AY -------------
 * Linha r pelo latch ~(1<<r) no reg 14; leitura no reg 15, bit c
 * = coluna c (ativo em 0). Colunas (EMU1000): col0 @ABCDEFG,
 * col1 HIJKLMNO, col2 PQRSTUVW, col3 XYZ[\]^_ ([ = ENTER,
 * \ = espaco, ] = DEL), col4 01234567, col5 89:;,-./ */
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
static int ev_char;             /* tecla nova (ASCII) ou 0 */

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

static void ay_tone(int period, int vol)
{
    ay_write(0, (unsigned char)(period & 0xFF));
    ay_write(1, (unsigned char)((period >> 8) & 0x0F));
    ay_write(8, (unsigned char)vol);
}

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++) {
        ay_write((unsigned char)(8 + i), 0);
    }
    ay_write(6, 16);
}

static void beep(int period, int vol, int frames)
{
    int i;
    ay_tone(period, vol);
    for (i = 0; i < frames; i++)
        frame_wait();
    ay_tone(0, 0);
}

/* notas: periodo/4, duracao (0 termina) */
static const unsigned char sfx_notes[6][8] = {
    {48,2,32,2,0,0,0,0},                /* ok */
    {125,4,0,0,0,0,0,0},                /* erro */
    {24,1,16,3,0,0,0,0},                /* caixa */
    {96,2,64,2,42,4,0,0},               /* viagem */
    {64,5,48,5,32,5,24,12},             /* fortuna */
    {32,6,48,6,96,14,191,8}             /* falencia */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i] * 4, 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 5) {
        ay_write(6, 12);
        ay_write(10, 8);
        beep(764, 9, 6);
        ay_write(10, 0);
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_coin()    sfx(2)
#define sfx_travel()  sfx(3)
#define sfx_fanfare() sfx(4)
#define sfx_doom()    sfx(5)

/* ---------------- o jogo ----------------------------------------
 * Ilha 11x11 sorteada a cada partida (agua e floresta mudam,
 * itens mudam; caminho por terra garantido ate todos os
 * objetivos). Naufrago na praia sudoeste (X), escape pelo
 * barco (B) alem da Porta Dourada Ornamentada (D), no canto
 * nordeste, cercada de mar. A porta pede a Chave Dourada do
 * Rei dos Ano~es (R): fale com ele e ofereca tesouro. O
 * Galrog (!) guarda a unica passagem por terra ate a porta:
 * lute, suborne (bem tratado, vira aliado e deixa passar),
 * fuja ou use magia. O Grande Feiticeiro (G), se voce levar
 * o Amuleto, ensina o vento favoravel (atravessar a agua),
 * da magias e cura; sem amuleto, vende magia por tesouro.
 * Itens: Jangada (J, atravessa agua), Espada (E, luta rende
 * metade a mais), Amuleto (A, floresta nao fere e o
 * Feiticeiro o reconhece), Pocao (P, tecla U cura 50).
 * Anda 1 casa nas 8 direcoes (Q W E / A D / Z X C); a cada
 * passo, arredores descritos e, muitas vezes, encontro:
 * criatura guardando tesouro (forca escondida, pista de
 * tamanho), L lutar gastando pontos de vida digitados,
 * S subornar oferecendo tesouro digitado, F fugir,
 * M magia. Vocabulario de ~10 verbos em teclas: ANDAR,
 * MAPA/LEGENDA (M), AJUDA (H), ITENS (I), LUTAR (L),
 * SUBORNAR/OFERECER (S), FUGIR (F), MAGIA (M no encontro),
 * FALAR (F com personagem), USAR (U), VOLTAR (V).
 * Valores numericos proprios. */

#define MW 11
#define CELLS 121
/* terreno: 0 terra, 1 agua, 2 floresta, 3 mar (nunca) */

unsigned char game_state;  /* 0 titulo 1 andar 2 encontro 3 quantidade
                    4 mapa 5 ajuda 6 fim 7 personagem
                    8 inventario */
int life;
int treasure;
unsigned char spells;
unsigned char px, py;
unsigned char prev_x, prev_y;
int moves;
unsigned char terrain[CELLS];
unsigned char item_x[4], item_y[4], item_taken[4];
unsigned char has_raft, has_sword, has_amulet, has_key,
    has_potion;
unsigned char vento;               /* ajuda do Feiticeiro p/ agua */
unsigned char king_x, king_y;
unsigned char sorc_x, sorc_y;
unsigned char galrog_x, galrog_y, galrog_done;
unsigned char sorcerer_done;
unsigned char door_x, door_y, door_open;
unsigned char exit_x, exit_y;
unsigned char npc_kind;            /* 1 rei, 2 feiticeiro */
unsigned char mon_kind;            /* 0-7 criatura, 8 Galrog */
unsigned char mon_strength;
unsigned char mon_treasure;
unsigned char mon_greed;
unsigned char end_kind;            /* 1 vitoria 2 morte */
int score;
int hi_score;

static unsigned char prompt_kind;  /* 1 lutar 2 subornar 3 rei 4 feit. */
static char qty_buf[6];
static unsigned char qty_len;
static char msg1[40], msg2[32];
static unsigned int rng_state;

static const char *mon_names[9] = {
    "OGRO", "TROLL", "HIDRA", "GOBLIN",
    "BRUXA", "LOBO", "SERPENTE", "ESPECTRO", "GALROG"
};
static const char *item_names[4] = {
    "JANGADA", "ESPADA", "AMULETO", "POCAO"
};
static const char item_letters[5] = "JEAP";

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static void set_msg(const char *a, const char *b)
{
    scopy(msg1, a);
    scopy(msg2, b);
}

static void scat_num(char *buf, int value)
{
    char n[8];
    num_to_str(n, value);
    scat(buf, n);
}

static void mirror_score(void)
{
    *(volatile unsigned char *)0x0123 =
        (unsigned char)(treasure & 0xFF);
    *(volatile unsigned char *)0x0124 =
        (unsigned char)(treasure >> 8);
}

static int iabs(int v)
{
    return v < 0 ? -v : v;
}

static int cell_terrain(int x, int y)
{
    return terrain[y * MW + x];
}

static int same(int x, int y, int a, int b)
{
    return x == a && y == b;
}

static int is_special(int x, int y)
{
    int i;
    if (same(x, y, 0, 10) || same(x, y, king_x, king_y)
        || same(x, y, sorc_x, sorc_y)
        || same(x, y, galrog_x, galrog_y)
        || same(x, y, door_x, door_y)
        || same(x, y, exit_x, exit_y))
        return 1;
    for (i = 0; i < 4; i++)
        if (same(x, y, item_x[i], item_y[i]))
            return 1;
    return 0;
}

/* caminho por terra da praia ate (tx,ty)? busca em largura.
 * Passavel: terra/floresta (agua e mar nao). */
static int path_to(int tx, int ty)
{
    static unsigned char seen[CELLS];
    static unsigned char queue[CELLS];
    int head = 0, tail = 0, i, x, y, t;
    for (i = 0; i < CELLS; i++)
        seen[i] = 0;
    queue[tail++] = 10 * MW;
    seen[10 * MW] = 1;
    while (head < tail) {
        i = queue[head++];
        y = 0;
        t = i;
        while (t >= MW) {
            t -= MW;
            y++;
        }
        x = t;
        if (x == tx && y == ty)
            return 1;
        if (x > 0 && !seen[i - 1]
            && terrain[i - 1] != 1 && terrain[i - 1] != 3) {
            seen[i - 1] = 1;
            queue[tail++] = (unsigned char)(i - 1);
        }
        if (x < 10 && !seen[i + 1]
            && terrain[i + 1] != 1 && terrain[i + 1] != 3) {
            seen[i + 1] = 1;
            queue[tail++] = (unsigned char)(i + 1);
        }
        if (y > 0 && !seen[i - MW]
            && terrain[i - MW] != 1 && terrain[i - MW] != 3) {
            seen[i - MW] = 1;
            queue[tail++] = (unsigned char)(i - MW);
        }
        if (y < 10 && !seen[i + MW]
            && terrain[i + MW] != 1 && terrain[i + MW] != 3) {
            seen[i + MW] = 1;
            queue[tail++] = (unsigned char)(i + MW);
        }
    }
    return 0;
}

static int all_paths(void)
{
    int i;
    if (!path_to(king_x, king_y) || !path_to(sorc_x, sorc_y)
        || !path_to(galrog_x, galrog_y)
        || !path_to(door_x, door_y))
        return 0;
    for (i = 0; i < 4; i++)
        if (!path_to(item_x[i], item_y[i]))
            return 0;
    return 1;
}

static void clear_corridor(int tx, int ty)
{
    int x = 0, y = 10;
    while (x != tx || y != ty) {
        if (terrain[y * MW + x] != 3)
            terrain[y * MW + x] = 0;
        if (x < tx) x++;
        else if (x > tx) x--;
        if (y < ty) y++;
        else if (y > ty) y--;
    }
    if (terrain[ty * MW + tx] != 3)
        terrain[ty * MW + tx] = 0;
}

/* ---------------- desenho das telas ---------------------------- */

static void draw_cell(int x, int y, int ox, int oy, int cell)
{
    int cx = ox + x * cell;
    int cy = oy + y * cell;
    int t = cell_terrain(x, y);
    if (t == 1 || t == 3) {
#ifdef MONO
        rect(cx, cy, cell, cell, C_WATER);
#else
        rect(cx + 1, cy + cell / 2, cell - 2, 1, C_TXT);
#endif
    } else {
#ifndef MONO
        rect(cx, cy, cell, cell, C_LAND);
#endif
        if (t == 2)
            rect(cx + 1, cy + 1, 1, 3, C_BAD);
    }
}

static int mg_ox, mg_oy, mg_cell;
static void draw_marker(int x, int y, char ch, unsigned char c)
{
    char letter[2];
    letter[0] = ch;
    letter[1] = 0;
    draw_text(mg_ox + x * mg_cell + mg_cell / 2 - 1,
              mg_oy + y * mg_cell + mg_cell / 2 - 2, letter, c);
}

static void draw_map_grid(int ox, int oy, int cell)
{
    int x, y, i;
    mg_ox = ox;
    mg_oy = oy;
    mg_cell = cell;
    for (y = 0; y < MW; y++)
        for (x = 0; x < MW; x++)
            draw_cell(x, y, ox, oy, cell);
    for (i = 0; i <= MW; i++) {
        rect(ox + i * cell, oy, 1, MW * cell + 1, C_PANEL);
        rect(ox, oy + i * cell, MW * cell + 1, 1, C_PANEL);
    }
    draw_marker(exit_x, exit_y, 'B', C_TXT);
    draw_marker(door_x, door_y, 'D', C_TXT);
    if (!galrog_done)
        draw_marker(galrog_x, galrog_y, '!', C_BAD);
    draw_marker(king_x, king_y, 'R', C_TXT);
    draw_marker(sorc_x, sorc_y, 'G', C_TXT);
    for (i = 0; i < 4; i++)
        if (!item_taken[i])
            draw_marker(item_x[i], item_y[i],
                        item_letters[i], C_TXT);
    draw_marker(px, py, 'X', C_MARK);
}

static void draw_title(void)
{
    static const char *lines[] = {
        "NAUFRAGO: ESCAPE DA ILHA!",
        "REI (R): CHAVE DA PORTA D",
        "GALROG (!) NA PASSAGEM",
        "ANDA: Q W E / A D / Z X C",
        "M MAPA H AJUDA I ITENS",
        "MARCELO COELHO SILVA",
        "OAB-ES 28266"
    };
    int i;
    clear_screen();
    draw_text_big_c(6, "SORCERER'S", C_TXT);
    draw_text_big_c(20, "ISLAND", C_HI);
    for (i = 0; i < 7; i++)
        draw_text_c(40 + i * 10, lines[i],
                    i == 5 ? C_HI : C_TXT);
    if (hi_score > 0) {
        draw_text(34, 148, "RECORDE", C_HI);
        draw_num(66, 148, hi_score, C_TXT);
    }
    draw_text_c(172, "ENTER COMECA", C_HI);
}

static const char *size_hint(void)
{
    if (mon_strength < 14)
        return "PEQUENA";
    if (mon_strength < 24)
        return "MEDIA";
    return "ENORME";
}

static void draw_prompt_line(void)
{
    char buf[32];
    rect(0, 140, 128, 18, C_BG);
    scopy(buf, prompt_kind == 1 ? "LUTAR: VIDA "
               : prompt_kind == 2 ? "SUBORNO: TESOURO "
               : "OFERECER: ");
    scat(buf, qty_buf);
    scat(buf, "_ ENTER");
    txt2(142, buf, C_HI);
    txt2(150, "DEL APAGA X CANCELA", C_TXT);
}

static void draw_monster_line(void)
{
    char buf[32];
    scopy(buf, mon_names[mon_kind]);
    scat(buf, " ");
    scat(buf, size_hint());
    scat(buf, " GUARDA ");
    scat_num(buf, mon_treasure);
    txt2(124, buf, C_BAD);
}

static void draw_main(void)
{
    char items[48];
    clear_screen();
    txt2(2, "SORCERER'S ISLAND", C_TXT);
    draw_map_grid(2, 12, 8);
    draw_text(94, 14, "VIDA", C_HI);
    draw_num(94, 22, life, life < 50 ? C_BAD : C_TXT);
    draw_text(94, 34, "TESOURO", C_HI);
    draw_num(94, 42, treasure, C_TXT);
    draw_text(94, 54, "MAGIA", C_HI);
    draw_num(94, 62, spells, C_TXT);
    draw_text(94, 74, "PASSOS", C_HI);
    draw_num(94, 82, moves, C_TXT);
    txt2(104, msg1, C_TXT);
    txt2(112, msg2, C_TXT);
    if (game_state == 2) {
        draw_monster_line();
        txt2(132, "L LUTAR S SUBORNO F FUGIR", C_HI);
        txt2(140, spells > 0 ? "M MAGIA" : "SEM MAGIA", C_HI);
    } else if (game_state == 3) {
        if (prompt_kind <= 2)
            draw_monster_line();
        else if (prompt_kind == 3)
            txt2(124, "REI DOS ANOES (R)", C_BAD);
        else
            txt2(124, "FEITICEIRO (G)", C_BAD);
        draw_prompt_line();
    } else if (game_state == 7) {
        if (npc_kind == 1)
            txt2(124, "REI DOS ANOES (R)", C_BAD);
        else
            txt2(124, "FEITICEIRO (G)", C_BAD);
        txt2(132, "F FALAR S OFERECER V", C_HI);
    } else {
        txt2(124, "QWE/AD/ZXC ANDA", C_HI);
        txt2(132, "M MAPA H AJUDA I ITENS U", C_TXT);
    }
    scopy(items, "ITENS:");
    if (has_raft) scat(items, " JANGADA");
    if (has_sword) scat(items, " ESPADA");
    if (has_amulet) scat(items, " AMULETO");
    if (has_key) scat(items, " CHAVE");
    if (has_potion) scat(items, " POCAO");
    if (vento) scat(items, " VENTO");
    if (slen(items) == 6)
        scat(items, " NENHUM");
    if (slen(items) > 31)
        items[31] = 0;
    txt2(160, items, C_TXT);
    txt2(172, !has_key ? "OBJ: CHAVE DO REI R"
              : !door_open ? "OBJ: PORTA DOURADA D"
              : "OBJ: BARCO B!", C_HI);
}

static void draw_end(void)
{
    clear_screen();
    if (end_kind == 1) {
        draw_text_big_c(20, "ESCAPOU!", C_HI);
        draw_text_c(42, "O BARCO DEIXA A ILHA!", C_TXT);
    } else {
        draw_text_big_c(20, "MORTE", C_BAD);
        draw_text_c(42, "SEM PONTOS DE VIDA...", C_TXT);
    }
    draw_text(30, 76, "TESOURO", C_HI);
    draw_num(70, 76, treasure, C_TXT);
    draw_text(30, 92, "VIDA", C_HI);
    draw_num(70, 92, life > 0 ? life : 0, C_TXT);
    draw_text(30, 108, "PONTOS", C_HI);
    draw_num(70, 108, score, C_TXT);
    draw_text(30, 124, "RECORDE", C_HI);
    draw_num(70, 124, hi_score, C_TXT);
    draw_text_c(160, "ENTER: TITULO", C_HI);
}

static void say(const char *a, const char *b, int kind)
{
    set_msg(a, b);
    if (kind >= 0)
        sfx(kind);
    draw_main();
}

static void end_game(int kind)
{
    end_kind = kind;
    game_state = 6;
    score = treasure;
    if (kind == 1)
        score += life + spells * 25 + 150;
    if (score > hi_score)
        hi_score = score;
    mirror_score();
    draw_end();
    if (kind == 1)
        sfx_fanfare();
    else
        sfx_doom();
}

static int check_death(void)
{
    if (life <= 0) {
        life = 0;
        end_game(2);
        return 1;
    }
    return 0;
}

static void place_terrain(int t, int count)
{
    int placed = 0, x, y;
    while (placed < count) {
        x = (int)(rng() & 15);
        y = (int)(rng() & 15);
        if (x >= MW || y >= MW)
            continue;
        if (terrain[y * MW + x] != 0 || is_special(x, y))
            continue;
        terrain[y * MW + x] = (unsigned char)t;
        placed++;
    }
}

static void new_game(void)
{
    int i, tries, x, y;
    rng_state = (unsigned int)(ticks * 977U + 424243U);
    px = prev_x = 0;
    py = prev_y = 10;
    galrog_x = 8;
    galrog_y = door_y = exit_y = 0;
    door_x = 9;
    exit_x = 10;
    king_x = 1 + (int)(rng() & 3);
    king_y = (int)(rng() & 3);
    sorc_x = 7 + (int)(rng() & 3);
    sorc_y = 7 + (int)(rng() & 3);
    for (tries = 0; tries < 80; tries++) {
        for (i = 0; i < CELLS; i++)
            terrain[i] = 0;
        terrain[MW + 10] = 3;   /* mar em volta da saida */
        terrain[MW + 9] = 3;
        terrain[MW + 8] = 3;
        for (i = 0; i < 4; i++) {
            item_taken[i] = 0;
            item_x[i] = 99;
            item_y[i] = 99;
        }
        place_terrain(1, 16);
        place_terrain(2, 12);
        for (i = 0; i < 4; i++) {
            while (item_x[i] == 99) {
                x = (int)(rng() & 15);
                y = (int)(rng() & 15);
                if (x >= MW || y >= MW)
                    continue;
                if (terrain[y * MW + x] != 0
                    || is_special(x, y))
                    continue;
                if (iabs(x) + iabs(y - 10) < 4)
                    continue;
                item_x[i] = (unsigned char)x;
                item_y[i] = (unsigned char)y;
            }
        }
        if (all_paths())
            break;
    }
    if (!all_paths()) {
        clear_corridor(king_x, king_y);
        clear_corridor(sorc_x, sorc_y);
        clear_corridor(galrog_x, galrog_y);
        for (i = 0; i < 4; i++)
            clear_corridor(item_x[i], item_y[i]);
        terrain[door_x] = 0;
    }
    life = 260;
    treasure = 0;
    spells = 1;
    moves = 0;
    has_raft = has_sword = has_amulet = has_key = 0;
    has_potion = vento = galrog_done = 0;
    sorcerer_done = door_open = npc_kind = 0;
    end_kind = score = mon_kind = 0;
    mon_strength = mon_treasure = mon_greed = 0;
    game_state = 1;
    mirror_score();
    say("NA PRAIA (X).",
        "CHAVE R, PORTA D, BARCO B.", -1);
}

static void win_encounter(const char *how)
{
    char buf[40];
    treasure += mon_treasure;
    if (mon_kind == 8)
        galrog_done = 1;
    scopy(buf, how);
    scat(buf, " TESOURO +");
    scat_num(buf, mon_treasure);
    scat(buf, ".");
    if ((int)(rng() & 127) < 26) {
        spells++;
        set_msg(buf, "MAGIA ACHADA!");
    } else if (mon_kind == 8) {
        set_msg(buf, "PORTA (D) LIVRE!");
    } else {
        set_msg(buf, "SIGA.");
    }
    game_state = 1;
    mirror_score();
    draw_main();
}

static void start_encounter(void)
{
    int roll = (int)(rng() & 127);
    if (roll < 32) {
        int t = cell_terrain(px, py);
        game_state = 1;
        say(t == 1 ? "SOBRE A AGUA."
                  : t == 2 ? "FLORESTA."
                  : "TERRA FIRME.",
            "VEJA O MAPA (M).", -1);
        return;
    }
    if (roll < 51) {
        if (rng() & 1) {
            life += 25;
            if (life > 300)
                life = 300;
            set_msg("FONTE! VIDA +25.", "QUE SORTE!");
        } else {
            spells++;
            set_msg("PERGAMINHO:", "MAGIA +1.");
        }
        game_state = 1;
        mirror_score();
        sfx_coin();
        draw_main();
        return;
    }
    mon_kind = (int)(rng() & 7);
    mon_strength = 6 + (int)(rng() & 31);
    mon_treasure = 15 + (int)(rng() & 63) + (int)(rng() & 31);
    mon_greed = (mon_treasure >> 2) + (int)(rng() & 15);
    game_state = 2;
        say("CRIATURA!",
            "L LUTAR S SUBORNO F FUGIR", 1);
}

static void start_galrog(void)
{
    mon_kind = 8;
    mon_strength = 55;
    mon_treasure = 120;
    mon_greed = 70;
    game_state = 2;
        say("GALROG NA PASSAGEM!",
            "BEM TRATADO, ALIADO.", 1);
}

static void pickup_item(int i)
{
    static const char *desc[4] = {
        "ATRAVESSA AGUA.",
        "LUTA RENDE +METADE.",
        "LEVE AO FEIT. (G).",
        "U: CURA 50."
    };
    char buf[32];
    item_taken[i] = 1;
    if (i == 0)
        has_raft = 1;
    else if (i == 1)
        has_sword = 1;
    else if (i == 2)
        has_amulet = 1;
    else
        has_potion = 1;
    scopy(buf, "ACHOU: ");
    scat(buf, item_names[i]);
    scat(buf, "!");
    game_state = 1;
    say(buf, desc[i], 2);
}

static void do_move(int dx, int dy)
{
    int nx = px + dx;
    int ny = py + dy;
    int t, i;
    if (nx < 0 || nx >= MW || ny < 0 || ny >= MW) {
        say("BEIRA DA ILHA.",
                "SO MAR POR AI.", 1);
        return;
    }
    t = cell_terrain(nx, ny);
    if (t == 3) {
        say("MAR BRAVO!",
                "NEM JANGADA PASSA.", 1);
        return;
    }
    if (t == 1 && !has_raft && !vento) {
        say("AGUA FUNDA!",
                "JANGADA OU VENTO (G).", 1);
        return;
    }
    if (nx == door_x && ny == door_y && !has_key) {
        say("PORTA TRANCADA.",
                "CHAVE: REI DOS ANOES (R).", 1);
        return;
    }
    prev_x = px;
    prev_y = py;
    px = nx;
    py = ny;
    moves++;
    if (px == exit_x && py == exit_y) {
        end_game(1);
        return;
    }
    if (px == door_x && py == door_y) {
        door_open = 1;
        game_state = 1;
        say("PORTA ABERTA!",
                "BARCO (B)!", 4);
        return;
    }
    if (px == galrog_x && py == galrog_y && !galrog_done) {
        start_galrog();
        return;
    }
    if (px == king_x && py == king_y) {
        npc_kind = 1;
        game_state = 7;
        say("O REI DOS ANOES OLHA.",
                "F FALAR S OFERECER V", 0);
        return;
    }
    if (px == sorc_x && py == sorc_y) {
        npc_kind = 2;
        game_state = 7;
        say("O FEITICEIRO SORRI.",
                "F FALAR S OFERECER V", 0);
        return;
    }
    for (i = 0; i < 4; i++)
        if (!item_taken[i] && px == item_x[i]
            && py == item_y[i]) {
            pickup_item(i);
            return;
        }
    if (t == 2 && !has_amulet) {
        life -= 3;
        set_msg("ESPINHOS!",
                "VIDA -3.");
        game_state = 1;
        sfx_bad();
        if (check_death())
            return;
        draw_main();
        return;
    }
    start_encounter();
}

static int qty_value(void)
{
    int i, v = 0;
    for (i = 0; i < qty_len; i++)
        v = v * 10 + (qty_buf[i] - '0');
    return v;
}

static void do_fight(int amount)
{
    char buf[32];
    int effective;
    if (amount < 1 || amount > life) {
        game_state = 2;
        say("INVALIDO.",
                "1 A SUA VIDA.", 1);
        return;
    }
    life -= amount;
    effective = amount;
    if (has_sword)
        effective += amount >> 1;
    if (effective >= mon_strength) {
        sfx_coin();
        win_encounter(mon_kind == 8 ? "GALROG VENCIDO!"
                                    : "VITORIA NA LUTA!");
        return;
    }
    life -= 5;
    scopy(buf, "FRACO! VIDA -");
    scat_num(buf, amount + 5);
    scat(buf, ".");
    set_msg(buf, "MAIS FORCA!");
    game_state = 2;
    sfx_bad();
    if (check_death())
        return;
    draw_main();
}

static void do_bribe(int amount)
{
    if (amount < 1 || amount > treasure) {
        game_state = 2;
        say("OFERTA INVALIDA.",
                "NAO TEM ISSO.", 1);
        return;
    }
    treasure -= amount;
    mirror_score();
    if (amount >= mon_greed) {
        if (mon_kind == 8) {
            galrog_done = 1;
            set_msg("GALROG ACEITOU:",
                    "ALIADO! LIVRE.");
        } else {
            set_msg("ACEITOU.",
                    "SUMIU NA MATA.");
        }
        game_state = 1;
        sfx_ok();
    draw_main();
        return;
    }
    life -= 8;
    set_msg("RECUSOU E MORDEU!",
            "VIDA -8.");
    game_state = 2;
    sfx_bad();
    if (check_death())
        return;
    draw_main();
}

static void do_run(void)
{
    if ((int)(rng() & 127) < 83) {
        px = prev_x;
        py = prev_y;
        game_state = 1;
        say("FUGA!",
                "VOLTOU, SEM TESOURO.", 3);
        return;
    }
    life -= 5 + (mon_strength >> 2);
    set_msg("PEGARAM VOCE!",
            "VIDA CAIU.");
    game_state = 2;
    sfx_bad();
    if (check_death())
        return;
    draw_main();
}

static void do_spell(void)
{
    if (spells <= 0) {
        say("SEM MAGIA!", "LUTE/SUBORNE/FUJA.", 1);
        return;
    }
    spells--;
    sfx_fanfare();
    win_encounter(mon_kind == 8 ? "MAGIA! GALROG DORME."
                                : "MAGIA! VIROU SAPO.");
}

static void npc_talk(void)
{
    if (npc_kind == 1) {
        if (has_key)
            say("REI: TEM A CHAVE.",
                    "VA A PORTA (D).", 0);
        else
            say("REI: CHAVE POR",
                    "60 TESOURO (S).", 0);
        return;
    }
    if (sorcerer_done) {
        say("FEIT.: O VENTO",
                "E SEU!", 0);
        return;
    }
    if (has_amulet) {
        sorcerer_done = 1;
        vento = 1;
        spells += 2;
        life += 30;
        if (life > 300)
            life = 300;
        say("AMULETO! VENTO,",
                "MAGIA+2 VIDA+30.", 4);
        return;
    }
    say("FEIT.: AMULETO",
            "(A) OU 40 (S).", 0);
}

static void npc_offer(int amount)
{
    int price = npc_kind == 1 ? 60 : 40;
    game_state = 7;
    if (amount < 1 || amount > treasure) {
        say("OFERTA INVALIDA.", "NAO TEM ISSO.", 1);
        return;
    }
    if ((npc_kind == 1 && has_key)
        || (npc_kind == 2 && sorcerer_done)) {
        say("NADA MAIS.", "GUARDE O TESOURO.", 0);
        return;
    }
    treasure -= amount;
    mirror_score();
    if (amount >= price) {
        if (npc_kind == 1) {
            has_key = 1;
            say("CHAVE SUA!", "VA A PORTA (D).", 4);
        } else {
            spells++;
            say("MAGIA ENSINADA.", "MAGIA +1.", 4);
        }
        return;
    }
    if (npc_kind == 1) {
        life -= 5;
        set_msg("REI OFENDIDO!", "VIDA -5.");
        sfx_bad();
        if (check_death())
            return;
        draw_main();
    } else
        say("FEIT. RI: FICOU", "C/ OFERTA: 40.", 1);
}

static void use_potion(void)
{
    if (!has_potion) {
        say("SEM POCAO.", "ACHE A POCAO (P).", 1);
        return;
    }
    has_potion = 0;
    life += 50;
    if (life > 300)
        life = 300;
    say("POCAO! VIDA +50.",
            "MAR E MEL.", 2);
}

/* ---------------- entrada por estado --------------------------- */

static void start_prompt(int kind)
{
    prompt_kind = kind;
    qty_len = 0;
    qty_buf[0] = 0;
    game_state = 3;
    draw_main();
}

static void handle_key(int ch)
{
    if (game_state == 0 || game_state == 6) {
        if (ch == '[' || ch == '\\'
            ) {
            if (game_state == 0)
                new_game();
            else if (game_state == 6) {
                game_state = 0;
                draw_title();
            }
        }
        return;
    }
    if (game_state == 1) {
        static const char dirs[9] = "QWEADZXC";
        static const char dxs[8] = {-1,0,1,-1,1,-1,0,1};
        static const char dys[8] = {-1,-1,-1,0,0,1,1,1};
        int i;
        for (i = 0; i < 8; i++)
            if (ch == dirs[i]) {
                do_move(dxs[i], dys[i]);
                return;
            }
        if (ch == 'M')
            say("R REI G FEIT. ! GALROG",
                "D PORTA B BARCO J/E/A/P", -1);
        else if (ch == 'H') {
            say("L LUTAR S SUBORNO F FUGIR",
                "M MAGIA F FALAR S OFERECER", -1);
        } else if (ch == 'I') {
            say("ITENS ABAIXO.",
                    "J/E/A/P/C/V", -1);
        } else if (ch == 'U')
            use_potion();
        return;
    }
    if (game_state == 2) {
        if (ch == 'L')
            start_prompt(1);
        else if (ch == 'S')
            start_prompt(2);
        else if (ch == 'F')
            do_run();
        else if (ch == 'M')
            do_spell();
        return;
    }
    if (game_state == 7) {
        if (ch == 'F')
            npc_talk();
        else if (ch == 'S')
            start_prompt(npc_kind == 1 ? 3 : 4);
        else if (ch == 'V' || ch == '[') {
            px = prev_x;
            py = prev_y;
            game_state = 1;
            say("VOLTOU.", "SIGA.", -1);
        }
        return;
    }
    if (game_state == 3) {
        if (ch >= '0' && ch <= '9') {
            if (qty_len < 4) {
                qty_buf[qty_len++] = (char)ch;
                qty_buf[qty_len] = 0;
                draw_prompt_line();
            }
        } else if (ch == ']') {
            if (qty_len > 0)
                qty_len--;
                qty_buf[qty_len] = 0;
            draw_prompt_line();
        } else if (ch == 'X') {
            set_msg("CANCELADO.", "DECIDA.");
            game_state = prompt_kind <= 2 ? 2 : 7;
            draw_main();
        } else if (ch == '[') {
            if (prompt_kind == 1)
                do_fight(qty_value());
            else if (prompt_kind == 2)
                do_bribe(qty_value());
            else
                npc_offer(qty_value());
        }
        return;
    }
}

/* ---------------- modo de jogo e partida ---------------- */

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
    __asm__("\tdi\n");
    gaming_mode_init();
#if VIDEO_RG6
    z80_outp(0x80, 0x9E);
#else
    z80_outp(0x80, 0x98);
#endif
    ay_init();
    *(unsigned char *)0x0038 = 0xC3;
    *(unsigned int *)0x0039 = (unsigned int)tick_isr;
    ticks = 0;
    next_frame = 0;
    __asm__("\tei\n");
    draw_title();
    for (;;) {
        poll_input();
        if (ev_char)
            handle_key(ev_char);
        frame_wait();
    }
    return 0;
}
