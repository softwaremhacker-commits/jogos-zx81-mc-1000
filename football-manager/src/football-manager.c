/*
 * FOOTBALL MANAGER MC-1000 - conversao homebrew para o CCE MC-1000
 * ----------------------------------------------------------------
 * Recriacao ORIGINAL, escrita do zero em C (z88dk, alvo +mc1000),
 * das regras publicamente descritas do Football Manager (Kevin
 * Toms, Addictive Games, Sinclair ZX81, 1982): gerencia de clube
 * de futebol - escolher o time na 4a divisao, escalar os 11,
 * treinar, comprar e vender jogadores, cuidar das financas e
 * subir de divisao temporada apos temporada, com as partidas
 * simuladas lance a lance. Times e jogadores sao genericos e
 * inventados. Nenhuma ROM foi baixada e nenhum codigo, desenho
 * ou som do original foi copiado. Sequencia 04 do conjunto
 * "ZX 81 - MC 1000".
 * Credito: Preparado pelo Dr. Marcelo Coelho Silva, advogado
 * OAB-ES 28266.
 *
 * Motor no padrao provado das sequencias 01-03:
 *  - Modo de jogo do MC-1000: fita principal -subtype=gaming
 *    (TLOAD, origem 0x0100, entrada 0x0200), pagina de variaveis
 *    0x0100-0x01FF reinicializada, placar (pontos de carreira)
 *    espelhado em MC_SCOREA/MC_SCOREB e IRQ da ROM NAO encadeada.
 *  - Duas variantes do mesmo fonte (fiel monocromatica E
 *    paralela colorida):
 *    monocromatica fiel (-DMONO): RG6/HGR 256x192, porta
 *    0x80 = 0x9E (CSS=1 branco/preto), tabelas em preto sobre
 *    branco como no ZX81 e campo da partida em preto com
 *    linhas e jogadores em branco.
 *    colorida CG6 (padrao): tabelas CG6 128x192, 4 cores
 *    CSS=0, porta 0x80 = 0x98 (texto amarelo sobre azul,
 *    selecao vermelha); a cena da partida troca a tela inteira
 *    para o semigrafico SG6 (64x48 blocos, porta 0x80 = 0x60):
 *    campo verde em blocos, times vermelho e azul, bola
 *    amarela e placar em letras de bloco. O A/S do MC6847 e
 *    global na porta 0x80: nao ha mistura de texto com blocos
 *    no mesmo quadro - a troca e de tela inteira, entre a
 *    tabela (CG6) e a partida (SG6), e volta ao fim do jogo.
 *    O EMU1000 so renderiza SG4: a cena SG6 nele aparece como
 *    SG4; ela e conferida em harness proprio que decodifica o
 *    SG6 (tests/smoke_z80.py) e ainda nao foi conferida no
 *    MAME4droid nem em hardware real.
 *  - Grade logica 128x192 (32 colunas de texto), AY-3-8910
 *    direto, reg7 reescrito a cada varredura da matriz.
 *    Joystick 1 em paralelo a linha Y1. Quem comeca escolhe:
 *    fogo = joystick, M/espaco = teclado (nao misturar: o Q e
 *    o "baixo" do joystick). IRQ propria de 368 Hz.
 *
 * Controles: Q/A sobe/desce nos menus, O/P esquerda/direita,
 * M/espaco/ENTER confirma, B volta; ou joystick 1 (direcoes +
 * fogo). Na partida, M/fogo pula para o resultado.
 * ATENCAO: o binario tem ~25 KB (BSS ate $6439 na CG6 e $5FCE
 * na mono) e exige expansao de 48 KB (PL48/EM1000, ou a PL48
 * ligada no EMU1000); nao cabe nos 16 KB de fabrica. E o limite
 * conhecido desta conversao, declarado no README.
 */

#include <stdint.h>
#include <arch/z80.h>

#define ACT_UP    1
#define ACT_DOWN  2
#define ACT_LEFT  4
#define ACT_RIGHT 8
#define ACT_OK    16
#define ACT_BACK  32

#if defined(MONO)
/* RG6: 1 = branco (fundo, como no ZX81), 0 = preto (tinta) */
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   0
#define C_RED    0
#define C_BG     1
#define C_INK    0
#define C_ACC    0
#define C_WARN   0
#define C_SELBG  0
#define C_SELINK 1
#else
/* CG6 CSS=0: 0 verde, 1 amarelo, 2 azul, 3 vermelho */
#define C_GREEN  0
#define C_YELLOW 1
#define C_BLUE   2
#define C_RED    3
#define C_BG     2
#define C_INK    1
#define C_ACC    0
#define C_WARN   3
#define C_SELBG  3
#define C_SELINK 1
#endif

static void plot(int x, int y, unsigned char c);
static void rect_fast(int x, int y, int w, int h, unsigned char c);
#ifndef MONO
static unsigned char *sg_target;
static void sg_plot_el(int ex, int ey, unsigned char c);
#endif

/* plot/rect_fast em assembly, reaproveitados do Freeway v2.
 * Servem as duas variantes: no RG6 cada pixel logico ocupa os
 * mesmos 2 bits (dobrado na horizontal), entao bx, deslocamento
 * e tabelas de mascara sao identicos; mudam so o padrao de
 * preenchimento (cor 2bpp x branco/preto) e o plot. */
#asm
_plot:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)         ; cor
    and 3
    ld (plot_c),a
    ld l,(ix+6)         ; y
    ld h,(ix+7)
    ld (plot_y),hl
    ld l,(ix+8)         ; x
    ld h,(ix+9)
    ld (plot_x),hl
    pop ix
plot_core:
    ld hl,(plot_x)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 128
    ret nc
    ld hl,(plot_y)
    ld a,h
    or a
    ret nz
    ld a,l
    cp 192
    ret nc
    ; p = $8000 + y*32 + x/4
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(plot_x)
    srl a
    srl a
    ld e,a
    ld d,0
    add hl,de
#ifdef MONO
    ; mascara = $C0 >> ((x&3)*2); cor 1 acende, 0 apaga os 2 bits
    ld a,(plot_x)
    and 3
    add a,a
    ld b,a
    ld a,$C0
    inc b
plot_msh:
    dec b
    jr z,plot_mdone
    srl a
    jr plot_msh
plot_mdone:
    ld b,a
    ld a,(plot_c)
    or a
    jr z,plot_off
    ld a,b
    or (hl)
    ld (hl),a
    ret
plot_off:
    ld a,b
    cpl
    and (hl)
    ld (hl),a
    ret
#else
    ; shift = 6 - (x&3)*2 ; mascara = 3<<shift ; padrao = cor<<shift
    ld a,(plot_x)
    and 3
    add a,a
    ld b,a
    ld a,6
    sub b
    ld b,a
    ld a,3
    ld c,a
    ld a,(plot_c)
    inc b
plot_shift:
    dec b
    jr z,plot_done
    sla c
    sla a
    jr plot_shift
plot_done:
    ld b,a              ; padrao
    ld a,c
    cpl
    and (hl)
    or b
    ld (hl),a
    ret
#endif
plot_x: dw 0
plot_y: dw 0
plot_c: db 0

rect_set_pat:
#ifdef MONO
    or a
    ld a,0
    jr z,rect_pat_done
    ld a,$FF
rect_pat_done:
    ld (rect_pat),a
    ret
#else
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
    ret
#endif

; span_small: retangulo pequeno com y/h ja validos; recorta so x.
; Entrada: span_x (dw, com sinal), span_y/w/h (db), rect_pat.
span_small:
    ld hl,(span_x)
    bit 7,h
    jr z,span_xok
    ld a,(span_w)
    ld e,a
    ld d,0
    add hl,de
    bit 7,h
    ret nz
    ld a,h
    or l
    ret z
    ld a,l
    ld (span_w),a
    ld hl,0
    ld (span_x),hl
span_xok:
    ld a,(span_x)
    cp 128
    ret nc
    ld b,a
    ld a,(span_w)
    or a
    ret z
    add a,b
    cp 129
    jr c,span_wok
    ld a,128
    sub b
    ld (span_w),a
