/*
 * STAR TREK (ZX81) MC-1000 - conversao para o CCE MC-1000
 * ------------------------------------------------------------
 * Recriacao original, escrita do zero em C (z88dk, alvo
 * +mc1000), a partir das descricoes publicas do Star Trek
 * de estrategia do Sinclair ZX81 (Timex/Sinclair, anos 80):
 * o jogador comanda a Enterprise numa galaxia de 5x5
 * setores (quadrantes) para destruir 15 cruzadores
 * klingons antes da data estelar 3290, com 40 estrelas e
 * 2 bases estelares distribuidas, comandos numerados 1-6
 * (1 warp, 2 varredura de longo alcance, 3 torpedos
 * fotonicos, 4 phasers, 5 escudos, 6 lista de comandos),
 * impulso dentro do setor com A/W/D/X, atracacao em base
 * para reabastecer, colisao com objeto que nao e base
 * danificando a nave e condicao da nave verde/ambar/
 * vermelho/critico conforme inimigos e energia. Nenhuma
 * ROM foi baixada e nenhum codigo, texto, desenho ou som
 * original foi copiado; textos em portugues, desenhos,
 * valores numericos e sons sao originais. Adaptacoes
 * declaradas no README (grade interna 8x8, rumos 1-8,
 * fator de warp 1-4, custos e danos proprios).
 * Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Sequencia 10 do conjunto ZX 81 - MC 1000. Motor no padrao
 * das sequencias 01-09: modo de jogo do MC-1000
 * (-subtype=gaming, TLOAD, origem 0x0100, entrada 0x0200,
 * pagina de variaveis reinicializada, placar espelhado,
 * IRQ da ROM nao encadeada, tick proprio de 368 Hz),
 * matriz completa do teclado direto pelo AY-3-8910 com
 * reg7 reescrito a cada varredura (entrada digitada).
 * Duas versoes do mesmo fonte, grade logica 128x192: CG6
 * colorida (principal, 128x192, 4 cores CSS=0, porta
 * 0x80 = 0x98) e fiel monocromatica RG6/HGR
 * (-DVIDEO_RG6=1, 256x192, branco sobre preto, porta
 * 0x80 = 0x9E, CSS=1), como no ZX81. SG6 nao usado: jogo
 * de grade, painel e texto digitado; blocos semigraficos
 * nao comportam grade 8x8, painel e mensagens juntos.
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
 * Galaxia 5x5 quadrantes; cada quadrante e uma grade 8x8 de
 * setores. gk/gb/gs guardam, por quadrante, quantos
 * cruzadores klingons, bases e estrelas ha (a varredura de
 * longo alcance mostra base*100 + klingons*10 + estrelas,
 * como na descricao do original). Comandos 1-6 como no
 * ZX81: 1 warp (rumo 1-8 e fator 1-4), 2 varredura de
 * longo alcance, 3 torpedo fotonico (rumo 1-8), 4 phaser
 * (energia digitada), 5 escudos (nivel digitado, 0-1000,
 * transferido da energia), 6 lista de comandos. Impulso
 * dentro do quadrante com A/W/D/X. Data estelar de 3200.0
 * a 3290.0 (date_tenths conta decimos desde 3200). */

int game_state;         /* 0 titulo 1 ponte 2 prompt 3 LRS 4 ajuda 5 fim */
int energy;
int shields;
int torps;
int klingons_left;
int kills;
int qx, qy;             /* quadrante 0..4 */
int sx, sy;             /* setor 0..7 */
int kcount;             /* klingons no quadrante atual */
int kx[4], ky[4], khp[4];
int base_x, base_y;     /* -1 se nao ha base no quadrante */
int star_count;
int star_x[8], star_y[8];
int gk[25], gb[25], gs[25];
int date_tenths;
int condition;          /* 1 verde 2 ambar 3 vermelho 4 critico */
int docked;
int end_kind;           /* 1 vitoria 2 nave perdida 3 prazo */
int hi_kills;

