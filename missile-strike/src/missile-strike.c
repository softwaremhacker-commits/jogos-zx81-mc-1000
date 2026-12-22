/* MISSILE STRIKE ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * Senecamen Apprentice Rat
 * nao tem edicao ZX81/TS1000
 * confirmada nas buscas.
 * Substituto: Missile Strike,
 * de David Lawrence, type-in
 * para ZX81 16K em Popular
 * Computing Weekly vol. 1
 * n. 32, 25 de novembro de
 * 1982, p. 8: seis bases de
 * misseis com estoque de
 * ogivas contra naves
 * alienigenas de escudo 0-9
 * que descem; comandos base,
 * angulo, atraso e potencia
 * (1, 2, 4, 8, 16...);
 * impacto direto causa o
 * dobro da potencia, explosao
 * proxima perde metade do
 * dano por casa de distancia;
 * dano igual ao escudo deixa
 * casco sem forca que bloqueia
 * tiros; nave que pousa rouba
 * ogivas iguais ao escudo;
 * nave de suprimento sem
 * escudo (asterisco) pousa e
 * entrega 100 ogivas, mas
 * some com qualquer explosao;
 * sem comando a tempo, os
 * alienigenas descem sem tiro
 * (DEFAULT). Corpo da edicao
 * conferido (ZX81 16K, nao
 * Spectrum nem ZX80).
 * Anti-duplicado: slug
 * missile-strike, titulo,
 * autor e fonte+edicao+pagina
 * conferidos nos 3 catalogos,
 * em repo/ e em todas as
 * pastas de sequencia, variantes com
 * e sem hifen livres (Missile,
 * Missile Command e Missile
 * Launcher ja convertidos sao
 * outros jogos, de outras
 * fontes). Descartados na
 * busca por colisao/variante:
 * Alphabet Invaders, ZX Maze,
 * Bat-and-Ball, Space Shuttle
 * e Chase ja convertidos;
 * Anagrams/Chomp/3-Dimensional
 * Cubes com variantes ja
 * convertidas; Micromouse,
 * Money Grabber, Pinball e
 * Power Boat idem; Island of
 * Secrets e Mystery of Silver
 * Mountain sem versao ZX81
 * confirmada (conversoes do
 * livro sao Spectrum 48K).
 * Sem ROM/codigo/arte/
 * listagem copiados; mecanica
 * recriada da descricao
 * publica, adaptacoes
 * declaradas: campo 20x9 com
 * atraso maximo 9 (o original
 * tinha 18 de altura), angulo
 * 0-9 para leste como no
 * original, quatro comandos
 * num painel (O/P ajusta, A/Z
 * escolhe o campo, M lanca)
 * em vez de prompts em
 * sequencia, suprimento a
 * cada 8 turnos a partir do
 * turno 2, pontos, vidas,
 * cota B 12/20 naves, nivel
 * A pelo tempo por turno
 * (facil 45 s, normal 25 s,
 * dificil 10 s) e ogivas
 * iniciais 160/96/48.
 * 3 vidas, metade da cota da
 * vida extra, bonus 300 da
 * cota e 100 por vida; ficar
 * sem ogivas custa vida e
 * chegam 32 de emergencia.
 * Q inerte no teclado (baixo
 * do joystick 1). ESPACO
 * pausa (ENTER/R/T), H ajuda.
 * Quem comeca escolhe
 * controle, sem misturar.
 * pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 570, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6,
 * RG6 -DMONO preto/branco,
 * SG6 -DSG6 placar blocos.
 * BSS<$4000.
 */
#define MOVE_RIGHT 1
#define MOVE_LEFT  2
#define MOVE_DOWN  4
#define MOVE_UP    8
#define MOVE_FIRE  16

#if defined(SG6)
#define C_BG      4
#define C_FIELD   4
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     0
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    3
#define C_PACK    2
#define C_SKIN    1
#define C_BEAM    2
#define C_TRAP    3
#define C_WIN     0
#define C_BORDER  2
#define C_PAREDE    0
#define C_FRIGHT  3
#define C_DIRTY   2
#define C_PIGEON   2
#define C_MAN  1
#define C_GOLD    1
#define C_FRAME  1
#define C_SQUEEGEE  0
#elif defined(MONO)
#define C_BG      1
#define C_FIELD   1
#define C_TXT     0
#define C_ACC     0
#define C_GHOST   0
#define C_FOG     0
#define C_DOT     0
#define C_EYE     1
#define C_SUIT    0
#define C_PACK    0
#define C_SKIN    0
#define C_BEAM    0
#define C_TRAP    0
#define C_WIN     1
#define C_BORDER  0
#define C_PAREDE    0
#define C_FRIGHT  0
#define C_DIRTY   0
#define C_PIGEON   0
#define C_MAN  0
#define C_GOLD    0
#define C_FRAME  0
#define C_SQUEEGEE  0
#else
/* CG6: sala azul, heroi,
 * letra e cartoes amarelos,
 * sombra vermelha, vela verde */
#define C_BG      2
#define C_FIELD   2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   0
#define C_FOG     2
#define C_DOT     1
#define C_EYE     2
#define C_SUIT    3
#define C_PACK    3
#define C_SKIN    1
#define C_BEAM    1
#define C_TRAP    3
#define C_WIN     1
#define C_BORDER  1
#define C_PAREDE    2
#define C_FRIGHT  3
#define C_DIRTY   3
#define C_PIGEON   3
#define C_MAN  3
#define C_GOLD    1
#define C_FRAME  1
#define C_SQUEEGEE  2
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

static void rect(int x, int y, int w, int h,
                 unsigned char c)
{
#ifdef MONO
    rect_raw(x, y, w, h, c ? 3 : 0);
#else
    rect_raw(x, y, w, h, c);
#endif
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
    ld      (hl), 0xAA  /* ceu azul CG6 */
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
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01},
    {0x20,0x10},{0x08,0x04},{0x02,0x01},{0x20,0x10},
    {0x08,0x04},{0x02,0x01},{0x20,0x10},{0x08,0x04},
    {0x02,0x01},{0x20,0x10},{0x08,0x04},{0x02,0x01}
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

