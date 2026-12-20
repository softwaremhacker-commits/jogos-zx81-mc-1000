# Maze of Death — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 87 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Atomfall** (Rebellion, 2025, PC e
consoles) — não há edição ZX81 dele. O substituto é
**Maze of Death** (Michael Orwin, 1982), confirmado para
o **ZX81** na *Cassette One* (programas de 1K, com versão
grande para 16K) e ainda não convertido neste conjunto
(slug `maze-of-death` ausente dos 344 títulos do
repositório e reservado nesta sequência). Recriação
original do gênero público (labirinto), sem ROM, código
ou arte copiados.

## O jogo

Fuja do **labirinto de pedra**: o **guardião** persegue o
explorador e abalroa se encostar ou ficar colado por
tempo demais. Encara a direção certa e lance a **chama
da tocha** (50 pontos por acerto); acertado, ele **recua
e fica atordoado** por alguns segundos, e zerado o **HP**
dele abre-se o próximo labirinto, mais exigente (200
pontos mais o tempo restante). **Espectros** nascem nas
bordas e também pegam (30 pontos se a chama os pegar), o
**cristal** devolve tempo (20 pontos) e, a cada cerca de
20 segundos, a **maldição** empurra o explorador uma
célula, se a célula estiver livre. Adaptações declaradas:
muros, chama na direção encarada, HP crescente por nível
e habilidade, espectros, cristal, maldição, tempo por
vida, morta a vida o HP do guardião permanece, 3 vidas
por jogador, recorde, três níveis de habilidade (tecla
**A** no título gira 1–3) e **dois jogadores** alternando
a cada vida perdida (tecla **2** no título alterna 1/2
jogadores), cada um com seu nível e HP.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam (e encaram a direção) e
  **M** lança a chama.
- **Joystick 1**: o **fogo** começa e lança a chama;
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
| Colorida | CG6 128×192 (`$80=$98`) | `maze-of-death.wav/.cas` | `maze-of-death-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `maze-of-death-mono.wav/.cas` | `maze-of-death-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `maze-of-death-sg6.wav/.cas` | `maze-of-death-sg6-basic.wav/.cas` |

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
incremental, guardião, espectros, maldição e tempo pelo
relógio de ticks para o ritmo ser o mesmo nas três versões)
e confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3D5A`/`$3F38`, RG6 `$3D73`/`$3F51`, SG6 `$3E1D`/`$3FFB`
(gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, anda nas quatro direções e lança a chama,
derrota o guardião alinhando a chama até o nível 2 pelo
teclado, maldição, fim das 3 vidas sem pokes, e fuga
completa pelo joystick, com Q=baixo) e gera os previews PNG: **23/23 verificações nas três versões**.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
