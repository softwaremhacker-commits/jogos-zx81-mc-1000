/*
 * TRADER MC-1000 - conversao para o CCE MC-1000
 * -----------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do classico do
 * Sinclair ZX81 Trader (Pixel Productions/Quicksilva, 1982,
 * 16K, aventura grafica em tres partes): Trentor, mercador
 * espacial, comeca no porto de Epsilon com 1.000 creditos,
 * compra combustivel e mercadorias (petroquimico, munch
 * doce e salgado, sintomunch, boosterspice, ouro e
 * combustivel bruto) e viaja entre as seis luas de
 * Meridien comprando e vendendo a precos variaveis, com
 * encontros em cada lua (quiz dos Psions em Psi, pouso
 * contra a gravidade em Beta, angulo de aproximacao em
 * Alpha, radiacao em Gamma), devendo voltar a Epsilon com
 * mais creditos do que comecou. Nenhuma ROM foi baixada e
 * nenhum codigo, texto, desenho ou som do original foi
 * copiado; regras numericas, textos em portugues, desenhos
 * e sons sao originais, feitos para o hardware do MC-1000.
 * Adaptacoes declaradas (ver README): programa unico em vez
 * de tres partes, destino livre entre as luas (o original
 * tinha rota fixa), meta de fortuna de 10.000 creditos ao
 * voltar a Epsilon, limite de 60 dias e falencia possivel.
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 08 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-07: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, origem 0x0100, entrada 0x0200,
 * pagina de variaveis reinicializada, placar espelhado,
 * IRQ da ROM nao encadeada, tick proprio de 368 Hz),
 * matriz completa do teclado direto pelo AY-3-8910 com
 * reg7 reescrito a cada varredura (entrada digitada:
 * letras, digitos, ENTER e DEL). Duas versoes do mesmo
 * fonte, grade logica 128x192: CG6 colorida (principal,
 * 128x192, 4 cores CSS=0 verde/amarelo/azul/vermelho,
 * porta 0x80 = 0x98) e fiel monocromatica RG6/HGR
 * (-DVIDEO_RG6=1, 256x192, branco sobre preto, porta
 * 0x80 = 0x9E, CSS=1), como no ZX81. SG6 nao foi usado:
 * e um jogo de tabelas e texto digitado; blocos semigraficos
 * dariam so 8 linhas de letras grandes, pouco para precos,
 * porao, mensagens e menus na mesma tela.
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
#define C_BG     0
#define C_TXT    1
#define C_HI     1
#define C_BAD    1
#define C_PANEL  1
#define C_DARK   0
#define C_SEL    0
#define BG_BYTE  0x00
#else
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     2
#define C_TXT    1
#define C_HI     0
#define C_BAD    3
#define C_PANEL  3
#define C_DARK   2
#define C_SEL    1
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
    ld      (hl), 0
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
 * Luas em anel: 0 EPSILON (porto) 1 PSI 2 ALPHA 3 BETA
 * 4 GAMMA 5 DELTA. Mercadorias: 0 petroquimico, 1 munch
 * doce, 2 munch salgado, 3 sintomunch, 4 boosterspice,
 * 5 ouro, 6 combustivel bruto. Preco base por lua: cada
 * lua vende barato o que produz e compra caro o que nao
 * tem; na chegada, cada preco varia +-25% e negociar em
 * quantidade mexe no preco (saturacao). */
#define NMOON 6
#define NCOMM 7
#define GOAL 10000
#define HOLD_CAP 50
#define TANK_CAP 90
#define DAY_LIMIT 60
#define PORT_FEE 15

