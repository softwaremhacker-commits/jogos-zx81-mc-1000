# Scorpirus — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 84 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Monster Hunter Wilds** (Capcom,
2025, para PS5, Xbox Series X/S e PC) — não há edição
ZX81 dele. O substituto é **Scorpirus** (ERE
Informatique, 1984), confirmado para o **ZX81 16K** e
ainda não convertido neste conjunto (slug `scorpirus`
ausente dos 332 títulos do repositório e reservado nesta
sequência). Recriação original do gênero público (caça ao
escorpião gigante no deserto), sem ROM, código ou arte
copiados.

## O jogo

Na **arena de areia** cercada de pedras, cace o
**Scorpirus**: alinhe-se com ele, encare a direção certa
e arremesse a **lança** (50 pontos por acerto). Acertado,
ele **recua e fica atordoado** por alguns segundos;
zerado o **HP** dele, a caçada seguinte é mais exigente
(200 pontos mais o tempo restante). Ele **persegue** o
caçador e pica com o **ferrão** se encostar ou ficar
colado por tempo demais; **filhotes** nascem nas bordas
e também picam (30 pontos se a lança os pegar), e a
**água** devolve tempo (20 pontos). Adaptações
declaradas: arena, lança na direção encarada, HP
crescente por nível e habilidade, filhotes, água, tempo
por vida, morto o HP do Scorpirus permanece, 3 vidas por
jogador, recorde, três níveis de habilidade (tecla **A**
no título gira 1–3) e **dois jogadores** alternando a
cada vida perdida (tecla **2** no título alterna 1/2
jogadores), cada um com seu nível e HP.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** arremessa a lança.
- **Joystick 1**: o **fogo** começa e arremessa;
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
| Colorida | CG6 128×192 (`$80=$98`) | `scorpirus.wav/.cas` | `scorpirus-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `scorpirus-mono.wav/.cas` | `scorpirus-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `scorpirus-sg6.wav/.cas` | `scorpirus-sg6-basic.wav/.cas` |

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
incremental, Scorpirus, filhotes e tempo pelo relógio de
ticks para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$39C5`/`$3BA3`, RG6 `$39F4`/`$3BD2`, SG6 `$3A82`/`$3C60`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e
arremessa, caça o Scorpirus alinhando a lança até o nível
2 pelo teclado, fim das 3 vidas sem pokes, e caçada
completa pelo joystick, com Q=baixo) e gera os previews
PNG: **22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