static void rect_el(int ex, int ey, int ew, int eh, unsigned char c);
#asm
; rect_el em assembly: a versao em C deixava
; a faixa do rio lenta demais na SG6
_rect_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    ld (re_c),a
    rrca
    rrca
    and $C0
    ld (re_col),a
    ld a,(ix+12)
    ld (re_ex),a
    cp 64
    jp nc,re_done
    ld a,(ix+10)
    ld (re_ey),a
    cp 48
    jp nc,re_done
    ld a,(ix+8)
    ld (re_ew),a
    ld a,(ix+6)
    ld (re_eh),a
re_row:
    ld a,(re_eh)
    or a
    jp z,re_done
    dec a
    ld (re_eh),a
    ld a,(re_ey)
    cp 48
    jp nc,re_nextrow
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_row_off
    add hl,de
    ld e,(hl)
    inc hl
    ld d,(hl)
    ld hl,(_sg_target)
    add hl,de
    ld a,(re_ex)
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld (re_ptr),hl
    ld a,(re_ey)
    ld l,a
    ld h,0
    add hl,hl
    ld de,_sg_mask
    add hl,de
    ld (re_mask),hl
    ld a,(re_ew)
    ld (re_i),a
    ld a,(re_ex)
    ld (re_x),a
re_elem:
    ld a,(re_i)
    or a
    jp z,re_nextrow
    dec a
    ld (re_i),a
    ld a,(re_x)
    cp 64
    jp nc,re_nextrow
    and 1
    ld e,a
    ld d,0
    ld hl,(re_mask)
    add hl,de
    ld b,(hl)
    ld hl,(re_ptr)
    ld a,(re_c)
    cp 4
    jp nc,re_clear
    ld a,(hl)
    ld c,a
    ld a,b
    cpl
    and c
    and $3F
    ld c,a
    ld a,(re_col)
    or c
    or b
    ld (hl),a
    jp re_adv
re_clear:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
re_adv:
    ld a,(re_x)
    inc a
    ld (re_x),a
    and 1
    jp nz,re_elem
    ld hl,(re_ptr)
    inc hl
    ld (re_ptr),hl
    jp re_elem
re_nextrow:
    ld a,(re_ey)
    inc a
    ld (re_ey),a
    jp re_row
re_done:
    pop ix
    ret
re_c: db 0
re_col: db 0
re_ex: db 0
re_ey: db 0
re_ew: db 0
re_eh: db 0
re_i: db 0
re_x: db 0
re_ptr: dw 0
re_mask: dw 0
#endasm

static void clear_screen(void)
{
#asm
    ld      hl, 0x8000
    ld      de, 0x8001
    ld      bc, 511
    ld      (hl), 0x00  /* fundo preto SG6 */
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

static const unsigned int font[46] = {
    0x0000, 0x7B6F, 0x2C97, 0x73E7, 0x72CF, 0x5BC9, 0x79CF, 0x79EF, 0x7292, 0x7BEF, 0x7BCF, 0x2BED, 0x6BAE, 0x3923, 0x6B6E, 0x79A7, 0x79A4, 0x396B, 0x5BED, 0x7497, 0x726A, 0x5BAD, 0x4927, 0x5FED, 0x5FFD, 0x2B6A, 0x6BA4, 0x2B73, 0x6BAD, 0x388E, 0x7492, 0x5B6F, 0x5B6A, 0x5BFD, 0x5AAD, 0x5A92, 0x72A7, 0x01C0, 0x2482, 0x4454, 0x05D0, 0x12A4, 0x0410, 0x0002, 0x0E38, 0x72C2
};

static unsigned int glyph_for(char ch)
{
    if (ch >= '0' && ch <= '9') return font[1 + ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return font[11 + ch - 'A'];
    if (ch == '-') return font[37];
    if (ch == '!') return font[38];
    if (ch == '>') return font[39];
    if (ch == '+') return font[40];
    if (ch == '/') return font[41];
    if (ch == ':') return font[42];
    if (ch == '.') return font[43];
    if (ch == '=') return font[44];
    if (ch == '?') return font[45];
    return font[0];
}

#ifndef SG6
static void plot_raw(int x, int y, unsigned char c);
#asm
_plot_raw:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+8)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,(ix+4)
    and 3
    ld c,a
    ld a,3
    inc b
    dec b
    jr z,plot_noshift
plot_shift:
    sla c
    sla a
    djnz plot_shift
plot_noshift:
    cpl
    ld b,a
    ld l,(ix+6)
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(ix+8)
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
    ld a,(hl)
    and b
    or c
    ld (hl),a
    pop ix
    ret
#endasm
#endif

static void draw_text_xy(int x, int y, const char *s,
                         unsigned char c, int scale)
{
    int r, col;
    unsigned int g;
#ifndef SG6
#ifdef MONO
    c = c ? 3 : 0;
#endif
#endif
    for (; *s; s++) {
        g = glyph_for(*s);
        for (r = 0; r < 5; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 3)) & 7) & (4 >> col)) {
#ifdef SG6
                    sg_plot_el(x + col, y + r, c);
#else
                    if (scale > 1)
                        rect_raw(x + col * scale,
                                 y + r * scale,
                                 scale, scale, c);
                    else
                        plot_raw(x + col, y + r, c);
#endif
                }
#ifdef SG6
        x += 4;
#else
        x += 4 * scale;
#endif
    }
}

#ifdef SG6
/* letras de bloco 3x3 (placar/muro SG6) */
static void mini_text(int x, int y, const char *s, unsigned char c)
{
    int r, col;
    for (; *s; s++) {
        unsigned int g = glyph_for(*s);
        for (r = 0; r < 3; r++)
            for (col = 0; col < 3; col++)
                if (((g >> (12 - r * 6)) & 7) & (4 >> col))
                    sg_plot_el(x + col, y + r, c);
        x += 4;
    }
}
#endif

/* linha de texto: apaga a faixa e escreve centrado.
 * row 0..11 nas telas de muro; no jogo, pos e o y
 * (pixels CG6/RG6, elementos SG6). */