static const char *moon_name[NMOON] = {
    "EPSILON", "PSI", "ALPHA", "BETA", "GAMMA", "DELTA"
};
/* o que cada lua compra bem / vende barato (dica na tela) */
static const char *moon_buys[NMOON] = {
    "DE TUDO", "MUNCH DOCE/SALGADO",
    "PETROQUIMICO E OURO", "SINTOMUNCH",
    "MUNCH E SINTOMUNCH", "PETROQUIMICO E OURO"
};
static const char *moon_sells[NMOON] = {
    "PRECO MEDIO", "SINTOMUNCH",
    "MUNCH", "PETROQUIMICO/MUNCH",
    "COMB. BRUTO E OURO", "BOOSTERSPICE"
};
static const char *comm_name[NCOMM] = {
    "PETROQUIMICO", "MUNCH DOCE", "MUNCH SALGADO",
    "SINTOMUNCH", "BOOSTERSPICE", "OURO", "COMB. BRUTO"
};
/* preco base [lua][mercadoria], creditos por unidade */
static const unsigned char base_price[NMOON][NCOMM] = {
    { 40, 18, 18,  8, 120,  60, 25 },   /* EPSILON */
    { 55, 34, 30,  5,  90,  45, 35 },   /* PSI */
    { 95, 22, 22, 10, 150, 110, 30 },   /* ALPHA */
    { 18,  7,  8, 12,  70,  35, 20 },   /* BETA */
    { 30, 26, 26, 14,  60,  22,  6 },   /* GAMMA */
    { 65, 15, 15,  6,  28,  80, 40 }    /* DELTA */
};
/* preco do combustivel do tanque, por unidade, em cada lua */
static const unsigned char fuel_base[NMOON] = { 2, 3, 2, 2, 1, 3 };
#ifndef MONO
static const unsigned char moon_col[NMOON] = { 1, 0, 3, 0, 3, 1 };
#endif

/* estados: 0 titulo 1 mercado 2 destino 3 quantidade
 * 4 encontro 5 fim 6 ajuda */
int game_state;
int credits;
int fuel;
int day;
int moon;
int cargo[NCOMM];
int price[NCOMM];
int fuel_price;
int sel;                /* mercadoria selecionada 0..6 */
int trips;
int end_kind;           /* 1 fortuna 2 falencia 3 tempo */
int event_kind;         /* 1 quiz PSI 2 pouso BETA 3 angulo ALPHA */
int quiz_answer;
int angle_ideal;
int landing_pos;        /* marcador do pouso 0..64 */
int hi_credits;

static int visited[NMOON];
static int qty_mode;    /* 0 compra 1 venda 2 combustivel */
static char qty_buf[6];
static int qty_len;
static char msg1[34];
static char msg2[34];
static int quiz_a, quiz_b, quiz_mul;
static int landing_dir;
static unsigned int rng_state;
static int dirty;

static unsigned int rng(void)
{
    rng_state = rng_state * 25173U + 13849U;
    return (rng_state >> 8) & 0xFF;
}

static int cargo_total(void)
{
    int i, t = 0;
    for (i = 0; i < NCOMM; i++)
        t += cargo[i];
    return t;
}

/* combustivel gasto entre duas luas do anel: 25/35/45 */
static int trip_fuel(int from, int to)
{
    int d = from > to ? from - to : to - from;
    if (d > 3)
        d = 6 - d;
    return 15 + d * 10;
}

static void set_msg(const char *a, const char *b)
{
    scopy(msg1, a);
    scopy(msg2, b);
}

static void mirror_score(void)
{
    int v = credits / 100;
    if (v < 0)
        v = 0;
    if (v > 255)
        v = 255;
    *(volatile unsigned char *)0x0123 = (unsigned char)v;
    v = hi_credits / 100;
    if (v > 255)
        v = 255;
    *(volatile unsigned char *)0x0124 = (unsigned char)v;
}

/* precos novos ao chegar a uma lua: base com variacao */
static void roll_prices(void)
{
    int i;
    for (i = 0; i < NCOMM; i++) {
        int p = (int)base_price[moon][i] * (75 + (int)(rng() % 51))
                / 100;
        price[i] = p < 1 ? 1 : p;
    }
    fuel_price = (int)fuel_base[moon] + (int)(rng() % 2);
}

/* ---------------- desenho das telas ---------------------------- */

/* meia-largura do circulo de raio 10, por linha -10..10 */
static const unsigned char disc_hw[21] = {
    0, 4, 6, 7, 8, 9, 9, 10, 10, 10, 10,
    10, 10, 10, 10, 9, 9, 8, 7, 6, 4
};

static void draw_moon_disc(int cx, int cy, int m)
{
    int r;
#ifdef MONO
    unsigned char col = 1;
#else
    unsigned char col = moon_col[m];
#endif
    for (r = 0; r < 21; r++) {
        int hw = disc_hw[r];
        if (hw > 0)
            rect(cx - hw, cy - 10 + r, hw * 2, 1, col);
    }
    /* crateras / faixa, na cor do fundo */
    rect(cx - 6, cy - 4, 4, 2, C_BG);
    rect(cx + 2, cy + 2, 5, 2, C_BG);
    rect(cx - 2, cy + 6, 3, 2, C_BG);
}

