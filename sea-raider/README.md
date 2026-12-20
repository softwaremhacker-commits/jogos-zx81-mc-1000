# Sea Raider - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado **Row Row Row Your Boat** nao tem edicao
ZX81/TS1000 confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers, zx81stuff) - e so
a cantiga infantil do barquinho, sem jogo de ZX81.
Substituto: **Sea Raider**, listagem em *70 Games for
the Timex/Sinclair 1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 23), na secao de jogos
graficos em movimento. O slug `sea-raider` estava
livre no catalogo, no repo e na sequencia 143
(conferido antes de fixar o substituto e de novo
antes de escrever); a pasta foi renomeada de
`row-row-row-your-boat` para `sea-raider`.

Nao ha descricao publica detalhada das regras da
listagem; a mecanica foi recriada do titulo e do
genero, sem ROM, codigo, arte ou textos copiados,
com adaptacoes declaradas: seu barco patrulha na
parte de baixo e dispara torpedos para cima contra
navios inimigos que cruzam em quatro faixas, nos
dois sentidos; eles soltam bombas. Afundar vale de
10 a 40 pontos conforme a faixa (a mais alta vale
mais), navio dourado vale 50; bomba no barco tira
uma vida (3 ou 5 vidas, com breve invulnerabilidade
apos o acerto); o nivel sobe a cada 8 afundados
(navios mais rapidos); 24 afundados vencem. Opcoes
no titulo: A velocidade dos navios
(lenta/normal/rapida), B vidas (3/5), H ajuda.

## Controles

- Teclado: O/P/A/Z move o barco, M dispara torpedo,
  T pausa, R recomeca, ENTER comeca/volta.
- Joystick 1: direcoes movem, fogo dispara e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `sea-raider.wav/.cas`,
  `sea-raider-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco:
  `sea-raider-mono.wav/.cas`,
  `sea-raider-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `sea-raider-sg6.wav/.cas`,
  `sea-raider-sg6-basic.wav/.cas` (previews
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

- sea-raider.bin BSS_END=$2A9C
- sea-raider-basic.bin BSS_END=$2C7A
- sea-raider-mono.bin BSS_END=$2ACA
- sea-raider-mono-basic.bin BSS_END=$2CA8
- sea-raider-sg6.bin BSS_END=$2C46
- sea-raider-sg6-basic.bin BSS_END=$2E24

Fonte unica em `src/sea-raider.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, barco move nas
4 direcoes, torpedo dispara, navios cruzam, pausa,
recomecar, relogio e joystick completo. Resultado:
34/34 verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