span_wok:
    ld a,(span_x)
    ld b,a
    ld a,(span_w)
    add a,b
    dec a
    ld (span_x2),a
    ld a,b
    srl a
    srl a
    ld (span_bx),a
    ld a,(span_x2)
    srl a
    srl a
    ld c,a
    ld a,(span_bx)
    ld b,a
    ld a,c
    sub b
    ld (span_n),a
    ld a,(span_x)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m1tab
    add hl,de
    ld a,(hl)
    ld (rect_m1v),a
    ld a,(span_x2)
    and 3
    ld e,a
    ld d,0
    ld hl,span_m2tab
    add hl,de
    ld a,(hl)
    ld (rect_m2v),a
    ld a,(rect_m1v)
    ld b,a
    cpl
    ld (rect_nm1),a
    ld a,(rect_pat)
    and b
    ld (rect_pat1),a
    ld a,(rect_m2v)
    ld b,a
    cpl
    ld (rect_nm2),a
    ld a,(rect_pat)
    and b
    ld (rect_pat2),a
    ld a,(rect_m1v)
    ld b,a
    ld a,(rect_m2v)
    and b
    ld b,a
    cpl
    ld (rect_nm),a
    ld a,(rect_pat)
    and b
    ld (rect_patm),a
    ld a,(span_y)
    ld l,a
    ld h,0
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    add hl,hl
    ld de,$8000
    add hl,de
    ld a,(span_bx)
    ld e,a
    ld d,0
    add hl,de
    ld a,(span_h)
    ld (span_rows),a
span_row:
    push hl
    ld a,(span_n)
    or a
    jr z,span_single
    ld a,(rect_nm1)
    and (hl)
    ld b,a
    ld a,(rect_pat1)
    or b
    ld (hl),a
    inc hl
    ld a,(span_n)
    dec a
    jr z,span_last
    ld b,a
    ld a,(rect_pat)
span_mid:
    ld (hl),a
    inc hl
    djnz span_mid
span_last:
    ld a,(rect_nm2)
    and (hl)
    ld b,a
    ld a,(rect_pat2)
    or b
    ld (hl),a
    jr span_next
span_single:
    ld a,(rect_nm)
    and (hl)
    ld b,a
    ld a,(rect_patm)
    or b
    ld (hl),a
span_next:
    pop hl
    ld de,32
    add hl,de
    ld a,(span_rows)
    dec a
    ld (span_rows),a
    jr nz,span_row
    ret
rect_pat: db 0
rect_pat1: db 0
rect_pat2: db 0
rect_patm: db 0
rect_m1v: db 0
rect_m2v: db 0
rect_nm1: db 0
rect_nm2: db 0
rect_nm: db 0
span_m1tab: db $FF,$3F,$0F,$03
span_m2tab: db $C0,$F0,$FC,$FF
span_x: dw 0
span_y: db 0
span_w: db 0
span_h: db 0
span_bx: db 0
span_x2: db 0
span_n: db 0
span_rows: db 0

_rect_fast:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+4)
    call rect_set_pat
    ld a,(ix+6)
    ld (span_h),a
    ld a,(ix+8)
    ld (span_w),a
    ld a,(ix+10)
    ld (span_y),a
    ld l,(ix+12)
    ld h,(ix+13)
    ld (span_x),hl
    pop ix
    jp span_small
#endasm


#ifndef MONO
/* ---------- desenho SG6: elementos 64x48, celula 2x3 ----------
 * Byte da celula: D7:D6 = cor (CSS=0), D5:D4 = par de cima,
 * D3:D2 = par do meio, D1:D0 = par de baixo; no par, o bit alto
 * e o elemento da esquerda. Elemento apagado = preto.
 * Coordenadas logicas 128x192 mapeiam ex = x/2, ey = y/4. */
static const unsigned int sg_row_off[48] = {
    0,0,0,32,32,32,64,64,64,96,96,96,128,128,128,160,160,160,
    192,192,192,224,224,224,256,256,256,288,288,288,320,320,320,
    352,352,352,384,384,384,416,416,416,448,448,448,480,480,480
};
/* mascara do elemento (esquerda, direita) por linha de elementos */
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

/* sg_plot_el em assembly: o C do sccz80 e lento demais para
 * ser chamado por elemento (titulo levava segundos) */
#asm
_sg_plot_el:
    push ix
    ld ix,0
    add ix,sp
    ld a,(ix+9)         ; ex alto
    or a
    jr nz,sgpe_ret
    ld a,(ix+8)         ; ex
    cp 64
    jr nc,sgpe_ret
    ld b,a
    ld a,(ix+7)         ; ey alto
    or a
    jr nz,sgpe_ret
    ld a,(ix+6)         ; ey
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
    add hl,de           ; hl = celula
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
    ld b,(hl)           ; mascara do elemento
    pop hl
    ld a,(ix+4)         ; cor
    cp 4
    jr nc,sgpe_clear
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a
    add a,a             ; cor << 6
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
#endif /* !MONO: cena SG6 da partida */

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
    {'S', {3,4,2,1,6}}, {'T', {7,2,2,2,2}}, {'V', {5,5,5,5,2}}, {'Y', {5,5,2,2,2}}, {'-', {0,0,7,0,0}}, {'!', {2,2,2,0,2}}, {'U', {5,5,5,5,7}}, {':', {0,2,0,2,0}},
    {'B', {6,5,6,5,6}}, {'J', {7,1,1,5,2}}, {'K', {5,5,6,5,5}},
    {'W', {5,5,7,7,5}}, {'X', {5,5,2,5,5}}, {'Z', {7,1,2,4,7}}, {'$', {3,6,2,3,6}},
    {'*', {5,2,7,2,5}}, {'+', {0,2,7,2,0}},
    {'.', {0,0,0,0,2}}, {',', {0,0,0,2,4}},
    {'/', {1,1,2,4,4}}, {'(', {1,2,2,2,1}}, {')', {4,2,2,2,4}},
    {'%', {5,1,2,4,5}}, {'=', {0,7,0,7,0}}, {'<', {1,2,4,2,1}},
    {'>', {4,2,1,2,4}},
    {0, {0,0,0,0,0}}
};

/* ---- texto por cursor (pen): at/txt/num compactam as telas ---- */
typedef unsigned char u8;
static int px,py;
static u8 pc;
static int slen(const char *s) __z88dk_fastcall {
    int n=0; while(s[n])n++; return n;
}
static void draw_text(int x,int y,const char *s,u8 c,int scale){
    int r,col; const struct glyph *g;
    for(;*s;s++){ g=font; while(g->ch&&g->ch!=*s)g++;
        for(r=0;r<5;r++)for(col=0;col<3;col++)
            if(g->rows[r]&(4>>col)){
                if(scale==1)plot(x+col,y+r,c);
                else rect_fast(x+col*scale,y+r*scale,scale,scale,c);
            }
        x+=4*scale;
    }
}
static void at(int x,int y){px=x;py=y;}
static void col(u8 c){pc=c;}
static void txt(const char *s) __z88dk_fastcall {
    draw_text(px,py,s,pc,1); px+=slen(s)*4;
}
static void txtc(int y,const char *s){
    draw_text((128-slen(s)*4+1)/2,y,s,pc,1);
}
static int itoa_buf(int v,char *buf){
    int i=0,j; unsigned int u;
    if(v<0){buf[i++]='-';u=(unsigned int)(-v);}else u=(unsigned int)v;
    j=i;
    if(u==0)buf[i++]='0';
    while(u>0){buf[i++]=(char)('0'+u%10);u/=10;}
    buf[i]=0; i--;
    while(j<i){char t=buf[j];buf[j]=buf[i];buf[i]=t;j++;i--;}
    return slen(buf);
}
static void num(int v) __z88dk_fastcall {
    char b[8]; int n=itoa_buf(v,b);
    draw_text(px,py,b,pc,1); px+=n*4;
}
static void numr(int x,int y,int v){
    char b[8]; int n=itoa_buf(v,b);
    draw_text(x-n*4+1,y,b,pc,1);
}
#ifndef MONO
/* letras de bloco SG6 (glifo 3x5, 1 elemento por pixel) */
static void sg_txt(int ex,int ey,const char *s,u8 c,int spacing){
    int r,cl; const struct glyph *g;
    for(;*s;s++){ g=font; while(g->ch&&g->ch!=*s)g++;
        for(r=0;r<5;r++)for(cl=0;cl<3;cl++)
            if(g->rows[r]&(4>>cl))sg_plot_el(ex+cl,ey+r,c);
        ex+=spacing;
    }
}
static void sg_num(int ex,int ey,int v,u8 c){
    char b[8]; itoa_buf(v,b); sg_txt(ex,ey,b,c,4);
}
#endif
#define AY_MIXER 0x5C
/* entrada: matriz direta pelo AY. Linha=bit apagado do latch,
 * coluna=bit lido: col0 @ABCDEFG col1 HIJKLMNO col2 PQRSTUVW
 * col3 XYZ[ENTER][espaco][DEL]^_ col4 01234567 col5 89:;,-./
 * Joystick 1 em paralelo a linha 1: I/Q/Y/1/9. */