static void draw_stars(int seed)
{
    int i;
    for (i = 0; i < 28; i++)
        plot((i * 37 + seed * 11) % 128, (i * 53 + seed * 7) % 170,
             C_TXT);
}

/* nave cargueira simples, desenho original */
static void draw_ship(int x, int y)
{
    rect(x, y + 4, 26, 5, C_TXT);           /* casco */
    rect(x + 20, y + 2, 6, 3, C_TXT);       /* cabine */
    rect(x + 22, y + 3, 2, 1, C_BG);        /* janela */
    rect(x - 3, y + 1, 4, 8, C_PANEL);      /* motor */
    rect(x + 4, y + 9, 14, 3, C_PANEL);     /* porao */
}

static void draw_hud(void)
{
    rect(0, 0, 128, 24, C_BG);
    draw_text(2, 2, "LUA", C_HI);
    draw_text(18, 2, moon_name[moon], C_TXT);
    draw_text(74, 2, "DIA", C_HI);
    draw_num(88, 2, day, C_TXT);
    draw_text(102, 2, "/60", C_HI);
    draw_text(2, 10, "CREDITOS", C_HI);
    draw_num(38, 10, credits, C_TXT);
    draw_text(76, 10, "META 10000", C_HI);
    draw_text(2, 18, "COMB", C_HI);
    draw_num(22, 18, fuel, C_TXT);
    draw_text(38, 18, "/90 PORAO", C_HI);
    draw_num(78, 18, cargo_total(), C_TXT);
    draw_text(90, 18, "/50", C_HI);
    rect(0, 24, 128, 1, C_PANEL);
}

static void draw_table(void);
static void draw_row(int i);

static void draw_market(void)
{
    draw_hud();
    rect(0, 25, 128, 167, C_BG);
    draw_moon_disc(15, 38, moon);
    draw_text(30, 27, "COMPRA BEM", C_HI);
    draw_text(30, 34, moon_buys[moon], C_TXT);
    draw_text(30, 42, "VENDE BARATO", C_HI);
    draw_text(30, 49, moon_sells[moon], C_TXT);
    draw_table();
    draw_text(2, 133, msg1, C_TXT);
    draw_text(2, 141, msg2, C_TXT);
    draw_text(2, 152, "1-7 ESCOLHE C COMPRA", C_HI);
    draw_text(2, 160, "V VENDE F COMBUSTIVEL", C_HI);
    draw_text(2, 168, "P PARTIR A AJUDA", C_HI);
    draw_text(2, 180, "COMB.TANQUE", C_HI);
    draw_num(56, 180, fuel_price, C_TXT);
    draw_text(68, 180, "CR/UN", C_HI);
}

static void draw_row(int i)
{
    int y = 66 + i * 9;
    unsigned char fg = i == sel ? C_SEL : C_TXT;
    rect(0, y - 1, 128, 8, i == sel ? C_PANEL : C_BG);
    draw_num(2, y, i + 1, i == sel ? fg : C_HI);
    draw_text(8, y, comm_name[i], fg);
    draw_num(66, y, price[i], fg);
    if (price[i] * 4 < (int)base_price[moon][i] * 3)
        draw_text(82, y, "-", i == sel ? fg : C_HI);
    else if (price[i] * 4 > (int)base_price[moon][i] * 5)
        draw_text(82, y, "+", i == sel ? fg : C_BAD);
    draw_num(94, y, cargo[i], fg);
}

static void draw_table(void)
{
    int i;
    rect(0, 56, 128, 74, C_BG);
    draw_text(6, 58, "MERCADORIA", C_HI);
    draw_text(62, 58, "PRECO", C_HI);
    draw_text(90, 58, "PORAO", C_HI);
    for (i = 0; i < NCOMM; i++)
        draw_row(i);
    rect(0, 130, 128, 1, C_PANEL);
}

static void draw_travel(void)
{
    int i, y;
    clear_screen();
    draw_hud();
    draw_text_c(30, "PARA ONDE?", C_TXT);
    for (i = 0; i < NMOON; i++) {
        y = 44 + i * 16;
        draw_num(8, y, i + 1, C_HI);
        draw_text(16, y, moon_name[i], C_TXT);
        if (i == moon) {
            draw_text(52, y, "(AQUI)", C_BAD);
        } else {
            draw_text(52, y, "COMB.", C_HI);
            draw_num(76, y, trip_fuel(moon, i), C_TXT);
        }
        draw_text(16, y + 7, moon_buys[i], C_HI);
    }
    draw_text(2, 150, msg1, C_TXT);
    draw_text(2, 158, msg2, C_TXT);
    draw_text_c(176, "1-6 VIAJA  X VOLTA", C_HI);
}

