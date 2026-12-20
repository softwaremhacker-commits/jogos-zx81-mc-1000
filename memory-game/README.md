# Memory Game — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 114 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
a lista NVG/WOS de snaps ZX81 registra
**"Memory Game. ZX81"** (`zx81/snaps/memory.p`)
e o INDEX da biblioteca TSLIB no NVG descreve
`MEMORY.P` como **"a memory game, seems too
fast for me"** — jogo de memória, rápido demais
para o autor do INDEX. Editora e ano não
constam dessas descrições. É título distinto de
*Concentration* (`CONCEN.P`, já convertido neste
conjunto): são entradas separadas nas duas
listas. Título e slug `memory-game` conferidos
com `grep -i` contra o `CATALOGO-ZX81.md` e
contra o `repo/` (450 títulos): ausentes dos
dois — "memory" não aparece no catálogo e não
há pasta `memory-game` no `repo/`. Recriação
original a partir da descrição pública, sem
ROM, código ou arte copiados. Adaptações
declaradas: sequência de símbolos que pisca
numa grade 3×3 e deve ser repetida com o
cursor (o "too fast" do INDEX vira a opção de
velocidade rápida), grade, símbolos, valores,
vidas, opções e ritmo são desta conversão.

## O jogo

A máquina pisca uma **sequência de símbolos**
na grade 3×3 (**OBSERVE**) e você a repete na
ordem com o cursor (**REPITA**). Cada acerto
vale **10 pontos**; fechar a sequência rende
bônus de **50 + 10 por nível** e a próxima vem
um símbolo mais longa (até 15). Errar custa uma
vida e a mesma sequência é mostrada de novo.
No título escolhem-se as opções: **A**
dificuldade **FACIL/NORMAL/DIFICIL** (sequência
inicial de 3/4/5 símbolos e tempo de exibição
menor), **Z** vidas **3/5** e **2** velocidade
rápida **SIM/NAO** (a sequência pisca na metade
do tempo).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** esquerda/direita, **A/Z**
  sobe/desce o cursor e **M** (ou espaço)
  escolhe a célula. Começa com **M**, espaço ou
  ENTER; **ENTER** pausa durante a partida (na
  pausa, ENTER volta e **T** sai para o título)
  e **M** segue para o próximo nível. O **Q**
  não é usado no teclado: é o baixo do
  joystick 1.
- **Joystick 1**: direções movem o cursor e o
  **fogo** escolhe a célula; fogo também segue
  para o próximo nível. Começa com fogo ou uma
  direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `memory-game.wav/.cas` | `memory-game-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `memory-game-mono.wav/.cas` | `memory-game-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `memory-game-sg6.wav/.cas` | `memory-game-sg6-basic.wav/.cas` |

Na colorida, fundo azul, cartas amarelas com
símbolos vermelhos, piscada vermelha e acerto
verde; na fiel mono, cartas e símbolos pretos
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`), com a piscada invertida;
na SG6 o fundo é preto, as cartas são pretas
com borda azul e símbolos amarelos em blocos
(a cor na SG6 é por byte, então a carta normal
não tem face colorida), a piscada preenche a
carta de vermelho com o símbolo vazado e o
placar vai em letras de bloco. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos) e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental — só as
células que mudam são redesenhadas) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2B61`/`$2D3F`, RG6 `$2B83`/`$2D61`, SG6
`$2CE8`/`$2EC6` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(só leitura de variáveis: opções A/Z/2 valendo
no jogo, ajuda, fase OBSERVE, cursor O/P/A/Z,
pausa, repetição da sequência célula a célula
lendo `seq_cells`, bônus de 90 no nível 1,
nível 2 com sequência de 4, três erros custando
as vidas até o fim do jogo e o mesmo pelo
joystick 1, com Q=baixo e fogo escolhendo) e
gera os previews PNG: **44/44 verificações em
cada uma das três versões** (CG6, RG6 fiel e
SG6), com os 6 previews conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além das descrições públicas ("Memory Game",
"a memory game, seems too fast for me"); grade
3×3, símbolos, valores, vidas e ritmo aqui são
adaptação declarada.

Preparado por Marcelo Coelho Silva.
