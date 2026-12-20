# Caterpillar - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Red Shoes nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Andersen. A pasta reservada
foi renomeada de `the-red-shoes/`
para `caterpillar/`, slug conferido
livre no catalogo, no repo e na
sequencia 171 antes de fixar o
substituto e de novo antes de
escrever.

Substituto: Caterpillar, arcade da
Beacon Electronics para o TS1000,
registrado no acervo Timex/Sinclair
Computers (lista de jogos, TS 1000),
e tambem type-in ZX81 em Sinclair
Programs, fevereiro de 1984, p. 63
(sumario da edicao no archive.org).

Mecanica recriada do titulo e do
genero (lagarta no campo de
cogumelos), sem ROM, codigo ou arte
copiados. Adaptacoes declaradas: o
canhao fica na zona de baixo da
grade 16x11 (fileiras 8-9) e atira
para cima, um tiro por vez; a
lagarta tem 8 segmentos que andam
pelo jardim e, ao bater em
cogumelo, tronco ou outro segmento,
viram e descem uma fileira (na zona
do jogador sobem e descem entre as
fileiras 8 e 9); segmento atingido
vira cogumelo novo e vale +50
(cabeca +100); cogumelo aguenta 2
tiros (+1 no primeiro, +5 ao
sumir); o campo comeca com 16
cogumelos sorteados; contato com a
lagarta custa uma vida (3 vidas) e
ela recomeca no topo, sem perder os
segmentos ja contados para a cota;
cota de 16 ou 24 segmentos (2 ou 3
ondas), com bonus de 100 por vida
restante; niveis A mudam o ritmo da
lagarta (FACIL, NORMAL, DIFICIL) e
cada onda nova acelera um pouco; B
cota 16 ou 24; ESPACO pausa (na
pausa, R recomeca e T volta ao
titulo), H ajuda. Textos pt-BR
proprios, sem acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move, M atira.
  Q e inerte no teclado (e o baixo do
  joystick 1). No titulo, A muda o
  nivel, B muda a cota, H ajuda,
  ENTER comeca.
- Joystick 1: direcoes movem, fogo
  atira.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `caterpillar` e
  `caterpillar-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `caterpillar-mono` e
  `caterpillar-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `caterpillar-sg6` e
  `caterpillar-sg6-basic`.

Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png`
e os de titulo `preview-title.png`,
`preview-title-mono.png`,
`preview-title-sg6.png`.

No MAME4droid, monte a fita WAV
principal (Gerenciador de Arquivos >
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

- caterpillar.bin BSS_END=$2F80
- caterpillar-basic.bin BSS_END=$315E
- caterpillar-mono.bin BSS_END=$2F9B
- caterpillar-mono-basic.bin
  BSS_END=$3179
- caterpillar-sg6.bin BSS_END=$2E87
- caterpillar-sg6-basic.bin
  BSS_END=$3065

Fonte unica em `src/caterpillar.c`
(C original, modo de jogo, IRQ
propria, teclado direto da matriz AY
com reg7 reescrito, desenho
incremental sem flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto que se alinha sob o segmento
mais baixo e atira ate completar a
cota de 16 vencendo, parede
bloqueando, tiro, derrota por contato
com a lagarta (3 vidas), pausa,
recomecar, cota 24 e joystick (baixo
no chao, sobe e atinge segmento).
Resultado: 65/65 na CG6, 66/66 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 65/65 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