static void draw_qty_line(void);

static void draw_qty(void)
{
    int y = 150;
    rect(0, 148, 128, 44, C_BG);
    rect(2, 148, 124, 1, C_PANEL);
    rect(2, 187, 124, 1, C_PANEL);
    rect(2, 148, 1, 40, C_PANEL);
    rect(125, 148, 1, 40, C_PANEL);
    if (qty_mode == 0) {
        draw_text(6, y + 4, "COMPRAR", C_TXT);
        draw_text(38, y + 4, comm_name[sel], C_TXT);
    } else if (qty_mode == 1) {
        draw_text(6, y + 4, "VENDER", C_TXT);
        draw_text(34, y + 4, comm_name[sel], C_TXT);
    } else {
        draw_text(6, y + 4, "COMBUSTIVEL DO TANQUE", C_TXT);
    }
    draw_qty_line();
    draw_text(6, y + 24, "T=TUDO ENTER=OK X=SAI", C_HI);
}

static void draw_qty_line(void)
{
    rect(4, 162, 120, 9, C_BG);
    draw_text(6, 164, "QUANTIDADE", C_HI);
    qty_buf[qty_len] = 0;
    draw_text(56, 164, qty_buf, C_TXT);
    draw_text(56 + qty_len * 4, 164, "_", C_TXT);
}

static void draw_answer(void);

static void draw_event(void)
{
    clear_screen();
    draw_hud();
    draw_moon_disc(64, 48, moon);
    if (event_kind == 1) {
        draw_text_c(72, "PSIONS DESDENHAM DE", C_TXT);
        draw_text_c(80, "VOCE E PERGUNTAM", C_TXT);
        draw_text(34, 94, "QUANTO E", C_HI);
        draw_num(70, 94, quiz_a, C_HI);
        draw_text(82, 94, quiz_mul ? "X" : "+", C_HI);
        draw_num(90, 94, quiz_b, C_HI);
        draw_text(102, 94, "?", C_HI);
        draw_text_c(108, "ACERTO +40  ERRO -50", C_HI);
    } else if (event_kind == 3) {
        draw_text_c(72, "ALPHA: CALCULE ANGULO", C_TXT);
        draw_text_c(80, "DE APROXIMACAO.", C_TXT);
        draw_text(10, 94, "VENTO", C_HI);
        draw_num(34, 94, (angle_ideal - 40) / 5, C_HI);
        draw_text(46, 94, ": ANGULO=40+5XVENTO", C_HI);
        draw_text_c(108, "EXATO +30  LONGE: MULTA", C_HI);
    }
    draw_text(2, 126, msg1, C_TXT);
    draw_text(2, 134, msg2, C_TXT);
    draw_answer();
    draw_text_c(168, "DIGITE+ENTER", C_HI);
}

static void draw_answer(void)
{
    rect(0, 148, 128, 9, C_BG);
    draw_text(6, 150, "RESPOSTA", C_HI);
    qty_buf[qty_len] = 0;
    draw_text(46, 150, qty_buf, C_TXT);
    draw_text(46 + qty_len * 4, 150, "_", C_TXT);
}

static int landing_prev_x;
static void draw_landing_marker(void)
{
    int x = 8 + landing_pos * 112 / 64;
    /* apaga o marcador anterior redesenhando o trilho */
    rect(landing_prev_x - 1, 106, 3, 4, C_BG);
    rect(landing_prev_x - 1, 110, 3, 10, C_PANEL);
    if (landing_prev_x >= 50 && landing_prev_x <= 78)
        rect(landing_prev_x - 1, 110, 3, 10, C_HI);
    rect(landing_prev_x - 1, 120, 3, 4, C_BG);
    rect(x - 1, 106, 3, 18, C_TXT);
    landing_prev_x = x;
}

