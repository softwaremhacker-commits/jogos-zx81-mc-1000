/*
 * PERILOUS SWAMP (ZX81) MC-1000 - conversao para o CCE MC-1000
 * ------------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Perilous
 * Swamp da Psion para o Sinclair ZX81 (cassete Fantasy
 * Games, 1981, lado A; 16K): num tabuleiro 9x9 que
 * representa o pantano, o jogador (X) deve resgatar a
 * princesa (*) das garras de um mago maligno e voltar em
 * seguranca, movendo-se uma casa por vez em qualquer
 * direcao (inclusive diagonais), sem atravessar as casas
 * pretas de brejo, so pelas casas secas. Comeca com pontos
 * de vida; a cada passo encontra uma criatura guardando
 * tesouro, com forca propria, e escolhe lutar (decidindo
 * quantos pontos de forca gastar), subornar ou fugir;
 * magias podem ser encontradas e usadas. O mapa pode ser
 * chamado a qualquer momento e muda a cada partida.
 * Nenhuma ROM foi baixada e nenhum codigo, texto, desenho
 * ou som original foi copiado; textos em portugues,
 * desenhos, valores numericos e sons sao originais.
 * Adaptacoes declaradas no README (mapa sempre visivel e
 * ampliavel com M, saida na casa inicial, valores proprios).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 11 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-10: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, origem 0x0100, entrada 0x0200,
 * pagina de variaveis reinicializada, placar espelhado,
 * IRQ da ROM nao encadeada, tick proprio de 368 Hz),
 * matriz completa do teclado direto pelo AY-3-8910 com
 * reg7 reescrito a cada varredura (entrada digitada).
 * Duas versoes do mesmo fonte, grade logica 128x192: CG6
 * colorida (principal, 128x192, 4 cores CSS=0, porta
 * 0x80 = 0x98; brejo azul, casas secas verdes) e fiel
 * monocromatica RG6/HGR (-DVIDEO_RG6=1, 256x192, preto
 * sobre branco, porta 0x80 = 0x9E, CSS=1), como no ZX81,
 * com as casas de brejo pretas. SG6 nao usado: jogo de
 * mapa, painel e texto digitado (nome da criatura, tesouro,
 * quantidades de luta/suborno e mensagens nao cabem em
 * letras de bloco de 16 colunas junto do mapa 9x9).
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
#define C_DRY    1
#define C_MARSH  0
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
#define C_DRY    0
#define C_MARSH  2
#define C_MARK   1
#define BG_BYTE  0xAA
#endif

/* ---------------- desenho basico (grade logica 128x192) -------- */

static void plot(int x, int y, unsigned char c)
{
    unsigned char *p;
    int shift;
    if (x < 0 || x >= 128 || y < 0 || y >= 192)
        return;
    p = (unsigned char *)(0x8000 + y * 32 + (x >> 2));
    shift = 6 - (x & 3) * 2;
#ifdef MONO
    if (c)
        *p = (unsigned char)(*p | (3 << shift));
    else
        *p = (unsigned char)(*p & ~(3 << shift));
#else
    *p = (unsigned char)((*p & ~(3 << shift)) | ((c & 3) << shift));
#endif
}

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

