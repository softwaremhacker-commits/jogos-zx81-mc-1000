# Jet Fighter - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Sing a Song of
Sixpence nao tem edicao ZX81/TS1000 confirmada
nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff); e cantiga
infantil. Substituto: **Jet Fighter**, listagem em
*70 Games for the Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley, 1983, p. 31). O slug
`jet-fighter` estava livre no catalogo, no repo e
na sequencia 146 (conferido antes de fixar e de
novo antes de escrever), e a pasta foi renomeada
de `sing-a-song-of-sixpence/` para
`jet-fighter/`.

Nao ha descricao publica detalhada das regras;
a mecanica foi recriada do titulo, sem ROM, codigo,
arte ou textos copiados, com adaptacoes declaradas:
o caca do jogador voa embaixo (lados e altitude) e
dispara o canhao reto para cima. Cacas inimigos
cruzam o ceu descendo devagar e atiram para baixo:
tiro ou colisao tira uma vida. Derrubar vale 20,
o dourado vale 50; a cada 6 derrubados sobe o
nivel (inimigos mais rapidos); 20 derrubados
vencem; 3 ou 5 vidas. Opcoes no titulo:
A velocidade (lenta/normal/rapida), B vidas (3/5),
H ajuda.

## Controles

- Teclado: O/P voa para os lados, A/Z sobe/desce,
  M dispara o canhao, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes voam, fogo dispara e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `jet-fighter.wav/.cas`,
  `jet-fighter-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `jet-fighter-mono.wav/.cas`,
  `jet-fighter-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `jet-fighter-sg6.wav/.cas`,
  `jet-fighter-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`, `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms` ao
lado do `mc1000.zip`, ligue ate o prompt do BASIC,
monte e rebobine a fita (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play no Controle
da Fita e aguarde. Alternativa `-basic`: monte,
digite `LOAD`, Play, depois `RUN` (rebobine antes
de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o z88dk
`+mc1000` local do projeto do Freeway (ou o do PATH)
e confere BSS_END < $4000 (16 KB) em todos:

- jet-fighter.bin BSS_END=$2AB9
- jet-fighter-basic.bin BSS_END=$2C97
- jet-fighter-mono.bin BSS_END=$2AD5
- jet-fighter-mono-basic.bin BSS_END=$2CB3
- jet-fighter-sg6.bin BSS_END=$2C5D
- jet-fighter-sg6-basic.bin BSS_END=$2E3B

Fonte unica em `src/jet-fighter.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, caca nas
4 direcoes, inimigo cruza o ceu, disparo do canhao
(teclado e joystick), pausa, recomecar, relogio e
joystick completo. Resultado: 35/35 verificacoes
em cada uma das tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
