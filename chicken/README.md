# Chicken? - ZX81/TS1000 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Old MacDonald -> Chicken?

O cogitado Old MacDonald nao tem edicao ZX81/TS1000
confirmada nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff). O titulo
conhecido, Old MacDonald's Farm, consta so no
ZX Spectrum 48K (pacote Look Sharp, Mirrorsoft/
Widgit, 1984) e no BBC/Electron. Farmer (CCS, ZX81)
ja estava convertido no conjunto e e outro jogo.

Substituto: **Chicken?**, jogo de 1K publicado no
boletim Sinclair Timex User Group Newsletter v2 n5
(maio/1983, Boston Computer Society), catalogado no
Timex/Sinclair Computers com a descricao de tentar
responder por que a galinha atravessou a rua. O slug
`chicken` estava livre no catalogo, no repo e na
sequencia 141 (conferido antes de fixar o substituto
e de novo antes de escrever). A pasta reservada
`old-macdonald/` foi renomeada para `chicken/`.

Mecanica recriada da descricao publica, sem ROM,
codigo, arte ou textos copiados; adaptacoes
declaradas: a galinha larga na grama, atravessa
6 faixas de transito (carros nos dois sentidos) e
chega ao galinheiro no topo, valendo 100 pontos e
subindo o nivel (carros mais rapidos). Espigas de
milho no canteiro central e na grama valem 10. O
canteiro central e seguro. Carro que pega a galinha
tira uma vida; sao 3 ou 5 vidas, e 5 travessias
vencem o jogo. M/fogo da um arranque curto com
recarga. Opcoes no titulo: A velocidade dos carros
(lento/normal/rapido), B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P/A/Z move, M arranca, T pausa,
  R recomeca, ENTER comeca/volta.
- Joystick 1: direcoes movem, fogo arranca e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `chicken.wav/.cas`,
  `chicken-basic.wav/.cas` (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco:
  `chicken-mono.wav/.cas`,
  `chicken-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `chicken-sg6.wav/.cas`,
  `chicken-sg6-basic.wav/.cas` (previews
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

- chicken.bin BSS_END=$28A3
- chicken-basic.bin BSS_END=$2A81
- chicken-mono.bin BSS_END=$28CD
- chicken-mono-basic.bin BSS_END=$2AAB
- chicken-sg6.bin BSS_END=$2AD8
- chicken-sg6-basic.bin BSS_END=$2CB6

Fonte unica em `src/chicken.c` (C original, modo de
jogo, IRQ propria, teclado direto da matriz AY com
reg7 reescrito, desenho incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, galinha move
nas 4 direcoes, carros andam, arranque, pausa,
recomecar, relogio e joystick completo.
Resultado: 33/33 verificacoes em cada uma das tres
versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
