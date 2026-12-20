# Zapman - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Frog Prince nao tem edicao
ZX81/TS1000 distinta confirmada nas
buscas (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto infantil dos irmaos Grimm. A
pasta reservada foi renomeada de
`the-frog-prince/` para `zapman/`,
slug conferido livre no catalogo, no
repo e na sequencia 167 antes de
fixar o substituto e de novo antes
de escrever.

Substituto: Zapman, type-in para
ZX81 em Sinclair Programs no 7, maio
de 1983, p. 19 (sumario da secao
ZX-81 da revista; Sinclair Library
lista Zapman ZX81 16K; autor nao
consta). Nao foi localizada
descricao publica alem de titulo e
pagina.

Mecanica recriada do titulo, sem ROM,
codigo ou arte copiados. Adaptacoes
declaradas: labirinto de tela unica
com pilares; pegue as celulas de
energia (100 pontos, reposicionadas
ao pegar) ate a cota de 10 ou 15
antes do tempo acabar, com bonus do
tempo restante e das vidas; dois
fantasmas perseguem pelo caminho
direto, desviando dos pilares, e
tocar neles custa uma vida (3 vidas,
renasce no centro piscando
invencivel por 3 segundos); o zap
acerta o fantasma a ate 3 casas de
distancia por 150 pontos e gasta
uma carga (comeca com 3, sem carga
nao acerta); a pilha da +1 carga e
50 pontos; niveis A (FACIL 140 s,
NORMAL 120 s, DIFICIL 80 s, com
fantasmas mais rapidos); B cota 10
ou 15; ESPACO pausa (na pausa, R
recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P/A/Z move o Zapman, M
  zap. Q e inerte no teclado (e o
  baixo do joystick 1). No titulo, A
  muda o nivel, B muda a cota, H
  ajuda, ENTER comeca.
- Joystick 1: direcoes movem, fogo
  zap.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `zapman` e
  `zapman-basic`.
- RG6 fiel monocromatica, preto sobre
  branco (conferido no
  preview-mono): `zapman-mono` e
  `zapman-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `zapman-sg6` e
  `zapman-sg6-basic`.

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

- zapman.bin BSS_END=$2ECE
- zapman-basic.bin BSS_END=$30AC
- zapman-mono.bin BSS_END=$2EF3
- zapman-mono-basic.bin BSS_END=$30D1
- zapman-sg6.bin BSS_END=$2E48
- zapman-sg6-basic.bin BSS_END=$3026

Fonte unica em `src/zapman.c` (C
original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker, sem soma de comparacoes
booleanas).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
piloto BFS que coleta as celulas
desviando dos fantasmas (com zap
quando um chega perto), parede
bloqueando, zap acionado, cota
completa vencendo, derrota esperando
os fantasmas pegarem as 3 vidas,
pausa, recomecar, cota 15 e joystick
(sobe, baixo e coleta celula).
Resultado: 66/66 na CG6, 67/67 na RG6
mono (checagem extra de preto sobre
branco) e 66/66 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