static void draw_landing(void)
{
    clear_screen();
    draw_hud();
    draw_moon_disc(64, 44, moon);
    draw_text_c(66, "BETA: GRAVIDADE!", C_TXT);
    draw_text_c(76, "ENTER COM MARCADOR NA", C_HI);
    draw_text_c(84, "FAIXA SEGURA.", C_HI);
    rect(8, 110, 112, 10, C_PANEL);
    rect(50, 110, 28, 10, C_HI);        /* faixa 24..40 de 0..64 */
    draw_ship(48, 140);
    draw_text(2, 168, msg1, C_TXT);
    draw_text(2, 176, msg2, C_TXT);
    landing_prev_x = 8 + landing_pos * 112 / 64;
    draw_landing_marker();
}

static void draw_help(void)
{
    clear_screen();
    draw_text_big_c(4, "AJUDA", C_TXT);
    draw_text(2, 24, "COMPRE BARATO ONDE LUA", C_TXT);
    draw_text(2, 32, "PRODUZ, VENDA ONDE", C_TXT);
    draw_text(2, 40, "PRECISA. PRECOS VARIAM", C_TXT);
    draw_text(2, 48, "A CADA CHEGADA; NEGOCIAR", C_TXT);
    draw_text(2, 56, "MUITO MEXE NO PRECO", C_TXT);
    draw_text(2, 70, "META: EPSILON COM", C_HI);
    draw_text(2, 78, "10000 CR. EM 60 DIAS", C_HI);
    draw_text(2, 92, "SEM CREDITOS/CARGA/", C_BAD);
    draw_text(2, 100, "COMBUSTIVEL: FALENCIA", C_BAD);
    draw_text(2, 114, "BOOSTERSPICE ILEGAL EM", C_BAD);
    draw_text(2, 122, "EPSILON. GAMMA IRRADIA", C_BAD);
    draw_text(2, 130, "COMIDA. TAXA PORTO 15", C_BAD);
    draw_text_c(160, "ENTER VOLTA", C_HI);
}

static void draw_title(void)
{
    clear_screen();
    draw_stars(7);
    draw_moon_disc(14, 46, 4);
    draw_moon_disc(114, 46, 2);
    draw_text_big_c(14, "TRADER", C_TXT);
    draw_text_c(30, "MERCADOR 6 LUAS", C_HI);
    draw_ship(50, 52);
    draw_text_c(78, "EPSILON PSI ALPHA", C_TXT);
    draw_text_c(86, "BETA GAMMA DELTA", C_TXT);
    draw_text_c(100, "COMECA: 1000 CR.", C_HI);
    draw_text_c(108, "EPSILON: 10000 CR.", C_HI);
    draw_text_c(122, "COMPRE-VIAJE-VENDA", C_TXT);
    draw_text_c(140, "MARCELO COELHO SILVA", C_TXT);
    draw_text_c(148, "OAB-ES 28266", C_TXT);
    if (hi_credits > 0) {
        draw_text(34, 160, "RECORDE", C_HI);
        draw_num(66, 160, hi_credits, C_TXT);
    }
    draw_text_c(178, "ENTER COMECA", C_HI);
}

static void draw_end(void)
{
    clear_screen();
    draw_stars(3);
    draw_ship(50, 30);
    if (end_kind == 1) {
        draw_text_big_c(56, "FORTUNA!", C_HI);
        draw_text_c(76, "VOLTOU A EPSILON", C_TXT);
        draw_text_c(84, "META BATIDA!", C_TXT);
    } else if (end_kind == 2) {
        draw_text_big_c(56, "FALENCIA", C_BAD);
        draw_text_c(76, "SEM CREDITOS P/ SEGUIR", C_TXT);
        draw_text_c(84, "NAVE FICA NO PORTO", C_TXT);
    } else {
        draw_text_big_c(56, "FIM DO PRAZO", C_BAD);
        draw_text_c(76, "60 DIAS PASSARAM", C_TXT);
        draw_text_c(84, "META ADIADA", C_TXT);
    }
    draw_text(30, 104, "CREDITOS", C_HI);
    draw_num(70, 104, credits, C_TXT);
    draw_text(30, 114, "DIAS", C_HI);
    draw_num(70, 114, day, C_TXT);
    draw_text(30, 124, "VIAGENS", C_HI);
    draw_num(70, 124, trips, C_TXT);
    draw_text_c(150, "ENTER VOLTA", C_HI);
}

/* ---------------- regras --------------------------------------- */

static void end_game(int kind)
{
    end_kind = kind;
    game_state = 5;
    if (credits > hi_credits)
        hi_credits = credits;
    mirror_score();
    draw_end();
    if (kind == 1)
        sfx_fanfare();
    else
        sfx_doom();
}

