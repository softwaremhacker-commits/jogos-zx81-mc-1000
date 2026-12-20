# Typing Test - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Down by
the Bay nao tem edicao ZX81/TS1000
confirmada nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair
Computers, zx81stuff, INDEX
TSLIB/NVG); e cantiga infantil.
Substituto: **Typing Test**, listagem
em *70 Games for the Timex/Sinclair
1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 182), na
secao de programas educativos (o
livro anuncia programas para melhorar
a digitacao). O slug `typing-test`
estava livre no catalogo, no repo e
na sequencia 151 (conferido antes de
fixar e de novo antes de escrever), e
a pasta foi renomeada de
`down-by-the-bay/` para
`typing-test/`.

A mecanica foi recriada do titulo e do
genero, sem ROM, codigo, arte ou
frases copiados: frases proprias em
pt-BR sem acentos e sem a letra Q (Q
e o baixo do joystick 1 e fica inerte
no teclado). Adaptacoes declaradas:
copie a frase letra a letra contra o
relogio; acerto avanca e vale 10
pontos, erro nao avanca, conta erro e
tira 2; frase completa da bonus de 50
e traz outra frase; no fim do tempo,
frases, acertos, erros, precisao,
palavras por minuto (PPM = acertos/5
por minuto), pontos e recorde.
Opcoes no titulo: A duracao (30, 60
ou 90 segundos), B nivel (facil,
normal, dificil - frases mais longas
e com letras raras), H ajuda.

## Controles

- Teclado: digite as letras e o
  espaco da frase; ENTER pausa (na
  pausa, ENTER volta e T volta ao
  titulo).
- Joystick 1: direcoes movem o cursor
  no teclado desenhado na tela, fogo
  digita a letra marcada (+ e o
  espaco); fogo com baixo segurado
  pausa.
- Quem comeca escolhe o controle; nao
  misture teclado e joystick no meio
  do jogo. Q e o baixo do joystick 1 e
  fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita
principal (TLOAD, modo de
jogo/gaming) e alternativa (BASIC
LOAD+RUN), WAV e CAS: 12 fitas no
total.

- Colorida CG6 128x192:
  `typing-test.wav/.cas`,
  `typing-test-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido visualmente
  no preview): `typing-test-mono.wav/
  .cas`, `typing-test-mono-basic.wav/
  .cas` (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda
  em blocos (A/S global na porta $80,
  sem mistura texto+blocos celula a
  celula; placar em letras de bloco):
  `typing-test-sg6.wav/.cas`,
  `typing-test-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta
`roms` ao lado do `mc1000.zip`, ligue
ate o prompt do BASIC, monte e
rebobine a fita (Gerenciador de
Arquivos > Cassete), digite `TLOAD`,
depois Play no Controle da Fita e
aguarde. Alternativa `-basic`: monte,
digite `LOAD`, Play, depois `RUN`
(rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com
o z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- typing-test.bin BSS_END=$2916
- typing-test-basic.bin BSS_END=$2AF4
- typing-test-mono.bin BSS_END=$2939
- typing-test-mono-basic.bin
  BSS_END=$2B17
- typing-test-sg6.bin BSS_END=$2A2D
- typing-test-sg6-basic.bin
  BSS_END=$2C0B

Fonte unica em `src/typing-test.c` (C
original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem pokes
(so leitura de variaveis): opcoes,
ajuda, Q inerte no teclado, letra
certa avanca, letra errada nao avanca
e tira pontos, precisao, frase
completa com bonus e frase nova,
relogio, pausa com relogio congelado,
volta ao titulo, partida de 30 s ate o
tempo esgotar com PPM/precisao/recorde
e joystick (direcoes na grade, fogo
digitando a letra certa e fogo+baixo
pausando). Resultado: 40/40
verificacoes em cada uma das tres
versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho.
A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
