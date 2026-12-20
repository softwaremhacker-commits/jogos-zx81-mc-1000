# Banana Game - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
Little Boy Blue nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e
cantiga infantil. Substituto:
**Banana Game**, de Stuart Moore,
listagem ZX81 na *Sinclair User*
de marco de 1984, p. 102 (indice
de type-ins ZX80/81 da revista).
O slug `banana-game` estava livre
no catalogo, no repo e na
sequencia 156 (conferido antes de
fixar e de novo antes de
escrever), e a pasta foi renomeada
de `little-boy-blue/` para
`banana-game/`.

Mecanica recriada do titulo, sem
ROM, codigo, arte ou textos
copiados: o macaco corre sob as
arvores apanhando as bananas que
caem (10 pontos) e fugindo dos
cocos; a banana dourada vale 50 e
a meta e apanhar 20. Adaptacoes
declaradas: modos B TEMPO (60
segundos; coco na cabeca atordoa
e tira 30 pontos) e VIDAS (3
vidas; perder banana ou levar
coco custa vida), niveis A
(velocidade da queda e dos
lancamentos, que acelera conforme
as bananas apanhadas), pulo,
H ajuda.

## Controles

- Teclado: O/P corre, M pula,
  T pausa, R recomeca.
- Joystick 1: esquerda/direita
  corre, fogo pula e comeca.
- Quem comeca escolhe o controle;
  nao misture teclado e joystick
  no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no
  teclado.

## Versoes e fitas

Tres versoes, cada uma com fita
principal (TLOAD, modo de
jogo/gaming) e alternativa (BASIC
LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `banana-game.wav/.cas`,
  `banana-game-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `banana-game-mono.wav/.cas`,
  `banana-game-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `banana-game-sg6.wav/.cas`,
  `banana-game-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a
pasta `roms` ao lado do
`mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita
(Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds
com o z88dk `+mc1000` local do
projeto do Freeway (ou o do PATH)
e confere BSS_END < $4000 (16 KB)
em todos:

- banana-game.bin BSS_END=$25B6
- banana-game-basic.bin BSS_END=$2794
- banana-game-mono.bin BSS_END=$25DE
- banana-game-mono-basic.bin BSS_END=$27BC
- banana-game-sg6.bin BSS_END=$26D1
- banana-game-sg6-basic.bin BSS_END=$28AF

Fonte unica em `src/banana-game.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, correr com O/P,
pular com M, apanhar banana
perseguindo os objetos lidos de
`obj_x/obj_y/obj_t`, pontos e score
espelhado, pausa, recomecar, modo
VIDAS custando vida ao errar e
joystick (corre nas duas direcoes,
baixo Q nao corre, fogo pula e
apanha banana). Resultado: 45/45
na CG6, 46/46 na RG6 mono
(checagem extra de preto sobre
branco) e 45/45 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
