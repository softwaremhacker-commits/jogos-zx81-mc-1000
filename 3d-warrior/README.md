# 3D Warrior — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 83 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Dragon Age: The Veilguard**
(BioWare, 2024, PlayStation 5, Windows e Xbox Series
X/S) — não há edição ZX81 dele. O substituto é
**3D Warrior** (New Generation Software, 1982), título
confirmado para o **ZX81** pelo Centre for Computing
History e ainda não convertido neste conjunto (slug
`3d-warrior` ausente dos 328 títulos do repositório e
reservado nesta sequência). Recriação original do
gênero público (guerreiro em labirinto pseudo-3D),
sem ROM, código ou arte copiados; as mecânicas exatas
do original são pouco documentadas, logo o que segue
são adaptações declaradas.

## O jogo

Vista em primeira pessoa de um labirinto de pedra, com
espada e escudo em primeiro plano. Ache as **3 gemas**
(50 pontos cada uma, e cada uma devolve energia),
derrote os **orcs** (30 pontos) e o **dragão** que
guarda a saída (100 pontos) e escape pela porta —
ela só abre com as 3 gemas e o dragão morto (100
pontos mais o tempo restante). A **bússola** no
cabeçalho mostra para onde você olha e para onde fica
o próximo objetivo (gema mais perto, depois o dragão,
depois a saída). Inimigo vizinho revida com o tempo
(o dragão bate mais forte); energia zerada ou tempo
esgotado (70/60/50 s conforme a habilidade) custa uma
vida, e as gemas já achadas ficam. A cada nível as
gemas e os orcs mudam de lugar e os inimigos ficam
mais resistentes. Três vidas por jogador, recorde,
três níveis de habilidade (tecla **A** no título gira
1–3) e **dois jogadores** alternando a cada vida
perdida (tecla **2** no título alterna 1/2 jogadores),
cada um com seu nível e suas gemas.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e ataca;
  **O**/**P** viram à esquerda/direita, **A** anda para
  a frente e **Z** volta.
- **Joystick 1**: o **fogo** começa e ataca;
  **esquerda/direita** viram, **cima** anda e **baixo**
  volta (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `3d-warrior.wav/.cas` | `3d-warrior-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `3d-warrior-mono.wav/.cas` | `3d-warrior-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `3d-warrior-sg6.wav/.cas` | `3d-warrior-sg6-basic.wav/.cas` |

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
incremental, bússola por BFS só quando algo muda e tempo
pelo relógio de ticks para o ritmo ser o mesmo nas três
versões) e confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$3ADA`/`$3CB8`, RG6 `$3AFD`/`$3CDB`, SG6
`$3B3C`/`$3D1A` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e jogadores
no título, ajuda, vira/anda/volta, segue a bússola achando
as 3 gemas, matando inimigos e o dragão até escapar pelo
teclado, fim das vidas sem pokes, e escapa pelo joystick,
com Q=baixo) e gera os previews PNG: **19/19 verificações
nas três versões**. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
