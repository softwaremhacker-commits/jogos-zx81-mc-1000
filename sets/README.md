# Sets — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 120 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca de título

O pedido era **Freecell**, mas não se confirmou
edição ZX81 distinta: a Sinclair Library só lista
*Free Cell* (1998, Free Group, ZX-Spectrum 128K) e
*Freecell* (2008, YRS, ZX-Spectrum 48K); uma menção
de 2008 a um Freecell de 1K de Dr Beep num fórum do
World of Spectrum não diz a plataforma, e o
*Solitaire* já convertido é a paciência Klondike.
O `grep -i freecell` no `CATALOGO-ZX81.md` e no
`repo/` não encontrou nada.

Entrou, no lugar, **Sets**, com edição ZX81
confirmada na página do autor, **Jonathan
Cauldwell**, no itch.io: "fast, frantic card game
for the 16K ZX81", com a descrição da mecânica —
três símbolos no centro em coluna vertical, movidos
para um de 4 conjuntos de 3 colunas com
cima/baixo/esquerda/direita, linhas de 3 símbolos
iguais na horizontal ou diagonal marcando pontos e
ganhando tempo. Slug `sets` conferido contra o
`CATALOGO-ZX81.md` e o `repo/`: ausente dos dois.
A pasta reservada `freecell/` foi renomeada para
`sets/`.

Recriação original a partir da descrição pública,
sem ROM, código ou arte copiados. Adaptações
declaradas: o trio entra na coluna mais baixa do
conjunto escolhido (empate: a primeira), cada
coluna guarda até 6 símbolos, linhas limpam e as
colunas descem (cadeias valem multiplicadas),
conjunto sem coluna com 3 vagas recusa o trio, fim
por tempo esgotado ou por todos os conjuntos
cheios, nível sobe a cada 10 linhas acelerando o
relógio, e símbolos/tempo/velocidade das opções e
os valores são desta conversão. Textos do jogo em
pt-BR sem acentos.

## O jogo

Um **trio de símbolos** aparece no centro. Mande-o
para um dos **4 conjuntos** (cima, baixo, esquerda,
direita), cada um com **3 colunas**. Forme **linhas
de 3 símbolos iguais** na horizontal ou na diagonal
dentro de um conjunto: cada linha vale **100
pontos** (cadeias multiplicam) e devolve **5
segundos**. O relógio drena sem parar — decidir
rápido é durar mais. No título: **A** dificuldade
**FÁCIL/NORMAL/DIFÍCIL** (3/4/5 símbolos), **Z**
tempo inicial **60/90** e **2** velocidade **1 a
4**. **H** mostra a ajuda.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **A** manda o trio para cima, **Z**
  para baixo, **O** para a esquerda, **P** para a
  direita, **ENTER** pausa (ENTER retoma) e **T**
  volta ao título. Começa com **M**. O **Q** não é
  usado no teclado: é o baixo do joystick 1.
- **Joystick 1**: as quatro direções mandam o trio
  para o conjunto daquele lado (baixo é o **Q**).
  Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `sets.wav/.cas` | `sets-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `sets-mono.wav/.cas` | `sets-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `sets-sg6.wav/.cas` | `sets-sg6-basic.wav/.cas` |

Na colorida, fundo azul, conjuntos com moldura
verde e símbolos amarelos/vermelhos; na fiel mono,
conjuntos, símbolos e placar pretos sobre fundo
branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e
conjuntos, trio, barra de tempo e placar vão em
blocos coloridos, com letras e dígitos em blocos.
Na SG6 o A/S é global na porta `$80` (sem mistura
de texto com blocos célula a célula) e o
**EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD`
(fitas gaming) e aperte Play; ou, nas fitas
`-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear
a da ROM, matriz de teclado via AY com reg7
reescrito a cada varredura e desenho incremental —
só o conjunto mexido, o trio novo e o placar) e
confere **BSS < $4000** (limite de 16 KB) nos
seis: CG6 `$2F62`/`$3140`, RG6 `$2F7C`/`$315A`,
SG6 `$3159`/`$3337` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três versões,
sem pokes, só leitura de variáveis (opções A/Z/2
valendo no jogo — fácil com 3 símbolos e tempo 90
—, ajuda, trio mandado aos 4 conjuntos pelo
teclado com consistência de células/alturas/
símbolos conferida a cada passo, bot que replica a
regra em Python e forma linha pontuando, pausa e
volta, conjunto cheio recusando o trio, tempo
esgotado até o fim, e o mesmo pelo joystick 1,
com Q=baixo mandando ao conjunto de baixo e o
teclado sem misturar) e gera os previews PNG:
**35/35 verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews conferidos
visualmente. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores
exatas, ritmo e leitura de teclado/joystick no
aparelho — isso fica para o teste no MAME4droid ou
em hardware real, e a versão SG6 não teve teste em
hardware (o EMU1000 não a renderiza). Também não
foram conferidos os detalhes do original além da
descrição do autor; a coluna de entrada do trio,
os limites, as opções e os valores são adaptação
declarada. Na SG6 as letras de bloco são menos
legíveis que nas outras versões.

Preparado por Marcelo Coelho Silva.