static u8 scan_line(u8 latch) __z88dk_fastcall {
    z80_outp(0x20,7); z80_outp(0x60,AY_MIXER);
    z80_outp(0x20,14); z80_outp(0x60,latch);
    z80_outp(0x20,15);
    return (u8)~z80_inp(0x40);
}
int control_joystick_mode;
static int input_fire_joy,input_fire_key;
static const u8 key_tab[][3]={
    {0xFD,0x04,ACT_UP},{0xFD,0x01,ACT_DOWN},
    {0x7F,0x02,ACT_LEFT},{0xFE,0x04,ACT_RIGHT},
    {0xDF,0x02,ACT_OK},{0xEF,0x08,ACT_OK},
    {0xF7,0x08,ACT_OK},
    {0xFB,0x01,ACT_BACK},{0xDF,0x08,ACT_BACK}
};
static int read_actions(void){
    int act=0,i; u8 y1=scan_line(0xFD);
    input_fire_joy=(y1&0x20)!=0; input_fire_key=0;
    if(control_joystick_mode){
        if(y1&0x02)act|=ACT_UP;
        if(y1&0x04)act|=ACT_DOWN;
        if(y1&0x08)act|=ACT_LEFT;
        if(y1&0x10)act|=ACT_RIGHT;
        if(y1&0x20)act|=ACT_OK;
        return act;
    }
    for(i=0;i<9;i++)
        if(scan_line(key_tab[i][0])&key_tab[i][1]){
            act|=key_tab[i][2];
            if(key_tab[i][2]==ACT_OK)input_fire_key=1;
        }
    return act;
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
static void frame_wait(void){
    unsigned int guard=0;
    next_frame+=12;
    if((int)(ticks-next_frame)>12)next_frame=ticks;
    while((int)(ticks-next_frame)<0)
        if(++guard>20000U){next_frame=ticks;break;}
}
/* som AY: canal A efeitos, ruido no C. Mixer 0x5C (IOA saida,
 * IOB entrada); a varredura reescreve o reg7 a cada leitura. */
static int sfx_frames,sfx_kind;
static void ay_write(u8 reg,u8 val){z80_outp(0x20,reg);z80_outp(0x60,val);}
static void ay_tone(int period,int vol){
    ay_write(0,(u8)period);
    ay_write(1,(u8)(period>>8));
    ay_write(8,(u8)vol);
}
static void ay_noise(int period,int vol){
    ay_write(6,(u8)period); ay_write(10,(u8)vol);
}
static void ay_init(void){
    ay_write(7,AY_MIXER); ay_tone(0,0);
    ay_write(9,0); ay_write(10,0); sfx_frames=0;
}
static void sound_off(void){ay_tone(0,0);ay_noise(16,0);sfx_frames=0;}
static const u8 sfx_len[8]={0,4,8,45,18,14,20,12};
static const int sfx_per[8]={0,180,127,120,60,500,95,160};
static void sfx_start(int kind) __z88dk_fastcall {
    sfx_kind=kind; sfx_frames=sfx_len[kind];
}
static void sfx_tick(int dt){
    int f,per;
    if(sfx_frames<=0)return;
    sfx_frames-=dt; f=sfx_frames;
    if(f<=0){sound_off();return;}
    per=sfx_per[sfx_kind];
    if(sfx_kind==3)per=255-((45-f)/9)*32;
    else if(sfx_kind==6)per=95+(f&3)*20;
    else if(sfx_kind==7)per=300-f*12;
    ay_tone(per,sfx_kind==3?12:9);
    if(sfx_kind==3||sfx_kind==4||sfx_kind==7)
        ay_noise(sfx_kind==4?4:8,7);
}
static int prev_actions,frame_no,rng_state;
static int rnd(int n) __z88dk_fastcall {
    int mask=1,r;
    if(n<=1)return 0;
    if(n>256){
        do{r=rnd(256)*4+rnd(4);}while(r>=n);
        return r;
    }
    while(mask<n)mask=mask+mask;
    mask--;
    do{
        rng_state^=rng_state<<7;
        rng_state^=(unsigned int)rng_state>>9;
        rng_state^=rng_state<<8;
        r=(rng_state>>8)&mask;
    }while(r>=n);
    return r;
}
static int wait_action(void){
    int act,fresh,held=0;
    for(;;){
        act=read_actions();
        fresh=act&~prev_actions;
        if(fresh){prev_actions=act;return fresh;}
        if(act&(ACT_UP|ACT_DOWN|ACT_LEFT|ACT_RIGHT)){
            held++;
            if(held>30&&(held%6)==0){
                prev_actions=act;
                return act&(ACT_UP|ACT_DOWN|ACT_LEFT|ACT_RIGHT);
            }
        }else held=0;
        prev_actions=act;
        sfx_tick(1); frame_wait(); frame_no++;
        if((frame_no&3)==0)rnd(2);
    }
}
/* ---- estado exposto (smoke le pelo .map) ---- */
#define NTEAM 8
#define MAXSQ 18
#define NMKT 6
#define PMAX 24
#define ROUNDS 14
struct player{ u8 pos,skill,energy,age,sel,inj,goals,name; };
struct team{ u8 str,pts,w,d,l,gf,ga,name; };
struct player sq[PMAX];
struct team tm[NTEAM];
u8 mkt_price[NMKT];
u8 fx_home[4],fx_away[4],res_home[4],res_away[4];
int screen_id,cursor,division,season_no,week,my_team,cash;
int morale,board,squad_count,selected_count,team_rating;
int league_pos,points,matches_played,wins,goals_for,goals_against;
int last_for,last_against,training_focus,training_done;
int transfers_done,promotions,relegations,titles,market_mode;
int match_minute,lives,deaths_count,wages_week,last_gate,season_prize;
unsigned int score;
static unsigned int hi_score;
static int att_rating,def_rating,msg_kind,opp_skip;
static char msg_buf[34];
static const char *team_names[32]={
    "NORTE","PORTO AZUL","SERRA","REAL VALE",
    "ATLETICO","RIO CLARO","ESTRELA","UNIAO",
    "LESTE","CAMPO BELO","VILA NOVA","SOL",
    "MAR","PLANALTO","FERROVIA","ALVORADA",
    "OESTE","BOA VISTA","LAGOA","MONTE",
    "PALMEIRA","STA RITA","CRUZEIRO","IPANEMA",
    "BAIRRO","OPERARIO","JUVENTUDE","COMERCIAL",
    "GUARANI","TROPICAL","CENTRAL","PROGRESSO"
};
static const char *surnames[24]={
    "SILVA","COSTA","ROCHA","MENDES","FREITAS","CARDOSO",
    "TEIXEIRA","MOREIRA","CORREIA","PINTO","GOMES","SANTOS",
    "FERREIRA","ALMEIDA","RIBEIRO","MARTINS","ARAUJO",
    "BARBOSA","DIAS","LIMA","SOUZA","PEREIRA","OLIVEIRA","RODRIGUES"
};
static const char *pos_names[4]={"GOL","DEF","MEI","ATA"};
static const char *my_name(void){return team_names[24+my_team];}
static const char *team_label(int t) __z88dk_fastcall {
    if(t==0)return my_name();
    return team_names[(division-1)*8+tm[t].name];
}
static const u8 skill_value[10]={0,6,16,30,48,70,96,126,160,198};
static int player_value(struct player *p){
    int v=skill_value[p->skill];
    if(p->age>30)v=v/2;
    if(p->age<21)v+=v/4;
    return v;
}
static void mirror_score(void){
    *(volatile u8 *)0x0123=(u8)(score>2040?255:score>>3);
    *(volatile u8 *)0x0124=(u8)(hi_score>2040?255:hi_score>>3);
}
static int clampi(int v,int lo,int hi){
    if(v<lo)return lo;
    if(v>hi)return hi;
    return v;
}
static void compute_rating(void){
    struct player *p;
    int c0=0,c1=0,c2=0,c3=0,s0=0,s1=0,s2=0,s3=0,esum=0,n=0,mid;
    for(p=sq;p<sq+squad_count;p++){
        if(!p->sel)continue;
        n++; esum+=p->energy;
        if(p->pos==0){c0++;s0+=p->inj?1:p->skill;}
        else if(p->pos==1){c1++;s1+=p->inj?1:p->skill;}
        else if(p->pos==2){c2++;s2+=p->inj?1:p->skill;}
        else{c3++;s3+=p->inj?1:p->skill;}
    }
    selected_count=n;
    def_rating=c1?s1*10/c1:10;
    mid=c2?s2*10/c2:10;
    att_rating=c3?s3*10/c3:10;
    team_rating=(def_rating+mid+att_rating)/3-4;
    if(c0>=1)team_rating+=(s0*10/c0)/10;
    else team_rating-=18;
    if(n!=11)team_rating-=12;
    if(c1<3)team_rating-=6;
    if(c2<3)team_rating-=6;
    if(c3<1)team_rating-=8;
    if(n>0)team_rating+=(esum/n-70)/6;
    team_rating+=(morale-50)/10;
    team_rating=clampi(team_rating,5,99);
    att_rating=clampi(att_rating-6+(c3-2)*3,5,99);
    def_rating=clampi(def_rating-6+(c1-4)*3,5,99);
}
static void compute_wages(void){
    struct player *p; int w=0;
    for(p=sq;p<sq+squad_count;p++)w+=p->skill/2+1;
    wages_week=w;
}
static u8 table_order[NTEAM];
static int team_key(struct team *t){
    return t->pts*64+(t->gf-t->ga+32)*2+t->gf/8;
}
static void sort_table(void){
    int i,j,t;
    for(i=0;i<NTEAM;i++)table_order[i]=(u8)i;
    for(i=0;i<NTEAM;i++)for(j=i+1;j<NTEAM;j++)
        if(team_key(&tm[table_order[j]])>
           team_key(&tm[table_order[i]])){
            t=table_order[i];table_order[i]=table_order[j];
            table_order[j]=(u8)t;
        }
    for(i=0;i<NTEAM;i++)if(table_order[i]==0)league_pos=i+1;
    points=tm[0].pts; wins=tm[0].w;
    goals_for=tm[0].gf; goals_against=tm[0].ga;
}
static void make_fixtures(int round){
    int ord[NTEAM],i,r=round;
    if(r>=7)r-=7;
    ord[0]=0;
    for(i=1;i<NTEAM;i++){
        ord[i]=i+r;
        if(ord[i]>7)ord[i]-=7;
    }
    for(i=0;i<4;i++){
        int a=ord[i],b=ord[7-i];
        if(((round+i)&1)==(round>=7)){
            fx_home[i]=(u8)a; fx_away[i]=(u8)b;
        }else{
            fx_home[i]=(u8)b; fx_away[i]=(u8)a;
        }
    }
}
static int my_fixture(void){
    int i;
    for(i=0;i<4;i++)if(fx_home[i]==0||fx_away[i]==0)return i;
    return 0;
}
static void setup_league(void){
    struct team *t;
    int i,idx=0,base=82-division*10;
    for(t=tm;t<tm+NTEAM;t++)
        t->pts=t->w=t->d=t->l=t->gf=t->ga=0;
    tm[0].str=(u8)team_rating; tm[0].name=(u8)my_team;
    for(i=0;i<8;i++){
        if(i==opp_skip)continue;
        idx++;
        tm[idx].name=(u8)i;
        tm[idx].str=(u8)clampi(base+((i*7+season_no*3)%13)-6+rnd(5)-2,
                               20,95);
    }
    week=1; make_fixtures(0); sort_table();
}
static void gen_market_player(int i) __z88dk_fastcall {
    struct player *p=&sq[MAXSQ+i];
    int v;
    p->pos=(u8)rnd(4);
    p->skill=(u8)clampi(3+(4-division)+rnd(5),1,9);
    p->age=(u8)(18+rnd(16));
    p->name=(u8)rnd(24);
    p->energy=85; p->sel=0; p->inj=0; p->goals=0;
    v=player_value(p);
    mkt_price[i]=(u8)clampi(v+v/8+rnd(v/4+1)+5,5,240);
}
static void setup_market(void){
    int i; for(i=0;i<NMKT;i++)gen_market_player(i);
}
static int best_bench(int pos) __z88dk_fastcall {
    struct player *p; int best=-1,i=0;
    for(p=sq;p<sq+squad_count;p++,i++){
        if(p->sel||p->inj||p->pos!=pos)continue;
        if(best<0||p->skill>sq[best].skill)best=i;
    }
    return best;
}
static void auto_pick_xi(void){
    static const u8 want[4]={1,4,4,2};
    struct player *p;
    int pos,k,best;
    for(p=sq;p<sq+squad_count;p++)p->sel=0;
    for(pos=0;pos<4;pos++)for(k=0;k<want[pos];k++){
        best=best_bench(pos);
        if(best>=0)sq[best].sel=1;
    }
    compute_rating();
}
static int choice_strength(int i) __z88dk_fastcall {
    return 38+((i*7)%13);
}
static int choice_cash(int i) __z88dk_fastcall {
    return 380-choice_strength(i)*4;
}
static void new_career(int team){
    static const u8 pattern[16]={0,0,1,1,1,1,1,2,2,2,2,2,3,3,3,3};
    struct player *p; int i=0;
    my_team=team; division=4; season_no=1;
    cash=choice_cash(team); morale=55; board=60;
    training_focus=0; training_done=0; transfers_done=0;
    promotions=0; relegations=0; titles=0; matches_played=0;
    last_for=last_against=0; last_gate=0; season_prize=0;
    score=0; lives=1; opp_skip=team; squad_count=16;
    for(p=sq;p<sq+16;p++,i++){
        p->pos=pattern[i];
        p->skill=(u8)clampi(choice_strength(team)/12+rnd(3),1,8);
        p->energy=(u8)(72+rnd(27));
        p->age=(u8)(18+rnd(16));
        p->inj=0; p->goals=0;
        p->name=(u8)rnd(24); p->sel=0;
    }
    auto_pick_xi(); compute_wages();
    setup_league(); setup_market(); mirror_score();
}
/* ---- telas ---- */
static void clear_screen(void){rect_fast(0,0,128,192,C_BG);}
static void set_msg(const char *s) __z88dk_fastcall {
    int i=0; while(s[i]&&i<32){msg_buf[i]=s[i];i++;}
    msg_buf[i]=0; msg_kind=1;
}
static void draw_header(const char *title) __z88dk_fastcall {
    rect_fast(0,0,128,11,C_ACC); col(C_YELLOW);
    at(2,3); txt(title);
    at(76,3); txt("DIV"); num(division);
    at(104,3); txt("ROD"); numr(127,3,week);
}
static void draw_footer(const char *s) __z88dk_fastcall {
    col(C_INK); txtc(184,s);
}
static void draw_msg(void){
    if(msg_kind){col(C_WARN);txtc(171,msg_buf);}
}
static u8 row_ink(int sel){return sel?C_SELINK:C_INK;}
static void draw_row(int y,const char *s,int sel){
    if(sel)rect_fast(0,y-1,128,8,C_SELBG);
    col(row_ink(sel)); at(1,y); txt(sel?"> ":"  "); txt(s);
}
static void draw_bar(int x,int y,int pct,u8 c){
    int fill=clampi(pct,0,100)*40/100;
    rect_fast(x,y,42,1,C_INK); rect_fast(x,y+4,42,1,C_INK);
    rect_fast(x,y,1,5,C_INK); rect_fast(x+41,y,1,5,C_INK);
    if(fill>0)rect_fast(x+1,y+1,fill,3,c);
}
static int nav(int count) __z88dk_fastcall {
    int act=wait_action();
    if(act&ACT_UP){
        cursor--; if(cursor<0)cursor=count-1; sfx_start(1);
    }else if(act&ACT_DOWN){
        cursor++; if(cursor>=count)cursor=0; sfx_start(1);
    }
    return act;
}
static void wait_back(void){
    int act;
    for(;;){
        act=wait_action();
        if(act&(ACT_OK|ACT_BACK|ACT_LEFT))return;
    }
}
/* segmentos do campo da partida (4,24,120,92): x,y,w,h */
static const u8 pitch_seg[]={
    4,24,120,1, 4,115,120,1, 4,24,1,92, 123,24,1,92, 64,24,1,92,
    4,56,11,1, 14,56,1,28, 4,83,11,1,
    113,56,11,1, 113,56,1,28, 113,83,11,1
};
static void draw_pitch(void){
    int i;
#ifdef MONO
    rect_fast(4,24,120,92,0);
#else
    rect_fast(4,24,120,92,C_GREEN);
#endif
    for(i=0;i<44;i+=4)
        rect_fast(pitch_seg[i],pitch_seg[i+1],
                  pitch_seg[i+2],pitch_seg[i+3],C_YELLOW);
}
static void draw_title(void){
    screen_id=0; clear_screen();
#ifndef MONO
    draw_text(18,8,"FOOTBALL",C_RED,2);
    draw_text(26,24,"MANAGER",C_RED,2);
#endif
    draw_text(16,6,"FOOTBALL",C_INK,2);
    draw_text(24,22,"MANAGER",C_INK,2);
    col(C_INK); txtc(40,"MC-1000 - ZX81");
    {
        static const u8 seg[]={
            14,52,100,1, 14,107,100,1, 14,52,1,56, 113,52,1,56,
            64,52,1,56, 14,71,9,1, 22,71,1,18, 14,88,9,1,
            105,71,9,1, 105,71,1,18, 105,88,9,1
        };
        int i;
#ifdef MONO
        rect_fast(14,52,100,56,0);
#else
        rect_fast(14,52,100,56,C_GREEN);
#endif
        for(i=0;i<44;i+=4)
            rect_fast(seg[i],seg[i+1],seg[i+2],seg[i+3],C_YELLOW);
    }
#ifdef MONO
    rect_fast(30,70,3,5,1); rect_fast(44,88,3,5,1);
    rect_fast(58,76,3,5,1);
    rect_fast(72,90,3,1,1); rect_fast(72,94,3,1,1);
    rect_fast(86,72,3,1,1); rect_fast(86,76,3,1,1);
    rect_fast(96,86,3,1,1); rect_fast(96,90,3,1,1);
#else
    rect_fast(30,70,3,5,C_RED); rect_fast(44,88,3,5,C_RED);
    rect_fast(58,76,3,5,C_RED); rect_fast(72,90,3,5,C_BLUE);
    rect_fast(86,72,3,5,C_BLUE); rect_fast(96,86,3,5,C_BLUE);
#endif
    rect_fast(63,79,2,2,C_YELLOW);
    col(C_INK);
    txtc(114,"SUBA DA 4A A 1A DIVISAO");
    txtc(123,"ESCALE TREINE COMPRE VENDA");
    if(hi_score>0){at(34,134);txt("RECORDE ");num((int)hi_score);}
    txtc(162,"Q/A MENU M CONFIRMA B VOLTA");
    txtc(182,"DR MARCELO COELHO SILVA");
}
static void title_screen(void){
    int act,blink=-1;
    control_joystick_mode=0;
    draw_title();
    for(;;){
        if(scan_line(0xFD)&0x20){
            control_joystick_mode=1; prev_actions=ACT_OK;
            sfx_start(2); return;
        }
        act=read_actions();
        if(act&ACT_OK){
            control_joystick_mode=0; prev_actions=ACT_OK;
            sfx_start(2); return;
        }
        prev_actions=act;
        sfx_tick(1); frame_wait(); frame_no++;
        if((frame_no&3)==0)rnd(2);
        if(((frame_no>>4)&1)!=blink){
            blink=(frame_no>>4)&1;
            rect_fast(8,146,112,9,C_BG);
            if(blink){col(C_WARN);
                txtc(147,"M TECLADO - FOGO JOYSTICK");}
        }
    }
}
static int choose_team(void){
    int i,y,act;
    cursor=0; screen_id=1;
    for(;;){
        clear_screen(); draw_header("ESCOLHA O TIME");
        col(C_INK); txtc(15,"4A DIVISAO - FORCA E CAIXA");
        for(i=0;i<8;i++){
            y=28+i*13;
            if(i==cursor)rect_fast(0,y-2,128,11,C_SELBG);
            col(row_ink(i==cursor));
            at(6,y); txt(team_names[24+i]);
            at(62,y); txt("FOR "); num(choice_strength(i));
            at(92,y); txt("$"); numr(127,y,choice_cash(i));
        }
        col(C_INK);
        txtc(140,"TIME FORTE COMECA COM");
        txtc(149,"MENOS DINHEIRO EM CAIXA");
        draw_footer("Q/A ESCOLHE M CONFIRMA");
        act=nav(8);
        if(act&ACT_OK){sfx_start(2);return cursor;}
    }
}
static const char *menu_items[6]={
    "ESCALACAO","TREINO","MERCADO","TABELA","FINANCAS","JOGAR RODADA"
};
static void draw_main(void){
    int i,f,opp,home;
    screen_id=2; clear_screen(); draw_header(my_name());
    col(C_INK);
    at(2,15); txt("TEMP "); num(season_no);
    at(40,15); txt("POS "); num(league_pos);
    at(68,15); txt("PTS "); num(points);
    at(98,15); txt("FOR "); numr(127,15,team_rating);
    at(2,24); txt("CAIXA $"); num(cash); txt(" MIL");
    at(82,24); txt("SAL $"); numr(127,24,wages_week);
    f=my_fixture(); home=fx_home[f]==0;
    opp=home?fx_away[f]:fx_home[f];
    at(2,33); txt("PROX: "); txt(team_label(opp));
    at(78,33); txt(home?"CASA":"FORA");
    at(102,33); txt("FOR "); numr(127,33,tm[opp].str);
    for(i=0;i<6;i++)draw_row(46+i*10,menu_items[i],i==cursor);
    col(C_INK); at(2,112); txt("MORAL");
    draw_bar(30,112,morale,C_ACC);
    at(76,112); num(morale);
    at(94,112); txt("11:"); num(selected_count);
    at(2,122); txt("DIRET");
    draw_bar(30,122,board,board<30?C_WARN:C_ACC);
    at(76,122); num(board);
    if(selected_count!=11){col(C_WARN);txtc(140,"ESCALE 11 JOGADORES!");}
    else if(cash<0){col(C_WARN);txtc(140,"CAIXA NEGATIVO!");}
    else if(training_done){col(C_INK);txtc(140,"TREINO DA SEMANA FEITO");}
    draw_msg();
    draw_footer("Q/A MENU M CONFIRMA");
}
static void player_row(int idx,int y,int sel,int mode){
    struct player *p=&sq[idx];
    if(sel)rect_fast(0,y-1,128,8,C_SELBG);
    col(row_ink(sel)); at(2,y);
    if(mode!=1)txt(p->sel?"* ":"  ");
    txt(pos_names[p->pos]);
    at(24,y); txt(surnames[p->name]);
    if(mode==0){
        numr(75,y,p->skill); numr(91,y,p->energy);
        if(p->inj){col(C_WARN);at(96,y);txt("LES ");num(p->inj);}
        else numr(115,y,p->goals);
    }else{
        numr(75,y,p->age); numr(91,y,p->skill);
        numr(127,y,mode==1?mkt_price[idx-MAXSQ]
                   :player_value(p)*13/16);
    }
}
static void squad_screen(void){
    int i,act;
    cursor=0; msg_kind=0; screen_id=3;
    for(;;){
        compute_rating();
        clear_screen(); draw_header("ESCALACAO");
        col(C_INK); at(2,14); txt("POS NOME       HAB ENE GOL");
        for(i=0;i<squad_count;i++)
            player_row(i,23+i*8,i==cursor,0);
        draw_row(23+squad_count*8,"VOLTAR",cursor==squad_count);
        col(C_INK); at(2,171); txt("11:"); num(selected_count);
        at(32,171); txt("FORCA "); num(team_rating);
        at(72,171); txt("DEF "); num(def_rating);
        at(100,171); txt("ATA "); numr(127,171,att_rating);
        draw_msg();
        draw_footer("M ALTERA P MELHOR 11 B VOLTA");
        act=nav(squad_count+1);
        if(act&(ACT_BACK|ACT_LEFT))return;
        if(act&ACT_RIGHT){
            auto_pick_xi(); set_msg("MELHOR 11 ESCALADO");
            sfx_start(2);
        }else if(act&ACT_OK){
            if(cursor>=squad_count)return;
            if(sq[cursor].sel){sq[cursor].sel=0;sfx_start(1);}
            else if(sq[cursor].inj){
                set_msg("JOGADOR LESIONADO");sfx_start(5);
            }else if(selected_count>=11){
                set_msg("JA TEM 11 - TIRE UM ANTES");sfx_start(5);
            }else{sq[cursor].sel=1;sfx_start(2);}
        }
    }
}
static const char *train_items[5]={
    "DEFESA","MEIO-CAMPO","ATAQUE","FISICO","VOLTAR"
};
static const char *train_desc[4]={
    "DEF PODEM MELHORAR","MEI PODEM MELHORAR",
    "ATA PODEM MELHORAR","ENERGIA DE TODOS SOBE"
};
static void apply_training(int focus) __z88dk_fastcall {
    struct player *p; int improved=0;
    cash-=focus==4?2:4;
    training_focus=focus; training_done=1;
    for(p=sq;p<sq+squad_count;p++){
        if(focus==4)
            p->energy=(u8)clampi(p->energy+14,0,99);
        else if(p->pos==focus&&!p->inj){
            p->energy=(u8)clampi(p->energy-4,0,99);
            if(rnd(100)<20&&p->skill<9){p->skill++;improved++;}
        }
    }
    morale=clampi(morale+2,0,100);
    compute_rating(); compute_wages();
    if(focus==4)set_msg("ELENCO DESCANSADO E FORTE");
    else if(improved>0)set_msg("TREINO RENDEU MELHORA!");
    else set_msg("TREINO FEITO SEM MELHORA");
}
static void training_screen(void){
    int i,act;
    cursor=0; msg_kind=0; screen_id=4;
    for(;;){
        clear_screen(); draw_header("TREINO");
        col(C_INK); txtc(16,"UM TREINO POR SEMANA");
        for(i=0;i<5;i++){
            draw_row(30+i*14,train_items[i],i==cursor);
            if(i<4){
                col(C_INK); at(90,30+i*14); txt("$");
                num(i==3?2:4); txt(" MIL");
                if(training_done&&training_focus==i+1){
                    col(C_WARN); at(120,30+i*14); txt("*");
                }
            }
        }
        col(C_INK);
        if(cursor<4)txtc(108,train_desc[cursor]);
        if(training_done){col(C_WARN);
            txtc(122,"TREINO DESTA SEMANA FEITO");}
        col(C_INK); at(2,140); txt("CAIXA $"); num(cash); txt(" MIL");
        draw_msg();
        draw_footer("Q/A M TREINA B VOLTA");
        act=nav(5);
        if(act&(ACT_BACK|ACT_LEFT))return;
        if(act&ACT_OK){
            if(cursor>=4)return;
            if(training_done){
                set_msg("JA TREINOU ESTA SEMANA");sfx_start(5);
            }else{apply_training(cursor+1);sfx_start(2);}
        }
    }
}
static void do_buy(int i) __z88dk_fastcall {
    if(squad_count>=MAXSQ){
        set_msg("ELENCO CHEIO (18)");sfx_start(5);return;
    }
    if(cash<mkt_price[i]){
        set_msg("SEM DINHEIRO PARA COMPRAR");sfx_start(5);return;
    }
    cash-=mkt_price[i];
    sq[squad_count]=sq[MAXSQ+i];
    squad_count++;
    gen_market_player(i);
    transfers_done++;
    compute_wages(); compute_rating();
    set_msg("CONTRATADO! VEJA NA ESCALACAO");
    sfx_start(6);
}
static void do_sell(int i) __z88dk_fastcall {
    struct player *p; int gk=0;
    if(squad_count<=12){
        set_msg("ELENCO MINIMO DE 12");sfx_start(5);return;
    }
    for(p=sq;p<sq+squad_count;p++)if(p->pos==0)gk++;
    if(sq[i].pos==0&&gk<=1){
        set_msg("NAO VENDA O UNICO GOL");sfx_start(5);return;
    }
    cash+=player_value(&sq[i])*13/16;
    for(p=&sq[i];p<sq+squad_count-1;p++)*p=*(p+1);
    squad_count--;
    transfers_done++;
    compute_wages(); compute_rating();
    set_msg("VENDIDO! DINHEIRO NO CAIXA");
    sfx_start(6);
}
static void market_screen(void){
    int i,act,n;
    cursor=0; market_mode=0; msg_kind=0; screen_id=5;
    for(;;){
        n=market_mode==0?NMKT:squad_count;
        clear_screen();
        draw_header(market_mode==0?"COMPRAR":"VENDER");
        col(C_INK); at(2,14); txt("POS NOME       ID HAB $");
        for(i=0;i<n;i++)
            player_row(market_mode==0?MAXSQ+i:i,23+i*8,i==cursor,
                       market_mode==0?1:2);
        if(23+n*8<164)
            draw_row(23+n*8,"VOLTAR",cursor==n);
        col(C_INK); at(2,164); txt("CAIXA $"); num(cash);
        txt(" MIL  ELENCO "); num(squad_count);
        draw_msg();
        draw_footer("O/P COMPRA/VENDE M OK B VOLTA");
        act=nav(n+1);
        if(act&(ACT_LEFT|ACT_RIGHT)){
            market_mode=market_mode==0?1:0; cursor=0; sfx_start(1);
        }else if(act&ACT_BACK)return;
        else if(act&ACT_OK){
            if(cursor>=n)return;
            if(market_mode==0)do_buy(cursor);
            else{
                do_sell(cursor);
                if(cursor>squad_count)cursor=squad_count;
            }
        }
    }
}
static void table_screen(void){
    int i,t,y,sel;
    screen_id=6; sort_table();
    clear_screen(); draw_header("TABELA");
    col(C_INK); at(2,15); txt("DIV "); num(division);
    txt(" - TEMPORADA "); num(season_no);
    at(2,26); txt("   TIME        P V E D  PTS");
    for(i=0;i<NTEAM;i++){
        struct team *tp;
        t=table_order[i]; tp=&tm[t]; y=38+i*13; sel=t==0;
        if(sel)rect_fast(0,y-2,128,11,C_SELBG);
        col(row_ink(sel));
        at(2,y); num(i+1);
        at(14,y); txt(team_label(t));
        numr(67,y,tp->w+tp->d+tp->l);
        numr(79,y,tp->w); numr(91,y,tp->d);
        numr(103,y,tp->l); numr(123,y,tp->pts);
        if(division>1&&i<2){col(C_ACC);at(124,y);txt("+");}
        if(division<4&&i>=6){col(C_WARN);at(124,y);txt("-");}
    }
    col(C_INK);
    txtc(148,division==1?"1O E CAMPEAO NACIONAL":"+ SOBE DE DIVISAO");
    if(division<4)txtc(157,"- CAI DE DIVISAO");
    draw_footer("M OU B VOLTA");
    wait_back();
}
static void finances_screen(void){
    struct player *p; int value=0;
    screen_id=7; compute_wages();
    for(p=sq;p<sq+squad_count;p++)value+=player_value(p);
    clear_screen(); draw_header("FINANCAS");
    col(C_INK);
    at(2,18); txt("CAIXA"); at(70,18); txt("$");
    numr(111,18,cash); at(112,18); txt("MIL");
    at(2,30); txt("SALARIOS/SEM"); at(70,30); txt("$");
    numr(111,30,wages_week); at(112,30); txt("MIL");
    at(2,42); txt("BILHETERIA"); at(70,42); txt("$");
    numr(111,42,last_gate); at(112,42); txt("MIL");
    at(2,54); txt("VALOR ELENCO"); at(70,54); txt("$");
    numr(111,54,value); at(112,54); txt("MIL");
    at(2,66); txt("PREMIO TEMP"); at(70,66); txt("$");
    numr(111,66,season_prize); at(112,66); txt("MIL");
    txtc(84,"BILHETERIA MAIOR EM CASA,");
    txtc(93,"NA 1A DIVISAO E NO TOPO");
    col(C_WARN);
    txtc(106,"CAIXA ABAIXO DE -100 MIL");
    txtc(115,"OU DIRETORIA A ZERO: DEMISSAO");
    col(C_INK); at(2,132); txt("MORAL");
    draw_bar(30,132,morale,C_ACC); at(76,132); num(morale);
    at(2,144); txt("DIRET");
    draw_bar(30,144,board,board<30?C_WARN:C_ACC);
    at(76,144); num(board);
    draw_footer("M OU B VOLTA");
    wait_back();
}
/* ---- partida ---- */
static char ev_buf[30];
static int match_home,match_away,match_gh,match_ga,ball_pct;
static void buf_cat(char *buf,const char *s){
    int i=0,j=0;
    while(buf[i])i++;
    while(s[j]&&i<28)buf[i++]=s[j++];
    buf[i]=0;
}
static void set_ev(const char *s){
    ev_buf[0]=0; buf_cat(ev_buf,s);
}
static const u8 form_x[11]={6,24,24,24,24,50,50,50,50,82,82};
static const u8 form_y[11]={46,17,37,55,75,17,37,55,75,32,60};
static void draw_match_mono(void){
#ifdef MONO
    int i,x,y,jx,jy;
    clear_screen(); col(C_INK);
    at(2,2); txt(team_label(match_home));
    at(52,2); num(match_gh); txt(" X "); num(match_ga);
    at(78,2); txt(team_label(match_away));
    at(2,12); txt("DIV "); num(division);
    at(104,12); txt("MIN "); numr(127,12,match_minute);
    draw_pitch();
    for(i=0;i<11;i++){
        jx=((match_minute*7+i*13)&3)-1;
        jy=((match_minute*5+i*11)&3)-1;
        rect_fast(4+form_x[i]+jx,24+form_y[i]+jy,3,4,1);
        x=124-form_x[i]-jx; y=116-form_y[i]-jy;
        rect_fast(x,y,3,1,1); rect_fast(x,y+3,3,1,1);
        rect_fast(x,y,1,4,1); rect_fast(x+2,y,1,4,1);
    }
    if((match_minute&1)==0)
        rect_fast(4+ball_pct*120/100,
                  70+((match_minute*9)%21)-10,2,2,1);
    col(C_INK); at(2,124); txt(ev_buf);
    draw_footer("M PULA PARA O RESULTADO");
#endif
}
#ifndef MONO
static const u8 sg_seg[]={
    2,9,60,1, 2,41,60,1, 2,9,1,33, 61,9,1,33, 32,9,1,33,
    2,21,6,1, 8,21,1,9, 2,29,6,1,
    56,21,6,1, 55,21,1,9, 56,29,6,1
};
static void draw_match_sg6(void){
    int i,x,y,jx,jy;
    u8 *vram=(u8 *)0x8000;
    char buf[16];
    sg_target=vram;
    for(i=0;i<512;i++)vram[i]=0;
    /* campo verde em blocos: celulas linhas 3..13, colunas 1..30
     * (verde=cor 0, elementos acesos: byte 0x3F) */
    for(y=3;y<=13;y++)for(x=1;x<=30;x++)vram[y*32+x]=0x3F;
    for(i=0;i<44;i+=4){
        int ex,ey;
        for(ey=0;ey<sg_seg[i+3];ey++)
            for(ex=0;ex<sg_seg[i+2];ex++)
                sg_plot_el(sg_seg[i]+ex,sg_seg[i+1]+ey,C_YELLOW);
    }
    sg_plot_el(29,22,C_YELLOW); sg_plot_el(35,22,C_YELLOW);
    sg_plot_el(29,28,C_YELLOW); sg_plot_el(35,28,C_YELLOW);
    for(i=0;i<11;i++){
        jx=((match_minute*7+i*13)&3)-1;
        jy=((match_minute*5+i*11)&3)-1;
        x=2+form_x[i]/2+jx; y=9+form_y[i]/3+jy;
        sg_plot_el(x,y,C_RED); sg_plot_el(x,y+1,C_RED);
        x=62-form_x[i]/2-jx; y=40-form_y[i]/3-jy;
        sg_plot_el(x,y,C_BLUE); sg_plot_el(x,y+1,C_BLUE);
    }
    sg_plot_el(2+ball_pct*60/100,25+((match_minute*9)%11)-5,C_YELLOW);
    /* placar em letras de bloco, sem texto misturado */
    buf[0]=0; buf_cat(buf,team_label(match_home)); buf[3]=0;
    sg_txt(1,1,buf,C_RED,4);
    sg_num(14,1,match_gh,C_YELLOW);
    sg_txt(19,1,"-",C_YELLOW,4);
    sg_num(23,1,match_ga,C_YELLOW);
    buf[0]=0; buf_cat(buf,team_label(match_away)); buf[3]=0;
    sg_txt(28,1,buf,C_BLUE,4);
    sg_num(44,1,match_minute,C_YELLOW);
    sg_txt(52,1,"MIN",C_YELLOW,4);
    sg_txt(1,42,ev_buf,C_YELLOW,3);
}
#endif
static void draw_match(void){
#ifdef MONO
    draw_match_mono();
#else
    draw_match_sg6();
#endif
}
static int pick_scorer(void){
    struct player *p; int i=0,pick=rnd(16),seen=0;
    for(p=sq;p<sq+squad_count;p++,i++){
        if(!p->sel)continue;
        if(p->pos==3)seen+=2;
        else if(p->pos==2)seen+=1;
        else continue;
        if(pick<seen)return i;
    }
    return 0;
}
static int sim_goals(int att,int def){
    int g=0,i,p=clampi(150+(att-def)*7,40,340);
    for(i=0;i<7;i++)if(rnd(1000)<p)g++;
    return g;
}
static void apply_result(int h,int a,int gh,int ga){
    struct team *th=&tm[h],*ta=&tm[a];
    th->gf=(u8)(th->gf+gh); th->ga=(u8)(th->ga+ga);
    ta->gf=(u8)(ta->gf+ga); ta->ga=(u8)(ta->ga+gh);
    if(gh>ga){th->w++;ta->l++;th->pts+=3;}
    else if(gh<ga){ta->w++;th->l++;ta->pts+=3;}
    else{th->d++;ta->d++;th->pts++;ta->pts++;}
}
static const char *chances[4]={
    "CHANCE! GOL DEFENDE","NA TRAVE!",
    "PERIGO NA AREA!","FALTA PERIGOSA"
};
static int play_match(void){
    int f,opp,my_home,opp_str,my_att,my_def;
    int minute,skip=0,act,pause,i;
    char buf[30];
    struct player *p;
    f=my_fixture();
    match_home=fx_home[f]; match_away=fx_away[f];
    my_home=match_home==0;
    opp=my_home?match_away:match_home;
    /* lesionado escalado: melhor 11 automatico */
    for(p=sq;p<sq+squad_count;p++)
        if(p->sel&&p->inj){auto_pick_xi();break;}
    compute_rating();
    my_att=att_rating+(my_home?3:0);
    my_def=def_rating+(my_home?3:0);
    opp_str=tm[opp].str+(my_home?0:3);
    match_gh=match_ga=0; match_minute=0; ball_pct=50;
    screen_id=8;
    buf[0]=0; buf_cat(buf,team_label(match_home));
    buf_cat(buf," X "); buf_cat(buf,team_label(match_away));
    set_ev(buf);
#ifndef MONO
    z80_outp(0x80,0x60);            /* tela inteira em SG6 */
#endif
    draw_match(); sfx_start(4);
    prev_actions=read_actions();
    for(minute=1;minute<=90;minute++){
        int p_home,p_away,goal=0;
        match_minute=minute; pause=5;
        ball_pct+=(my_home?(my_att-opp_str):(opp_str-my_att))/4
                  +rnd(17)-8;
        ball_pct=clampi(ball_pct,4,96);
        if(my_home){
            p_home=13+(my_att-opp_str)/2;
            p_away=13+(opp_str-my_def)/2;
        }else{
            p_home=13+(opp_str-my_def)/2;
            p_away=13+(my_att-opp_str)/2;
        }
        if(rnd(1000)<clampi(p_home,3,36)){match_gh++;goal=1;}
        else if(rnd(1000)<clampi(p_away,3,36)){match_ga++;goal=2;}
        if(goal){
            int mine=(goal==1&&my_home)||(goal==2&&!my_home);
            char nb[8];
            buf[0]=0;
            if(mine){
                int sc=pick_scorer();
                sq[sc].goals++;
                buf_cat(buf,"GOL! ");
                buf_cat(buf,surnames[sq[sc].name]);
            }else{
                buf_cat(buf,"GOL DELES! ");
                buf_cat(buf,surnames[rnd(24)]);
            }
            buf_cat(buf," ");
            itoa_buf(minute,nb); buf_cat(buf,nb);
            buf_cat(buf," MIN");
            set_ev(buf);
            if(!skip){draw_match();sfx_start(mine?3:5);pause=42;}
        }else if(rnd(1000)<34){
            set_ev(chances[rnd(4)]);
            if(!skip){draw_match();sfx_start(7);pause=20;}
        }
        if(minute==45){
            set_ev("FIM DO 1O TEMPO");
            if(!skip){draw_match();sfx_start(4);pause=36;}
        }
        if(!skip){
            if(pause==5&&(minute&1)==0)draw_match();
            for(i=0;i<pause;i++){
                act=read_actions();
                if((act&ACT_OK)&&!(prev_actions&ACT_OK)){
                    skip=1; prev_actions=act; break;
                }
                prev_actions=act;
                sfx_tick(1); frame_wait(); frame_no++;
            }
        }
    }
    match_minute=90;
    set_ev("FIM DE JOGO");
    if(!skip){
        draw_match(); sfx_start(4);
        for(i=0;i<40;i++){sfx_tick(1);frame_wait();frame_no++;}
    }
    sound_off();
#ifndef MONO
    z80_outp(0x80,0x98);            /* volta as tabelas CG6 */
#endif
    last_for=my_home?match_gh:match_ga;
    last_against=my_home?match_ga:match_gh;
    return opp;
}
static void draw_results(int gate,int injured){
    int i,y;
    screen_id=9;
    clear_screen(); draw_header("RESULTADOS");
    col(C_INK); at(2,16); txt("RODADA "); num(week);
    for(i=0;i<4;i++){
        y=30+i*12;
        col(fx_home[i]==0?C_WARN:C_INK);
        at(2,y); txt(team_label(fx_home[i]));
        col(C_INK); numr(63,y,res_home[i]);
        at(66,y); txt("-"); at(74,y); num(res_away[i]);
        col(fx_away[i]==0?C_WARN:C_INK);
        at(86,y); txt(team_label(fx_away[i]));
    }
    col(C_INK);
    at(2,86); txt("POSICAO "); num(league_pos);
    at(54,86); txt("PONTOS "); num(points);
    at(2,98); txt("BILHETERIA $"); num(gate);
    at(82,98); txt("SALARIOS $"); numr(127,98,wages_week);
    at(2,110); txt("CAIXA $"); num(cash); txt(" MIL");
    if(injured>=0){
        col(C_WARN); at(2,124); txt("LESIONADO: ");
        txt(surnames[sq[injured].name]);
        txt(" "); num(sq[injured].inj); txt(" SEM");
    }
    col(last_for<last_against?C_WARN:C_INK);
    txtc(140,last_for>last_against?"VITORIA! A TORCIDA FESTEJA"
         :last_for==last_against?"EMPATE"
         :"DERROTA. DIRETORIA COBRA");
    draw_footer("M CONTINUA");
}
static void season_end_screen(int final_pos,int prize,int outcome){
    screen_id=10;
    clear_screen(); draw_header("FIM DA TEMPORADA");
    col(C_INK);
    draw_text((128-slen(my_name())*8+2)/2,24,my_name(),C_INK,2);
    at(20,48); txt("DIVISAO "); num(division);
    at(70,48); txt("POSICAO "); num(final_pos);
    at(20,60); txt("PONTOS "); num(points);
    at(70,60); txt("VITORIAS "); num(wins);
    at(20,72); txt("PREMIO $"); num(prize); txt(" MIL");
    if(outcome==2)draw_text(8,94,"CAMPEAO NACIONAL!",C_WARN,2);
    else if(outcome==1)draw_text(8,94,"SUBIU DE DIVISAO!",C_WARN,2);
    else if(outcome==-1)draw_text(16,94,"CAIU DE DIVISAO",C_WARN,2);
    else txtc(98,"FICA NA MESMA DIVISAO");
    col(C_INK); at(20,124); txt("CAIXA $"); num(cash); txt(" MIL");
    txtc(144,"NOVA TEMPORADA COMECA");
    draw_footer("M CONTINUA");
    wait_back();
}
static void new_season(int outcome){
    struct player *p;
    if(outcome==1&&division>1)division--;
    else if(outcome==-1&&division<4)division++;
    season_no++;
    for(p=sq;p<sq+squad_count;p++){
        p->age++; p->goals=0; p->inj=0;
        p->energy=(u8)(82+rnd(17));
        if(p->age>36){
            p->age=(u8)(18+rnd(3));
            p->skill=(u8)(2+rnd(3));
            p->name=(u8)rnd(24);
        }else if(p->age<24&&rnd(100)<35&&p->skill<9)
            p->skill++;
        else if(p->age>31&&rnd(100)<40&&p->skill>1)
            p->skill--;
    }
    morale=clampi(morale,40,75);
    board=clampi(board,35,80);
    training_done=0; training_focus=0;
    opp_skip=division==4?my_team:season_no%8;
    auto_pick_xi(); compute_wages();
    setup_league(); setup_market();
}
static int play_round(void){
    struct player *p;
    int i,f,gate,injured=-1,my_home;
    play_match();
    f=my_fixture(); my_home=fx_home[f]==0;
    for(i=0;i<4;i++){
        if(i==f){
            res_home[i]=(u8)match_gh; res_away[i]=(u8)match_ga;
        }else{
            int h=fx_home[i],a=fx_away[i];
            res_home[i]=(u8)sim_goals(tm[h].str+3,tm[a].str);
            res_away[i]=(u8)sim_goals(tm[a].str,tm[h].str+3);
        }
        apply_result(fx_home[i],fx_away[i],res_home[i],res_away[i]);
    }
    matches_played++;
    sort_table();
    gate=62-division*11+(9-league_pos)*2+rnd(6);
    if(!my_home)gate=gate/3;
    last_gate=gate;
    compute_wages();
    cash+=gate-wages_week;
    for(p=sq;p<sq+squad_count;p++){
        if(p->inj)p->inj--;
        if(p->sel)p->energy=(u8)clampi(p->energy-8-rnd(7),5,99);
        else p->energy=(u8)clampi(p->energy+10,5,99);
    }
    if(rnd(100)<14){
        int tries=0;
        while(tries<20){
            i=rnd(squad_count);
            if(sq[i].sel&&!sq[i].inj){
                sq[i].inj=(u8)(1+rnd(3)); injured=i; break;
            }
            tries++;
        }
    }
    if(last_for>last_against){morale+=6;board+=4;score+=3;}
    else if(last_for==last_against){morale+=1;board+=1;score+=1;}
    else{morale-=5;board-=4;}
    score+=(unsigned int)last_for;
    if(league_pos<=2)board+=1;
    if(league_pos>=7)board-=2;
    morale=clampi(morale,0,100);
    board=clampi(board,0,100);
    if(score>hi_score)hi_score=score;
    mirror_score();
    draw_results(gate,injured);
    wait_back();
    if(cash<-100||board<=0)return 1;
    if(week>=ROUNDS){
        int final_pos=league_pos,prize,outcome=0;
        if(division==1&&final_pos==1){
            outcome=2;prize=300;titles++;score+=50;
        }else if(division>1&&final_pos<=2){
            outcome=1;prize=150;promotions++;score+=30;
        }else if(division<4&&final_pos>=7){
            outcome=-1;prize=10;relegations++;
        }else prize=final_pos<=4?60:20;
        cash+=prize; season_prize=prize;
        if(score>hi_score)hi_score=score;
        mirror_score();
        season_end_screen(final_pos,prize,outcome);
        if(cash<-100)return 1;
        new_season(outcome);
        return 0;
    }
    week++; training_done=0; training_focus=0;
    make_fixtures(week-1);
    gen_market_player(rnd(NMKT));
    gen_market_player(rnd(NMKT));
    compute_rating();
    return 0;
}
static void game_over_screen(void){
    screen_id=11; lives=0; deaths_count++;
    clear_screen();
    draw_text(24,30,"DEMITIDO!",C_WARN,2);
    col(C_INK);
    txtc(56,cash<-100?"O CLUBE QUEBROU"
         :"A DIRETORIA PERDEU A FE");
    at(24,78); txt("TEMPORADAS "); num(season_no);
    at(24,90); txt("DIVISAO "); num(division);
    at(24,102); txt("SUBIDAS "); num(promotions);
    at(24,114); txt("TITULOS "); num(titles);
    at(24,126); txt("PONTOS "); num((int)score);
    at(24,138); txt("RECORDE "); num((int)hi_score);
    draw_footer("M VOLTA AO TITULO");
    sfx_start(5);
    wait_back();
}
/* modo de jogo: pagina 0x0100 reinicializada, IRQ da ROM fora */
static const u8 gaming_tab[]={
    0x04,0x01,0x05,0x01,0x06,0x00,0x20,0xC9,
    0x23,0x00,0x24,0x00,0x25,0xFF,0x30,0xC9,
    0x39,0x00,0x42,0x00,0x4B,0x00,0x5E,0x00
};
static void gaming_mode_init(void){
    int i;
    volatile u8 *page=(volatile u8 *)0x0100;
    for(i=0;i<256;i++)page[i]=0xFF;
    for(i=0;i<24;i+=2)page[gaming_tab[i]]=gaming_tab[i+1];
    *(volatile unsigned int *)0x0109=0x010B;
    for(i=0;i<16;i++)page[0x0B+i]=0;
    for(i=0;i<4;i++)page[0x1B+i]=0xFF;
    *(volatile unsigned int *)0x0163=0x8000;
    *(volatile unsigned int *)0x0165=0x8200;
}
int main(void){
    int act,team,sacked,item;
    hi_score=0; rng_state=12345; frame_no=0; prev_actions=0;
    lives=1; deaths_count=0; division=4; week=1; season_no=1;
    __asm__("\tdi\n");
    gaming_mode_init();
#ifdef MONO
    z80_outp(0x80,0x9E);            /* RG6/HGR, CSS=1 */
#else
    z80_outp(0x80,0x98);            /* CG6, CSS=0 */
#endif
    ay_init();
    *(u8 *)0x0038=0xC3;
    *(unsigned int *)0x0039=(unsigned int)tick_isr;
    ticks=0; next_frame=0;
    __asm__("\tei\n");
    for(;;){
        title_screen();
        team=choose_team();
        new_career(team);
        cursor=0; msg_kind=0; sacked=0;
        while(!sacked){
            compute_rating(); sort_table(); draw_main();
            act=nav(6);
            if(act&ACT_OK){
                item=cursor; sfx_start(2); msg_kind=0;
                if(item==0)squad_screen();
                else if(item==1)training_screen();
                else if(item==2)market_screen();
                else if(item==3)table_screen();
                else if(item==4)finances_screen();
                else{
                    compute_rating();
                    if(selected_count!=11){
                        set_msg("ESCALE 11 ANTES DE JOGAR");
                        squad_screen();
                    }else sacked=play_round();
                }
                cursor=item;
            }
        }
        game_over_screen();
    }
    return 0;
}
