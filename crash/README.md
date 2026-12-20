# Crash — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 108 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Clive Barker's Hellraiser:
Revival**, jogo de horror de 2026 para PS5, Xbox
Series X/S, Nintendo Switch 2 e PC — nas descrições
públicas não há edição ZX81 dele. O substituto é
**Crash**, com edição ZX81 confirmada (Michael
Orwin, **Cassette Two**, ZX81 16K, dez jogos em
BASIC de P. Canter e C. Panayi, com Laser Bases e
Rectangles do próprio Orwin e Roulette de
P. Rushton). Na descrição pública da época, em
Crash você usa as teclas de cursor para dirigir a
sua **minhoca xadrez** e encurralar a **minhoca
preta**, controlada pelo ZX81, para que ela não
possa se mover sem bater em você ou nela mesma —
e ela tenta fazer o mesmo com você. Título "Crash"
e slug `crash` ausentes do repositório (426 títulos)
e do catálogo (conferido com `grep -i` no título e
no slug) e reservado nesta sequência, sem colisão
com `alien-rain`, `impact` e `virus`, os outros
títulos dela até aqui. Recriação original a partir
da descrição pública, sem ROM, código, arte ou
texto copiados.

## O jogo

As duas minhocas andam **sem parar** pela arena,
deixando **rastro sólido**. Dirija a **xadrez** para
**encurralar a preta**: quem bate na **parede**, num
**rastro** (o seu ou o dela) ou **de frente** com a
outra perde a rodada; empate não pontua. Primeiro a
**5 rodadas** vence a partida. Pontos: **2 por
passo**, **100 por rodada** vencida e **250 pela
partida**. No título, **A** gira a **velocidade de
1 a 3** e **2** alterna **normal/treino** (treino:
primeiro a 3 e a minhoca preta anda metade dos
passos).

Adaptações declaradas: placar de rodadas e meta,
pontos por passo e por rodada, velocidade, modo
treino, recorde e **R** desistindo da rodada. A
minhoca preta escolhe o rumo pelo espaço livre
alcançável, com erro ocasional, para dar chance.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** começa; **O/P** dirige para os
  lados; **I** sobe; **Q** desce; **R** desiste da
  rodada.
- **Joystick 1**: o **fogo** começa;
  **esquerda/direita** dirige para os lados; **cima**
  sobe; **baixo** (o **Q** da matriz) desce.
- No título, **H** mostra a ajuda, **A** gira a
  velocidade e **2** alterna normal/treino. **T**
  volta ao título durante a partida. Não dá para
  inverter o rumo de uma vez.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `crash.wav/.cas` | `crash-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `crash-mono.wav/.cas` | `crash-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `crash-sg6.wav/.cas` | `crash-sg6-basic.wav/.cas` |

Na colorida, arena azul com parede amarela, minhoca
xadrez verde/amarela e a do ZX81 vermelha; na fiel
mono, entidades pretas sobre fundo branco, como no
ZX81, com a xadrez alternando preto e branco
(conferido no `preview-mono.png`); na SG6 o fundo é
preto, a parede azul, a sua minhoca amarela (o
xadrez não cabe na cor por bloco da SG6) e a outra
vermelha. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o painel vai em letras
de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas
`-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a
da ROM, matriz de teclado via AY com reg7 reescrito
a cada varredura e desenho incremental — só as
cabeças novas de cada passo) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6
`$2F89`/`$3167`, RG6 `$2FAA`/`$3188`, SG6
`$30B2`/`$3290` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro
em emulador Z80 genérico nas três versões, sem pokes
(velocidade e normal/treino no título, ajuda,
direção nos quatro sentidos no teclado, bot que lê
a arena da memória, sobrevive e encurrala a minhoca
preta vencendo uma rodada, bater perdendo rodada,
desistência com R, e direção pelo joystick, com
Q=baixo descendo, desistências levando ao fim de
jogo) e gera os previews PNG: **36/36 verificações
nas três versões**. Precisa dos módulos Python `z80`
e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou
em hardware real.

Preparado por Marcelo Coelho Silva.
