# Histogram - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
Wynken Blynken and Nod nao tem
edicao ZX81/TS1000 confirmada
nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair
Computers, zx81stuff, INDEX
TSLIB/NVG); e cantiga infantil
de Eugene Field. Substituto:
**Histogram**, listagem em
*70 Games for the Timex/Sinclair
1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 187),
na secao de programas
educativos. O slug `histogram`
estava livre no catalogo, no
repo e na sequencia 154
(conferido antes de fixar e de
novo antes de escrever; o
primeiro cogitado, Label
Printer, ja estava em conversao
nesta sequencia por outro
conversor e foi descartado), e
a pasta foi renomeada de
`wynken-blynken-and-nod/` para
`histogram/`.

Regras recriadas do titulo, sem
ROM, codigo, arte ou textos
copiados. Adaptacao declarada:
o programa de tracar
histogramas vira jogo - o
grafico alvo aparece em
contorno e o jogador empilha
blocos coluna a coluna ate
igualar as 8 alturas exatas,
contra o prazo. Bloco vale 5,
coluna exata vale 10 extras,
grafico certo vale 50 mais o
tempo que sobrou. Passar do
alvo e erro: a coluna esvazia
e perde 10 pontos; no modo
VIDAS, 3 erros (ou o prazo
estourado) custam uma das 3
vidas, e no modo LIVRE so
perde pontos e recomeca o
grafico. Niveis pela altura
maxima das colunas (facil 4,
normal 6, dificil 8). Completar
8 graficos vence. Opcoes no
titulo: A nivel, B modo,
H ajuda.

## Controles

- Teclado: O/P move a coluna,
  1-8 vai direto a coluna,
  ENTER/M empilha um bloco,
  Z tira um bloco, T pausa,
  R recomeca.
- Joystick 1: esquerda/direita
  move, fogo empilha, baixo
  tira um bloco.
- Quem comeca escolhe o
  controle; nao misture teclado
  e joystick no meio do jogo.
  Q e o baixo do joystick 1 e
  fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita
principal (TLOAD, modo de
jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS:
12 fitas no total.

- Colorida CG6 128x192:
  `histogram.wav/.cas`,
  `histogram-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR,
  preto sobre branco (conferido
  visualmente no preview):
  `histogram-mono.wav/.cas`,
  `histogram-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6,
  tela toda em blocos (A/S
  global na porta $80, sem
  mistura texto+blocos celula a
  celula; placar em letras de
  bloco): `histogram-sg6.wav/.cas`,
  `histogram-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para
a pasta `roms` ao lado do
`mc1000.zip`, ligue ate o prompt
do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois
Play no Controle da Fita e
aguarde. Alternativa `-basic`:
monte, digite `LOAD`, Play,
depois `RUN` (rebobine antes de
tentar de novo).

## Build

`./build.sh` recompila os 6
builds com o z88dk `+mc1000`
local do projeto do Freeway
(ou o do PATH) e confere
BSS_END < $4000 (16 KB) em
todos:

- histogram.bin BSS_END=$2311
- histogram-basic.bin BSS_END=$24EF
- histogram-mono.bin BSS_END=$2338
- histogram-mono-basic.bin
  BSS_END=$2516
- histogram-sg6.bin BSS_END=$2413
- histogram-sg6-basic.bin
  BSS_END=$25F1

Fonte unica em `src/histogram.c`
(C original, modo de jogo, IRQ
propria, teclado direto da
matriz AY com reg7 reescrito,
desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o
binario num emulador Z80
generico, sem pokes (so leitura
de variaveis): opcoes de nivel
e modo, ajuda, Q inerte no
teclado, empilhar e tirar
bloco, passar do alvo zerando
a coluna e contando erro,
resolver o grafico lendo
`pat[]`/`cnt[]`, pontos e score
espelhado, novo grafico, pausa,
recomecar, 3 erros custando
vida, modo livre resolvendo e
joystick (move, fogo empilha,
baixo tira). Resultado: 53/53
na CG6, 54/54 na RG6 mono
(checagem extra de preto sobre
branco) e 53/53 na SG6.

O smoke nao prova: carregamento
da fita, cores exatas, ritmo e
leitura de teclado/joystick no
MAME4droid real - isso e teste
de Marcelo no aparelho. A
versao SG6 nao tem teste em
hardware real e o EMU1000 nao
renderiza SG6; ela foi
conferida so no harness proprio.
