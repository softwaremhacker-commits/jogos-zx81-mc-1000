# Adventure in Time — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 83 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Indiana Jones and the Great
Circle** (MachineGames/Bethesda, 2024, Xbox Series X|S
e PC, depois PlayStation 5) — não há edição ZX81
dele. O substituto é **Adventure in Time** (Work
Force, 1983), aventura confirmada para o **ZX81 com
16K** (anunciada em partes, quase 60K no total) e
ainda não convertida neste conjunto (slug
`adventure-in-time` ausente dos 328 títulos do
repositório e reservado nesta sequência). Recriação
original do gênero público (viagem no tempo em busca
de relíquias), sem ROM, código ou arte copiados.

## O jogo

Cruze as **eras** pelos **portais**, ache as **3
relíquias** escondidas nas eras e fuja dos **detritos
do tempo** que caem — eles piscam um aviso no topo
antes de despencar. Adaptações declaradas: o **portal
final só abre com as 3 relíquias** (50 pontos cada
uma, 10 por era nova, 100 mais o tempo restante pelo
portal), tempo por vida (75/60/45 s conforme a
habilidade), **vórtice do tempo** empurrando o
viajante a partir do nível 3, portais e relíquias
mudando de lugar a cada nível, detritos mais
frequentes e rápidos nos níveis seguintes, 3 vidas
por jogador, recorde, três níveis de habilidade
(tecla **A** no título gira 1–3) e **dois jogadores**
alternando a cada vida perdida (tecla **2** no título
alterna 1/2 jogadores), cada um com seu nível e suas
relíquias. Detrito na cabeça ou tempo esgotado custa
uma vida; as relíquias já achadas ficam.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O**
  esquerda, **P** direita, **A** sobe pelo portal, **Z**
  desce pelo portal e **M** também sobe.
- **Joystick 1**: o **fogo** começa e sobe;
  **esquerda/direita/sobe/desce** andam e sobem (baixo é
  o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `adventure-in-time.wav/.cas` | `adventure-in-time-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `adventure-in-time-mono.wav/.cas` | `adventure-in-time-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `adventure-in-time-sg6.wav/.cas` | `adventure-in-time-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só
e o **EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, detritos e tempo pelo relógio de ticks para o
ritmo ser o mesmo nas três versões) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6 `$3306`/`$34E4`,
RG6 `$3329`/`$3507`, SG6 `$33DB`/`$35B9` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, move nos dois eixos, cruza os portais
achando as 3 relíquias até o portal final pelo teclado
desviando dos detritos, fim das 3 vidas sem pokes, e
cruza e move pelo joystick, com Q=baixo) e gera os
previews PNG: **21/21 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
