# Krypton Ordeal — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 87 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Monster Train 2** (Shiny Shoe /
Big Fan Games, 2025, PC, PS5, Xbox Series X|S e
Switch) — não há edição ZX81 dele. O substituto é
**Krypton Ordeal** (Novus Software), confirmado para
o **ZX81 16K** na fita dupla com *Hole in One Golf*
(3º lugar na parada ZX81 de 1984) e ainda não
convertido neste conjunto (slug `krypton-ordeal`
ausente dos 344 títulos do repositório e reservado
nesta sequência). Recriação original do gênero
público (ação em grade), sem ROM, código ou arte
copiados.

## O jogo

Na **câmara de criptônio**, entre paredes de
**cristal**, quebre o **guardião cristalino**:
alinhe-se com ele, encare a direção certa e dispare
o **feixe** (50 pontos por acerto). Acertado, ele
**recua e fica atordoado** por alguns segundos;
zerado o **HP** dele, a câmara seguinte é mais
exigente (200 pontos mais o tempo restante). Ele
**persegue** o astronauta e abalroa se encostar ou
ficar colado por tempo demais; **drones sentinelas**
nascem nas bordas e também abalroam (30 pontos se o
feixe os pegar), o **cristal de energia** devolve
tempo (20 pontos) e, a cada cerca de 20 segundos, um
**campo gravitacional** empurra o astronauta uma
célula, se a célula estiver livre. Adaptações
declaradas: câmara, paredes de cristal, feixe na
direção encarada, HP crescente por nível e
habilidade, drones, cristal, campo gravitacional,
tempo por vida, morto o astronauta o HP do guardião
permanece, 3 vidas por jogador, recorde, três níveis
de habilidade (tecla **A** no título gira 1–3) e
**dois jogadores** alternando a cada vida perdida
(tecla **2** no título alterna 1/2 jogadores), cada
um com seu nível e HP.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** dispara o feixe.
- **Joystick 1**: o **fogo** começa e dispara;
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
| Colorida | CG6 128×192 (`$80=$98`) | `krypton-ordeal.wav/.cas` | `krypton-ordeal-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `krypton-ordeal-mono.wav/.cas` | `krypton-ordeal-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `krypton-ordeal-sg6.wav/.cas` | `krypton-ordeal-sg6-basic.wav/.cas` |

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
incremental, guardião, drones, campo gravitacional e tempo
pelo relógio de ticks para o ritmo ser o mesmo nas três
versões) e confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$3C93`/`$3E71`, RG6 `$3CB6`/`$3E94`, SG6
`$3D4B`/`$3F29` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, anda nas quatro direções e dispara,
quebra o guardião alinhando o feixe até o nível 2 pelo
teclado, campo gravitacional, fim das 3 vidas sem pokes,
e missão completa pelo joystick, com Q=baixo) e gera os
previews PNG: **23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
