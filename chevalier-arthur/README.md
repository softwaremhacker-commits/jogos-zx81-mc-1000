# Chevalier Arthur — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 88 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Dune: Awakening**
(Funcom, 2025, PC e consoles) — não há edição ZX81
dele. O substituto é **Chevalier Arthur**
(Loriciels, 1985), aventura confirmada para o
**ZX81** 16K. Slug `chevalier-arthur` ausente dos
348 itens do repositório (347 jogos + README) e da
sequência 88, e reservado nesta sequência.
Recriação original do gênero público, sem ROM,
código ou arte copiados.

## O jogo

Na **clareira da floresta**, entre **árvores** e a
**muralha**, Arthur enfrenta o **dragão**: alinhe-se
com ele, encare a direção certa e arremesse a
**lança** — cada golpe tira 1 do HP dele (50
pontos). Ferido, ele **recua e fica atordoado** por
alguns segundos; zerado o HP, o dragão seguinte é
mais forte (200 pontos mais o tempo restante). Ele
**persegue** Arthur e fere se encostar ou ficar
colado por tempo demais; **lobos** nascem nas
bordas e também mordem (30 pontos se a lança os
pegar), a **maçã dourada** devolve tempo (20
pontos) e, a cada cerca de 20 segundos, a **névoa
de Morgana** empurra Arthur uma célula na direção
do vento, se a célula estiver livre. Adaptações
declaradas: clareira, árvores, muralha, lança na
direção encarada, HP crescente por nível e
habilidade, lobos, maçã, névoa, tempo por vida,
morto Arthur o HP restante do dragão permanece, 3
vidas por jogador, recorde, três níveis de
habilidade (tecla **A** no título gira 1–3) e
**dois jogadores** alternando a cada vida perdida
(tecla **2** no título alterna 1/2 jogadores), cada
um com seu nível e seu dragão.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** arremessa a lança.
- **Joystick 1**: o **fogo** começa e arremessa a lança;
  **esquerda/direita/sobe/desce** andam (baixo é o **Q**
  da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `chevalier-arthur.wav/.cas` | `chevalier-arthur-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `chevalier-arthur-mono.wav/.cas` | `chevalier-arthur-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `chevalier-arthur-sg6.wav/.cas` | `chevalier-arthur-sg6-basic.wav/.cas` |

Na colorida, a floresta é verde, Arthur amarelo, o
dragão vermelho e as árvores azuis; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`). Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco numa linha
só e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, dragão, lobos, névoa e tempo pelo relógio de
ticks para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3C83`/`$3E61`, RG6 `$3CBC`/`$3E9A`, SG6
`$3D46`/`$3F24` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e
arremessa a lança, vence o dragão alinhando a lança até o
nível 2 pelo teclado, névoa de Morgana, fim das 3 vidas sem
pokes, e missão completa pelo joystick, com Q=baixo) e gera
os previews PNG: **23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
