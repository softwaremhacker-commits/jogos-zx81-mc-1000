# Cave Crusade — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 84 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Kingdom Come: Deliverance II**
(Warhorse Studios/Deep Silver, 2025, PS5/Windows/Xbox
Series) — não há edição ZX81 dele. O substituto é
**Cave Crusade** (AWA Software), confirmado para o
**ZX81 16K** e ainda não convertido neste conjunto
(slug `cave-crusade` ausente do repositório e reservado
nesta sequência). Recriação original do gênero público
(cavaleiro em caverna medieval), sem ROM, código ou arte
copiados.

## O jogo

O cavaleiro entra na caverna e recolhe a **cota de
relíquias** (30 pontos cada uma, cota crescente por
nível e habilidade); cumprida a cota, a **porta de saída
abre** e ele volta a ela (100 pontos mais o tempo
restante) para a caverna seguinte, mais exigente.
Adaptações declaradas: **guardas** patrulhando a caverna
(a espada os **atordoa** por alguns segundos), tempo por
caverna, guarda ou tempo esgotado custa uma vida e as
relíquias voltam aos lugares, 3 vidas por jogador,
recorde, três níveis de habilidade (tecla **A** no título
gira 1–3) e **dois jogadores** alternando a cada vida
perdida (tecla **2** no título alterna 1/2 jogadores),
cada um com seu nível e pontos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam e **M** é a espada que
  atordoa os guardas.
- **Joystick 1**: o **fogo** começa e atordoa;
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
| Colorida | CG6 128×192 (`$80=$98`) | `cave-crusade.wav/.cas` | `cave-crusade-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `cave-crusade-mono.wav/.cas` | `cave-crusade-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `cave-crusade-sg6.wav/.cas` | `cave-crusade-sg6-basic.wav/.cas` |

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
incremental, guardas e tempo pelo relógio de ticks para o
ritmo ser o mesmo nas três versões) e confere **BSS <
$4000** (limite de 16 KB) nos seis: CG6 `$2ABC`/`$2C9A`,
RG6 `$2AE5`/`$2CC3`, SG6 `$2BA7`/`$2D85` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, anda nas quatro direções, espada
atordoa, recolhe a cota de relíquias e sai pela porta pelo
teclado, fim das 3 vidas sem pokes, e caverna completa
pelo joystick, com Q=baixo) e gera os previews PNG:
**22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