static void text_at(int pos, const char *s, unsigned char c)
{
    int x;
#ifdef SG6
    rect_el(0, pos, 64, 3, C_BG);
    x = (64 - slen(s) * 4) / 2;
    if (x < 0) x = 0;
    mini_text(x, pos, s, c);
#else
    rect(0, pos, 128, 16, C_BG);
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
 * Y1 (0xFD): A=01 I/joy-sobe=02 Q/joy-cai=04 Y/joy-esq=08
 *            1/joy-dir=10 9/fogo=20
 * Y0 (0xFE): P=04   Y5 (0xDF): M=02   Y7 (0x7F): O=02
 * Y4 (0xEF): espaco=08. Matriz completa p/ teclas extras:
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
    /* passos simples: "return ~z80_inp(0x40)"
     * miscompilou aqui (lia a porta $20) */
    latch = (unsigned char)z80_inp(0x40);
    latch = (unsigned char)~latch;
    return latch;
}

int control_joystick_mode;
static int input_fire_joy;
int input_fire_key;
static unsigned int ev_prev;
int ev_char;

static unsigned char prev_line[8];

static void poll_input(void)
{
    /* matriz completa: linha r pelo latch
     * ~(1<<r), bit c = coluna c das tabelas
     * @ABCDEFG / HIJKLMNO / PQRSTUVW /
     * XYZ[\]^_ / 01234567 / 89:;,-./
     * ([ = ENTER, ] = apagar, \ = espaco) */
    static const char cols[6][9] = {
        "@ABCDEFG", "HIJKLMNO", "PQRSTUVW",
        "XYZ[\\]^_", "01234567", "89:;,-./"
    };
    int r, c;
    unsigned char cur, novo;
    ev_char = 0;
    for (r = 0; r < 8; r++) {
        cur = scan_line((unsigned char)~(1 << r));
        novo = (unsigned char)(cur & ~prev_line[r]);
        if (novo && !ev_char) {
            for (c = 0; c < 6; c++)
                if (novo & (1 << c)) {
                    ev_char = cols[c][r];
                    break;
                }
        }
        prev_line[r] = cur;
    }
}

static void input_reset(void)
{
    int i;
    for (i = 0; i < 8; i++) prev_line[i] = 0;
    ev_prev = 0;
    ev_char = 0;
}


