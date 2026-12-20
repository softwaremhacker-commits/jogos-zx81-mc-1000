# Zac-Man — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 73 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Slay the Spire**, mas as descrições
públicas **não confirmam edição ZX81**: é um deckbuilder
roguelike de 2019 (Mega Crit), lançado para Windows e depois
para consoles e celular. O substituto é **Zac-Man**, da
Macronics (1981), confirmado para o ZX81 e ainda não
convertido neste conjunto: clone de Pac-Man em que você guia
o Zac-Man pelo labirinto comendo todos os pontos para
completar o labirinto, com os fantasmas atrás. Recriação
original gráfica a partir dessas regras públicas (pílulas,
susto, cadeia de fantasmas, cereja e vidas no molde clássico
do gênero), sem ROM, código ou arte copiados.

## O jogo

Labirinto de 16×10 cheio de pontos (10 pontos cada). Coma
**todos** para limpar o labirinto (+500 de bônus) e passar de
nível. As **4 pílulas** dos cantos valem 50 e deixam os
**4 fantasmas** assustados por alguns segundos — aí você pode
comê-los, em cadeia de 200/400/800/1600. Encostar num
fantasma normal custa **1 das 3 vidas**. Depois de 25 pontos
comidos aparece uma **cereja** bônus (+300) no meio do
labirinto. Nos níveis seguintes os fantasmas ficam mais
rápidos e o susto dura menos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **A/L** ou
  **O/P** andam para os lados, **K** sobe e **S** desce. O
  Zac-Man continua na direção até você virar ou bater na
  parede; a virada pode ser pedida um pouco antes da esquina.
- **Joystick 1**: o **fogo** começa; as direções andam
  (**baixo é o Q** da matriz).
- No título, **A** gira o nível inicial (1–3) e **H** mostra a
  ajuda. **T** volta ao título durante o jogo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `zac-man.wav/.cas` | `zac-man-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `zac-man-mono.wav/.cas` | `zac-man-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `zac-man-sg6.wav/.cas` | `zac-man-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto com
blocos), o placar vai em letras de bloco e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas gaming)
e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play e depois
`RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (teclado e joystick,
sem pokes: come pontos, pega uma pílula e deixa os fantasmas
assustados) e gera os previews PNG. Precisa dos módulos
Python `z80` e `pillow` (venv próprio em
`~/workspace/zacman-smoke-venv`). O smoke não prova carga de
fita, cores exatas nem ritmo no aparelho — isso fica para o
teste no MAME4droid.

Preparado por Marcelo Coelho Silva.
