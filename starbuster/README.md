# Starbuster — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 85 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Death Stranding 2: On the Beach**
(Kojima Productions, PS5 em 2025 e Windows em 2026) — não
há edição ZX81 dele. O substituto é **Starbuster** (Meow
Micros, 1983), confirmado para o **ZX81 16K** na fita
dupla *Stormforce + Starbuster* e ainda não convertido
neste conjunto (slug `starbuster` ausente dos 336 títulos
do repositório e reservado nesta sequência). Recriação
original do gênero público (tiro espacial), sem ROM,
código ou arte copiados.

## O jogo

No **setor de asteroides**, destrua o **cruzador**:
alinhe-se com ele, encare a direção certa e dispare o
**laser** (50 pontos por acerto). Acertado, ele **recua
e fica atordoado** por alguns segundos; zerado o **HP**
dele, o setor seguinte é mais exigente (200 pontos mais
o tempo restante). Ele **persegue** a nave e abalroa se
encostar ou ficar colado por tempo demais; **drones**
nascem nas bordas e também abalroam (30 pontos se o
laser os pegar), e o **cristal de energia** devolve
tempo (20 pontos). Adaptações declaradas: setor, laser
na direção encarada, HP crescente por nível e
habilidade, drones, cristal, tempo por vida, morta a
nave o HP do cruzador permanece, 3 vidas por jogador,
recorde, três níveis de habilidade (tecla **A** no
título gira 1–3) e **dois jogadores** alternando a cada
vida perdida (tecla **2** no título alterna 1/2
jogadores), cada um com seu nível e HP.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** voam (e encaram a direção) e
  **M** dispara o laser.
- **Joystick 1**: o **fogo** começa e dispara;
  **esquerda/direita/sobe/desce** voam (baixo é o **Q**
  da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `starbuster.wav/.cas` | `starbuster-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `starbuster-mono.wav/.cas` | `starbuster-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `starbuster-sg6.wav/.cas` | `starbuster-sg6-basic.wav/.cas` |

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
incremental, cruzador, drones e tempo pelo relógio de
ticks para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3993`/`$3B71`, RG6 `$39B2`/`$3B90`, SG6 `$3A4B`/`$3C29`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, voa nas quatro direções e
dispara, destrói o cruzador alinhando o laser até o nível
2 pelo teclado, fim das 3 vidas sem pokes, e missão
completa pelo joystick, com Q=baixo) e gera os previews
PNG: **22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
