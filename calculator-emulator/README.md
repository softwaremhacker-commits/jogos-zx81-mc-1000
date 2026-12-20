# Calculator Emulator - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado If You're
Happy and You Know It nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff,
INDEX TSLIB/NVG); e cantiga infantil.
Substituto: **Calculator Emulator**,
listagem em *70 Games for the
Timex/Sinclair 1000 and 1500* (Tim
Hartnell, Addison-Wesley, 1983,
p. 180), na secao de programas
educativos. O slug
`calculator-emulator` estava livre no
catalogo, no repo e na sequencia 152
(conferido antes de fixar e de novo
antes de escrever; o primeiro
substituto cogitado, `graph-plotter`,
foi ocupado por outro conversor no
mesmo instante e abandonado, com a
pasta restaurada), e a pasta foi
renomeada de
`if-youre-happy-and-you-know-it/` para
`calculator-emulator/`.

A mecanica foi recriada do titulo, sem
ROM, codigo, arte ou textos copiados,
com adaptacao de jogo declarada:
calculadora desenhada com visor e
teclado 4x4. No modo DESAFIO sao 10
contas geradas; digite a resposta e
confirme com =/ENTER. Acerto vale 10
mais bonus de tempo, erro ou tempo
esgotado custa uma das 3 vidas e a
resposta certa e mostrada. No modo
LIVRE e uma calculadora de verdade
(numero, operacao, numero, =), com 5
pontos por conta. Adaptacoes
declaradas: opcoes no titulo A nivel
(facil: soma/subtracao ate 20, 30s;
normal: tambem multiplicacao, 25s;
dificil: tambem divisao exata e
negativos, 20s), B modo
(desafio/livre), H ajuda.

## Controles

- Teclado: digitos digitam, ENTER ou =
  confirma, C limpa, apagar corrige,
  - negativo; no livre, P soma, X
  vezes, / divide. T pausa, R recomeca.
- Joystick 1: move o cursor no teclado
  da calculadora, fogo aperta a tecla
  e comeca.
- Quem comeca escolhe o controle; nao
  misture teclado e joystick no meio do
  jogo. Q e o baixo do joystick 1 e fica
  inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `calculator-emulator.wav/.cas`,
  `calculator-emulator-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no
  preview): `calculator-emulator-mono.wav/.cas`,
  `calculator-emulator-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `calculator-emulator-sg6.wav/.cas`,
  `calculator-emulator-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta
`roms` ao lado do `mc1000.zip`, ligue ate
o prompt do BASIC, monte e rebobine a
fita (Gerenciador de Arquivos > Cassete),
digite `TLOAD`, depois Play no Controle
da Fita e aguarde. Alternativa `-basic`:
monte, digite `LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o
z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- calculator-emulator.bin BSS_END=$271C
- calculator-emulator-basic.bin BSS_END=$28FA
- calculator-emulator-mono.bin BSS_END=$2784
- calculator-emulator-mono-basic.bin BSS_END=$2962
- calculator-emulator-sg6.bin BSS_END=$28A8
- calculator-emulator-sg6-basic.bin BSS_END=$2A86

Fonte unica em
`src/calculator-emulator.c` (C original,
modo de jogo, IRQ propria, teclado direto
da matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel e
modo, ajuda, conta coerente lendo
expressao e resposta da memoria, erro
custando vida e mostrando a resposta, Q
inerte no teclado, apagar corrigindo,
acerto pontuando e score espelhado,
pausa, recomecar, modo livre calculando
12+30=42 e joystick (cursor no teclado
da calculadora e fogo digitando 7 e 78).
Resultado: 47/47 na CG6, 48/48 na RG6
mono (checagem extra de preto sobre
branco) e 47/47 na SG6.

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela
foi conferida so no harness proprio.
