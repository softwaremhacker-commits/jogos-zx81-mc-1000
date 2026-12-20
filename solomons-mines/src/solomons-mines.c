/* SOLOMON'S MINES ZX81 -> MC-1000
 * Troca declarada: o cogitado
 * The Birds, the Beasts and
 * the Bat nao tem edicao
 * ZX81/TS1000 confirmada nas
 * buscas: e fabula de Esopo,
 * sem jogo ZX81 localizado
 * com esse titulo (so um jogo
 * de cartas moderno).
 * Candidatos descartados por
 * serem do Spectrum no corpo
 * da edicao, apesar do sumario:
 * Card Gambit e Carol
 * (Sinclair Programs,
 * dezembro de 1983), Thirst e
 * Tank Battle (maio de 1984),
 * Hunt Saboteurs, Safari e
 * Ladder Attack (julho de
 * 1984), Blocked e Cockpit
 * (setembro de 1984).
 * Substituto: Solomon's
 * Mines, de Stuart Green,
 * type-in ZX81 16K em
 * Sinclair Programs, marco
 * de 1985 (pagina nao
 * localizada no texto
 * digitalizado; a descricao
 * publica diz que, cavando no
 * quintal, voce cai numa mina
 * desativada com sacos de
 * ouro espalhados pelos
 * niveis, que as teclas de
 * cursor 5 a 8 movem pelos
 * niveis para apanhar o ouro,
 * que e preciso ouro
 * suficiente para passar a
 * tela seguinte antes de o ar
 * acabar e que cair de um
 * nivel mata e encerra).
 * O slug solomons-mines
 * estava livre no catalogo,
 * no repo e em todas as
 * sequencias (conferido
 * antes de fixar, com/sem
 * hifen e a fonte; miner,
 * manic-miner e mines-of-
 * saturn sao outros jogos).
 * A pasta reservada
 * the-birds-the-beasts-and-
 * the-bat/ foi renomeada para
 * solomons-mines/ apos
 * confirmar que o destino
 * nao existia.
 * Sem ROM/codigo/arte/
 * listagem copiados;
 * mecanica recriada da
 * descricao publica.
 * Adaptacoes declaradas:
 * mina de 4 niveis com
 * plataformas, buracos e
 * escadas; O/P anda, A/Z
 * sobe e desce a escada e
 * M/fogo pula uma casa na
 * direcao encarada; 6 sacos
 * de ouro por tela, 4 abrem
 * a porta do topo para a
 * tela seguinte; o ar drena
 * sem parar e acabar custa
 * uma vida (3 vidas); queda
 * de 3 casas ou mais custa
 * uma vida (o original
 * encerrava na queda);
 * saco vale 50, tela vale
 * 100 mais 2 por segundo de
 * ar restante; na metade da
 * cota o ar drena o dobro;
 * nivel muda o ar inicial.
 * Q inerte no teclado (e o
 * baixo do joystick 1).
 * Cota 12/20 sacos (B),
 * A nivel, ESPACO pausa
 * (R recomeca, T titulo),
 * H ajuda. Bonus de 300 pela
 * cota e 100 por vida.
 * Quem comeca escolhe o
 * controle; nao misture.
 * Textos pt-BR sem acentos.
 * Preparado por Marcelo Coelho Silva.
 * Sequencia 255, ZX 81. Modo
 * de jogo, IRQ propria,
 * matriz AY reg7 reescrito,
 * desenho incremental. CG6
 * (fundo azul, ouro e textos
 * amarelos, plataformas
 * vermelhas, mineiro verde),
 * RG6 -DMONO (preto sobre
 * branco), SG6 -DSG6 (placar
 * em blocos, EMU1000 nao
 * renderiza SG6). BSS<$4000.
 * Sem soma de comparacoes
 * booleanas.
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
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     4
#define C_SUIT    1
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    4
#define C_TRAP    3
#define C_WIN     2
#define C_BORDER  0
#define C_PAREDE    3
#define C_FRIGHT  3
#define C_DIRTY   3
#define C_PIGEON   0
#define C_MAN  0
#define C_GOLD    1
#define C_FRAME  0
#define C_SQUEEGEE  3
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
/* CG6: fundo azul, textos
 * amarelos, moldura verde,
 * fantasmas vermelhos */