static void sound_off(void)
{
    ay_tone(0, 0, 0);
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

/* sequencias de notas: periodo, duracao (0 termina) */
static const int sfx_notes[6][8] = {
    {192,2,128,2,0,0,0,0},              /* ok */
    {500,4,0,0,0,0,0,0},                /* erro */
    {96,1,64,3,0,0,0,0},                /* caixa */
    {384,2,256,2,170,4,0,0},            /* viagem */
    {256,5,192,5,128,5,96,12},          /* fortuna */
    {128,6,192,6,384,14,764,8}          /* falencia */
};
static void sfx(int kind)
{
    int i;
    for (i = 0; i < 8; i += 2) {
        if (sfx_notes[kind][i] == 0)
            break;
        beep(sfx_notes[kind][i], 10, sfx_notes[kind][i + 1]);
    }
    if (kind == 5) {
        ay_noise(12, 8);
        beep(764, 9, 6);
        sound_off();
    }
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_coin()    sfx(2)
#define sfx_travel()  sfx(3)
#define sfx_fanfare() sfx(4)
#define sfx_doom()    sfx(5)

/* ---------------- o jogo ----------------------------------------
 * Pantano 9x9: casas secas e casas de brejo (pretas no ZX81,
 * intransponiveis), sorteadas a cada partida com caminho
 * garantido. O jogador comeca na casa de saida (S, canto
 * inferior esquerdo), resgata a princesa (*) e volta a S
 * para vencer. Movimento de uma casa nas 8 direcoes com
 * Q W E / A D / Z X C. A cada passo em casa seca, encontro:
 * criatura guardando tesouro (forca escondida, com pista de
 * tamanho) e as opcoes L lutar (gastar pontos de vida
 * digitados; vence se gastar pelo menos a forca dela),
 * S subornar (oferecer tesouro digitado; ela aceita se a
 * oferta alcancar a cobica escondida), F fugir (pode falhar
 * e custar vida) e M magia (derrota sem custo, se tiver).
 * As vezes o passo e de sorte: fonte de vida, magia ou
 * tesouro achado. Valores numericos proprios. */

int game_state;  /* 0 titulo 1 andar 2 encontro 3 quantidade
                    4 mapa 5 ajuda 6 fim */
int life;
int treasure;
int spells;
int px, py;              /* jogador */
int prev_x, prev_y;      /* casa anterior (fuga) */
int prin_x, prin_y;      /* princesa */
int rescued;
int moves;
int marsh[81];           /* 1 = brejo */
int mon_kind;
int mon_strength;        /* forca escondida da criatura */
int mon_treasure;
int mon_greed;           /* cobica escondida (suborno) */
int end_kind;            /* 1 vitoria 2 morte */
int score;
int hi_score;

static int prompt_kind;  /* 1 lutar 2 subornar */
static char qty_buf[8];
static int qty_len;
static char msg1[40], msg2[40];
static unsigned int rng_state;

static const char *mon_names[8] = {
    "OGRO", "TROLL", "HIDRA", "GOBLIN",
    "BRUXA", "LOBO NEGRO", "SERPENTE", "ESPECTRO"
};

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

static int cell_marsh(int x, int y)
{
    return marsh[y * 9 + x];
}

/* caminho seco de (0,8) ate a princesa? busca em largura */
static int path_exists(void)
{
    static unsigned char seen[81];
    static unsigned char queue[81];
    int head = 0, tail = 0, i, x, y, dx, dy, nx, ny;
    for (i = 0; i < 81; i++)
        seen[i] = 0;
    queue[tail++] = (unsigned char)(8 * 9 + 0);
    seen[8 * 9 + 0] = 1;
    while (head < tail) {
        i = queue[head++];
        x = i % 9;
        y = i / 9;
        if (x == prin_x && y == prin_y)
            return 1;
        for (dy = -1; dy <= 1; dy++) {
            for (dx = -1; dx <= 1; dx++) {
                nx = x + dx;
                ny = y + dy;
                if (nx < 0 || nx > 8 || ny < 0 || ny > 8)
                    continue;
                if (seen[ny * 9 + nx])
                    continue;
                if (marsh[ny * 9 + nx])
                    continue;
                seen[ny * 9 + nx] = 1;
                queue[tail++] = (unsigned char)(ny * 9 + nx);
            }
        }
    }
    return 0;
}

/* ---------------- desenho das telas ---------------------------- */

static void draw_cell(int x, int y, int ox, int oy, int cell)
{
    int cx = ox + x * cell;
    int cy = oy + y * cell;
    /* fundo ja e a cor do brejo (CG6 azul) ou da casa seca
     * (RG6 branco): so desenha a outra metade das casas */
    if (cell_marsh(x, y)) {
#ifdef MONO
        rect(cx, cy, cell, cell, C_MARSH);
#else
        /* ondinhas do brejo azul */
        rect(cx + 2, cy + cell / 2, cell - 4, 1, C_TXT);
#endif
    } else {
#ifndef MONO
        rect(cx, cy, cell, cell, C_DRY);
#endif
    }
    if (x == px && y == py)
        draw_text(cx + cell / 2 - 1, cy + cell / 2 - 2, "X",
                  C_MARK);
    else if (x == prin_x && y == prin_y && !rescued)
        draw_text(cx + cell / 2 - 1, cy + cell / 2 - 2, "*",
                  C_BAD);
    else if (x == 0 && y == 8)
        draw_text(cx + cell / 2 - 1, cy + cell / 2 - 2, "S",
                  C_MARK);
}

static void draw_map_grid(int ox, int oy, int cell)
{
    int x, y, i;
    for (y = 0; y < 9; y++)
        for (x = 0; x < 9; x++)
            draw_cell(x, y, ox, oy, cell);
    for (i = 0; i <= 9; i++) {
        rect(ox + i * cell, oy, 1, 9 * cell + 1, C_PANEL);
        rect(ox, oy + i * cell, 9 * cell + 1, 1, C_PANEL);
    }
}

static void draw_title(void)
{
    static const char *lines[] = {
        "RESGATE A PRINCESA (*)",
        "DO MAGO MALIGNO E VOLTE",
        "A SAIDA (S) DO PANTANO",
        "TABULEIRO 9X9: BREJO",
        "NAO SE ATRAVESSA",
        "ANDA: Q W E / A D / Z X C",
        "A CADA PASSO, UMA CRIATURA",
        "GUARDA TESOURO: LUTE (L),",
        "SUBORNE (S), FUJA (F) OU",
        "USE MAGIA (M). M=MAPA",
        "MARCELO COELHO SILVA",
        "OAB-ES 28266"
    };
    int i;
    clear_screen();
    draw_text_big_c(8, "PERILOUS", C_TXT);
    draw_text_big_c(22, "SWAMP", C_HI);
    for (i = 0; i < 12; i++)
        draw_text_c(38 + i * 9, lines[i],
                    i == 5 ? C_HI : C_TXT);
    if (hi_score > 0) {
        draw_text(34, 150, "RECORDE", C_HI);
        draw_num(66, 150, hi_score, C_TXT);
    }
    draw_text_c(172, "ENTER COMECA", C_HI);
}

static void draw_prompt_line(void)
{
    char buf[40];
    int i;
    rect(0, 140, 128, 18, C_BG);
    if (prompt_kind == 1)
        scopy(buf, "LUTAR: PONTOS DE VIDA ");
    else
        scopy(buf, "SUBORNO: TESOURO ");
    for (i = 0; i < qty_len; i++) {
        int n = slen(buf);
        buf[n] = qty_buf[i];
        buf[n + 1] = 0;
    }
    scat(buf, "_ ENTER");
    draw_text(2, 142, buf, C_HI);
    draw_text(2, 150, "DEL APAGA  X CANCELA", C_TXT);
}

static const char *size_hint(void)
{
    if (mon_strength < 18)
        return "PEQUENA";
    if (mon_strength < 32)
        return "MEDIA";
    return "ENORME";
}

static void draw_main(void)
{
    int i;
    static const char *lab[4] = {"VIDA", "TESOURO", "MAGIA",
                                 "PASSOS"};
    int val[4];
    clear_screen();
    draw_text(2, 2, "PERILOUS SWAMP", C_TXT);
    if (rescued)
        draw_text(82, 2, "VOLTE A S!", C_BAD);
    else
        draw_text(82, 2, "RESGATE *", C_HI);
    draw_map_grid(4, 12, 10);
    val[0] = life;
    val[1] = treasure;
    val[2] = spells;
    val[3] = moves;
    for (i = 0; i < 4; i++) {
        draw_text(98, 14 + i * 20, lab[i], C_HI);
        draw_num(98, 22 + i * 20, val[i],
                 i == 0 && life < 40 ? C_BAD : C_TXT);
    }
    draw_text(2, 106, msg1, C_TXT);
    draw_text(2, 114, msg2, C_TXT);
    if (game_state == 2) {
        char buf[40], n[8];
        scopy(buf, mon_names[mon_kind]);
        scat(buf, " ");
        scat(buf, size_hint());
        scat(buf, " GUARDA ");
        num_to_str(n, mon_treasure);
        scat(buf, n);
        draw_text(2, 124, buf, C_BAD);
        draw_text(2, 132, "L LUTAR  S SUBORNAR", C_HI);
        if (spells > 0)
            draw_text(2, 140, "F FUGIR  M MAGIA", C_HI);
        else
            draw_text(2, 140, "F FUGIR", C_HI);
    } else if (game_state == 3) {
        char buf[40], n[8];
        scopy(buf, mon_names[mon_kind]);
        scat(buf, " ");
        scat(buf, size_hint());
        scat(buf, " GUARDA ");
        num_to_str(n, mon_treasure);
        scat(buf, n);
        draw_text(2, 124, buf, C_BAD);
        draw_prompt_line();
    } else {
        draw_text(2, 124, "QWE/AD/ZXC ANDA 1 CASA", C_HI);
        draw_text(2, 132, "M MAPA AMPLIADO  H AJUDA", C_TXT);
        draw_text(2, 140, "X=VOCE *=PRINCESA S=SAIDA", C_TXT);
    }
    draw_text(2, 176, "BREJO NAO SE ATRAVESSA", C_TXT);
    draw_text(2, 184, "VOLTE A S COM A PRINCESA", C_TXT);
}

static void draw_map_screen(void)
{
    clear_screen();
    draw_text_big_c(4, "MAPA", C_TXT);
    draw_map_grid(1, 18, 14);
    draw_text_c(150, "X=VOCE *=PRINCESA S=SAIDA", C_TXT);
    draw_text_c(160, "BREJO: CASA ESCURA", C_TXT);
    draw_text_c(176, "ENTER VOLTA", C_HI);
}

static void draw_help(void)
{
    static const char *lines[] = {
        "ANDA 1 CASA: Q W E",
        "              A   D",
        "              Z X C",
        "BREJO NAO SE ATRAVESSA.",
        "A CADA PASSO, UMA CRIATURA",
        "GUARDA TESOURO. A FORCA",
        "DELA E ESCONDIDA: A PISTA",
        "E O TAMANHO (PEQUENA/",
        "MEDIA/ENORME).",
        "L LUTAR: GASTE PONTOS DE",
        "VIDA; VENCE SE GASTAR",
        "PELO MENOS A FORCA DELA.",
        "S SUBORNAR: OFERECA",
        "TESOURO; ELA ACEITA SE",
        "A OFERTA BASTAR.",
        "F FUGIR: VOLTA A CASA",
        "ANTERIOR, MAS PODE FALHAR.",
        "M MAGIA: DERROTA SEM CUSTO",
        "(SE TIVER MAGIA).",
        "RESGATE * E VOLTE A S."
    };
    int i;
    clear_screen();
    draw_text_big_c(4, "AJUDA", C_TXT);
    for (i = 0; i < 20; i++)
        draw_text(4, 20 + i * 8, lines[i], C_TXT);
    draw_text_c(184, "ENTER VOLTA", C_HI);
}

static void draw_end(void)
{
    clear_screen();
    if (end_kind == 1) {
        draw_text_big_c(20, "VITORIA!", C_HI);
        draw_text_c(40, "PRINCESA A SALVO!", C_TXT);
        draw_text_c(50, "O PANTANO FICOU PARA TRAS", C_TXT);
    } else {
        draw_text_big_c(20, "MORTE", C_BAD);
        draw_text_c(40, "SEM PONTOS DE VIDA...", C_TXT);
        draw_text_c(50, "O BREJO GUARDA O TESOURO", C_TXT);
    }
    draw_text(30, 76, "TESOURO", C_HI);
    draw_num(66, 76, treasure, C_TXT);
    draw_text(30, 88, "VIDA", C_HI);
    draw_num(54, 88, life > 0 ? life : 0, C_TXT);
    draw_text(30, 100, "MAGIA", C_HI);
    draw_num(58, 100, spells, C_TXT);
    draw_text(30, 112, "PASSOS", C_HI);
    draw_num(62, 112, moves, C_TXT);
    draw_text(30, 128, "PONTOS", C_HI);
    draw_num(62, 128, score, C_TXT);
    draw_text(30, 140, "RECORDE", C_HI);
    draw_num(66, 140, hi_score, C_TXT);
    draw_text_c(168, "ENTER VOLTA AO TITULO", C_HI);
}

/* ---------------- regras --------------------------------------- */

static void end_game(int kind)
{
    end_kind = kind;
    game_state = 6;
    score = treasure;
    if (kind == 1)
        score += life + spells * 25;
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

static void new_game(void)
{
    int i, placed, tries, x, y;
    rng_state = (unsigned int)(ticks * 977U + 31337U);
    px = 0;
    py = 8;
    prev_x = 0;
    prev_y = 8;
    /* princesa longe da saida */
    do {
        prin_x = (int)(rng() % 9);
        prin_y = (int)(rng() % 9);
    } while (iabs(prin_x - 0) + iabs(prin_y - 8) < 9);
    /* brejo: 16 casas, com caminho seco garantido */
    for (tries = 0; tries < 60; tries++) {
        for (i = 0; i < 81; i++)
            marsh[i] = 0;
        placed = 0;
        while (placed < 16) {
            x = (int)(rng() % 9);
            y = (int)(rng() % 9);
            if (marsh[y * 9 + x])
                continue;
            if (x == 0 && y == 8)
                continue;
            if (x == prin_x && y == prin_y)
                continue;
            marsh[y * 9 + x] = 1;
            placed++;
        }
        if (path_exists())
            break;
    }
    if (!path_exists()) {
        /* reserva: abre um corredor em L ate a princesa */
        x = 0;
        y = 8;
        while (x != prin_x) {
            marsh[y * 9 + x] = 0;
            x += prin_x > x ? 1 : -1;
        }
        while (y != prin_y) {
            marsh[y * 9 + x] = 0;
            y += prin_y > y ? 1 : -1;
        }
        marsh[prin_y * 9 + prin_x] = 0;
    }
    life = 200;
    treasure = 0;
    spells = 1;
    rescued = 0;
    moves = 0;
    end_kind = 0;
    score = 0;
    mon_kind = 0;
    mon_strength = 0;
    mon_treasure = 0;
    mon_greed = 0;
    set_msg("ENTRE NO PANTANO, HEROI.",
            "A PRINCESA ESPERA EM *.");
    game_state = 1;
    mirror_score();
    draw_main();
}

static void win_encounter(const char *how)
{
    char buf[40], n[8];
    treasure += mon_treasure;
    scopy(buf, how);
    scat(buf, " TESOURO +");
    num_to_str(n, mon_treasure);
    scat(buf, n);
    scat(buf, ".");
    if ((int)(rng() % 100) < 20) {
        spells++;
        set_msg(buf, "ACHOU UMA MAGIA!");
    } else {
        set_msg(buf, "SIGA PELO PANTANO.");
    }
    game_state = 1;
    mirror_score();
    draw_main();
}

static void start_encounter(void)
{
    int roll = (int)(rng() % 100);
    if (roll < 15) {
        /* passo de sorte, sem criatura */
        int kind = (int)(rng() % 3);
        if (kind == 0) {
            life += 20;
            if (life > 240)
                life = 240;
            set_msg("FONTE CLARA! VIDA +20.",
                    "QUE SORTE, HEROI.");
        } else if (kind == 1) {
            spells++;
            set_msg("UM PERGAMINHO NA LAMA:",
                    "MAGIA +1.");
        } else {
            int gain = 15 + (int)(rng() % 30);
            char buf[40], n[8];
            treasure += gain;
            scopy(buf, "BOLSA PERDIDA: TESOURO +");
            num_to_str(n, gain);
            scat(buf, n);
            scat(buf, ".");
            set_msg(buf, "NINGUEM RECLAMOU.");
        }
        game_state = 1;
        mirror_score();
        sfx_coin();
        draw_main();
        return;
    }
    mon_kind = (int)(rng() % 8);
    mon_strength = 8 + (int)(rng() % 38);
    mon_treasure = 10 + (int)(rng() % 90);
    mon_greed = mon_treasure / 3 + (int)(rng() % 20);
    set_msg("UMA CRIATURA SURGE DO BREJO!",
            "LUTE, SUBORNE, FUJA OU MAGIA.");
    game_state = 2;
    sfx_bad();
    draw_main();
}

static void do_move(int dx, int dy)
{
    int nx = px + dx;
    int ny = py + dy;
    if (nx < 0 || nx > 8 || ny < 0 || ny > 8) {
        set_msg("A BEIRA DO PANTANO.",
                "NAO HA CAMINHO POR AI.");
        sfx_bad();
        draw_main();
        return;
    }
    if (cell_marsh(nx, ny)) {
        set_msg("BREJO FUNDO! NAO DA",
                "PARA ATRAVESSAR.");
        sfx_bad();
        draw_main();
        return;
    }
    prev_x = px;
    prev_y = py;
    px = nx;
    py = ny;
    moves++;
    if (!rescued && px == prin_x && py == prin_y) {
        rescued = 1;
        set_msg("PRINCESA RESGATADA!",
                "VOLTE A SAIDA (S), RAPIDO.");
        game_state = 1;
        sfx_fanfare();
        draw_main();
        return;
    }
    if (rescued && px == 0 && py == 8) {
        end_game(1);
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
    char buf[40], n[8];
    if (amount < 1 || amount > life) {
        set_msg("PONTOS INVALIDOS.",
                "DIGITE DE 1 A SUA VIDA.");
        game_state = 2;
        sfx_bad();
        draw_main();
        return;
    }
    life -= amount;
    if (amount >= mon_strength) {
        sfx_coin();
        win_encounter("VITORIA NA LUTA!");
        return;
    }
    life -= 5;
    scopy(buf, "FRACO! ELA BATEU: VIDA -");
    num_to_str(n, amount + 5);
    scat(buf, n);
    scat(buf, ".");
    set_msg(buf, "TENTE MAIS FORCA, OUTRO JEITO.");
    game_state = 2;
    sfx_bad();
    if (check_death())
        return;
    draw_main();
}

static void do_bribe(int amount)
{
    if (amount < 1 || amount > treasure) {
        set_msg("OFERTA INVALIDA.",
                "VOCE NAO TEM ISSO.");
        game_state = 2;
        sfx_bad();
        draw_main();
        return;
    }
    treasure -= amount;
    mirror_score();
    if (amount >= mon_greed) {
        set_msg("ELA ACEITOU O SUBORNO",
                "E SUMIU NO BREJO.");
        game_state = 1;
        sfx_ok();
        draw_main();
        return;
    }
    life -= 8;
    set_msg("RECUSOU E MORDEU!",
            "VIDA -8. OFERECA MAIS.");
    game_state = 2;
    sfx_bad();
    if (check_death())
        return;
    draw_main();
}

static void do_run(void)
{
    if ((int)(rng() % 100) < 65) {
        px = prev_x;
        py = prev_y;
        set_msg("FUGA! VOLTOU A CASA",
                "ANTERIOR, SEM TESOURO.");
        game_state = 1;
        sfx_travel();
        draw_main();
        return;
    }
    life -= 5 + mon_strength / 4;
    set_msg("ELA PEGOU VOCE NA FUGA!",
            "VIDA CAIU. DECIDA OUTRA VEZ.");
    game_state = 2;
    sfx_bad();
    if (check_death())
        return;
    draw_main();
}

static void do_spell(void)
{
    if (spells <= 0) {
        set_msg("SEM MAGIA!", "LUTE, SUBORNE OU FUJA.");
        sfx_bad();
        draw_main();
        return;
    }
    spells--;
    sfx_fanfare();
    win_encounter("MAGIA! ELA VIROU SAPO.");
}

/* ---------------- entrada por estado --------------------------- */

static void start_prompt(int kind)
{
    prompt_kind = kind;
    qty_len = 0;
    game_state = 3;
    draw_main();
}

static void handle_key(int ch)
{
    if (game_state == 0) {
        if (ch == '[' || ch == '\\')
            new_game();
        return;
    }
    if (game_state == 6) {
        if (ch == '[' || ch == '\\') {
            game_state = 0;
            draw_title();
        }
        return;
    }
    if (game_state == 4 || game_state == 5) {
        if (ch == '[' || ch == '\\' || ch == 'X') {
            game_state = 1;
            draw_main();
        }
        return;
    }
    if (game_state == 1) {
        if (ch == 'Q')
            do_move(-1, -1);
        else if (ch == 'W')
            do_move(0, -1);
        else if (ch == 'E')
            do_move(1, -1);
        else if (ch == 'A')
            do_move(-1, 0);
        else if (ch == 'D')
            do_move(1, 0);
        else if (ch == 'Z')
            do_move(-1, 1);
        else if (ch == 'X')
            do_move(0, 1);
        else if (ch == 'C')
            do_move(1, 1);
        else if (ch == 'M') {
            game_state = 4;
            draw_map_screen();
        } else if (ch == 'H') {
            game_state = 5;
            draw_help();
        }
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
    if (game_state == 3) {
        if (ch >= '0' && ch <= '9') {
            if (qty_len < 4) {
                qty_buf[qty_len++] = (char)ch;
                draw_prompt_line();
            }
        } else if (ch == ']') {
            if (qty_len > 0)
                qty_len--;
            draw_prompt_line();
        } else if (ch == 'X') {
            set_msg("CANCELADO.", "DECIDA OUTRA VEZ.");
            game_state = 2;
            draw_main();
        } else if (ch == '[') {
            if (prompt_kind == 1)
                do_fight(qty_value());
            else
                do_bribe(qty_value());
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
    hi_score = 0;
    game_state = 0;
    life = 0;
    treasure = 0;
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
    input_reset();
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