static int prompt_kind; /* 1 warp 3 torpedo 4 phaser 5 escudos */
static int prompt_stage;
static int warp_dir;
static char qty_buf[8];
static int qty_len;
static char msg1[34], msg2[34];
static unsigned int rng_state;

static const int dir_x[9] = {0, 1, 1, 0, -1, -1, -1, 0, 1};
static const int dir_y[9] = {0, 0, -1, -1, -1, 0, 1, 1, 1};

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
    *(volatile unsigned char *)0x0123 = (unsigned char)(kills & 0xFF);
    *(volatile unsigned char *)0x0124 = (unsigned char)(kills >> 8);
}

static int iabs(int v)
{
    return v < 0 ? -v : v;
}

static int quad_index(void)
{
    return qy * 5 + qx;
}

static void update_condition(void)
{
    if (energy < 500)
        condition = 4;
    else if (kcount > 0)
        condition = 3;
    else if (base_x >= 0)
        condition = 2;
    else
        condition = 1;
}

static const char *condition_name(void)
{
    if (condition == 4) return "CRITICO";
    if (condition == 3) return "VERMELHO";
    if (condition == 2) return "AMBAR";
    return "VERDE";
}

static unsigned char condition_color(void)
{
    if (condition == 4) return C_BAD;
    if (condition == 3) return C_BAD;
    if (condition == 2) return C_TXT;
    return C_HI;
}

/* ---------------- desenho das telas ---------------------------- */

static void draw_ship_big(int x, int y)
{
    /* Enterprise esquematica, desenho proprio */
    rect(x + 10, y, 20, 3, C_HI);          /* disco */
    rect(x + 17, y + 3, 6, 3, C_HI);
    rect(x + 18, y + 6, 4, 10, C_TXT);     /* casco */
    rect(x + 2, y + 12, 5, 3, C_BAD);      /* naceles */
    rect(x + 33, y + 12, 5, 3, C_BAD);
    rect(x + 4, y + 10, 14, 2, C_TXT);
    rect(x + 22, y + 10, 14, 2, C_TXT);
}

static void draw_title(void)
{
    static const char *lines[] = {
        "COMANDO DA ENTERPRISE", "15 CRUZADORES KLINGONS",
        "GALAXIA 5X5 - 2 BASES", "DESTRUA TODOS ATE",
        "A DATA ESTELAR 3290", "1 WARP 2 VARREDURA",
        "3 TORPEDO 4 PHASER", "5 ESCUDOS 6 COMANDOS",
        "IMPULSO: A W D X", "MARCELO COELHO SILVA",
        "OAB-ES 28266"
    };
    int i;
    clear_screen();
    draw_text_big_c(10, "STAR TREK", C_TXT);
    draw_ship_big(44, 24);
    for (i = 0; i < 11; i++)
        draw_text_c(46 + i * 9, lines[i], i == 4 ? C_HI : C_TXT);
    if (hi_kills > 0) {
        draw_text(38, 150, "RECORDE", C_HI);
        draw_num(70, 150, hi_kills, C_TXT);
    }
    draw_text_c(172, "ENTER COMECA", C_HI);
}

static void draw_prompt_line(void)
{
    char buf[34];
    int i;
    rect(0, 140, 128, 16, C_BG);
    if (prompt_kind == 1 && prompt_stage == 0)
        draw_text(2, 142, "WARP: RUMO 1-8", C_HI);
    else if (prompt_kind == 1)
        draw_text(2, 142, "WARP: FATOR 1-4", C_HI);
    else if (prompt_kind == 3)
        draw_text(2, 142, "TORPEDO: RUMO 1-8", C_HI);
    else if (prompt_kind == 4 || prompt_kind == 5) {
        if (prompt_kind == 4)
            scopy(buf, "PHASER: ENERGIA ");
        else
            scopy(buf, "ESCUDOS: NIVEL ");
        for (i = 0; i < qty_len; i++) {
            int n = slen(buf);
            buf[n] = qty_buf[i];
            buf[n + 1] = 0;
        }
        scat(buf, "_ ENTER");
        draw_text(2, 142, buf, C_HI);
    }
    draw_text(2, 150, "RUMOS: 1E 2NE 3N 4NW 5W", C_TXT);
}

