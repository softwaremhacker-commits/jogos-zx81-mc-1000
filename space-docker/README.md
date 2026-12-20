# Space Docker - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Old King Cole nao
tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); so a cantiga e jogos de
outras maquinas. Substituto: **Space Docker**,
listagem em *70 Games for the Timex/Sinclair
1000 and 1500* (Tim Hartnell, Addison-Wesley,
1983, p. 19). O slug `space-docker` estava livre
no catalogo, no repo e na sequencia 144
(conferido antes de fixar e de novo antes de
escrever), e a pasta foi renomeada de
`old-king-cole/` para `space-docker/`.

Nao ha descricao publica detalhada das regras;
a mecanica foi recriada do titulo, sem ROM, codigo,
arte ou textos copiados, com adaptacoes declaradas:
a capsula tem inercia e propulsao consome
combustivel; acople na porta da estacao alinhado
e devagar (+100 e bonus do combustivel restante).
Bater na estacao, chegar rapido demais, bater num
asteroide que deriva ou ficar sem combustivel
tira uma vida. A cada 3 acoplagens sobe o nivel
(porta mais estreita, mais asteroides); 12
acoplagens vencem; 3 ou 5 vidas. M/fogo e o freio
curto, com recarga. Opcoes no titulo: A gravidade
(zero/leve/forte), B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P/A/Z propulsao, M freio,
  T pausa, R recomeca, ENTER comeca/volta.
- Joystick 1: direcoes dao propulsao, fogo freia
  e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `space-docker.wav/.cas`,
  `space-docker-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `space-docker-mono.wav/.cas`,
  `space-docker-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `space-docker-sg6.wav/.cas`,
  `space-docker-sg6-basic.wav/.cas` (previews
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

- space-docker.bin BSS_END=$27FD
- space-docker-basic.bin BSS_END=$29DB
- space-docker-mono.bin BSS_END=$2823
- space-docker-mono-basic.bin BSS_END=$2A01
- space-docker-sg6.bin BSS_END=$29A1
- space-docker-sg6-basic.bin BSS_END=$2B7F

Fonte unica em `src/space-docker.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, capsula com
inercia move nas 4 direcoes, porta e asteroides,
freio, pausa, recomecar, relogio e joystick
completo. Resultado: 35/35 verificacoes em cada
uma das tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
