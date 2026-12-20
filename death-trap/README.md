# Death Trap — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 85 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Doom: The Dark Ages** (id Software,
2025, para PC, PS5 e Xbox Series X|S) — não há edição
ZX81 dele. O substituto é **Death Trap** (Fawkes
Computing, na Gamestape 1, 1983), confirmado para o
**ZX81 16K** e ainda não convertido neste conjunto (slug
`death-trap` ausente dos 336 títulos do repositório e
reservado nesta sequência). Recriação original do gênero
público (fugir dos quadrados pretos que o computador
preenche ao lado do jogador), sem ROM, código ou arte
copiados.

## O jogo

Na **arena murada**, mova-se sem pisar nos **quadrados
pretos**: a cada poucos passos — e também com o tempo,
mesmo parado — o computador **preenche um quadrado preto
adjacente** a você, de preferência atrás, e a sua trilha
vira um labirinto. Pisar num preto, ficar **encurralado**
sem explosivo ou deixar o **tempo** acabar custa uma
vida. Colete a **cota de gemas** do nível (50 pontos e
mais tempo por gema, 1 ponto por passo) para abrir a
arena seguinte, mais exigente (200 pontos mais o tempo
restante); o **explosivo** limpa os quadrados pretos
vizinhos (5 pontos por quadrado) e cada gema repõe um.
Adaptações declaradas: arena, gemas e cota por nível,
explosivo, tempo por vida, morto as gemas já coletadas
do nível permanecem e a arena limpa, 3 vidas por
jogador, recorde, três níveis de habilidade (tecla **A**
no título gira 1–3; muda o ritmo de preenchimento e a
cota) e **dois jogadores** alternando a cada vida
perdida (tecla **2** no título alterna 1/2 jogadores),
cada um com seu nível e suas gemas.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** andam e **M** explode.
- **Joystick 1**: o **fogo** começa e explode;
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
| Colorida | CG6 128×192 (`$80=$98`) | `death-trap.wav/.cas` | `death-trap-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `death-trap-mono.wav/.cas` | `death-trap-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `death-trap-sg6.wav/.cas` | `death-trap-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco numa linha só
e o **EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão. Nas versões coloridas os
quadrados "pretos" são verdes (CG6) e vermelhos (SG6),
as cores escuras de cada modo; na RG6 são pretos mesmo.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental, preenchimento e tempo pelo relógio de ticks
para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$31D4`/`$33B2`, RG6 `$31F7`/`$33D5`, SG6 `$3298`/`$3476`
(gaming/BASIC). `tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, anda nas quatro direções e
explode, coleta a cota de gemas desviando dos pretos até o
nível 2 pelo teclado, fim das 3 vidas sem pokes, e coleta
completa pelo joystick, com Q=baixo) e gera os previews
PNG: **22/22 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
