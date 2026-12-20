# Master of the Rings — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 81 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Rise of the Ronin**, jogo de
2024 para PlayStation 5 e Windows — não há edição
ZX81 dele. O substituto é **Master of the Rings**
(Meow Micros, 1983), confirmado para o **ZX81 com
16K** como jogo arcade e ainda não convertido neste
conjunto (slug `master-of-the-rings` ausente dos 320
títulos do repositório e das demais pastas da
sequência 81). As fontes públicas consultadas
confirmam título, editora, ano, plataforma e gênero,
mas não detalham as regras; por isso esta é uma
recriação original a partir do tema do título, sem
ROM, código ou arte copiados, e as regras abaixo são
adaptações declaradas.

## O jogo

Recolha os **seis anéis** do salão (100 pontos cada)
sem ser alcançado pelos guardiões que perseguem o
jogador pelo labirinto. A **espada** derruba um
guardião vizinho (+50) e ele renasce longe. Os anéis
voltam a cada vida; completar o nível rende 200
pontos mais o tempo restante, troca os anéis de
margem e acelera os guardiões. Tempo por vida, 3
vidas por jogador, recorde, três níveis de habilidade
(tecla **A** no título gira 1–3, com mais guardiões
e mais rápidos) e **dois jogadores** alternando a
cada vida perdida (tecla **2** no título alterna
1/2 jogadores).

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa; **O**
  esquerda, **P** direita, **A** sobe, **Z** desce e
  **M** é a espada.
- **Joystick 1**: o **fogo** começa e é a espada;
  **esquerda/direita/sobe/desce** andam (baixo é o
  **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível
  e **2** alterna 1/2 jogadores. **T** volta ao
  título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `master-of-the-rings.wav/.cas` | `master-of-the-rings-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `master-of-the-rings-mono.wav/.cas` | `master-of-the-rings-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `master-of-the-rings-sg6.wav/.cas` | `master-of-the-rings-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o placar vai em letras de bloco
numa linha só, o salão é preto e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real
para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas
`-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a
da ROM, matriz de teclado via AY com reg7 reescrito
a cada varredura, desenho incremental, guardiões e
tempo pelo relógio de ticks para o ritmo ser o mesmo
nas três versões) e confere **BSS < $4000** (limite
de 16 KB) nos seis. `tests/smoke_z80.py <binário>`
roda o mesmo roteiro em emulador Z80 genérico nas
três versões (nível e jogadores no título, ajuda,
move nos dois eixos, recolhe os seis anéis e
completa o nível pelo teclado, fim das 3 vidas
parado sem pokes, e recolhe os anéis e move pelo
joystick, com Q=baixo) e gera os previews PNG.
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou
em hardware real.

Preparado por Marcelo Coelho Silva.