static int read_input(void)
{
    int input = 0;
    unsigned char y1 = scan_line(0xFD);
    input_fire_joy = (y1 & 0x20) != 0;    /* fogo ou 9 */
    input_fire_key = 0;
    if (control_joystick_mode) {
        /* joystick 1 na linha Y1: I sobe, Q cai,
         * Y esquerda, 1 direita, 9 fogo */
        if (y1 & 0x02) input |= MOVE_UP;
        if (y1 & 0x04) input |= MOVE_DOWN;
        if (y1 & 0x08) input |= MOVE_LEFT;
        if (y1 & 0x10) input |= MOVE_RIGHT;
        if (input_fire_joy) input |= MOVE_FIRE;
    } else {
        /* teclado: O/P esquerda/
         * direita, A/Z sobe/desce,
         * M lanca luz.
         * Q nao e usado
         * no teclado: e o baixo do joystick */
        if (scan_line(0x7F) & 0x02) input |= MOVE_LEFT;
        if (scan_line(0xFE) & 0x04) input |= MOVE_RIGHT;
        if (y1 & 0x01) input |= MOVE_UP;
        if (scan_line(0xFB) & 0x08) input |= MOVE_DOWN;
        if (scan_line(0xDF) & 0x02) {
            input_fire_key = 1;
            input |= MOVE_FIRE;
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

static void ay_tone(int chan, int period, int vol)
{
    ay_write((unsigned char)(chan * 2), (unsigned char)(period & 0xFF));
    ay_write((unsigned char)(chan * 2 + 1),
             (unsigned char)((period >> 8) & 0x0F));
    ay_write((unsigned char)(8 + chan), (unsigned char)vol);
}

static void ay_init(void)
{
    int i;
    ay_write(7, AY_MIXER);
    for (i = 0; i < 3; i++)
        ay_tone(i, 0, 0);
}

/* som sem bloquear o jogo: o tom fica
 * ligado por alguns quadros e o laco
 * principal desliga (pulo e queda
 * acontecem toda hora neste jogo) */
static int sfx_left;
static void sfx(int kind)
{
    static const int per[5] = {128, 500, 170, 90, 510};
    ay_tone(0, per[kind], 10);
    sfx_left = kind == 3 ? 18 : 4;
}
#define sfx_ok()      sfx(0)
#define sfx_bad()     sfx(1)
#define sfx_flag()    sfx(2)
#define sfx_fanfare() sfx(3)
#define sfx_boom()    sfx(4)


/* ---------------- o jogo ---------------- */
int game_state;

unsigned int score, hi_score;
int round_no, games, frame_no;
int phase_no, last_result;
int opt_speed, opt_lives;
int seconds_no, total_pts;
int cursor_x, cursor_y, pcursor_x, pcursor_y;
int lives_no, done_no, matches_no;
int peeks_no, turns_no, nsym_no;
int time_left, view_left, hud_dirty;
int fire_prev, move_cool;
int sel_x, sel_y;
static int act_cool;
unsigned char pat[16];
unsigned char inv_on[6];
unsigned char inv_x[6];
unsigned char inv_y[6];
unsigned char stun_no[6];
static char msg_buf[20];
static unsigned int rng_state;
static int msg_tick;
static void pair(char *buf, const char *rotulo, int v)
{
    char num[10];
    scat(buf, rotulo);
    if (v < 0) { scat(buf, "-"); num_to_str(num, -v); }
    else num_to_str(num, v);
    scat(buf, num);
}
static void set_msg(const char *s)
{ scopy(msg_buf, s); msg_tick = 150; hud_dirty = 1; }
static void sync_score(void)
{
    score = total_pts > 0 ? (unsigned int)total_pts : 0;
    *(unsigned char *)0x0123 = (unsigned char)(score & 0xFF);
    *(unsigned char *)0x0124 =
        (unsigned char)((score >> 8) & 0xFF);
    if (score > hi_score) hi_score = score;
}
static int rnd(int n)
{
    rng_state = rng_state * 25173U + 13849U;
    return (int)((rng_state >> 8) % (unsigned int)n);
}
static void fillr(int x, int y, int w, int h,
                  unsigned char c)
{
#ifdef SG6
    rect_el(x, y, w, h, c);
#else
    rect(x, y, w, h, c);
#endif
}
/* Missile Strike: seis bases
 * na fileira de baixo, naves
 * de escudo 0-9 descendo um
 * passo por turno. Painel de
 * comandos: BASE 1-6, ANG
 * 0-9 (deriva para leste),
 * ATRASO 1-9 casas ate
 * explodir, POT 1/2/4/8/16
 * ogivas. O/P ajusta, A/Z
 * escolhe o campo, M lanca.
 * Dano direto = dobro da
 * potencia; por casa de
 * distancia, metade. Dano
 * maior que o escudo destroi,
 * igual deixa casco (tipo 2)
 * que bloqueia tiros, menor
 * reduz o escudo. Nave que
 * pousa rouba ogivas iguais
 * ao escudo; suprimento
 * (tipo 1, sem escudo) pousa
 * e entrega 100 ogivas, mas
 * qualquer explosao o destroi.
 * Sem lancar a tempo, DEFAULT:
 * descem sem tiro. Nivel A:
 * tempo por turno e ogivas
 * iniciais. Cota B: 12/20
 * naves destruidas.
 * grid 20x10: 0 ceu, 1 estrela,
 * 2 nave fraca, 3 solo,
 * 4 base, 5 nave forte,
 * 6 base escolhida, 7 explosao,
 * 8 solo, 9 suprimento/casco,
 * 10 missil.
 * pat0=destruidas pat1=turno
 * pat2=metade pat3=cota
 * pat4=baixo joy pat5=cota ok
 * pat6=base pat7=angulo
 * pat8=faltam pat9=tiros
 * pat10=cena pat11=turnos
 * pat12=vidas perdidas
 * pat13=tempo limite (s)
 * pat14=faltam
 * pat15=evento 1 destruiu
 * 2 casco 3 suprimento perdido
 * 5 metade 6 suprimento pousou
 * 7 cota 8 perdeu vida
 * 9 default/tempo
 * inv0 base/angulo
 * inv1 atraso/potencia exp
 * inv2 vidas/ogivas (teto 255)
 * inv3 faltam/cota ok
 * inv4 destruidas/turnos
 * inv5 nivel/campo
 * matches=destruidas nsym=cota
 * ore=destruidas
 * ore_price=suprimentos perdidos
 * sel_x=base sel_y=angulo
 * hung=tiros weight=destruidas
 * limit=tempo limite (s)
 * slot=base sel=nivel
 * spar_state=suprimento presente */
unsigned char grid[200];
static unsigned char prev_grid[200];
int ore_no, ore_price, year_no;
static int ammo_no;
static int px, py;
static int gx, gy, ex;
static int hp_no, spells_no;
static int boom_x, boom_y, boom_left;
int weight_no, limit_no, hung_no;
int sel_no, slot_no, round_timer;
int spar_state, spar_x, spar_timer, spar_target;
int stock_no[3];
int slot_item[9];
static int bee_x, bee_dir, bee_tick;
static int q_entry, q_pic, q_correct, q_off;
int base_no, angle_no, delay_no, pow_no, field_no;
int warheads_no, alien_count;
unsigned char alien_on[8];
unsigned char alien_x[8];
unsigned char alien_y[8];
unsigned char alien_shield[8];
unsigned char alien_type[8];
int miss_x, miss_y, miss_step, miss_acc, miss_tick;
static int opt_dirty;
static char hud_old[3][20];
static int hud_force;
static const unsigned char base_col[6] = {1, 4, 7, 10, 13, 16};
static int hud_same(const char *a, const char *b)
{
    int i;
    for (i = 0; i < 20; i++) {
        if (a[i] != b[i]) return 0;
        if (a[i] == 0) return 1;
    }
    return 1;
}
static void draw_hud(void)
{
    char buf[24];
    buf[0] = 0;
    pair(buf, "", total_pts);
    pair(buf, " ", matches_no);
    pair(buf, "/", nsym_no);
    pair(buf, " V", lives_no);
    if (hud_force || !hud_same(buf, hud_old[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_old[0], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_old[2])) {
#ifdef SG6
        text_at(34, msg_buf, C_TXT);
#else
        panel_line(10, msg_buf, C_TXT);
#endif
        scopy(hud_old[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static unsigned char cell_color(int code)
{
#ifdef SG6
    if (code == 1) return 1;
    if (code == 2) return 0;
    if (code == 3) return 0;
    if (code == 4) return 1;
    if (code == 5) return 3;
    if (code == 6) return 3;
    if (code == 7) return 3;
    if (code == 8) return 0;
    if (code == 9) return 1;
    if (code == 10) return 3;
    return 4;
#elif defined(MONO)
    if (code == 0) return 1;
    return 0;
#else
    if (code == 1) return 1;
    if (code == 2) return 0;
    if (code == 3) return 0;
    if (code == 4) return 1;
    if (code == 5) return 3;
    if (code == 6) return 3;
    if (code == 7) return 3;
    if (code == 8) return 0;
    if (code == 9) return 1;
    if (code == 10) return 3;
    return 2;
#endif
}
static int alien_at(int col, int row)
{
    int i;
    for (i = 0; i < 8; i++)
        if (alien_on[i] && alien_x[i] == col
            && alien_y[i] == row)
            return i;
    return -1;
}
static void draw_cell(int col, int row)
{
    int code, x, y, a;
    char buf[2];
    code = grid[row * 20 + col];
#ifdef SG6
    x = 2 + col * 3;
    y = 11 + row;
    fillr(x, y, 3, 1, C_BG);
    if (code != 0)
        fillr(x, y, 3, 1, cell_color(code));
#else
    x = 4 + col * 6;
    y = 48 + row * 8;
    fillr(x, y, 6, 8, C_BG);
    if (code == 2 || code == 5 || code == 9) {
        /* disco voador com o escudo */
        fillr(x, y + 2, 6, 3, cell_color(code));
        fillr(x + 2, y, 2, 2, cell_color(code));
        fillr(x + 1, y + 5, 1, 2, cell_color(code));
        fillr(x + 4, y + 5, 1, 2, cell_color(code));
        a = alien_at(col, row);
        if (a >= 0 && alien_type[a] == 0) {
            buf[0] = (char)('0' + alien_shield[a]);
            buf[1] = 0;
#ifdef MONO
            draw_text_xy(x + 1, y + 1, buf, 1, 1);
#else
            draw_text_xy(x + 1, y + 1, buf, C_BG, 1);
#endif
        }
    } else if (code == 4 || code == 6) {
        /* base de misseis */
        fillr(x, y + 5, 6, 3, cell_color(code));
        fillr(x + 2, y + 1, 2, 4, cell_color(code));
        fillr(x + 1, y + 3, 4, 2, cell_color(code));
    } else if (code == 10) {
        fillr(x + 2, y, 2, 5, cell_color(code));
        fillr(x + 1, y + 5, 1, 3, cell_color(code));
        fillr(x + 4, y + 5, 1, 3, cell_color(code));
    } else if (code == 7) {
        fillr(x, y + 3, 6, 2, cell_color(code));
        fillr(x + 2, y, 2, 8, cell_color(code));
        fillr(x + 1, y + 1, 1, 1, cell_color(code));
        fillr(x + 4, y + 6, 1, 1, cell_color(code));
    } else if (code == 1) {
        fillr(x + 2, y + 3, 2, 2, cell_color(code));
    } else if (code == 3 || code == 8) {
        fillr(x, y + 4, 6, 4, cell_color(code));
    } else if (code != 0) {
        fillr(x, y, 6, 8, cell_color(code));
    }
#endif
}
static void build_grid(void)
{
    int i, c;
    for (i = 0; i < 200; i++) grid[i] = 0;
    /* estrelas fixas */
    grid[0 * 20 + 3] = 1;
    grid[0 * 20 + 17] = 1;
    grid[2 * 20 + 9] = 1;
    grid[4 * 20 + 2] = 1;
    grid[5 * 20 + 18] = 1;
    grid[7 * 20 + 12] = 1;
    /* solo e bases */
    for (c = 0; c < 20; c++)
        grid[9 * 20 + c] = 8;
    for (i = 0; i < 6; i++)
        grid[9 * 20 + base_col[i]] =
            (unsigned char)(i == base_no ? 6 : 4);
    /* naves */
    for (i = 0; i < 8; i++) {
        if (!alien_on[i]) continue;
        if (alien_type[i] != 0)
            grid[alien_y[i] * 20 + alien_x[i]] = 9;
        else if (alien_shield[i] >= 6)
            grid[alien_y[i] * 20 + alien_x[i]] = 5;
        else
            grid[alien_y[i] * 20 + alien_x[i]] = 2;
    }
    if (phase_no == 3 && miss_x >= 0 && miss_x < 20
        && miss_y >= 0 && miss_y < 10)
        grid[miss_y * 20 + miss_x] = 10;
    if (boom_left > 0)
        grid[boom_y * 20 + boom_x] = 7;
}
static void field_text(char *buf, int field)
{
    buf[0] = 0;
    if (field == 0) pair(buf, "BASE ", base_no + 1);
    else if (field == 1) pair(buf, "ANG ", angle_no);
    else if (field == 2) pair(buf, "ATRASO ", delay_no);
    else pair(buf, "POT ", 1 << pow_no);
}
static void draw_options(void)
{
    int f, x, y;
    char buf[12];
    unsigned char c;
#ifdef SG6
    rect_el(0, 22, 64, 6, C_BG);
    rect_el(0, 28, 64, 6, C_BG);
#else
    rect(0, 130, 128, 14, C_BG);
    rect(0, 144, 128, 14, C_BG);
#endif
    for (f = 0; f < 4; f++) {
        field_text(buf, f);
        c = f == field_no ? C_ACC : C_TXT;
#ifdef SG6
        x = (f % 2) ? 36 : 0;
        y = 22 + (f / 2) * 6;
        draw_text_xy(x, y, buf, c, 1);
        if (f == field_no)
            fillr(x, y + 5, slen(buf) * 4 - 1, 1, C_ACC);
#else
        x = (f % 2) ? 70 : 2;
        y = 132 + (f / 2) * 14;
        draw_text_xy(x, y, buf, c, 2);
        if (f == field_no)
            fillr(x, y + 11, slen(buf) * 8 - 2, 1, C_ACC);
#endif
    }
    opt_dirty = 0;
}
static int sb_shown;
static void draw_info_lines(void)
{
    char buf[24];
    panel_line(1, "DEFENDA BASES", C_ACC);
    buf[0] = 0;
    pair(buf, "OGI ", warheads_no);
    pair(buf, " T ", round_timer / 30);
    panel_line(2, buf, C_ACC);
    sb_shown = round_timer / 30 + warheads_no * 100
        + opt_speed * 100000;
}
static void draw_entities(void)
{
    int i, col, row, key;
    build_grid();
    for (i = 0; i < 200; i++) {
        if (prev_grid[i] != grid[i]) {
            col = i;
            row = 0;
            while (col >= 20) { col -= 20; row++; }
            draw_cell(col, row);
            prev_grid[i] = grid[i];
        }
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    key = round_timer / 30 + warheads_no * 100
        + opt_speed * 100000;
    if (sb_shown != key)
        draw_info_lines();
    if (opt_dirty)
        draw_options();
}
static void draw_arena(void)
{
    int i, col, row;
#ifdef SG6
    fillr(0, 21, 64, 1, C_TXT);
#else
    fillr(2, 46, 124, 2, C_TXT);
    fillr(2, 128, 124, 2, C_TXT);
#endif
    build_grid();
    for (i = 0; i < 200; i++) {
        col = i;
        row = 0;
        while (col >= 20) { col -= 20; row++; }
        draw_cell(col, row);
        prev_grid[i] = grid[i];
    }
    pcursor_x = cursor_x;
    pcursor_y = cursor_y;
    draw_info_lines();
    draw_options();
#ifdef SG6
    text_at(38, "O/P A/Z M LANCA", C_TXT);
#else
    panel_line(11, "O/P A/Z M LANCA", C_TXT);
#endif
    pat[10] = 1;
    hud_force = 1;
    hud_dirty = 1;
}
static void draw_field(void)
{
    clear_screen();
    draw_arena();
    hud_force = 1;
    draw_hud();
}
static void finish_game(int won)
{
    last_result = won;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "BASES SALVAS!", C_ACC);
    else
        panel_line(1, "BASES CAIRAM!", C_ACC);
    panel_line(2, "MISSILE STRIKE", C_TXT);
    panel_line(3, "DESTRUIDAS", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
        buf[0] = 0; pair(buf, "TURNOS ", turns_no);
        panel_line(5, buf, C_TXT);
        buf[0] = 0; pair(buf, "PLACAR ", total_pts);
        panel_line(6, buf, C_TXT);
        buf[0] = 0; pair(buf, "RECORD ", (int)hi_score);
        panel_line(7, buf, C_ACC);
    }
    panel_line(8, "ENTER VOLTA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
    if (won) sfx_fanfare(); else sfx_boom();
}
static void sync_pat(void)
{
    int faltam, i, n;
    cursor_x = base_no;
    cursor_y = angle_no;
    px = base_no;
    py = angle_no;
    gx = field_no;
    gy = spar_state;
    ex = spar_x;
    hp_no = round_timer / 30;
    ammo_no = warheads_no;
    spells_no = hung_no;
    peeks_no = hung_no;
    n = 0;
    for (i = 0; i < 8; i++)
        if (alien_on[i]) n++;
    alien_count = n;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)base_no;
    inv_y[0] = (unsigned char)angle_no;
    inv_on[1] = 1;
    inv_x[1] = (unsigned char)delay_no;
    inv_y[1] = (unsigned char)pow_no;
    inv_on[2] = 1;
    inv_x[2] = (unsigned char)lives_no;
    inv_y[2] = (unsigned char)(warheads_no > 255
                               ? 255 : warheads_no);
    inv_on[3] = 1;
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    inv_x[3] = (unsigned char)faltam;
    inv_y[3] = (unsigned char)(matches_no >= nsym_no
                               ? 1 : 0);
    inv_on[4] = 1;
    inv_x[4] = (unsigned char)matches_no;
    inv_y[4] = (unsigned char)turns_no;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)opt_speed;
    inv_y[5] = (unsigned char)field_no;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[5] = matches_no >= nsym_no ? 1 : 0;
    pat[3] = (unsigned char)nsym_no;
    pat[6] = (unsigned char)base_no;
    pat[7] = (unsigned char)angle_no;
    pat[8] = (unsigned char)faltam;
    pat[9] = (unsigned char)hung_no;
    pat[13] = (unsigned char)limit_no;
    pat[14] = (unsigned char)faltam;
    sel_x = base_no;
    sel_y = angle_no;
    time_left = round_timer;
    weight_no = matches_no;
    sel_no = opt_speed;
    slot_no = base_no;
    stock_no[0] = opt_speed;
    stock_no[1] = field_no;
    stock_no[2] = warheads_no;
    slot_item[0] = base_no;
    slot_item[1] = angle_no;
    slot_item[2] = delay_no;
    slot_item[3] = pow_no;
    q_entry = warheads_no;
    q_pic = alien_count;
    q_correct = base_no;
}
static void spawn_alien(int type)
{
    int i, col, tries;
    for (i = 0; i < 8; i++)
        if (!alien_on[i]) break;
    if (i >= 8) return;
    col = rnd(20);
    for (tries = 0; tries < 20; tries++) {
        if (alien_at(col, 0) < 0) break;
        col++;
        if (col >= 20) col = 0;
    }
    if (alien_at(col, 0) >= 0) return;
    alien_on[i] = 1;
    alien_x[i] = (unsigned char)col;
    alien_y[i] = 0;
    alien_type[i] = (unsigned char)type;
    alien_shield[i] = type ? 0 : (unsigned char)rnd(10);
    if (type == 1) {
        spar_state = 1;
        spar_x = col;
    }
}
static void setup_turn(void)
{
    if (opt_speed == 0) round_timer = 1350;
    else if (opt_speed == 2) round_timer = 300;
    else round_timer = 750;
    limit_no = round_timer / 30;
    sb_shown = -1;
    opt_dirty = 1;
    act_cool = 0;
    sync_pat();
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    for (i = 0; i < 8; i++) alien_on[i] = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 12 : 20;
    matches_no = 0;
    done_no = 0;
    ore_no = 0;
    ore_price = 0;
    lives_no = 3;
    total_pts = 0;
    seconds_no = 0;
    year_no = 1;
    turns_no = 0;
    hung_no = 0;
    weight_no = 0;
    q_off = rnd(6);
    cursor_x = 0;
    cursor_y = 0;
    pcursor_x = 0;
    pcursor_y = 0;
    base_no = 2;
    angle_no = 0;
    delay_no = 5;
    pow_no = 2;
    field_no = 0;
    if (opt_speed == 0) warheads_no = 160;
    else if (opt_speed == 2) warheads_no = 48;
    else warheads_no = 96;
    spar_state = 0;
    spar_x = 0;
    spar_timer = 0;
    spar_target = 0;
    bee_x = 6;
    bee_dir = 1;
    bee_tick = 0;
    boom_left = 0;
    miss_x = -1;
    miss_y = -1;
    spawn_alien(0);
    if (opt_speed == 2) spawn_alien(0);
    setup_turn();
    set_msg("PROGRAME MISSIL");
    last_result = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    phase_no = 0;
    view_left = 20;
    sync_score();
    game_state = 2;
    draw_field();
}
static void end_round_pending(int code)
{
    stun_no[5] = (unsigned char)code;
    phase_no = 2;
    view_left = 50;
    act_cool = 20;
    sync_pat();
    hud_dirty = 1;
}
static void apply_pending(void)
{
    int p;
    p = stun_no[5];
    stun_no[5] = 0;
    if (p == 3) {
        total_pts += lives_no * 100;
        sync_score();
        finish_game(1);
    } else if (p == 2) {
        finish_game(0);
    } else {
        phase_no = 1;
        setup_turn();
        draw_field();
    }
}
static void boom_at(int x, int y, int left)
{
    boom_x = x;
    boom_y = y;
    boom_left = left;
    if (x >= 0 && x < 20 && y >= 0 && y < 10)
        prev_grid[y * 20 + x] = 255;
}
/* fim do turno: alienigenas
 * descem, pousos resolvem,
 * novas naves surgem; confere
 * cota, metade e ogivas */
static void end_turn(void)
{
    int i, landed_supply;
    turns_no++;
    year_no = turns_no + 1;
    landed_supply = 0;
    for (i = 0; i < 8; i++) {
        if (!alien_on[i]) continue;
        prev_grid[alien_y[i] * 20 + alien_x[i]] = 255;
        alien_y[i]++;
        if (alien_y[i] >= 9) {
            alien_on[i] = 0;
            if (alien_type[i] == 1) {
                warheads_no += 100;
                total_pts += 50;
                landed_supply = 1;
                spar_state = 0;
            } else if (alien_type[i] == 0) {
                warheads_no -= alien_shield[i];
            }
        }
    }
    if (landed_supply) {
        pat[15] = 6;
        set_msg("SUPRIMENTO +100");
        sfx_flag();
    }
    if (matches_no >= nsym_no) {
        total_pts += 300;
        pat[15] = 7;
        sync_score();
        sfx_fanfare();
        set_msg("COTA CUMPRIDA!");
        sync_pat();
        end_round_pending(3);
        return;
    }
    if (warheads_no <= 0) {
        warheads_no = 0;
        lives_no--;
        pat[12]++;
        pat[15] = 8;
        sfx_boom();
        if (lives_no <= 0) {
            set_msg("SEM OGIVAS!");
            sync_pat();
            end_round_pending(2);
            return;
        }
        warheads_no = 32;
        set_msg("EMERGENCIA +32");
    }
    spawn_alien(0);
    if (turns_no >= 10 && rnd(2))
        spawn_alien(0);
    if ((turns_no % 8) == 2 && !spar_state)
        spawn_alien(1);
    phase_no = 1;
    setup_turn();
    if (!landed_supply && pat[15] != 8)
        set_msg("PROGRAME MISSIL");
    sync_pat();
    hud_dirty = 1;
}
static void explode(void)
{
    int i, dx, dy, dist, dmg, power, killed;
    char buf[20];
    power = 1 << pow_no;
    killed = 0;
    boom_at(miss_x, miss_y, 25);
    for (i = 0; i < 8; i++) {
        if (!alien_on[i]) continue;
        dx = alien_x[i] - miss_x;
        if (dx < 0) dx = -dx;
        dy = alien_y[i] - miss_y;
        if (dy < 0) dy = -dy;
        dist = dx > dy ? dx : dy;
        if (dist > 4) continue;
        dmg = (2 * power) >> dist;
        if (dmg <= 0) continue;
        prev_grid[alien_y[i] * 20 + alien_x[i]] = 255;
        if (dmg > alien_shield[i]) {
            alien_on[i] = 0;
            if (alien_type[i] == 1) {
                ore_price++;
                spar_state = 0;
                pat[15] = 3;
                set_msg("SUPRIMENTO FOI!");
                sfx_bad();
            } else if (alien_type[i] == 2) {
                total_pts += 5;
                if (!killed) set_msg("CASCO DESTRUIDO");
            } else {
                matches_no++;
                done_no++;
                ore_no++;
                killed++;
                total_pts += 20 + alien_shield[i] * 10
                    + opt_speed * 10;
                pat[15] = 1;
            }
        } else if (dmg == alien_shield[i]
                   && alien_type[i] == 0) {
            alien_type[i] = 2;
            alien_shield[i] = 0;
            pat[15] = 2;
            set_msg("VIROU CASCO!");
            sfx_flag();
        } else if (alien_type[i] == 0) {
            alien_shield[i] =
                (unsigned char)(alien_shield[i] - dmg);
            buf[0] = 0;
            pair(buf, "ESCUDO -", dmg);
            set_msg(buf);
        }
    }
    if (killed) {
        buf[0] = 0;
        pair(buf, "DESTRUIDA x", killed);
        set_msg(buf);
        sfx_ok();
        if (matches_no * 2 >= nsym_no && !pat[2]) {
            pat[2] = 1;
            if (lives_no < 9) lives_no++;
            pat[15] = 5;
            set_msg("METADE! VIDA +1");
            sfx_flag();
        }
    } else if (pat[15] != 2 && pat[15] != 3) {
        set_msg("EXPLOSAO!");
        sfx_boom();
    }
    sync_score();
    sync_pat();
    phase_no = 4;
    view_left = 30;
    hud_dirty = 1;
}
static void launch(void)
{
    int power;
    power = 1 << pow_no;
    if (warheads_no < power) {
        set_msg("POT SEM OGIVA");
        sfx_bad();
        return;
    }
    warheads_no -= power;
    hung_no++;
    miss_x = base_col[base_no];
    miss_y = 9;
    miss_step = 0;
    miss_acc = 0;
    miss_tick = 0;
    phase_no = 3;
    set_msg("MISSIL VOANDO");
    sfx_flag();
    sync_pat();
    hud_dirty = 1;
}
static void missile_step(void)
{
    miss_tick++;
    if (miss_tick < 3) return;
    miss_tick = 0;
    if (miss_x >= 0 && miss_x < 20
        && miss_y >= 0 && miss_y < 10)
        prev_grid[miss_y * 20 + miss_x] = 255;
    miss_step++;
    miss_y--;
    miss_acc += angle_no;
    if (miss_acc >= 10) {
        miss_acc -= 10;
        miss_x++;
    }
    if (miss_x >= 20) {
        miss_x = 19;
        explode();
        return;
    }
    if (miss_y < 0) {
        miss_y = 0;
        explode();
        return;
    }
    if (alien_at(miss_x, miss_y) >= 0
        || miss_step >= delay_no)
        explode();
    sync_pat();
}
static void adjust_field(int dir)
{
    if (field_no == 0) {
        base_no += dir;
        if (base_no < 0) base_no = 0;
        if (base_no > 5) base_no = 5;
    } else if (field_no == 1) {
        angle_no += dir;
        if (angle_no < 0) angle_no = 0;
        if (angle_no > 9) angle_no = 9;
    } else if (field_no == 2) {
        delay_no += dir;
        if (delay_no < 1) delay_no = 1;
        if (delay_no > 9) delay_no = 9;
    } else {
        pow_no += dir;
        if (pow_no < 0) pow_no = 0;
        if (pow_no > 4) pow_no = 4;
    }
    opt_dirty = 1;
    sync_pat();
    hud_dirty = 1;
}
static void play_frame(int input)
{
    int fire;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (boom_left > 0) boom_left--;
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            apply_pending();
            return;
        }
    } else if (phase_no == 3) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        missile_step();
    } else if (phase_no == 4) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0)
            end_turn();
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT) {
                adjust_field(-1);
                move_cool = 5;
            } else if (input & MOVE_RIGHT) {
                adjust_field(1);
                move_cool = 5;
            } else if (input & MOVE_UP) {
                field_no--;
                if (field_no < 0) field_no = 3;
                move_cool = 8;
                opt_dirty = 1;
                sync_pat();
                hud_dirty = 1;
            } else if (input & MOVE_DOWN) {
                field_no++;
                if (field_no > 3) field_no = 0;
                move_cool = 8;
                opt_dirty = 1;
                sync_pat();
                hud_dirty = 1;
            }
        }
        fire = (input & MOVE_FIRE) ? 1 : 0;
        if (phase_no == 1 && fire && !fire_prev)
            launch();
        fire_prev = fire;
        if (phase_no == 1) {
            if (round_timer > 0) round_timer--;
            if (round_timer == 150) {
                set_msg("TEMPO ACABANDO!");
                sfx_bad();
            }
            if (round_timer == 0) {
                pat[15] = 9;
                set_msg("DEFAULT! DESCEU");
                sfx_boom();
                phase_no = 4;
                view_left = 30;
            }
            sync_pat();
        }
    }
    draw_entities();
    if (msg_tick > 0) msg_tick--;
    if (hud_dirty) draw_hud();
}
static const char *speed_name(void)
{
    if (opt_speed == 0) return "FACIL";
    if (opt_speed == 2) return "DIFICIL";
    return "NORMAL";
}
static void draw_title_status(void)
{
    char buf[24];
    buf[0] = 0; scat(buf, "A NIVEL ");
    scat(buf, speed_name());
    panel_line(6, buf, C_TXT);
    buf[0] = 0; scat(buf, "B COTA ");
    scat(buf, opt_lives ? "12" : "20");
    panel_line(7, buf, C_TXT);
}
static void draw_title(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "MISSILE", C_ACC);
    panel_line(1, "STRIKE", C_TXT);
    panel_line(2, "SEIS BASES", C_ACC);
    panel_line(3, "CONTRA AS NAVES", C_TXT);
    panel_line(4, "O/P AJUSTA", C_ACC);
    panel_line(5, "M LANCA MISSIL", C_TXT);
    draw_title_status();
    panel_line(8, "ENTER JOGA", C_ACC);
    panel_line(9, "PREPARADO POR", C_TXT);
    panel_line(10, "MARCELO COELHO", C_TXT);
    panel_line(11, "SILVA", C_TXT);
}
static void draw_help(void)
{
    hud_force = 1;
    clear_screen();
    panel_line(0, "AJUDA", C_ACC);
    panel_line(1, "BASE ANG ATRASO", C_TXT);
    panel_line(2, "POT 1 2 4 8 16", C_ACC);
    panel_line(3, "ESCUDO NAVE 0-9", C_TXT);
    panel_line(4, "DIRETO: DOBRO", C_ACC);
    panel_line(5, "DANO CAI P/CASA", C_TXT);
    panel_line(6, "VIRA CASCO", C_ACC);
    panel_line(7, "POUSO ROUBA OGI", C_TXT);
    panel_line(8, "SUPRIMENTO +100", C_ACC);
    panel_line(9, "NAO EXPLODA!", C_TXT);
    panel_line(10, "TEMPO: DEFAULT", C_ACC);
    panel_line(11, "ENTER VOLTA", C_ACC);
}
static void redraw_play(void)
{
    draw_field();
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
    int frame_div;
    round_no = 57001;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 0; opt_lives = 1;
    score = 0; total_pts = 0;
    seconds_no = 0;
    cursor_x = 0; cursor_y = 0;
    pcursor_x = 0; pcursor_y = 0;
    lives_no = 3; nsym_no = 12;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    phase_no = 0; frame_div = 0;
    rng_state = 0xACE1U;
    set_msg("PREPARE!");
    game_state = 0;
#ifdef SG6
    sg_target = (unsigned char *)0x8000;
#endif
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
    ticks = 0; next_frame = 0;
    input_reset();
    __asm__("\tei\n");
    sync_score();
    draw_title();
    for (;;) {
        int input;
        poll_input();
        input = read_input();
        frame_no++;
        rng_state += (unsigned int)frame_no;
        frame_div++;
        if (frame_div >= 30) {
            frame_div = 0;
            if (game_state == 2) seconds_no++;
        }
        if (game_state == 0) {
            if (ev_char == 'H') {
                draw_help(); game_state = 1;
            } else if (ev_char == 'A') {
                opt_speed++;
                if (opt_speed > 2) opt_speed = 0;
                draw_title_status();
            } else if (ev_char == 'B') {
                opt_lives = opt_lives ? 0 : 1;
                draw_title_status();
            } else if (ev_char == 'M'
                       || ev_char == '\\'
                       || ev_char == '[') {
                control_joystick_mode = 0;
                setup_game();
            } else if (ev_char == '9'
                       || ev_char == 'Y'
                       || ev_char == '1'
                       || ev_char == 'I'
                       || ev_char == 'Q') {
                control_joystick_mode = 1;
                setup_game();
            }
        } else if (game_state == 1
                   || game_state == 5) {
            if (ev_char == 'M' || ev_char == '9'
                || ev_char == 'S'
                || ev_char == '\\'
                || ev_char == '[') {
                draw_title(); game_state = 0;
            }
        } else if (game_state == 3) {
            if (ev_char == 'R') {
                setup_game();
            } else if (ev_char == 'T') {
                draw_title(); game_state = 0;
            } else if (ev_char == '['
                       || ev_char == '\\') {
                game_state = 2;
                redraw_play();
            }
        } else if (game_state == 2) {
            if (ev_char == '\\') {
                game_state = 3;
                panel_line(4, "PAUSA", C_ACC);
                panel_line(5, "ENTER VOLTA", C_TXT);
                panel_line(6, "R RECOMECA", C_TXT);
                panel_line(7, "T TITULO", C_TXT);
            }
            if (game_state == 2) play_frame(input);
        }
        if (msg_tick > 0) msg_tick--;
        if (sfx_left > 0) {
            sfx_left--;
            if (sfx_left == 0) ay_tone(0, 0, 0);
        }
        if (hud_dirty && game_state == 2) draw_hud();
        frame_wait();
    }
    return 0;
}
