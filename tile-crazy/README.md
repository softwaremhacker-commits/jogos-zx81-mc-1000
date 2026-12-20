# Tile Crazy - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Oh Susanna nao
tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff, INDEX TSLIB/NVG); e
cantiga infantil. Substituto: **Tile Crazy**,
listagem em *70 Games for the Timex/Sinclair
1000 and 1500* (Tim Hartnell, Addison-Wesley,
1983, p. 150), na secao de jogos de palavras
e letras. O slug `tile-crazy` estava livre no
catalogo, no repo e na sequencia 149
(conferido antes de fixar e de novo antes de
escrever), e a pasta foi renomeada de
`oh-susanna/` para `tile-crazy/`.

A mecanica foi recriada do titulo e da secao,
sem ROM, codigo, arte ou textos copiados, com
adaptacoes declaradas: grade 6x5 de pecas com
desenhos (cruz, anel, triangulo, bloco).
Marque uma peca e troque com a vizinha; 3 ou
mais iguais em linha ou coluna somem, valem
10 pontos por peca, as de cima caem e novas
entram no topo (cascata multiplica os
pontos). Troca sem trinca volta atras. K
embaralha a grade, 3 vezes por partida; se
nao houver jogada, a grade e refeita. Bater
a meta de pontos antes do tempo vence; o
tempo acabando encerra. Opcoes no titulo:
A modo (facil 3 desenhos/120 s, normal
4/90 s, rapido 4/60 s), B meta (300/500),
H ajuda.

## Controles

- Teclado: O/P esquerda/direita, A/Z
  cima/baixo, M marca/troca, K embaralha,
  T pausa, R recomeca, ENTER comeca/volta.
- Joystick 1: direcoes movem o cursor, fogo
  marca/troca e comeca; fogo com baixo
  segurado embaralha.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o
  baixo do joystick 1 e fica inerte no
  teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `tile-crazy.wav/.cas`,
  `tile-crazy-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no preview):
  `tile-crazy-mono.wav/.cas`,
  `tile-crazy-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `tile-crazy-sg6.wav/.cas`,
  `tile-crazy-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`, `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms`
ao lado do `mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita (Gerenciador
de Arquivos > Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite `LOAD`,
Play, depois `RUN` (rebobine antes de tentar
de novo).

## Build

`./build.sh` recompila os 6 builds com o
z88dk `+mc1000` local do projeto do Freeway
(ou o do PATH) e confere BSS_END < $4000
(16 KB) em todos:

- tile-crazy.bin BSS_END=$2BF9
- tile-crazy-basic.bin BSS_END=$2DD7
- tile-crazy-mono.bin BSS_END=$2C15
- tile-crazy-mono-basic.bin BSS_END=$2DF3
- tile-crazy-sg6.bin BSS_END=$2C04
- tile-crazy-sg6-basic.bin BSS_END=$2DE2

Fonte unica em `src/tile-crazy.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so leitura
de variaveis): opcoes, ajuda, Q inerte no
teclado, grade sem trinca inicial e com
jogada, cursor nas 4 direcoes, marcar e
desmarcar, duas trocas validas lendo a grade
da memoria (pontos e pecas limpas), K
embaralhando, pausa, recomecar, relogio,
joystick (direcoes, troca com fogo e
fogo+baixo embaralhando). Resultado: 43/43
verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real - isso e
teste de Marcelo no aparelho. A versao SG6
nao tem teste em hardware real e o EMU1000
nao renderiza SG6; ela foi conferida so no
harness proprio.
