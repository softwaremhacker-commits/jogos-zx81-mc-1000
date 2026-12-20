# Night Rally - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada e confirmacao ZX81

Troca declarada: o cogitado **Hickory Dickory
Dock** nao tem edicao ZX81/TS1000 confirmada.
Nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff) ele consta
so no ZX Spectrum 48K (Sinclair Library) e no
Atari 8-bit (Thorn EMI, com Baa Baa Black Sheep);
anuncios de revista da epoca sao dessas edicoes.

Substituto: **Night Rally**, da coletanea
**Ten 1K Games** (1983, ZX81 1K), distinto do
Night Rally de ZX Spectrum (Spider Games, 1984).
Descricao publica: subir a estrada movendo para
a esquerda e para a direita sem bater nas
laterais. O slug `night-rally` estava livre no
catalogo, no repo e nas pastas da sequencia 143
(conferido antes de fixar e de novo antes de
escrever; a pasta foi renomeada de
`hickory-dickory-dock` para `night-rally`).

Mecanica recriada da descricao publica, sem ROM,
codigo, arte ou textos copiados, com adaptacoes
declaradas: estrada noturna que rola e faz
curvas, cones para desviar, bandeiras valendo
50, turbo com recarga, nivel sobe a cada 400 m
(pista mais estreita e curvas mais fechadas),
2000 m vencem, bater tira uma vida (3 ou 5).
Opcoes no titulo: A velocidade
(lenta/normal/rapida), B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P direcao, A acelera, Z freia,
  M turbo, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: esquerda/direita guia, cima
  acelera, baixo freia, fogo turbo e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo
  do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `night-rally.wav/.cas`,
  `night-rally-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferida visualmente no preview):
  `night-rally-mono.wav/.cas`,
  `night-rally-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em letras
  de bloco): `night-rally-sg6.wav/.cas`,
  `night-rally-sg6-basic.wav/.cas` (previews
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
`+mc1000` local do projeto do Freeway (ou o do
PATH) e confere BSS_END < $4000 (16 KB) em todos:

- night-rally.bin BSS_END=$2964
- night-rally-basic.bin BSS_END=$2B42
- night-rally-mono.bin BSS_END=$298E
- night-rally-mono-basic.bin BSS_END=$2B6C
- night-rally-sg6.bin BSS_END=$2B08
- night-rally-sg6-basic.bin BSS_END=$2CE6

Fonte unica em `src/night-rally.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker: so as bordas da estrada que mudam
sao redesenhadas a cada rolagem).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador
Z80 generico, sem pokes (so leitura de
variaveis): opcoes, ajuda, Q inerte no teclado,
carro guia/acelera/freia, estrada rola, cones
surgem, turbo, pausa, recomecar, relogio e
joystick completo. Resultado: 35/35 verificacoes
em cada uma das tres versoes (CG6, RG6 mono e
SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