static void check_end(void)
{
    if (game_state == 5)
        return;
    if (moon == 0 && credits >= GOAL) {
        end_game(1);
        return;
    }
    if (credits < 0) {
        end_game(2);
        return;
    }
    /* encalhado: sem carga e sem como comprar o combustivel
     * minimo para sair da lua (25 unidades) */
    if (cargo_total() == 0 && fuel < 25
        && credits < (25 - fuel) * fuel_price) {
        end_game(2);
        return;
    }
    if (day > DAY_LIMIT)
        end_game(3);
}

static void new_game(void)
{
    int i;
    credits = 1000;
    fuel = 0;
    day = 1;
    moon = 0;
    sel = 0;
    trips = 0;
    end_kind = 0;
    event_kind = 0;
    for (i = 0; i < NCOMM; i++)
        cargo[i] = 0;
    for (i = 0; i < NMOON; i++)
        visited[i] = 0;
    visited[0] = 1;
    rng_state = (unsigned int)(ticks * 977U + 54321U);
    roll_prices();
    set_msg("BEM-VINDO A EPSILON",
            "COMPRE COMB. (F) E CARGA.");
    game_state = 1;
    mirror_score();
    draw_market();
}

/* saturacao: negociar q unidades mexe no preco local */
static void saturate(int comm, int qty, int buying)
{
    int p = price[comm];
    if (buying)
        p = p * (100 + qty / 2) / 100;
    else
        p = p * (100 - qty / 2) / 100;
    price[comm] = p < 1 ? 1 : p;
}

static void msg_qty(const char *verb, int qty, const char *what,
                    const char *tail)
{
    char buf[34], n[8];
    scopy(buf, verb);
    num_to_str(n, qty);
    scat(buf, n);
    scat(buf, " ");
    scat(buf, what);
    scat(buf, ".");
    set_msg(buf, tail);
}

static void do_buy(int qty)
{
    int room = HOLD_CAP - cargo_total();
    int afford = credits / price[sel];
    if (qty > room)
        qty = room;
    if (qty > afford)
        qty = afford;
    if (qty <= 0) {
        set_msg("NAO DA P/ COMPRAR",
                "VEJA CREDITOS/PORAO");
        sfx_bad();
        return;
    }
    credits -= qty * price[sel];
    cargo[sel] += qty;
    msg_qty("COMPROU ", qty, comm_name[sel],
            "BOA VIAGEM");
    saturate(sel, qty, 1);
    sfx_coin();
    mirror_score();
}

static void do_sell(int qty)
{
    if (qty > cargo[sel])
        qty = cargo[sel];
    if (qty <= 0) {
        set_msg("SEM ISSO NO PORAO", "");
        sfx_bad();
        return;
    }
    credits += qty * price[sel];
    cargo[sel] -= qty;
    msg_qty("VENDEU ", qty, comm_name[sel],
            "CAIXA FELIZ");
    saturate(sel, qty, 0);
    sfx_coin();
    mirror_score();
}

static void do_fuel(int qty)
{
    int room = TANK_CAP - fuel;
    int afford = credits / fuel_price;
    if (qty > room)
        qty = room;
    if (qty > afford)
        qty = afford;
    if (qty <= 0) {
        set_msg("SEM CREDITOS P/ COMB.",
                "VENDA CARGA OU FALENCIA");
        sfx_bad();
        return;
    }
    credits -= qty * fuel_price;
    fuel += qty;
    msg_qty("TANQUE: +", qty, "UNIDADES",
            "PARTA COM P");
    sfx_ok();
    mirror_score();
}

static int qty_value(void)
{
    int i, v = 0;
    for (i = 0; i < qty_len; i++)
        v = v * 10 + (qty_buf[i] - '0');
    return v;
}