#define C_BG      2
#define C_FIELD   2
#define C_TXT     1
#define C_ACC     3
#define C_GHOST   3
#define C_FOG     2
#define C_DOT     1
#define C_EYE     0
#define C_SUIT    1
#define C_PACK    1
#define C_SKIN    1
#define C_BEAM    0
#define C_TRAP    3
#define C_WIN     2
#define C_BORDER  0
#define C_PAREDE    3
#define C_FRIGHT  3
#define C_DIRTY   3
#define C_PIGEON   0
#define C_MAN  0
#define C_GOLD    1
#define C_FRAME  0
#define C_SQUEEGEE  3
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
    ld      (hl), 0xAA  /* fundo azul CG6 */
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
        /* teclado: O/P anda,
         * A/Z sobe/desce a
         * escada, M pula.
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

/* ---------------- o jogo ---------------- */
int game_state;

unsigned int score, hi_score;
int round_no, games, frame_no, msg_id;
int phase_no, end_reason, last_result;
int opt_speed, opt_lives;
int level_no, seconds_no, total_pts;
int cursor_x, cursor_y, pcursor_x, pcursor_y;
int lives_no, done_no, matches_no;
int peeks_no, turns_no, nsym_no;
int time_left, view_left, hud_dirty;
int fire_prev, move_cool;
int sel_x, sel_y, sel_on;
static int act_cool;
static int bags_screen, screens_done, grav_tick;
static int air_left, fall_dist, facing;
static int gold_x[6];
static int gold_y[6];
static int gold_on[6];
static int lad_x[3];
static int gap_x[3];
static int door_x;
static int sec_tick;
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
{ scopy(msg_buf, s); msg_id++; msg_tick = 150; hud_dirty = 1; }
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

#ifdef SG6
#define GX(i) ((i) * 4)
#define GY(j) (5 + (j) * 3)
#define GW 4
#define GH 3
#else
#define GX(i) ((i) * 8)
#define GY(j) (28 + (j) * 11)
#define GW 8
#define GH 11
#endif

/* arena 16x9; plataformas nas
 * fileiras 8 (chao), 6, 4 e 2;
 * o mineiro anda nas fileiras
 * 7, 5, 3 e 1 e sobe escadas
 * que furam as plataformas.
 * grid: 0 vazio 1 plataforma
 * 2 escada 3 ouro 4 porta.
 * cursor_x/y = mineiro.
 * pat[0]=sacos apanhados
 * pat[1]=tela
 * pat[2]=metade da cota
 *   (ar drena o dobro)
 * pat[3]=cota (12/20)
 * pat[4]=baixo do joystick
 * pat[5]=x do mineiro
 * pat[6]=y do mineiro
 * pat[7]=ouro restante na tela
 * pat[8]=sacos na tela
 * pat[9]=ar em segundos
 * pat[10]=cena visivel
 * pat[11]=telas montadas
 * pat[12]=vidas perdidas
 * pat[13]=ar inicial (seg)
 * pat[14]=faltam p a cota
 * pat[15]=ultimo evento
 *   1 saco 5 metade
 *   7 cota 8 tela feita
 *   9 vida perdida
 * inv 0 = mineiro,
 * inv 1..4 = ouro 0..3,
 * inv 5 = porta
 * sel_on=cena, sel_x=sacos,
 * sel_y=perdas
 * stun_no[0]=espera (q)
 * stun_no[1]=passos
 * stun_no[5]=pendente
 *   3 cota 4 tela seguinte
 * matches=sacos, nsym=cota
 * peeks=pulos, turns=passos
 * done=sacos, time_left=ar
 * phase 0 prepare 1 jogando
 * 2 resultado
 * money=ouro restante,
 * people=sacos na tela,
 * mines=sacos+1, ore=telas
 * feitas, prod=telas,
 * sat=sacos, ore_price=ar
 * inicial, mine_price=sacos
 * na tela, food_spent=
 * perdas, year=tela */
