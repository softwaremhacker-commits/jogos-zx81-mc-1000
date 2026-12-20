# Humpty Dumpty - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Sem troca: o cogitado tem edicao ZX81 confirmada.
**Humpty Dumpty's egg drop** (YRS, 2017, ZX81 1K)
esta catalogado na Sinclair Library. Os titulos
"Humpty Dumpty" dos anos 80 (Widgit, Firefly e a
serie da Artic) constam so no ZX Spectrum/C64 nas
buscas (NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff). O slug `humpty-dumpty`
estava livre no catalogo, no repo e na sequencia
142 (conferido antes de fixar e de novo antes de
escrever).

Nao ha descricao publica detalhada das regras do
original de 1K; a mecanica foi recriada do titulo
e da cantiga, sem ROM, codigo, arte ou textos
copiados, com adaptacoes declaradas: Humpty anda
sobre o muro soltando ovos e voce move a cesta
dos homens do rei para apanha-los antes de
quebrarem no chao. Ovo vale 10, ovo dourado vale
50; ovo quebrado tira uma vida (3 ou 5 vidas); a
cada 10 apanhados sobe o nivel (queda mais
rapida, mais ovos de uma vez); 50 apanhados
vencem. A/Z sobe/desce a cesta entre tres
alturas. M/fogo da um arranque curto da cesta
com recarga. Opcoes no titulo: A velocidade da
queda (lenta/normal/rapida), B vidas (3/5),
H ajuda.

## Controles

- Teclado: O/P move a cesta, A/Z altura,
  M arranca, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes movem, fogo arranca e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo do
  joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `humpty-dumpty.wav/.cas`,
  `humpty-dumpty-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco:
  `humpty-dumpty-mono.wav/.cas`,
  `humpty-dumpty-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura texto+blocos
  celula a celula; placar em letras de bloco):
  `humpty-dumpty-sg6.wav/.cas`,
  `humpty-dumpty-sg6-basic.wav/.cas` (previews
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

- humpty-dumpty.bin BSS_END=$27B7
- humpty-dumpty-basic.bin BSS_END=$2995
- humpty-dumpty-mono.bin BSS_END=$27DB
- humpty-dumpty-mono-basic.bin BSS_END=$29B9
- humpty-dumpty-sg6.bin BSS_END=$2873
- humpty-dumpty-sg6-basic.bin BSS_END=$2A51

Fonte unica em `src/humpty-dumpty.c` (C original,
modo de jogo, IRQ propria, teclado direto da
matriz AY com reg7 reescrito, desenho incremental
sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador Z80
generico, sem pokes (so leitura de variaveis):
opcoes, ajuda, Q inerte no teclado, cesta move
nas 4 direcoes, Humpty anda e ovos caem,
arranque, pausa, recomecar, relogio e joystick
completo. Resultado: 35/35 verificacoes em cada
uma das tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
