# The Gauntlet — CCE MC-1000

**Troca declarada.** O jogo pedido era *Teenage
Mutant Hero Turtles*, mas não se confirmou edição
ZX81 dele nas descrições públicas: a edição
Sinclair é ZX Spectrum 48K/128K (Image Works,
1990), ao lado de Amiga, Amstrad CPC, Commodore
64, Atari ST, MSX e outros, sem ZX81. No lugar
entrou **The Gauntlet**, clássico com edição ZX81
confirmada (Colourmatic Computing, 1982, ZX81
16K; reeditado pela PSS em 1984), versão de
*Scramble* descrita na imprensa da época. Não
havia pasta `the-gauntlet` entre os 220 jogos já
convertidos (sequências 01–55) nem entre os
outros da sequência 56 no momento da reserva,
conferido em `jogos-zx81-mc1000-github/repo/` e
na pasta da sequência 56 antes de codar — a pasta
`the-gauntlet` foi reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado — a nave, o terreno
e os sons são desenhados pelo próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 56 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Bombardeios sucessivos sobre território inimigo:
o terreno montanhoso rola sem parar, com
**canhões**, **depósitos de mísseis** e
**depósitos de combustível** no solo, de onde
**foguetes** sobem contra a nave. **M** (ou
espaço) dispara o **laser** para a frente e
**B** (ou **N**) solta **bombas** que caem em
arco — é bombardeando os depósitos de
combustível (amarelos) que o tanque se
reabastece, pois o **combustível cai com o voo**
e zerar custa uma nave. São **seis fases**, como
no original: **1 aberto** (só foguetes e alvos
de solo), **2 caverna** (alienígenas vêm ao
encontro), **3 meteoros** (rochas em diagonal),
**4 canal** (passagem estreita entre teto e
solo), **5 base** (caverna mais dura) e **6
final** (canal com meteoros). Limpar as seis
fases vence. Começa-se com **3 naves** e
ganha-se **outra a cada 6.000 pontos**, regra do
original. Bater em foguete, alienígena, meteoro,
alvo, solo ou teto custa uma nave. Pontos:
alienígena 200, meteoro 300, foguete 100,
depósito de combustível 200, depósito de
mísseis 300, canhão 150.

Controles: **5/8** esquerda/direita, **7/6**
sobe/desce (diagonais combinando), **M** laser,
**B** bomba, **P** pausa, **A** abandona, **X**
volta ao título. No título, **D** escolhe o
nível (1–3: geração e velocidade dos foguetes),
**H** abre a ajuda, **M**/espaço/ENTER começam
pelo teclado e o **fogo** do joystick começa no
modo joystick — quem começa escolhe o controle,
sem misturar no meio (o **Q** é o baixo do
joystick 1). No joystick, o fogo é o laser e
**cima+fogo** solta a bomba; pausa com
**fogo+baixo**. Placar espelhado nas variáveis
de placar do modo de jogo.

Adaptações declaradas desta conversão: os
valores numéricos (pontos por alvo, combustível,
ritmos de geração, duração de cada fase) e o
perfil do terreno são próprios desta conversão;
seis fases, três naves e nave extra a cada
6.000 pontos são do original descrito. O modo
de dois jogadores alternados do original não
entrou: esta conversão é para um jogador.

## Versões e fitas

Três versões do mesmo fonte (`src/gauntlet.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria,
matriz de teclado direta pelo AY com o
registrador 7 reescrito a cada varredura,
desenho incremental), cada uma com a fita
principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV
e CAS gerados com `-Cz--fast` (para emulador;
em hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `gauntlet` — 15.158 bytes, BSS `$3C36` | `gauntlet-basic` — 14.911 bytes, BSS `$3E14` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `gauntlet-mono` — 15.202 bytes, BSS `$3C62` | `gauntlet-mono-basic` — 14.955 bytes, BSS `$3E40` |
| blocos | SG6 64×48 (`$80=$60`) | `gauntlet-sg6` — 15.247 bytes, BSS `$3C8F` | `gauntlet-sg6-basic` — 15.000 bytes, BSS `$3E6D` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o céu é azul, o
solo verde com crista vermelha, a nave amarela
e os alienígenas vermelhos; na fiel tudo é
preto sobre branco, no espírito do ZX81. Na
versão SG6 o pino A/S é global — não há mistura
de texto com blocos, então os textos vão em
letras de bloco e o céu vai preto. O EMU1000
não renderiza SG6. Para carregar: monte o WAV
da versão escolhida, rebobine, digite `TLOAD`
(ou `LOAD` e depois `RUN`, na fita BASIC) e dê
play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com nível, vidas e combustível, ajuda,
**D** girando os níveis 1–3, início pelo
teclado na fase aberta, voo com **7/6/8/5**,
laser com **M**, bomba com **B**, laser abatendo
alienígena e pontuando, foguetes gerados na
fase aberta, bomba no depósito reabastecendo,
fases 2–6 em sequência (caverna com
alienígenas gerados, meteoros, canal estreito
centrando a nave, base, final), nave extra aos
6.000 pontos, colisão com a superfície custando
nave, sem combustível custando nave, vitória ao
limpar as seis fases, **M** jogando de novo,
pausa com **P** congelando e retomando, **A**
encerrando, **X** para o título e, em seguida, o
modo joystick (fogo começa, cima/baixo/
esquerda/direita voam, fogo dispara o laser,
cima+fogo solta a bomba, pausa com fogo+baixo).
Resultado: **43/43 verificações nas três
versões**, sem violação de direção do AY. Os
previews (`preview*.png`, título e jogo das
três versões) foram gerados pelo próprio smoke
e conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.