/* chegada a uma lua: taxa, precos, perigos e encontros */
static void arrive(int dest)
{
    char buf[34];
    moon = dest;
    trips++;
    day++;
    roll_prices();
    if (dest != 5) {                    /* DELTA nao cobra taxa */
        credits -= PORT_FEE;
    }
    scopy(buf, "CHEGOU A ");
    scat(buf, moon_name[dest]);
    scat(buf, ". TAXA 15.");
    if (dest == 5)
        scopy(buf, "CHEGOU A DELTA, SEM TAXA.");
    set_msg(buf, "PRECOS NOVOS");
    if (dest == 0 && cargo[4] > 0) {
        /* alfandega de Epsilon: boosterspice e ilegal */
        cargo[4] = 0;
        credits -= 100;
        set_msg("ALFANDEGA CONFISCOU O",
                "BOOSTERSPICE. MULTA 100!");
        sfx_bad();
    }
    if (dest == 4) {
        /* radiacao de Gamma estraga parte da comida */
        int lost = 0, i;
        for (i = 1; i <= 3; i++) {
            int spoil = (cargo[i] + 3) / 4;
            if (cargo[i] > 0 && spoil < 1)
                spoil = 1;
            if (spoil > cargo[i])
                spoil = cargo[i];
            cargo[i] -= spoil;
            lost += spoil;
        }
        if (lost > 0) {
            char n[8];
            scopy(buf, "RADIACAO ESTRAGOU ");
            num_to_str(n, lost);
            scat(buf, n);
            scat(buf, " DE COMIDA.");
            set_msg(buf, "GAMMA NAO PERDOA.");
            sfx_bad();
        }
    }
    mirror_score();
    check_end();
    if (game_state == 5)
        return;
    game_state = 1;
    /* encontro especial na primeira visita a cada lua */
    if (!visited[dest]) {
        visited[dest] = 1;
        qty_len = 0;
        if (dest == 1) {
            event_kind = 1;
            quiz_a = 3 + (int)(rng() % 17);
            quiz_b = 3 + (int)(rng() % 10);
            quiz_mul = (int)(rng() % 2);
            quiz_answer = quiz_mul ? quiz_a * quiz_b
                                   : quiz_a + quiz_b;
            game_state = 4;
            draw_event();
            return;
        }
        if (dest == 3) {
            event_kind = 2;
            landing_pos = 0;
            landing_dir = 2;
            game_state = 4;
            draw_landing();
            return;
        }
        if (dest == 2) {
            event_kind = 3;
            angle_ideal = 40 + ((int)(rng() % 5) - 2) * 5;
            game_state = 4;
            draw_event();
            return;
        }
    }
    draw_market();
}

static void travel_to(int dest)
{
    int need;
    if (dest == moon) {
        set_msg("JA ESTA NESSA LUA", "");
        sfx_bad();
        draw_travel();
        return;
    }
    need = trip_fuel(moon, dest);
    if (fuel < need) {
        char buf[34], n[8];
        scopy(buf, "FALTA COMBUSTIVEL: ");
        num_to_str(n, need);
        scat(buf, n);
        scat(buf, ".");
        set_msg(buf, "ABASTECA COM F");
        sfx_bad();
        game_state = 1;
        draw_market();
        return;
    }
    fuel -= need;
    sfx_travel();
    arrive(dest);
}

static void resolve_event(void)
{
    int ans = qty_value();
    if (event_kind == 1) {
        if (ans == quiz_answer) {
            credits += 40;
            set_msg("PSIONS PAGAM 40", "BOM CALCULO!");
            sfx_coin();
        } else {
            credits -= 50;
            set_msg("ERRADO. PSIONS RIEM", "MULTA DE 50");
            sfx_bad();
        }
    } else if (event_kind == 3) {
        int diff = ans > angle_ideal ? ans - angle_ideal
                                     : angle_ideal - ans;
        if (diff == 0) {
            credits += 30;
            set_msg("POUSO PERFEITO!", "BONUS 30");
            sfx_coin();
        } else if (diff <= 10) {
            credits -= 20;
            set_msg("POUSO DURO.", "REPAROS: 20.");
            sfx_bad();
        } else {
            credits -= 80;
            set_msg("ANGULO ERRADO!", "REPARO: 80.");
            sfx_bad();
        }
    }
    event_kind = 0;
    qty_len = 0;
    mirror_score();
    game_state = 1;
    check_end();
    if (game_state != 5)
        draw_market();
}

static void resolve_landing(void)
{
    if (landing_pos >= 24 && landing_pos <= 40) {
        credits += 30;
        set_msg("POUSO SUAVE!", "BONUS 30");
        sfx_coin();
    } else {
        int lost = cargo_total() / 10;
        int i;
        credits -= 60;
        for (i = 0; i < NCOMM && lost > 0; i++) {
            int take = cargo[i] < lost ? cargo[i] : lost;
            cargo[i] -= take;
            lost -= take;
        }
        set_msg("POUSO BRUSCO!", "REPARO 60, CARGA PERDIDA");
        sfx_bad();
    }
    event_kind = 0;
    mirror_score();
    game_state = 1;
    check_end();
    if (game_state != 5)
        draw_market();
}