static void draw_main(void)
{
    int i, cx, cy;
    char buf[12];
    clear_screen();
    draw_text(2, 2, "STAR TREK", C_TXT);
    draw_text(52, 2, condition_name(), condition_color());
    if (docked)
        draw_text(96, 2, "ATRACADO", C_HI);
    /* grade do quadrante: celulas 9x9, origem (4,14) */
    for (i = 0; i <= 8; i++) {
        rect(4 + i * 9, 14, 1, 73, C_PANEL);
        rect(4, 14 + i * 9, 73, 1, C_PANEL);
    }
    for (i = 0; i < star_count; i++)
        draw_text(7 + star_x[i] * 9, 16 + star_y[i] * 9, "*", C_TXT);
    if (base_x >= 0)
        draw_text(7 + base_x * 9, 16 + base_y * 9, "B", C_TXT);
    for (i = 0; i < kcount; i++)
        draw_text(7 + kx[i] * 9, 16 + ky[i] * 9, "K", C_BAD);
    draw_text(7 + sx * 9, 16 + sy * 9, "E", C_HI);
    /* painel */
    {
        static const char *lab[8] = {"DATA","KLING","ENERG","ESCUD",
            "TORP","QUAD","SETOR","E=VOCE"};
        int val[5];
        val[0] = 3200 + date_tenths / 10;
        val[1] = klingons_left;
        val[2] = energy;
        val[3] = shields;
        val[4] = torps;
        for (i = 0; i < 8; i++) {
            draw_text(82, 14 + i * 8, lab[i], C_HI);
            if (i < 5)
                draw_num(106, 14 + i * 8, val[i], C_TXT);
        }
        num_to_str(buf, qx + 1);
        scat(buf, ",");
        num_to_str(buf + slen(buf), qy + 1);
        draw_text(102, 54, buf, C_TXT);
        num_to_str(buf, sx + 1);
        scat(buf, ",");
        num_to_str(buf + slen(buf), sy + 1);
        draw_text(106, 62, buf, C_TXT);
        draw_text(82, 78, "K=KLING", C_BAD);
    }
    /* mensagens e comandos */
    draw_text(2, 92, msg1, C_TXT);
    draw_text(2, 100, msg2, C_TXT);
    draw_text(2, 112, "1WARP 2SCAN 3TORPEDO", C_HI);
    draw_text(2, 120, "4PHASER 5ESCUDOS 6AJUDA", C_HI);
    draw_text(2, 128, "IMPULSO A W D X", C_TXT);
    if (game_state == 2)
        draw_prompt_line();
    else
        draw_text(2, 142, "B=BASE *=ESTRELA", C_TXT);
}

static void draw_lrs(void)
{
    int dx, dy, gx, gy, v;
    char buf[12];
    clear_screen();
    draw_text_big_c(10, "VARREDURA", C_TXT);
    draw_text_c(26, "BASE/KLINGONS/ESTRELAS", C_HI);
    draw_text_c(34, "CENTENA/DEZENA/UNIDADE", C_TXT);
    for (dy = -1; dy <= 1; dy++) {
        for (dx = -1; dx <= 1; dx++) {
            int x = 28 + (dx + 1) * 26;
            int y = 56 + (dy + 1) * 26;
            gx = qx + dx;
            gy = qy + dy;
            rect(x, y, 24, 1, C_PANEL);
            rect(x, y + 23, 24, 1, C_PANEL);
            rect(x, y, 1, 24, C_PANEL);
            rect(x + 23, y, 1, 24, C_PANEL);
            if (gx < 0 || gx > 4 || gy < 0 || gy > 4) {
                draw_text(x + 5, y + 9, "---", C_TXT);
            } else {
                v = gb[gy * 5 + gx] * 100 + gk[gy * 5 + gx] * 10
                    + gs[gy * 5 + gx];
                buf[0] = (char)('0' + v / 100);
                buf[1] = (char)('0' + (v / 10) % 10);
                buf[2] = (char)('0' + v % 10);
                buf[3] = 0;
                draw_text(x + 5, y + 9, buf,
                          gk[gy * 5 + gx] > 0 ? C_BAD : C_TXT);
            }
            if (dx == 0 && dy == 0)
                draw_text(x + 9, y + 16, "E", C_HI);
        }
    }
    draw_text_c(140, "CENTRO: VOCE", C_TXT);
    draw_text_c(160, "ENTER VOLTA A PONTE", C_HI);
}