unsigned char grid[144];
int money_no, people_no, mines_no, ore_no;
int prod_no, sat_no, ore_price, mine_price;
int food_spent, year_no;

static int cell_at(int x, int y)
{
    unsigned char c;
    if (x < 0 || x > 15) return 1;
    if (y < 0 || y > 8) return 1;
    c = grid[y * 16 + x];
    return c;
}
static int supported_at(int x, int y)
{
    int here, below;
    here = cell_at(x, y);
    below = cell_at(x, y + 1);
    if (here == 2) return 1;
    if (below == 1) return 1;
    if (below == 2) return 1;
    return 0;
}
static int gold_at(int x, int y)
{
    int g, gx, gy, on;
    for (g = 0; g < 6; g++) {
        on = gold_on[g];
        gx = gold_x[g];
        gy = gold_y[g];
        if (on && gx == x && gy == y)
            return g + 1;
    }
    return 0;
}
static int count_gold(void)
{
    int g, n, on;
    n = 0;
    for (g = 0; g < 6; g++) {
        on = gold_on[g];
        if (on) n++;
    }
    return n;
}
static int air_seconds(void)
{
    int s;
    s = air_left / 30;
    if (s < 0) s = 0;
    return s;
}
static int air_initial(void)
{
    if (opt_speed == 0) return 1800;
    if (opt_speed == 2) return 900;
    return 1350;
}

