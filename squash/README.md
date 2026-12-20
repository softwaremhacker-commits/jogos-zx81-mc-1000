# Squash — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 106 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Clockwork Revolution** — RPG
steampunk em primeira pessoa da inXile/Xbox Game
Studios para Xbox Series X|S e PC, previsto para
2027, sem edição ZX81 nas descrições públicas. O
substituto é **Squash**, com edição ZX81 confirmada
nas descrições públicas (Games Pack 1 para ZX81 1K,
anunciado em Popular Computing Weekly de 25/11/1982
com Invaders, Breakout e Squash; versões BASIC e em
código de máquina catalogadas para Timex/Sinclair):
um jogador com a raquete embaixo da quadra fechada,
a bola rebate nas paredes, acertar pontua para o
jogador e errar pontua para o Sinclair, primeiro a
10 vence. Título e slug `squash` conferidos com
`grep -i` contra as pastas do repositório (418
títulos) e contra o catálogo: ausentes. Pasta
reservada nesta sequência, sem colisão com as demais
pastas da sequência 106. Recriação original, sem
ROM, código, arte ou texto copiados; quadra, alvos
da parede frontal, rally de 4 rebatidas valendo
ponto, profundidade da raquete e habilidade 1–10 são
adaptações desta versão.

## O jogo

Rebata a **bola** com a **raquete** na quadra
fechada: ela rebate nas laterais e na parede
frontal, e o ângulo da devolução depende de onde a
bola bate na raquete. Cada rebatida vale **10
pontos**; **4 rebatidas seguidas** valem **1 ponto**
seu, e acertar um dos dois **alvos** da parede
frontal vale **+50 pontos e 1 ponto**. Deixar a bola
passar dá **1 ponto ao Sinclair**. Quem fizer **10
pontos** primeiro vence a partida. Dez **níveis de
habilidade** (tecla **A** sobe e **2** desce no
título): habilidade maior, bola mais rápida e
raquete menor; o rally longo também acelera a bola.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O/P**
  lados, **A/Z** sobe/desce a raquete (profundidade
  na quadra).
- **Joystick 1**: o **fogo** começa; **Y/1** lados,
  **I/Q** sobe/desce (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A**/**2** ajustam
  a habilidade 1–10. **T** volta ao título; no fim da
  partida, **M**/fogo abre uma partida nova.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `squash.wav/.cas` | `squash-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `squash-mono.wav/.cas` | `squash-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `squash-sg6.wav/.cas` | `squash-sg6-basic.wav/.cas` |

Na colorida, quadra verde com linhas e raquete
vermelhas, bola e alvos amarelos sobre fundo azul;
na fiel mono, entidades pretas sobre fundo branco,
como no ZX81 (conferido no `preview-mono.png`); na
SG6 o fundo é preto, com quadra azul em blocos,
linhas e raquete vermelhas, alvos verdes e bola
amarela. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o painel vai em letras
de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas `-basic`,
`LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a
da ROM e matriz de teclado via AY com reg7 reescrito
a cada varredura) e confere **BSS < $4000** (limite
de 16 KB) nos seis: CG6 `$20FA`/`$22D8`, RG6
`$2119`/`$22F7`, SG6 `$2157`/`$2335` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro
em emulador Z80 genérico nas três versões (habilidade
A/2, ajuda, início pelo teclado, Z/A na profundidade
da raquete, rebater seguindo a bola e lendo as
posições da memória — sem pokes —, ponto do rally de
4, errar de propósito até o Sinclair fechar a
partida aos 10, voltar ao título e o mesmo pelo
joystick, com Q=baixo) e gera os previews PNG:
**24/24 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou em
hardware real. Nada foi publicado no GitHub.

Preparado por Marcelo Coelho Silva.