static void draw_help(void)
{
    static const char *lines[] = {
        "1 WARP: RUMO 1-8, FATOR 1-4",
        "  50 ENERGIA E 1 DATA/FATOR",
        "2 VARREDURA LONGO ALCANCE",
        "3 TORPEDO RUMO 1-8: ABATE",
        "  KLINGON/BASE, PARA NA ESTRELA",
        "4 PHASER: ENERGIA DIGITADA,",
        "  DIVIDIDA, MENOS DE LONGE",
        "5 ESCUDOS: NIVEL 0-1000",
        "6 ESTA LISTA",
        "IMPULSO A/W/D/X NO QUADRANTE",
        "ATRACAR NA BASE RECARREGA",
        "COLIDIR DANIFICA A NAVE"
    };
    int i;
    clear_screen();
    draw_text_big_c(8, "COMANDOS", C_TXT);
    for (i = 0; i < 12; i++)
        draw_text(4, 30 + i * 10, lines[i], C_TXT);
    draw_text_c(164, "ENTER VOLTA", C_HI);
}

static void draw_end(void)
{
    clear_screen();
    draw_ship_big(44, 20);
    if (end_kind == 1) {
        draw_text_big_c(46, "VITORIA!", C_HI);
        draw_text_c(64, "GALAXIA LIVRE DOS KLINGONS", C_TXT);
    } else if (end_kind == 3) {
        draw_text_big_c(46, "PRAZO!", C_BAD);
        draw_text_c(64, "DATA 3290: INVASAO VENCEU", C_TXT);
    } else {
        draw_text_big_c(46, "DERROTA", C_BAD);
        draw_text_c(64, "ENTERPRISE SEM ENERGIA", C_TXT);
    }
    draw_text(30, 88, "ABATES", C_HI);
    draw_num(62, 88, kills, C_TXT);
    draw_text(30, 98, "KLINGONS", C_HI);
    draw_num(66, 98, klingons_left, C_TXT);
    draw_text(30, 108, "DATA", C_HI);
    draw_num(54, 108, 3200 + date_tenths / 10, C_TXT);
    draw_text(30, 118, "ENERGIA", C_HI);
    draw_num(62, 118, energy, C_TXT);
    draw_text_c(144, "ENTER VOLTA AO TITULO", C_HI);
}

/* ---------------- regras --------------------------------------- */

static void end_game(int kind)
{
    end_kind = kind;
    game_state = 5;
    if (kills > hi_kills)
        hi_kills = kills;
    mirror_score();
    draw_end();
    if (kind == 1)
        sfx_fanfare();
    else
        sfx_doom();
}

static int check_end(void)
{
    if (game_state == 5)
        return 1;
    if (klingons_left <= 0) {
        end_game(1);
        return 1;
    }
    if (energy <= 0) {
        end_game(2);
        return 1;
    }
    if (date_tenths >= 900) {
        end_game(3);
        return 1;
    }
    return 0;
}

static int cell_busy(int x, int y)
{
    int i;
    if (x == sx && y == sy)
        return 1;
    if (x == base_x && y == base_y)
        return 1;
    for (i = 0; i < kcount; i++)
        if (kx[i] == x && ky[i] == y)
            return 1;
    for (i = 0; i < star_count; i++)
        if (star_x[i] == x && star_y[i] == y)
            return 1;
    return 0;
}

