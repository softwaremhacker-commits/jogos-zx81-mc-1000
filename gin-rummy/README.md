# Gin Rummy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 122 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca de título

O pedido era **Uno**, mas não se confirmou edição
ZX81: as buscas por Uno no ZX81 só encontram o
jogo de cartas físico, edições de outras máquinas
(Acorn Electron/BBC, 1991; ZX Spectrum) e o ZX-Uno
(placa FPGA) — nada nas listas NVG/WOS, Sinclair
Library, Timex/Sinclair Computers ou zx81stuff.
O `grep -iw uno` no `CATALOGO-ZX81.md` e no
`repo/` não encontrou nada.

Entrou, no lugar, **Gin Rummy**, com edição ZX/TS
confirmada: a revista *Syntax* (vol. 5, maio/1984)
anuncia entre os lançamentos da **Biocal Software**
para ZX/TS as fitas de *Blackjack*, *Gin-Rummy* e
*Solitaire*, a 10 dólares cada. É distinto do
*Rummy* já convertido: o gin é para 2 jogadores,
as combinações ficam na mão e bate-se com sobra
de até 10. Slug `gin-rummy` conferido contra o
`CATALOGO-ZX81.md`, o `repo/` e as pastas já
existentes da sequência 122 (spades, euchre,
canasta): ausente/livre nos três. A pasta
reservada `uno/` foi renomeada para `gin-rummy/`.

Recriação original das regras clássicas do gin
rummy, sem ROM, código ou arte copiados.
Adaptações declaradas: sem a oferta inicial do
vira (quem não carteou compra direto), sem bônus
de caixa/shutout, monte esgotado reembaralha o
descarte (menos o topo) em vez de anular a mão,
encostar só nas pontas originais das sequências e
calculado de forma gulosa sobre as combinações
lidas em ordem, carteador alterna a cada mão,
meta 50/100 e nível/velocidade da CPU nas opções,
e as heurísticas da CPU são desta conversão.
Textos do jogo em pt-BR sem acentos.

## O jogo

Você contra a CPU, **10 cartas** cada e um vira
abrindo o descarte. Na sua vez, **compre** do
monte ou do descarte (cursor entre os dois) e
**descarte** uma carta — não pode ser a que
acabou de pegar do descarte. Combinações são
**trinca/quadra** do mesmo valor ou **sequência**
de 3 ou mais do mesmo naipe (ás baixo); a
**sobra** é o total dos pontos fora das
combinações (ás 1, figuras 10), mostrado no
placar. **Bata** descartando com sobra de até
10; sobra 0 é **gin**. Quem bate marca a
diferença das sobras, com **+25** no gin; o
defensor **encosta** cartas nas combinações de
quem bateu (não no gin) e, se a sobra dele ficar
igual ou menor, marca a diferença **+25**
(undercut). Vence a partida quem chega à meta.
No título: **A** nível da CPU
**FÁCIL/NORMAL/DIFÍCIL** (o fácil bate só com
sobra até 5 e às vezes compra errado; o difícil
espera sobra até 7), **Z** meta **50/100** e
**2** velocidade da CPU **1 a 4**. **H** mostra a
ajuda.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** move o cursor (entre monte
  e descarte ao comprar; na sua mão ao descartar),
  **M** (ou espaço) compra/descarta, **N** bate
  descartando a carta do cursor, **ENTER** pausa
  (ENTER retoma) e **T** volta ao título. Começa
  com **M**. O **Q** não é usado no teclado: é o
  baixo do joystick 1.
- **Joystick 1**: esquerda/direita move o cursor,
  fogo compra/descarta, **cima** bate. Começa com
  fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `gin-rummy.wav/.cas` | `gin-rummy-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `gin-rummy-mono.wav/.cas` | `gin-rummy-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `gin-rummy-sg6.wav/.cas` | `gin-rummy-sg6-basic.wav/.cas` |

Na colorida, mesa azul, cartas amarelas, copas e
ouros vermelhos e paus e espadas verdes; na fiel
mono, cartas, naipes e placar pretos sobre fundo
branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e
cartas, valores, naipes e placar vão em blocos
coloridos, com letras e dígitos em blocos. Na SG6
o A/S é global na porta `$80` (sem mistura de
texto com blocos célula a célula) e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware
real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas
`-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear
a da ROM, matriz de teclado via AY com reg7
reescrito a cada varredura e desenho incremental —
só as pilhas, a mão ou o placar) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3BEB`/`$3DC9`, RG6 `$3C0F`/`$3DED`, SG6
`$3E19`/`$3FF7` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões,
sem pokes, só leitura de variáveis (opções A/Z/2
valendo, ajuda, pausa e volta, 52 cartas sem
repetição entre mãos, monte e descarte conferidas
durante a mão, bot ótimo que joga a mão inteira
com sobras recalculadas em Python e comparadas,
bate com sobra maior que 10 recusado, descartar a
carta que pegou do descarte recusado, pontos da
mão conferidos contra a regra — diferença das
sobras, gin +25, encostar e undercut +25 — e o
mesmo pelo joystick 1, com fogo comprando, Q sem
efeito no cursor e o teclado sem misturar) e gera
os previews PNG: **33/33 verificações em cada uma
das três versões** (CG6, RG6 fiel e SG6), com os 6
previews conferidos visualmente. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/.venvs/life-smoke`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou
em hardware real, e a versão SG6 não teve teste em
hardware (o EMU1000 não a renderiza). Também não
foram conferidos os detalhes do original da
Biocal além da existência da edição ZX/TS; meta,
opções, heurísticas da CPU e as adaptações acima
são declaradas. Na SG6 as letras de bloco são
menos legíveis que nas outras versões.

Preparado por Marcelo Coelho Silva.
