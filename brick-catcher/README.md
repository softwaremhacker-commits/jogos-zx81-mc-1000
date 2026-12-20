# Brick Catcher - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Jack and Jill -> Brick Catcher

O cogitado Jack and Jill nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff).
O titulo conhecido e a cantiga infantil
e um jogo educativo de outras maquinas,
sem edicao ZX81 localizada.

Substituto: **Brick Catcher**, listagem
publicada na Sinclair Programs de
setembro/outubro de 1982, p. 45, e
catalogado na Sinclair Library como
jogo ZX81 16K (editora nao consta).
O slug `brick-catcher` estava livre no
catalogo, no repo e na sequencia 142
(conferido antes de fixar o substituto
e de novo antes de escrever). A pasta
reservada `jack-and-jill/` foi
renomeada para `brick-catcher/`.

Mecanica recriada do titulo/genero, sem
ROM, codigo, arte ou textos copiados;
adaptacoes declaradas: um carrinho de
obra em dois trilhos apara os tijolos
que caem do andaime. Tijolo comum vale
10 e o dourado vale 50. Perder um
tijolo comum ou aparar uma bomba tira
uma vida (3 ou 5); bomba que cai no
chao e segura e dourado perdido nao
tira vida. A cada 10 tijolos aparados
sobe o nivel e a queda acelera; aparar
50 vence o jogo. M/fogo acelera o
carrinho por um instante, com recarga.
Opcoes no titulo: A velocidade da
queda (lento/normal/rapido), B vidas
(3/5), H ajuda.

## Controles

- Teclado: O/P move o carrinho, A/Z
  muda de trilho, M acelera, T pausa,
  R recomeca, ENTER comeca/volta.
- Joystick 1: esquerda/direita move,
  cima/baixo muda de trilho, fogo
  acelera e comeca.
- Quem comeca escolhe o controle; nao
  misture teclado e joystick no meio
  do jogo. Q e o baixo do joystick 1 e
  fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita
principal (TLOAD, modo de jogo/gaming)
e alternativa (BASIC LOAD+RUN), WAV e
CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `brick-catcher.wav/.cas`,
  `brick-catcher-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco:
  `brick-catcher-mono.wav/.cas`,
  `brick-catcher-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda
  em blocos (A/S global na porta $80,
  sem mistura texto+blocos celula a
  celula; placar em letras de bloco):
  `brick-catcher-sg6.wav/.cas`,
  `brick-catcher-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta
`roms` ao lado do `mc1000.zip`, ligue
ate o prompt do BASIC, monte e rebobine
a fita (Gerenciador de Arquivos >
Cassete), digite `TLOAD`, depois Play
no Controle da Fita e aguarde.
Alternativa `-basic`: monte, digite
`LOAD`, Play, depois `RUN` (rebobine
antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com
o z88dk `+mc1000` local do projeto do
Freeway (ou o do PATH) e confere
BSS_END < $4000 (16 KB) em todos:

- brick-catcher.bin BSS_END=$263F
- brick-catcher-basic.bin BSS_END=$281D
- brick-catcher-mono.bin BSS_END=$2667
- brick-catcher-mono-basic.bin
  BSS_END=$2845
- brick-catcher-sg6.bin BSS_END=$27E8
- brick-catcher-sg6-basic.bin
  BSS_END=$29C6

Fonte unica em `src/brick-catcher.c`
(C original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes, ajuda,
Q inerte no teclado, carrinho move e
muda de trilho, tijolos caem, acelerar,
pausa, recomecar, relogio e joystick
completo.
Resultado: 33/33 verificacoes em cada
uma das tres versoes (CG6, RG6 mono e
SG6). A versao mono foi conferida
visualmente nos previews: preto sobre
branco.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho.
A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
