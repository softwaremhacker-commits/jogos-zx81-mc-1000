# Checkers Seven - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado The Grand Old Duke
of York nao tem edicao ZX81/TS1000 confirmada
nas buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff, INDEX
TSLIB/NVG); e cantiga infantil. Substituto:
**Checkers Seven**, listagem em *70 Games for
the Timex/Sinclair 1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 70). O slug
`checkers-seven` estava livre no catalogo, no
repo e na sequencia 147 (conferido antes de
fixar e de novo antes de escrever), e a pasta
foi renomeada de `grand-old-duke-of-york/` para
`checkers-seven/`. Distinto do Checkers 8x8 ja
convertido: aqui o tabuleiro e 7x7.

Regras da descricao publica do livro, recriadas
sem ROM, codigo, arte ou textos copiados: damas
em tabuleiro 7x7; as pecas andam na diagonal
uma casa, ou saltam o adversario capturando
para a casa vazia alem dele; toda peca anda
para frente e para tras como dama; nao ha
saltos multiplos; o computador e X e desce a
tela, o jogador e O; vence quem capturar 5
pecas do adversario. Adaptacoes declaradas:
7 pecas por lado nas casas escuras das duas
fileiras de cada ponta; cursor com O/P/A/Z ou
joystick e M/fogo escolhe a peca e depois o
destino (no livro digitava-se o numero da
casa); opcoes no titulo: A nivel do computador
(1 aleatorio, 2 captura e avanca, 3 tambem
evita ficar exposto), B quem comeca, H ajuda;
quem ficar sem lance possivel perde; captura
vale 20 pontos e vencer vale 100.

## Controles

- Teclado: O/P/A/Z move o cursor, M escolhe a
  peca O e depois o destino (M na mesma casa
  desmarca), T pausa, R recomeca, ENTER
  comeca/volta.
- Joystick 1: direcoes movem o cursor, fogo
  escolhe e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo
  do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192: `checkers-seven.wav/.cas`,
  `checkers-seven-basic.wav/.cas` (previews
  `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `checkers-seven-mono.wav/.cas`,
  `checkers-seven-mono-basic.wav/.cas` (previews
  `preview-mono.png`, `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em letras
  de bloco): `checkers-seven-sg6.wav/.cas`,
  `checkers-seven-sg6-basic.wav/.cas` (previews
  `preview-sg6.png`, `preview-title-sg6.png`).

Carregamento: copie o WAV para a pasta `roms`
ao lado do `mc1000.zip`, ligue ate o prompt do
BASIC, monte e rebobine a fita (Gerenciador de
Arquivos > Cassete), digite `TLOAD`, depois
Play no Controle da Fita e aguarde. Alternativa
`-basic`: monte, digite `LOAD`, Play, depois
`RUN` (rebobine antes de tentar de novo).

## Build

`./build.sh` recompila os 6 builds com o z88dk
`+mc1000` local do projeto do Freeway (ou o do
PATH) e confere BSS_END < $4000 (16 KB) em
todos:

- checkers-seven.bin BSS_END=$2D36
- checkers-seven-basic.bin BSS_END=$2F14
- checkers-seven-mono.bin BSS_END=$2D7F
- checkers-seven-mono-basic.bin BSS_END=$2F5D
- checkers-seven-sg6.bin BSS_END=$2D0F
- checkers-seven-sg6-basic.bin BSS_END=$2EED

Fonte unica em `src/checkers-seven.c` (C
original, modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7 reescrito, desenho
incremental sem flicker, sem soma de
comparacoes booleanas).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so leitura
de variaveis): opcoes, ajuda, Q inerte no
teclado, cursor nas 4 direcoes, selecionar
peca, lance do jogador com resposta do
computador, coerencia de pecas/pontos, pausa,
recomecar, relogio e joystick completo.
Resultado: 37/37 verificacoes em cada uma das
tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em
hardware real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness proprio.
