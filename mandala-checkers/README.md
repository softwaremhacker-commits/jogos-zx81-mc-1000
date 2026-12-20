# Mandala Checkers - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado The Ants Go
Marching nao tem edicao ZX81/TS1000
confirmada nas buscas (NVG/WOS, Sinclair
Library, Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e cantiga
infantil (e jogo de mesa moderno).
Substituto: **Mandala Checkers**, listagem
em *70 Games for the Timex/Sinclair 1000
and 1500* (Tim Hartnell, Addison-Wesley,
1983, p. 99), na secao de jogos de
tabuleiro e simulacoes. O slug
`mandala-checkers` estava livre no
catalogo, no repo e na sequencia 150
(conferido antes de fixar e de novo antes
de escrever), e a pasta foi renomeada de
`the-ants-go-marching/` para
`mandala-checkers/`.

As regras foram recriadas da descricao
publica do programa, sem ROM, codigo,
arte ou textos copiados: damas comecando
nos cantos opostos do tabuleiro, sem
salto multiplo, sem reis, qualquer peca
anda em qualquer diagonal e captura
saltando por cima da adversaria para uma
casa vazia. Adaptacoes declaradas:
tabuleiro 8x8, triangulos de canto de 6
ou 10 pecas (voce no canto inferior
esquerdo, o computador no superior
direito), partida contra o computador,
vence quem captura todas as pecas ou
deixa o outro sem jogada; em 120
meios-lances vence quem tiver mais pecas.
Captura vale 100 pontos. Opcoes no
titulo: A nivel do computador (facil,
normal, esperto - o esperto evita
entregar captura), B pecas (6/10),
H ajuda. K pede uma dica de lance.

## Controles

- Teclado: O/P esquerda/direita, A/Z
  cima/baixo, M marca a peca e confirma
  o destino, K dica, T pausa, R recomeca,
  ENTER comeca/volta.
- Joystick 1: direcoes movem o cursor,
  fogo marca/confirma e comeca; fogo com
  baixo segurado pede dica.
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
  `mandala-checkers.wav/.cas`,
  `mandala-checkers-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto sobre
  branco (conferido visualmente no
  preview): `mandala-checkers-mono.wav/.cas`,
  `mandala-checkers-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela toda em
  blocos (A/S global na porta $80, sem
  mistura texto+blocos celula a celula;
  placar em letras de bloco):
  `mandala-checkers-sg6.wav/.cas`,
  `mandala-checkers-sg6-basic.wav/.cas`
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

- mandala-checkers.bin BSS_END=$3147
- mandala-checkers-basic.bin BSS_END=$3325
- mandala-checkers-mono.bin BSS_END=$31ED
- mandala-checkers-mono-basic.bin BSS_END=$33CB
- mandala-checkers-sg6.bin BSS_END=$3142
- mandala-checkers-sg6-basic.bin BSS_END=$3320

Fonte unica em `src/mandala-checkers.c`
(C original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes, ajuda,
Q inerte no teclado, cantos 10x10,
cursor nas 4 direcoes, marcar e
desmarcar, lance reto recusado, dica K
legal e confirmada, CPU respondendo,
pecas coerentes com capturas, lances
seguintes lendo o tabuleiro da memoria,
pausa, recomecar, relogio, joystick
(direcoes, lance com fogo e fogo+baixo
pedindo dica). Resultado: 43/43
verificacoes em cada uma das tres versoes
(CG6, RG6 mono e SG6).

O smoke nao prova: carregamento da fita,
cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho.
A versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6; ela
foi conferida so no harness proprio.