static char hud_cache[4][20];
static int hud_force;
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
    pair(buf, " ", air_seconds());
    if (hud_force || !hud_same(buf, hud_cache[0])) {
        panel_line(0, buf, C_TXT);
        scopy(hud_cache[0], buf);
    }
    if (hud_force || !hud_same(msg_buf, hud_cache[2])) {
        panel_line(10, msg_buf, C_TXT);
        scopy(hud_cache[2], msg_buf);
    }
    hud_force = 0;
    hud_dirty = 0;
}
static void draw_cell(int i, int j)
{
    int x, y, c;
    x = GX(i);
    y = GY(j);
    fillr(x, y, GW, GH, C_BG);
    c = cell_at(i, j);
    if (c == 1) {
        /* plataforma de pedra */
#ifdef SG6
        fillr(x, y + 1, GW, 2, C_PAREDE);
        fillr(x, y + 1, GW, 1, C_ACC);
#else
        fillr(x, y + 3, GW, 8, C_PAREDE);
        fillr(x, y + 3, GW, 2, C_ACC);
        fillr(x + 3, y + 6, 1, 5, C_BG);
#endif
    } else if (c == 2) {
        /* escada */
#ifdef SG6
        fillr(x, y, 1, GH, C_FRAME);
        fillr(x + 3, y, 1, GH, C_FRAME);
        fillr(x, y + 1, GW, 1, C_FRAME);
#else
        fillr(x + 1, y, 1, GH, C_FRAME);
        fillr(x + 6, y, 1, GH, C_FRAME);
        fillr(x + 1, y + 2, 6, 1, C_FRAME);
        fillr(x + 1, y + 6, 6, 1, C_FRAME);
        fillr(x + 1, y + 10, 6, 1, C_FRAME);
#endif
    } else if (c == 3) {
        /* saco de ouro */
#ifdef SG6
        fillr(x + 1, y, 2, 1, C_GOLD);
        fillr(x, y + 1, 4, 2, C_GOLD);
#else
        fillr(x + 3, y + 1, 2, 2, C_GOLD);
        fillr(x + 2, y + 3, 4, 2, C_GOLD);
        fillr(x + 1, y + 5, 6, 5, C_GOLD);
        fillr(x + 3, y + 7, 2, 2, C_BG);
#endif
    } else if (c == 4) {
        /* porta do topo */
#ifdef SG6
        fillr(x, y, 4, 3, C_FRAME);
        if (bags_screen >= 4)
            fillr(x + 1, y + 1, 2, 2, C_BG);
        else
            fillr(x + 1, y + 1, 2, 2, C_PAREDE);
#else
        fillr(x + 1, y, 6, 11, C_FRAME);
        if (bags_screen >= 4)
            fillr(x + 2, y + 1, 4, 10, C_BG);
        else
            fillr(x + 2, y + 1, 4, 10, C_PAREDE);
        fillr(x + 5, y + 5, 1, 2, C_GOLD);
#endif
    }
    if (i == cursor_x && j == cursor_y) {
        /* o mineiro */
#ifdef SG6
        fillr(x + 1, y, 2, 1, C_SKIN);
        fillr(x + 1, y + 1, 2, 2, C_MAN);
        fillr(x + 3, y, 1, 1, C_GOLD);
#else
        fillr(x + 2, y, 4, 2, C_GOLD);
        fillr(x + 2, y + 2, 4, 3, C_SKIN);
        fillr(x + 1, y + 5, 6, 4, C_MAN);
        fillr(x + 1, y + 9, 2, 2, C_MAN);
        fillr(x + 5, y + 9, 2, 2, C_MAN);
#endif
    }
}
static void draw_arena(void)
{
    int i, j;
    for (j = 0; j < 9; j++)
        for (i = 0; i < 16; i++)
            draw_cell(i, j);
#ifdef SG6
    fillr(0, GY(9), 64, 1, C_TXT);
#else
    fillr(0, GY(9), 128, 2, C_TXT);
#endif
    panel_line(11, "O/P A/Z M PULA", C_TXT);
    pat[10] = 1;
    sel_on = 1;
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
    end_reason = won ? 1 : 2;
    game_state = 5;
    sync_score();
    hud_force = 1;
    clear_screen();
    if (won)
        panel_line(1, "OURO DA MINA!", C_ACC);
    else
        panel_line(1, "MINA FECHOU!", C_ACC);
    panel_line(2, "SOLOMON MINES", C_TXT);
    panel_line(3, "SACOS DE OURO", C_TXT);
    {
        char buf[24];
        buf[0] = 0; pair(buf, "", matches_no);
        pair(buf, "/", nsym_no);
        panel_line(4, buf, C_TXT);
        buf[0] = 0; pair(buf, "TEMPO ", seconds_no);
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
    int faltam, g, gx, gy, on;
    for (g = 0; g < 4; g++) {
        on = gold_on[g];
        gx = gold_x[g];
        gy = gold_y[g];
        inv_on[g + 1] = (unsigned char)on;
        inv_x[g + 1] = (unsigned char)gx;
        inv_y[g + 1] = (unsigned char)gy;
    }
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)door_x;
    inv_y[5] = 1;
    inv_on[0] = 1;
    inv_x[0] = (unsigned char)cursor_x;
    inv_y[0] = (unsigned char)cursor_y;
    pat[0] = (unsigned char)matches_no;
    pat[1] = (unsigned char)year_no;
    pat[3] = (unsigned char)nsym_no;
    pat[5] = (unsigned char)cursor_x;
    pat[6] = (unsigned char)cursor_y;
    pat[7] = (unsigned char)count_gold();
    pat[8] = (unsigned char)bags_screen;
    pat[9] = (unsigned char)air_seconds();
    faltam = nsym_no - matches_no;
    if (faltam < 0) faltam = 0;
    if (faltam > 40) faltam = 40;
    pat[14] = (unsigned char)faltam;
    money_no = count_gold();
    people_no = bags_screen;
    mines_no = matches_no + 1;
    ore_no = screens_done;
    prod_no = pat[11];
    sat_no = done_no;
    mine_price = bags_screen;
    stun_no[0] = act_cool > 255
        ? 255 : (unsigned char)act_cool;
    sel_x = matches_no;
}
/* x esta no trecho principal da
 * plataforma k (o lado da escada
 * que chega nela)? */
