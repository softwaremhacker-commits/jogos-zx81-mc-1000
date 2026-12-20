# Blackjack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 115 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em descrição pública:
a lista de software ZX81/TS1000 do
Timex/Sinclair Computers registra **"Black
Jack"** (1982), blackjack com cartas gráficas
em blocos, hit/stick, ás valendo 1/11,
blackjack, bônus de cinco cartas e apostas; e
**"Blackjack"** (198x), com apostas, seguro,
dobrar e dividir. Editora não consta dessas
descrições. É título distinto de *Pontoon* e
de *Poker*, já convertidos neste conjunto: são
entradas próprias nas listas ZX81. Título e
slug `blackjack` conferidos com `grep -i`
contra o `CATALOGO-ZX81.md` e contra o `repo/`:
ausentes dos dois. Recriação original a partir
das descrições públicas, sem ROM, código ou
arte copiados. Adaptações declaradas: baralho
de 52 embaralhado, aposta de 10 em 10 (até
200), seguro e dobrar incluídos, dividir
(split) fora, blackjack e cinco cartas pagam
lucro de 2× a aposta, vitória comum lucro de
1×, seguro lucro de 2× o seguro; dificuldade
muda o limite da banca (para com 16/17/18),
opção Z muda as fichas iniciais (200/500) e a
opção 2 acelera a banca. Textos em pt-BR.

## O jogo

Aposte e receba **duas cartas** contra a banca
(uma virada). **PEDE** compra carta, **PARA**
encerra a mão e **DOBRA** dobra a aposta e
compra uma carta só. Ás da banca oferece
**seguro** (metade da aposta). **Blackjack**
(ás + carta de 10) e **cinco cartas** sem
estourar pagam lucro de **2× a aposta**; passar
de 21 estoura e perde. Sem fichas, fim do
jogo. No título escolhem-se as opções: **A**
dificuldade **FACIL/NORMAL/DIFICIL** (a banca
para com 16/17/18), **Z** fichas iniciais
**200/500** e **2** banca rápida **SIM/NAO**.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** ajusta a aposta e move a
  escolha no menu (PEDE/PARA/DOBRA, seguro
  SIM/NAO) e **M** (ou espaço) confirma. Começa
  com **M**, espaço ou ENTER; **ENTER** pausa
  durante a mão (na pausa, ENTER volta e **T**
  sai para o título), **M** segue para a próxima
  mão e **T** volta ao título após a mão. O
  **Q** não é usado no teclado: é o baixo do
  joystick 1.
- **Joystick 1**: esquerda/direita ajustam a
  aposta e o menu e o **fogo** confirma; fogo
  também segue para a próxima mão. Começa com
  fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `blackjack.wav/.cas` | `blackjack-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `blackjack-mono.wav/.cas` | `blackjack-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `blackjack-sg6.wav/.cas` | `blackjack-sg6-basic.wav/.cas` |

Na colorida, fundo azul, cartas amarelas com
naipes vermelhos (copas/ouros) e azuis
(espadas/paus) e verso vermelho; na fiel mono,
cartas e naipes pretos sobre fundo branco,
como no ZX81 (conferido no `preview-mono.png`);
na SG6 o fundo é preto, as cartas são pretas
com borda azul e naipes em blocos (a cor na
SG6 é por byte, então a carta não tem face
colorida) e o placar vai em letras de bloco.
Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos) e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware
real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental — só a
carta e a linha que mudam são redesenhadas) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$30AA`/`$3288`, RG6 `$30C7`/`$32A5`, SG6
`$322C`/`$340A` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(só leitura de variáveis: opções A/Z/2 valendo
no jogo, ajuda, aposta O/P, pausa, mãos
parando/pedindo/dobrando com totais e fichas
conferidos em Python a partir das cartas
lidas, seguro recusado quando oferecido e o
mesmo pelo joystick 1, com direções ajustando
aposta e menu e fogo confirmando) e gera os
previews PNG: **40/40 verificações em cada uma
das três versões** (CG6, RG6 fiel e SG6), com
os 6 previews conferidos visualmente. Precisa
dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além das descrições públicas ("Black Jack",
1982; "Blackjack" com seguro/dobrar/dividir);
valores, limites da banca e ritmo aqui são
adaptação declarada, e o dividir (split) ficou
fora desta conversão.

Preparado por Marcelo Coelho Silva.