/* ---------------- entrada por estado --------------------------- */

static void start_qty(int mode)
{
    qty_mode = mode;
    qty_len = 0;
    game_state = 3;
    draw_qty();
}

static void confirm_qty(int all)
{
    int qty;
    if (all) {
        if (qty_mode == 0)
            qty = HOLD_CAP;
        else if (qty_mode == 1)
            qty = cargo[sel];
        else
            qty = TANK_CAP;
    } else {
        qty = qty_value();
    }
    game_state = 1;
    if (qty_mode == 0)
        do_buy(qty);
    else if (qty_mode == 1)
        do_sell(qty);
    else
        do_fuel(qty);
    check_end();
    if (game_state != 5)
        draw_market();
}

static void handle_key(int ch)
{
    if (game_state == 0) {              /* titulo */
        if (ch == '[' || ch == '\\')
            new_game();
        return;
    }
    if (game_state == 5) {              /* fim */
        if (ch == '[' || ch == '\\') {
            game_state = 0;
            draw_title();
        }
        return;
    }
    if (game_state == 6) {              /* ajuda */
        if (ch == '[' || ch == '\\' || ch == 'X') {
            game_state = 1;
            draw_market();
        }
        return;
    }
    if (game_state == 1) {              /* mercado */
        if (ch >= '1' && ch <= '7') {
            {
                int old = sel;
                sel = ch - '1';
                draw_row(old);
                draw_row(sel);
            }
        } else if (ch == 'C') {
            start_qty(0);
        } else if (ch == 'V') {
            start_qty(1);
        } else if (ch == 'F') {
            start_qty(2);
        } else if (ch == 'P') {
            game_state = 2;
            set_msg("ESCOLHA DESTINO", "");
            draw_travel();
        } else if (ch == 'A') {
            game_state = 6;
            draw_help();
        }
        return;
    }
    if (game_state == 2) {              /* destino */
        if (ch >= '1' && ch <= '6')
            travel_to(ch - '1');
        else if (ch == 'X') {
            game_state = 1;
            set_msg("VIAGEM CANCELADA", "");
            draw_market();
        }
        return;
    }
    if (game_state == 3) {              /* quantidade */
        if (ch >= '0' && ch <= '9') {
            if (qty_len < 3) {
                qty_buf[qty_len++] = (char)ch;
                draw_qty_line();
            }
        } else if (ch == ']') {         /* DEL */
            if (qty_len > 0)
                qty_len--;
            draw_qty_line();
        } else if (ch == 'T') {
            confirm_qty(1);
        } else if (ch == '[') {         /* ENTER */
            confirm_qty(0);
        } else if (ch == 'X') {
            game_state = 1;
            set_msg("CANCELADO.", "");
            draw_market();
        }
        return;
    }
    if (game_state == 4) {              /* encontro */
        if (event_kind == 2) {          /* pouso em Beta */
            if (ch == '[' || ch == '\\')
                resolve_landing();
            return;
        }
        if (ch >= '0' && ch <= '9') {
            if (qty_len < 4) {
                qty_buf[qty_len++] = (char)ch;
                draw_answer();
            }
        } else if (ch == ']') {
            if (qty_len > 0)
                qty_len--;
            draw_answer();
        } else if (ch == '[') {
            if (qty_len > 0)
                resolve_event();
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
    for (i = 0; i < 16; i++)
        MC_RECORD[i] = 0;
    *MC_JOB = 0xC9;                 /* RET */
    *MC_SCOREA = 0;
    *MC_SCOREB = 0;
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
    hi_credits = 0;
    credits = 0;
    game_state = 0;
    __asm__("\tdi\n");
    gaming_mode_init();
#if VIDEO_RG6
    z80_outp(0x80, 0x9E);           /* RG6/HGR, CSS=1 */
#else
    z80_outp(0x80, 0x98);           /* CG6, CSS=0 */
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
        if (game_state == 4 && event_kind == 2) {
            landing_pos += landing_dir;
            if (landing_pos >= 64) {
                landing_pos = 64;
                landing_dir = -2;
            }
            if (landing_pos <= 0) {
                landing_pos = 0;
                landing_dir = 2;
            }
            draw_landing_marker();
        }
        frame_wait();
    }
    return 0;
}
