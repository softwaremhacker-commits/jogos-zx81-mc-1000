# Regular Polygons - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o cogitado
Little Orphan Annie nao tem
edicao ZX81/TS1000 confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers,
zx81stuff, INDEX TSLIB/NVG); e
cantiga/personagem. Substituto:
**Regular Polygons**, listagem
educacional em *70 Games for the
Timex/Sinclair 1000 and 1500*
(Tim Hartnell, Addison-Wesley,
1983, p. 186). O slug
`regular-polygons` estava livre
no catalogo, no repo e na
sequencia 154 (conferido antes
de fixar e de novo antes de
escrever), e a pasta foi renomeada
de `little-orphan-annie/` para
`regular-polygons/`.

Mecanica recriada do titulo, sem
ROM, codigo, arte ou textos
copiados: o poligono regular alvo
aparece por alguns segundos e
some; o jogador monta outro com o
mesmo numero de lados e tamanho,
de memoria, e confirma. Exato
vale 100 mais bonus de tempo;
perto vale pontos pela
proximidade. Adaptacoes
declaradas: 10 rodadas, vence
com 5 exatos ou mais, espiar com
D custa 25 pontos (so teclado),
niveis A (facil 3-6 lados, normal
3-9, dificil 3-12, com tempo de
vista menor), modos B TEMPO
(relogio por rodada, 3 vidas) e
LIVRE (sem relogio), H ajuda.

## Controles

- Teclado: O/P muda os lados,
  A/Z muda o tamanho, ENTER
  confirma, D espia o alvo,
  T pausa, R recomeca.
- Joystick 1: esquerda/direita
  muda os lados, cima/baixo muda
  o tamanho, fogo confirma e
  comeca.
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
  `regular-polygons.wav/.cas`,
  `regular-polygons-basic.wav/.cas`
  (previews `preview.png`,
  `preview-title.png`).
- Fiel monocromatica RG6/HGR, preto
  sobre branco (conferido
  visualmente no preview):
  `regular-polygons-mono.wav/.cas`,
  `regular-polygons-mono-basic.wav/.cas`
  (previews `preview-mono.png`,
  `preview-title-mono.png`).
- Semigrafica de blocos SG6, tela
  toda em blocos (A/S global na
  porta $80, sem mistura
  texto+blocos celula a celula;
  placar em letras de bloco):
  `regular-polygons-sg6.wav/.cas`,
  `regular-polygons-sg6-basic.wav/.cas`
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

- regular-polygons.bin BSS_END=$27E8
- regular-polygons-basic.bin BSS_END=$29C6
- regular-polygons-mono.bin BSS_END=$280C
- regular-polygons-mono-basic.bin BSS_END=$29EA
- regular-polygons-sg6.bin BSS_END=$2926
- regular-polygons-sg6-basic.bin BSS_END=$2B04

Fonte unica em
`src/regular-polygons.c` (C
original, modo de jogo, IRQ
propria, teclado direto da matriz
AY com reg7 reescrito, desenho
incremental sem flicker; vertices
de tabela propria).

## Smoke

`tests/smoke_z80.py` roda o binario
num emulador Z80 generico, sem
pokes (so leitura de variaveis):
opcoes de nivel e modo, ajuda, Q
inerte no teclado, vista do alvo,
ajuste de lados/tamanho, espiada,
montagem exata lendo `pat[]`,
pontos e score espelhado, nova
rodada, pausa, recomecar, tempo
esgotado custando vida, modo
livre resolvendo e joystick
(ajusta nas quatro direcoes e
confirma com fogo). Resultado:
60/60 na CG6, 61/61 na RG6 mono
(checagem extra de preto sobre
branco) e 60/60 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura
de teclado/joystick no MAME4droid
real - isso e teste de Marcelo no
aparelho. A versao SG6 nao tem
teste em hardware real e o EMU1000
nao renderiza SG6; ela foi
conferida so no harness proprio.