static void place_free(int *ox, int *oy)
{
    int tries, x, y;
    for (tries = 0; tries < 200; tries++) {
        x = (int)(rng() & 7);
        y = (int)(rng() & 7);
        if (!cell_busy(x, y)) {
            *ox = x;
            *oy = y;
            return;
        }
    }
    for (y = 0; y < 8; y++)
        for (x = 0; x < 8; x++)
            if (!cell_busy(x, y)) {
                *ox = x;
                *oy = y;
                return;
            }
    *ox = 0;
    *oy = 0;
}

static void enter_quadrant(void)
{
    int i, idx = quad_index();
    kcount = 0;
    star_count = 0;
    base_x = -1;
    base_y = -1;
    docked = 0;
    if (gb[idx] > 0)
        place_free(&base_x, &base_y);
    for (i = 0; i < gk[idx] && kcount < 4; i++) {
        place_free(&kx[kcount], &ky[kcount]);
        khp[kcount] = 120 + (int)(rng() % 80);
        kcount++;
    }
    for (i = 0; i < gs[idx] && star_count < 8; i++) {
        place_free(&star_x[star_count], &star_y[star_count]);
        star_count++;
    }
    update_condition();
}

static void new_game(void)
{
    int i, placed, idx;
    for (i = 0; i < 25; i++) {
        gk[i] = 0;
        gb[i] = 0;
        gs[i] = 0;
    }
    rng_state = (unsigned int)(ticks * 977U + 4242U);
    qx = (int)(rng() % 5);
    qy = (int)(rng() % 5);
    sx = 3;
    sy = 3;
    placed = 0;
    while (placed < 15) {
        idx = (int)(rng() % 25);
        if (gk[idx] < 3) {
            gk[idx]++;
            placed++;
        }
    }
    placed = 0;
    while (placed < 2) {
        idx = (int)(rng() % 25);
        if (gb[idx] == 0) {
            gb[idx] = 1;
            placed++;
        }
    }
    for (i = 0; i < 40; i++) {
        idx = (int)(rng() % 25);
        if (gs[idx] < 6)
            gs[idx]++;
    }
    energy = 3000;
    shields = 0;
    torps = 10;
    klingons_left = 15;
    kills = 0;
    date_tenths = 0;
    end_kind = 0;
    enter_quadrant();
    set_msg("15 KLINGONS ATE 3290.",
            "2 VARREDURA, 6 AJUDA.");
    game_state = 1;
    mirror_score();
    draw_main();
}

static void apply_damage(int dmg)
{
    int absorbed = dmg < shields ? dmg : shields;
    shields -= absorbed;
    energy -= dmg - absorbed;
}

static void klingon_attack(void)
{
    int i, dist, dmg, total = 0;
    char buf[34], n[8];
    if (kcount == 0 || docked)
        return;
    for (i = 0; i < kcount; i++) {
        dist = iabs(kx[i] - sx) + iabs(ky[i] - sy);
        if (dist > 8)
            dist = 8;
        dmg = (25 + (int)(rng() % 45)) * (9 - dist) / 9;
        if (dmg < 5)
            dmg = 5;
        total += dmg;
    }
    apply_damage(total);
    scopy(buf, "KLINGONS ATIRAM: DANO ");
    num_to_str(n, total);
    scat(buf, n);
    scat(buf, ".");
    set_msg(buf, shields > 0 ? "ESCUDOS SEGURAM." :
            "ESCUDOS BAIXOS!");
    update_condition();
}

static void kill_klingon(int i)
{
    int j;
    for (j = i; j < kcount - 1; j++) {
        kx[j] = kx[j + 1];
        ky[j] = ky[j + 1];
        khp[j] = khp[j + 1];
    }
    kcount--;
    gk[quad_index()]--;
    klingons_left--;
    kills++;
    mirror_score();
}

static void after_action(int attack)
{
    update_condition();
    if (check_end())
        return;
    if (attack)
        klingon_attack();
    update_condition();
    if (check_end())
        return;
    game_state = 1;
    draw_main();
}

