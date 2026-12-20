# Checkers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 117 do conjunto **ZX 81 - MC 1000**.

## Confirmação da edição ZX81

**Checkers** tem edição confirmada para a
linha ZX81: a lista de jogos do
Timex/Sinclair Computers registra
*Checkers*, da **Biocal Software**, para o
**TS1000** (a versão americana do ZX81),
**16K**, com jogo de demonstração e modo
para dois jogadores; a mesma lista traz
outro *Checkers* da Zemog Scientific e o
título dentro da coletânea *6 Programs*
(Blaine Geddes, 16K). É título distinto de
*Draughts*, já convertido neste conjunto:
o slug `checkers` foi conferido no
`CATALOGO-ZX81.md` e no `repo/` e não
constava de nenhum dos dois.

Recriação original das regras americanas
8×8 a partir da descrição pública, sem
ROM, código ou arte copiados.

**Adaptações declaradas:** cursor com
seleção em duas etapas (peça e destino),
CPU em 3 níveis (busca de 1 a 3 lances),
modos contra a CPU, 2 jogadores e
demonstração (como no original da
Biocal), escolha de quem começa, pontos
por captura (10) e por promoção a dama
(5) e empate após 80 lances sem captura.

## O jogo

Damas americanas em tabuleiro 8×8, 12
peças por lado nas casas escuras. O homem
anda e captura **1 casa na diagonal para
a frente**; a **dama** anda e captura 1
casa em qualquer diagonal (sem voar).
A **captura é obrigatória** — havendo
captura, só peça que captura pode ser
selecionada — e a **captura múltipla** é
encadeada com a mesma peça. Chegar à
última fileira promove a dama e encerra
o lance. Quem ficar sem peças ou sem
lance legal perde. No título escolhem-se
as opções: **A** nível da CPU **1/2/3**,
**Z** modo **CPU / 2 JOG / DEMO** e **2**
quem começa **VOCE/CPU**. Na demonstração,
**M** (ou fogo) volta ao título.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** esquerda/direita,
  **A** sobe, **Z** desce o cursor; **M**,
  espaço ou **ENTER** seleciona a peça e
  confirma o destino (confirmar na própria
  casa desseleciona) e **T** pausa (na
  pausa, ENTER volta e **T** sai para o
  título). Começa com M, espaço ou ENTER.
  O **Q** não é usado no teclado: é o baixo
  do joystick 1.
- **Joystick 1**: direções movem o cursor
  (baixo é a linha do **Q**) e **fogo**
  seleciona/confirma. Começa com fogo ou
  uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `checkers.wav/.cas` | `checkers-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `checkers-mono.wav/.cas` | `checkers-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `checkers-sg6.wav/.cas` | `checkers-sg6-basic.wav/.cas` |

Na colorida, casas claras amarelas e
escuras verdes sobre fundo azul, suas
peças vermelhas e as da CPU azuis, com
cursor de dupla moldura; na fiel mono,
desenho preto sobre fundo branco, como no
ZX81 (suas peças pretas, as da CPU brancas
com miolo preto; conferido no
`preview-mono.png`); na SG6 o tabuleiro
vai em blocos sobre fundo preto (células
6×4 alinhadas ao byte, para a cor não
vazar ao vizinho, peça como faixa central
e dama com miolo), com o placar em letras
de bloco. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos) e
o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3B98`/`$3D76`, RG6 `$3C18`/`$3DF6`, SG6
`$3BA3`/`$3D81` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, posição
inicial 12×12 conferida casa a casa, seleção de
casa vazia e jogada ilegal recusadas, Q inerte no
teclado, pausa, jogada legal com resposta da CPU
mantendo a contagem de peças consistente, partida
guiada pelas regras lendo o tabuleiro até a captura
obrigatória — peça sem captura recusada e captura
executada —, modos 2 jogadores e demonstração, e o
mesmo pelo joystick 1, com cursor, Q como baixo e
fogo selecionando) e gera os previews PNG:
**50/50 verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews conferidos
visualmente. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública; o cursor em duas etapas,
os níveis da CPU, os pontos e o empate por 80
lances são adaptações declaradas desta conversão.

Preparado por Marcelo Coelho Silva.
