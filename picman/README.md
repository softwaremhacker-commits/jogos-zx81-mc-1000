# Picman - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Confirmacao da edicao ZX81

Troca declarada: o titulo cogitado
The Old Street Lamp nao tem edicao
ZX81/TS1000 confirmada nas buscas
(NVG/WOS, Sinclair Library,
Timex/Sinclair Computers, zx81stuff
e indice The Type Fantastic); e o
conto de Hans Christian Andersen
(1847), sem jogo ZX81 conhecido. A
pasta reservada foi renomeada de
`the-old-street-lamp/` para
`picman/`, slug conferido livre no
catalogo, no repo e na sequencia 174
antes de fixar o substituto e de
novo antes de escrever.

Substituto: Picman, de Adam Peel,
type-in da secao ZX-81 de Sinclair
Programs, maio de 1983, p. 26.

Mecanica recriada da descricao da
revista, sem ROM, codigo ou arte
copiados: o comilao anda pelo
labirinto comendo pontos (+1) e
asteriscos (+10 e +15 de poder); o
poder cai sem parar e so com poder
acima de zero da para comer os
fantasmas (+20 cada); sem poder, o
fantasma que pega - ou o poder
zerado - custa uma vida.
Adaptacoes declaradas: labirinto
proprio de 16x11, 3 fantasmas que
fogem enquanto ha poder e cacam
quando ele acaba (mudam de cor),
3 vidas, poder inicial 36 caindo 1
a cada 10-14 quadros conforme o
nivel, asteriscos repostos quando
os quatro sao comidos e pontos
repostos a cada 100 comidos (+50),
cota de 4 ou 8 fantasmas comidos
para vencer, com bonus de 100 por
vida restante; niveis A mudam o
ritmo dos fantasmas e a queda do
poder (FACIL, NORMAL, DIFICIL); B
cota 4 ou 8; ESPACO pausa (na pausa,
R recomeca e T volta ao titulo), H
ajuda. Textos pt-BR proprios, sem
acentos.

## Controles

Quem comeca escolhe o controle; nao
misture teclado e joystick na mesma
partida.

- Teclado: O/P esquerda/direita, A
  sobe, Z desce. Q e inerte no
  teclado (e o baixo do joystick 1).
  No titulo, A muda o nivel, B muda
  a cota, H ajuda, ENTER comeca.
- Joystick 1: move nas quatro
  direcoes.

## Versoes e fitas

Tres versoes, cada uma com a fita
principal (modo de jogo, TLOAD) e a
alternativa BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS.

- CG6 colorida: `picman` e
  `picman-basic`.
- RG6 fiel monocromatica, preto sobre
  branco: `picman-mono` e
  `picman-mono-basic`.
- SG6 em blocos (tela toda em blocos,
  placar em blocos; o SG4/SG6 do
  MC-1000 e global pela porta $80, sem
  mistura de texto e blocos celula a
  celula): `picman-sg6` e
  `picman-sg6-basic`.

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

- picman.bin BSS_END=$2F02
- picman-basic.bin BSS_END=$30E0
- picman-mono.bin BSS_END=$2F29
- picman-mono-basic.bin
  BSS_END=$3107
- picman-sg6.bin BSS_END=$2EE4
- picman-sg6-basic.bin
  BSS_END=$30C2

Fonte unica em `src/picman.c` (C
original, modo de jogo, IRQ propria,
teclado direto da matriz AY com reg7
reescrito, desenho incremental sem
flicker).

## Smoke

`tests/smoke_z80.py` roda o binario num
emulador Z80 generico, sem pokes (so
leitura de variaveis): opcoes de nivel
e cota, ajuda, Q inerte no teclado,
movimento nas quatro direcoes comendo
ponto e asterisco, piloto BFS que caca
fantasmas com poder (e busca asterisco
quando o poder baixa) ate completar a
cota de 4 vencendo, derrota com o
poder zerando parado (3 vidas), pausa,
recomecar, cota 8 e joystick (sobe,
baixo com Q, come fantasma).
Resultado: 66/66 na CG6, 67/67 na RG6
mono (checagem extra de preto sobre
branco, conferida tambem no
preview-mono) e 66/66 na SG6.

O smoke nao prova: carregamento da
fita, cores exatas, ritmo e leitura de
teclado/joystick no MAME4droid real -
isso e teste de Marcelo no aparelho. A
versao SG6 nao tem teste em hardware
real e o EMU1000 nao renderiza SG6;
ela foi conferida so no harness
proprio.