static void do_impulse(int dx, int dy)
{
    int tx = sx + dx, ty = sy + dy, i;
    if (tx < 0 || tx > 7 || ty < 0 || ty > 7) {
        set_msg("BORDA DO QUADRANTE.", "USE WARP P/ SAIR.");
        sfx_bad();
        draw_main();
        return;
    }
    energy -= 10;
    date_tenths += 1;
    docked = 0;
    if (tx == base_x && ty == base_y) {
        sx = tx;
        sy = ty;
        docked = 1;
        energy = 3000;
        torps = 10;
        set_msg("ATRACADO NA BASE.", "ENERGIA/TORPEDOS CHEIOS.");
        sfx_coin();
        after_action(0);
        return;
    }
    for (i = 0; i < kcount; i++) {
        if (kx[i] == tx && ky[i] == ty) {
            apply_damage(120);
            set_msg("COLISAO COM KLINGON!", "DANO 120 NA NAVE.");
            sfx_bad();
            after_action(1);
            return;
        }
    }
    for (i = 0; i < star_count; i++) {
        if (star_x[i] == tx && star_y[i] == ty) {
            apply_damage(120);
            set_msg("COLISAO COM ESTRELA!", "DANO 120 NA NAVE.");
            sfx_bad();
            after_action(1);
            return;
        }
    }
    sx = tx;
    sy = ty;
    set_msg("IMPULSO OK.", "");
    sfx_ok();
    after_action(1);
}

static void do_warp(int dir, int factor)
{
    int nx = qx + dir_x[dir] * factor;
    int ny = qy + dir_y[dir] * factor;
    char buf[34], n[8];
    if (nx < 0 || nx > 4 || ny < 0 || ny > 4) {
        set_msg("FORA DA GALAXIA 5X5.", "WARP CANCELADO.");
        sfx_bad();
        game_state = 1;
        draw_main();
        return;
    }
    energy -= 50 * factor;
    date_tenths += 10 * factor;
    qx = nx;
    qy = ny;
    enter_quadrant();
    scopy(buf, "QUADRANTE ");
    num_to_str(n, qx + 1);
    scat(buf, n);
    scat(buf, ",");
    num_to_str(n, qy + 1);
    scat(buf, n);
    scat(buf, ".");
    set_msg(buf, kcount > 0 ? "KLINGONS AQUI!"
            : "SETOR TRANQUILO.");
    sfx_travel();
    after_action(1);
}

static void do_torpedo(int dir)
{
    int x = sx, y = sy, i;
    torps--;
    date_tenths += 1;
    sfx_travel();
    for (;;) {
        x += dir_x[dir];
        y += dir_y[dir];
        if (x < 0 || x > 7 || y < 0 || y > 7) {
            set_msg("TORPEDO SE PERDEU.", "");
            after_action(1);
            return;
        }
        for (i = 0; i < kcount; i++) {
            if (kx[i] == x && ky[i] == y) {
                kill_klingon(i);
                set_msg("KLINGON DESTRUIDO!", "TORPEDO CERTEIRO.");
                sfx_coin();
                after_action(1);
                return;
            }
        }
        if (x == base_x && y == base_y) {
            gb[quad_index()] = 0;
            base_x = -1;
            base_y = -1;
            docked = 0;
            set_msg("BASE DESTRUIDA!", "QUE DESASTRE.");
            sfx_bad();
            after_action(1);
            return;
        }
        for (i = 0; i < star_count; i++) {
            if (star_x[i] == x && star_y[i] == y) {
                set_msg("TORPEDO NA ESTRELA.",
                        "ESTRELA.");
                after_action(1);
                return;
            }
        }
    }
}

static int qty_value(void)
{
    int i, v = 0;
    for (i = 0; i < qty_len; i++)
        v = v * 10 + (qty_buf[i] - '0');
    return v;
}