static int seg_ok(int k, int x)
{
    int gap, lad;
    gap = gap_x[k];
    lad = lad_x[k];
    if (x == gap) return 0;
    if (lad < gap) {
        if (x < gap) return 1;
        return 0;
    }
    if (x > gap) return 1;
    return 0;
}
static int pick_x(int k, int avoid)
{
    int tries, x;
    for (tries = 0; tries < 60; tries++) {
        x = rnd(16);
        if (x == avoid) continue;
        if (k < 0) return x;
        if (seg_ok(k, x)) return x;
    }
    for (x = 0; x < 16; x++) {
        if (x == avoid) continue;
        if (k < 0) return x;
        if (seg_ok(k, x)) return x;
    }
    return 0;
}
static void setup_round(void)
{
    int i, k, g, x, y, row;
    static const int plat_row[3] = {6, 4, 2};
    static const int gold_row[6] = {7, 7, 5, 5, 3, 1};
    pat[11]++;
    year_no++;
    for (i = 0; i < 144; i++) grid[i] = 0;
    for (i = 0; i < 16; i++) grid[8 * 16 + i] = 1;
    for (k = 0; k < 3; k++) {
        row = plat_row[k];
        gap_x[k] = 2 + rnd(12);
        if (k > 0 && year_no >= 2 && rnd(2) == 0)
            gap_x[k] = gap_x[k - 1];
        for (i = 0; i < 16; i++)
            if (i != gap_x[k])
                grid[row * 16 + i] = 1;
    }
    lad_x[0] = pick_x(-1, gap_x[0]);
    lad_x[1] = pick_x(0, gap_x[1]);
    lad_x[2] = pick_x(1, gap_x[2]);
    for (k = 0; k < 3; k++) {
        row = plat_row[k];
        x = lad_x[k];
        grid[row * 16 + x] = 2;
    }
    door_x = pick_x(2, lad_x[2]);
    grid[1 * 16 + door_x] = 4;
    inv_on[5] = 1;
    inv_x[5] = (unsigned char)door_x;
    inv_y[5] = 1;
    for (g = 0; g < 6; g++) {
        y = gold_row[g];
        if (y == 7) k = -1;
        else if (y == 5) k = 0;
        else if (y == 3) k = 1;
        else k = 2;
        x = pick_x(k, door_x);
        while (cell_at(x, y) != 0
               || (k >= 0 && !seg_ok(k, x))) {
            x++;
            if (x > 15) x = 0;
        }
        gold_on[g] = 1;
        gold_x[g] = x;
        gold_y[g] = y;
        grid[y * 16 + x] = 3;
    }
    cursor_x = 0;
    cursor_y = 7;
    pcursor_x = 0;
    pcursor_y = 7;
    facing = 1;
    bags_screen = 0;
    fall_dist = 0;
    grav_tick = 5;
    air_left = air_initial();
    ore_price = air_left / 30;
    pat[13] = (unsigned char)ore_price;
    time_left = air_left;
    sec_tick = air_seconds();
    sync_pat();
    set_msg("APANHE 4 SACOS!");
    hud_dirty = 1;
}
static void setup_game(void)
{
    int i;
    games++;
    for (i = 0; i < 16; i++) pat[i] = 0;
    sel_on = 0;
    sel_x = 0;
    sel_y = 0;
    nsym_no = opt_lives ? 12 : 20;
    peeks_no = 0;
    turns_no = 0; seconds_no = 0;
    matches_no = 0;
    done_no = 0;
    screens_done = 0;
    lives_no = 3;
    total_pts = 0;
    food_spent = 0;
    sat_no = 0;
    year_no = 0;
    setup_round();
    last_result = 0; end_reason = 0;
    fire_prev = 1; act_cool = 0; move_cool = 0;
    level_no = opt_speed;
    phase_no = 0;
    view_left = 20;
    sync_score();
    game_state = 2;
    draw_field();
}
static void lose_life(const char *msg, int ev)
{
    lives_no--;
    pat[12]++;
    sel_y = pat[12];
    pat[15] = (unsigned char)ev;
    food_spent++;
    sync_pat();
    sfx_bad();
    last_result = 0;
    phase_no = 2;
    view_left = 45;
    set_msg(msg);
    hud_dirty = 1;
}
static void round_done(void)
{
    total_pts += 300;
    pat[15] = 7;
    sync_pat();
    sync_score();
    sfx_fanfare();
    last_result = 1;
    phase_no = 2;
    view_left = 45;
    stun_no[5] = 3;
    act_cool = 20;
    set_msg("COTA CUMPRIDA!");
    hud_dirty = 1;
}
static void screen_done(void)
{
    int pts;
    pts = 100 + air_seconds() * 2;
    total_pts += pts;
    screens_done++;
    pat[15] = 8;
    sync_pat();
    sync_score();
    sfx_fanfare();
    last_result = 1;
    phase_no = 2;
    view_left = 45;
    stun_no[5] = 4;
    act_cool = 20;
    set_msg("TELA FEITA!");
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
        phase_no = 2;
        view_left = 45;
    } else if (p == 4) {
        setup_round();
        last_result = 0;
        phase_no = 0;
        view_left = 10;
        draw_field();
        hud_dirty = 1;
    }
}
static void collect_check(void)
{
    int g;
    char buf[24];
    if (phase_no != 1) return;
    g = gold_at(cursor_x, cursor_y);
    if (g > 0) {
        gold_on[g - 1] = 0;
        grid[cursor_y * 16 + cursor_x] = 0;
        total_pts += 50;
        matches_no++;
        done_no++;
        bags_screen++;
        pat[15] = 1;
        buf[0] = 0;
        pair(buf, "OURO +50! ", bags_screen);
        pair(buf, "/4", 0);
        buf[slen(buf) - 1] = 0;
        set_msg(buf);
        sfx_ok();
        draw_cell(cursor_x, cursor_y);
        if (bags_screen == 4)
            set_msg("PORTA ABERTA!");
        if (matches_no * 2 >= nsym_no && !pat[2]) {
            pat[2] = 1;
            pat[15] = 5;
            set_msg("METADE! AR RAPIDO!");
            sfx_flag();
        }
        sync_pat();
        sync_score();
        hud_dirty = 1;
        if (matches_no >= nsym_no) {
            round_done();
            return;
        }
    }
    if (cell_at(cursor_x, cursor_y) == 4
        && bags_screen >= 4)
        screen_done();
}
static void move_player(int nx, int ny)
{
    int ox, oy;
    ox = cursor_x;
    oy = cursor_y;
    cursor_x = nx;
    cursor_y = ny;
    draw_cell(ox, oy);
    draw_cell(nx, ny);
    turns_no++;
    stun_no[1]++;
    sync_pat();
    collect_check();
}
static void try_move(int dx, int dy)
{
    int nx, ny, here, target;
    if (phase_no != 1) return;
    nx = cursor_x + dx;
    ny = cursor_y + dy;
    if (nx < 0 || nx > 15) return;
    if (ny < 0 || ny > 8) return;
    target = cell_at(nx, ny);
    if (target == 1) return;
    here = cell_at(cursor_x, cursor_y);
    if (dy < 0) {
        if (here != 2 && target != 2) return;
    }
    if (dy > 0) {
        if (here != 2 && target != 2) return;
    }
    if (dx != 0) facing = dx;
    fall_dist = 0;
    move_cool = 4;
    move_player(nx, ny);
}
static void try_jump(void)
{
    int nx, mid;
    if (phase_no != 1) return;
    if (!supported_at(cursor_x, cursor_y)) return;
    peeks_no++;
    nx = cursor_x + facing * 2;
    mid = cursor_x + facing;
    if (nx < 0 || nx > 15) return;
    if (cell_at(nx, cursor_y) == 1) return;
    if (cell_at(mid, cursor_y - 1) == 1) return;
    if (cell_at(nx, cursor_y - 1) == 1) return;
    fall_dist = 0;
    move_cool = 6;
    move_player(nx, cursor_y);
    sfx_flag();
}
static void gravity_step(void)
{
    int ny;
    if (phase_no != 1) return;
    if (supported_at(cursor_x, cursor_y)) {
        if (fall_dist >= 3) {
            fall_dist = 0;
            lose_life("QUEDA FATAL!", 9);
        } else {
            fall_dist = 0;
        }
        return;
    }
    ny = cursor_y + 1;
    if (ny > 8) return;
    fall_dist++;
    move_player(cursor_x, ny);
}
static void play_frame(int input)
{
    int fire, sec;
    pat[4] = 0;
    if (control_joystick_mode) {
        if (input & MOVE_DOWN) pat[4] = 1;
    }
    if (act_cool > 0) act_cool--;
    if (phase_no == 0) {
        fire_prev = (input & MOVE_FIRE) ? 1 : 0;
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            phase_no = 1;
            hud_dirty = 1;
        }
    } else if (phase_no == 2) {
        if (stun_no[5] && act_cool == 0)
            apply_pending();
        if (view_left > 0) view_left--;
        if (view_left == 0) {
            if (matches_no >= nsym_no) {
                finish_game(1);
                return;
            }
            if (lives_no <= 0) {
                finish_game(0);
                return;
            }
            setup_round();
            last_result = 0;
            phase_no = 0;
            view_left = 10;
            draw_field();
            hud_dirty = 1;
        }
    } else {
        if (move_cool > 0) move_cool--;
        if (move_cool == 0) {
            if (input & MOVE_LEFT)
                try_move(-1, 0);
            else if (input & MOVE_RIGHT)
                try_move(1, 0);
            else if (input & MOVE_UP)
                try_move(0, -1);
            else if (input & MOVE_DOWN)
                try_move(0, 1);
        }
        if (phase_no == 1) {
            fire = (input & MOVE_FIRE) ? 1 : 0;
            if (fire && !fire_prev)
                try_jump();
            fire_prev = fire;
        }
        if (phase_no == 1) {
            grav_tick--;
            if (grav_tick <= 0) {
                grav_tick = 5;
                gravity_step();
            }
        }
        if (phase_no == 1) {
            if (pat[2]) air_left -= 2;
            else air_left -= 1;
            time_left = air_left;
            sec = air_seconds();
            if (sec != sec_tick) {
                sec_tick = sec;
                sync_pat();
                hud_dirty = 1;
            }
            if (air_left <= 0)
                lose_life("AR ACABOU!", 9);
        }
    }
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
    panel_line(0, "SOLOMON MINES", C_ACC);
    panel_line(1, "SACOS DE OURO", C_TXT);
    panel_line(2, "NA MINA VELHA!", C_TXT);
    panel_line(3, "4 SACOS ABREM", C_ACC);
    panel_line(4, "A PORTA DO TOPO", C_ACC);
    panel_line(5, "H AJUDA", C_TXT);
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
    panel_line(1, "O/P ANDA A/Z", C_TXT);
    panel_line(2, "SOBE E DESCE", C_ACC);
    panel_line(3, "M PULA O BURACO", C_TXT);
    panel_line(4, "4 SACOS ABREM", C_ACC);
    panel_line(5, "A PORTA DO TOPO", C_TXT);
    panel_line(6, "O AR DRENA SEM", C_ACC);
    panel_line(7, "PARAR. SEM AR,", C_TXT);
    panel_line(8, "PERDE UMA VIDA", C_ACC);
    panel_line(9, "QUEDA ALTA MATA", C_TXT);
    panel_line(10, "Q INERTE", C_ACC);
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
    round_no = 25501;
    games = 0; hi_score = 0; frame_no = 0;
    opt_speed = 1; opt_lives = 1;
    score = 0; total_pts = 0;
    level_no = 1; seconds_no = 0;
    cursor_x = 0; cursor_y = 7;
    pcursor_x = 0; pcursor_y = 7;
    lives_no = 3; nsym_no = 12;
    done_no = 0; matches_no = 0;
    peeks_no = 0; turns_no = 0;
    sel_on = 0; sel_x = 0; sel_y = 0;
    time_left = 0; view_left = 0;
    end_reason = 0; phase_no = 0; frame_div = 0;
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
