# Broodslayer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 85 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Clair Obscur: Expedition 33**
(Sandfall Interactive, 2025, para PS5, Xbox Series X/S e
PC) — não há edição ZX81 dele. O substituto é
**Broodslayer** (John Sherry, 1983), confirmado para o
**ZX81 16K** e ainda não convertido neste conjunto (slug
`broodslayer` ausente dos 336 títulos do repositório e
reservado nesta sequência). Recriação original do gênero
público (expedição pelo Outland infestado, com o
Broodshield, até matar a Broodmother no ninho), sem ROM,
código ou arte copiados.

## O jogo

Atravesse o **Outland** em faixas de terreno — **floresta,
rio, pântano e planície**, com árvores e túneis como
obstáculos — e mate a **Broodmother** no ninho: alinhe-se
com ela, encare a direção certa e golpeie com a **espada**
(50 pontos por acerto). Acertada, ela **recua e fica
atordoada** por alguns segundos; zerado o **HP** dela, a
expedição seguinte é mais exigente (200 pontos mais o
tempo restante). Ela **persegue** o caçador e ataca com
**veneno** se encostar ou ficar colada por tempo demais;
**Broodlings** nascem nas bordas e também picam (30 pontos
se a espada os pegar). O **Broodshield** (20 pontos)
guarda até **3 cargas** e **salva de um ataque venenoso**
por carga, devolvendo o caçador à entrada do Outland com
a Mãe atordoada — mas não salva do tempo esgotado.
Adaptações declaradas: zonas de terreno, espada na direção
encarada, HP crescente por nível e habilidade, Broodlings,
escudo em cargas, tempo por vida, morto o HP da Mãe
permanece, 3 vidas por jogador, recorde, três níveis de
habilidade (tecla **A** no título gira 1–3) e **dois
jogadores** alternando a cada vida perdida (tecla **2** no
título alterna 1/2 jogadores), cada um com seu nível, HP
da Mãe e cargas de escudo.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** golpeia com a espada.
- **Joystick 1**: o **fogo** começa e golpeia;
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
| Colorida | CG6 128×192 (`$80=$98`) | `broodslayer.wav/.cas` | `broodslayer-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `broodslayer-mono.wav/.cas` | `broodslayer-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `broodslayer-sg6.wav/.cas` | `broodslayer-sg6-basic.wav/.cas` |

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
incremental, Broodmother, Broodlings e tempo pelo relógio
de ticks para o ritmo ser o mesmo nas três versões) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3BC8`/`$3DA6`, RG6 `$3BF5`/`$3DD3`, SG6 `$3C87`/`$3E65`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e
golpeia, mata a Broodmother alinhando a espada até o nível
2 pelo teclado, fim das 3 vidas sem pokes, e expedição
completa pelo joystick, com Q=baixo) e gera os previews
PNG: **22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