static void do_phaser(int amount)
{
    int i, dist, dmg, dead = 0;
    char buf[34], n[8];
    if (kcount == 0) {
        set_msg("SEM KLINGON AQUI.", "");
        sfx_bad();
        game_state = 1;
        draw_main();
        return;
    }
    if (amount <= 0 || amount > energy) {
        set_msg("ENERGIA INVALIDA.", "");
        sfx_bad();
        game_state = 1;
        draw_main();
        return;
    }
    energy -= amount;
    date_tenths += 1;
    sfx_travel();
    for (i = kcount - 1; i >= 0; i--) {
        dist = iabs(kx[i] - sx) + iabs(ky[i] - sy);
        if (dist > 7)
            dist = 7;
        dmg = (amount / kcount) * (10 - dist) / 10;
        if (dmg < 1)
            dmg = 1;
        khp[i] -= dmg;
        if (khp[i] <= 0) {
            kill_klingon(i);
            dead++;
        }
    }
    scopy(buf, "PHASER: ");
    num_to_str(n, dead);
    scat(buf, n);
    scat(buf, " ABATE(S).");
    set_msg(buf, kcount > 0 ? "AINDA HA KLINGONS."
            : "QUADRANTE LIMPO.");
    after_action(1);
}

static void do_shields(int level)
{
    int diff = level - shields;
    if (level < 0 || level > 1000 || diff > energy) {
        set_msg("NIVEL INVALIDO (0-1000).",
                "VEJA A ENERGIA.");
        sfx_bad();
        game_state = 1;
        draw_main();
        return;
    }
    energy -= diff;
    shields = level;
    set_msg("ESCUDOS AJUSTADOS.", "");
    sfx_ok();
    after_action(0);
}

/* ---------------- entrada por estado --------------------------- */

static void start_prompt(int kind)
{
    prompt_kind = kind;
    prompt_stage = 0;
    qty_len = 0;
    game_state = 2;
    draw_prompt_line();
}

static void handle_key(int ch)
{
    if (game_state == 0) {
        if (ch == '[' || ch == '\\')
            new_game();
        return;
    }
    if (game_state == 5) {
        if (ch == '[' || ch == '\\') {
            game_state = 0;
            draw_title();
        }
        return;
    }
    if (game_state == 3 || game_state == 4) {
        if (ch == '[' || ch == '\\' || ch == 'X') {
            game_state = 1;
            draw_main();
        }
        return;
    }
    if (game_state == 1) {
        if (ch == '1')
            start_prompt(1);
        else if (ch == '2') {
            game_state = 3;
            draw_lrs();
        } else if (ch == '3') {
            if (torps <= 0) {
                set_msg("SEM TORPEDOS.", "ATRACE NUMA BASE.");
                sfx_bad();
                draw_main();
            } else
                start_prompt(3);
        } else if (ch == '4')
            start_prompt(4);
        else if (ch == '5')
            start_prompt(5);
        else if (ch == '6') {
            game_state = 4;
            draw_help();
        } else if (ch == 'A')
            do_impulse(-1, 0);
        else if (ch == 'D')
            do_impulse(1, 0);
        else if (ch == 'W')
            do_impulse(0, -1);
        else if (ch == 'X')
            do_impulse(0, 1);
        return;
    }
    if (game_state == 2) {
        if (prompt_kind == 1 || prompt_kind == 3) {
            if (ch == '0' || ch == 'X') {
                set_msg("CANCELADO.", "");
                game_state = 1;
                draw_main();
                return;
            }
            if (ch < '1' || ch > '8')
                return;
            if (prompt_kind == 3) {
                do_torpedo(ch - '0');
                return;
            }
            if (prompt_stage == 0) {
                warp_dir = ch - '0';
                prompt_stage = 1;
                draw_prompt_line();
            } else if (ch >= '1' && ch <= '4') {
                do_warp(warp_dir, ch - '0');
            }
            return;
        }
        /* phaser / escudos: quantidade digitada */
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
            set_msg("CANCELADO.", "");
            game_state = 1;
            draw_main();
        } else if (ch == '[') {
            if (prompt_kind == 4)
                do_phaser(qty_value());
            else
                do_shields(qty_value());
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
    hi_kills = 0;
    game_state = 0;
    energy = 0;
    klingons_left = 15;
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
