# Angling - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
Hey Diddle Diddle nao tem edicao
ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair
Computers, zx81stuff, INDEX
TSLIB/NVG); e cantiga infantil
e jogo da Spinnaker para Apple,
Atari, Commodore 64 e IBM.
Banana Game foi cogitado como
substituto e abandonado: outro
conversor da sequencia 156 fixou
esse slug segundos antes, e os
arquivos escritos por engano
nessa pasta foram retirados.
Substituto: **Angling**, de
J Crick, listagem ZX81 em
*Sinclair User*, fevereiro de
1984, p. 105 (indice Type
Fantastic de type-ins da
revista). O slug `angling`
estava livre no catalogo, no
repo e na sequencia 156
(conferido antes de fixar e de
novo antes de escrever), e a
pasta foi renomeada de
`hey-diddle-diddle/` para
`angling/`.

Mecanica recriada do titulo, sem
ROM, codigo, arte ou textos
copiados: o barco se move na
superficie, solta o anzol e
fisga os peixes que nadam no
lago (peixe na coluna do anzol
ou na vizinha; bota e tubarao
so na coluna exata). Peixe
fundo vale mais pontos.
Adaptacoes declaradas: 10
peixes vencem, peixe dourado
vale 50, bota velha nao vale
nada, tubarao tira uma das 3
vidas, niveis A (velocidade dos
peixes), modos B COM TUBARAO e
CALMO (sem tubarao), H ajuda.

## Controles

- Teclado: O/P move o barco,
  M ou ENTER solta o anzol,
  T pausa, R recomeca.
- Joystick 1: esquerda/direita
  move o barco, baixo (Q) ou
  fogo solta o anzol, cima
  recolhe depressa.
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
  `angling.wav/.cas`,
  `angling-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `angling-mono.wav/.cas`,
  `angling-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `angling-sg6.wav/.cas`,
  `angling-sg6-basic.wav/.cas`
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

- angling.bin BSS_END=$295C
- angling-basic.bin BSS_END=$2B3A
- angling-mono.bin BSS_END=$2981
- angling-mono-basic.bin BSS_END=$2B5F
- angling-sg6.bin BSS_END=$2B02
- angling-sg6-basic.bin BSS_END=$2CE0

Fonte unica em `src/angling.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, barco move nos
dois sentidos, anzol solta, desce,
fisga peixe lendo `pat[]`, pontos
e score espelhado, pausa,
recomecar e joystick (move nos
dois sentidos, baixo e fogo soltam
o anzol e fisga peixe).
Resultado: 48/48 na CG6, 49/49 na
RG6 mono (checagem extra de preto
sobre branco) e 48/48 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
