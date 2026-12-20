# Whist — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 121 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca de título

O pedido era **Patience**, mas não se confirmou
edição ZX81 distinta: a Spectrum Computing lista
*Patience* da Haven Hardware para **ZX Spectrum
16K**, com "ZX81 due next month", e a descrição é
o Carlton/Klondike de sete colunas — a mesma
paciência do *Solitaire* já convertido. O
`grep -i patience` no `CATALOGO-ZX81.md` e no
`repo/` não encontrou nada.

Entrou, no lugar, **Whist**, com edição ZX81
confirmada: o índice MIA do **zx81stuff.org.uk**
lista "Bug Byte — Whist" (referência Sinclair
User 1) e o anúncio da **Bug-Byte** na *Sinclair
User* nº 1 (abril/1982) oferece *Whist* a £4,00
entre os títulos para ZX81. Slug `whist` conferido
contra o `CATALOGO-ZX81.md`, o `repo/` e as
pastas já existentes da sequência 121 (bridge,
gomoku, craps): ausente/livre nos três. A pasta
reservada `patience/` foi renomeada para `whist/`.

Recriação original das regras clássicas do whist,
sem ROM, código ou arte copiados. Adaptações
declaradas: sem pontos de honras, jogada ilegal é
recusada (sem penalidade de renúncia), o carteador
gira a cada mão, meta 5/7 e nível/velocidade da
CPU nas opções, e as heurísticas da CPU e os
valores são desta conversão. Textos do jogo em
pt-BR sem acentos.

## O jogo

Whist em **duplas**: você e o parceiro (CPU)
contra esquerda e direita (CPU). Cada um recebe
**13 cartas**; o **trunfo** é o naipe da última
carta do carteador. Quem está à esquerda do
carteador sai; é obrigatório **seguir o naipe da
saída** se tiver. A vaza é do **maior trunfo** ou,
sem trunfo, da maior carta do naipe da saída;
quem faz a vaza sai na seguinte. A dupla com mais
de **6 vazas** marca o excedente; vence a partida
quem chega à **meta**. No título: **A** nível da
CPU **FÁCIL/NORMAL/DIFÍCIL**, **Z** meta **5/7** e
**2** velocidade da CPU **1 a 4**. **H** mostra a
ajuda.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** move o cursor na sua mão,
  **M** (ou espaço) joga a carta, **ENTER** pausa
  (ENTER retoma) e **T** volta ao título. Começa
  com **M**. O **Q** não é usado no teclado: é o
  baixo do joystick 1.
- **Joystick 1**: esquerda/direita move o cursor,
  fogo joga a carta. Começa com fogo ou uma
  direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `whist.wav/.cas` | `whist-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `whist-mono.wav/.cas` | `whist-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `whist-sg6.wav/.cas` | `whist-sg6-basic.wav/.cas` |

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
só a vaza, a mão ou o placar) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$399A`/`$3B78`, RG6 `$39BC`/`$3B9A`, SG6
`$3BB1`/`$3D8F` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões,
sem pokes, só leitura de variáveis (opções A/Z/2
valendo — fácil, meta 5, velocidade 4 —, ajuda,
pausa e volta, 52 cartas sem repetição conferidas
na distribuição, bot que segue o naipe e joga a
mão inteira de 13 vazas com o vencedor de cada
vaza recalculado em Python e comparado, jogada
ilegal fora do naipe recusada sem sair da mão,
pontos iguais às vazas além de 6, CPU com 39
jogadas, e o mesmo pelo joystick 1, com fogo
jogando carta legal, Q sem efeito no cursor e o
teclado sem misturar) e gera os previews PNG:
**30/30 verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews conferidos
visualmente. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou
em hardware real, e a versão SG6 não teve teste em
hardware (o EMU1000 não a renderiza). Também não
foram conferidos os detalhes do original da
Bug-Byte além da existência da edição ZX81; meta,
opções, heurísticas da CPU e valores são adaptação
declarada. Na SG6 as letras de bloco são menos
legíveis que nas outras versões.

Preparado por Marcelo Coelho Silva.
