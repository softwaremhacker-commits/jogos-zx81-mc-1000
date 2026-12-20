# I Love the Sound of Breaking Glass - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado Pop Goes the Weasel
nao tem edicao ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff); e cantiga infantil.
Substituto: **I Love the Sound of Breaking
Glass**, listagem em *70 Games for the
Timex/Sinclair 1000 and 1500* (Tim Hartnell,
Addison-Wesley, 1983, p. 28), na secao de jogos
graficos em movimento. O slug
`i-love-the-sound-of-breaking-glass` estava livre
no catalogo, no repo e na sequencia 148
(conferido antes de fixar e de novo antes de
escrever), e a pasta foi renomeada de
`pop-goes-the-weasel/` para
`i-love-the-sound-of-breaking-glass/`.

A mecanica foi recriada do titulo, sem ROM,
codigo, arte ou textos copiados, com adaptacoes
declaradas: fachada de 8 colunas x 5 andares
(40 vidros); o atirador anda na rua embaixo,
mira o andar e joga a pedra no vidro marcado.
Vidro escuro vale 50, aceso 100, dourado 250;
vidro com gato atras tira 150; pedra em vidro ja
quebrado e desperdicada. Quebrar 20 vidros
vence; as pedras (20 ou 30) e o relogio de
120 segundos limitam a partida, e o zelador
conserta um vidro quebrado de tempos em tempos
(ritmo lento/normal/rapido, acelerando a cada
5 vidros quebrados). Opcoes no titulo: A ritmo
do zelador, B pedras (20/30), H ajuda.

## Controles

- Teclado: O/P anda na rua, A/Z mira o andar,
  M joga a pedra, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: esquerda/direita anda, cima/baixo
  mira o andar, fogo joga a pedra e comeca.
- Quem comeca escolhe o controle; nao misture
  teclado e joystick no meio do jogo. Q e o baixo
  do joystick 1 e fica inerte no teclado.

## Versoes e fitas

Tres versoes, cada uma com fita principal
(TLOAD, modo de jogo/gaming) e alternativa
(BASIC LOAD+RUN), WAV e CAS: 12 fitas no total.

- Colorida CG6 128x192:
  `i-love-the-sound-of-breaking-glass.wav/.cas`,
  `i-love-the-sound-of-breaking-glass-basic.wav/.cas`
  (previews `preview.png`, `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre branco
  (conferido visualmente no preview):
  `i-love-the-sound-of-breaking-glass-mono.wav/.cas`,
  `i-love-the-sound-of-breaking-glass-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em blocos
  (A/S global na porta $80, sem mistura
  texto+blocos celula a celula; placar em letras
  de bloco):
  `i-love-the-sound-of-breaking-glass-sg6.wav/.cas`,
  `i-love-the-sound-of-breaking-glass-sg6-basic.wav/.cas`
  (previews `preview-sg6.png`,
  `preview-title-sg6.png`).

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

- i-love-the-sound-of-breaking-glass.bin BSS_END=$280D
- i-love-the-sound-of-breaking-glass-basic.bin BSS_END=$29EB
- i-love-the-sound-of-breaking-glass-mono.bin BSS_END=$2830
- i-love-the-sound-of-breaking-glass-mono-basic.bin BSS_END=$2A0E
- i-love-the-sound-of-breaking-glass-sg6.bin BSS_END=$27CE
- i-love-the-sound-of-breaking-glass-sg6-basic.bin BSS_END=$29AC

Fonte unica em
`src/i-love-the-sound-of-breaking-glass.c` (C
original, modo de jogo, IRQ propria, teclado
direto da matriz AY com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num emulador
Z80 generico, sem pokes (so leitura de
variaveis): opcoes, ajuda, Q inerte no teclado,
andar na rua, mira de andar, pedra jogada
(teclado e joystick), fachada de 40 vidros,
pontos coerentes, pausa, recomecar e relogio.
Resultado: 34/34 verificacoes em cada uma das
tres versoes (CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no
MAME4droid real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela foi
conferida so no harness proprio.
