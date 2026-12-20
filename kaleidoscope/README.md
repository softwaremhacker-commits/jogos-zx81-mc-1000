# Kaleidoscope — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 114 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada: **Kaleidoscope**,
**J.K. Greye Software Ltd**, **1981**, ZX81 **1K**,
na coletânea *10 Games* / *Gamestape 1* (com
Klingons, Crash Landing, Simon, Artist, UFO, Code,
Asteroids, Bomber e Guillotine). A descrição
pública diz que é um programa baseado no
brinquedo caleidoscópio: pontos se movem pela
tela formando desenhos simétricos, **sem
interação do jogador** — não era um jogo. Não
confundir com os *Kaleidoscope* do ZX Spectrum
nem com o de 2014 (Paul Farrow, ZX81 16K).
Título e slug `kaleidoscope` conferidos com
`grep -i` contra o `CATALOGO-ZX81.md` e contra
o `repo/` (450 títulos): ausentes dos dois.
Recriação original a partir da descrição
pública, sem ROM, código ou arte copiados.

**Adaptação declarada:** o caleidoscópio
interativo vira **jogo de padrão/memória**. Um
padrão de células num quadrante, espelhado nos
quatro quadrantes como no brinquedo, é mostrado
por alguns segundos e depois some; o jogador
move o cursor (também espelhado) e marca as
células lembradas. Grade, valores, vidas,
opções, tempo e ritmo são desta conversão.

## O jogo

Memorize o padrão simétrico (**MEMORIZE!**) e,
quando ele sumir (**REPRODUZA!**), marque as
células certas: cada acerto vale **50 pontos**,
errar custa **uma vida** e o tempo esgotado
também custa uma vida e mostra o padrão de
novo. Fechar o padrão rende bônus de
**100 + 20 por nível + tempo restante**, e o
nível seguinte tem uma célula a mais (até 12).
No título escolhem-se as opções: **A**
dificuldade **FACIL/NORMAL/DIFICIL** (4/6/8
células no nível 1 e tempo de exibição maior ou
menor), **Z** vidas **3/5** e **2** rápido
**SIM/NAO** (cursor mais ágil, exibição pela
metade).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **O/P** esquerda/direita, **A/Z**
  sobe/desce e **M** marca a célula. Começa com
  **M**, espaço ou ENTER; **ENTER** pausa durante
  a partida (na pausa, ENTER volta e **T** sai
  para o título) e **M** segue para o próximo
  nível. O **Q** não é usado no teclado: é o
  baixo do joystick 1.
- **Joystick 1**: direções movem o cursor e o
  **fogo** marca; fogo também segue para o
  próximo nível. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `kaleidoscope.wav/.cas` | `kaleidoscope-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `kaleidoscope-mono.wav/.cas` | `kaleidoscope-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `kaleidoscope-sg6.wav/.cas` | `kaleidoscope-sg6-basic.wav/.cas` |

Na colorida, fundo azul, padrão amarelo, acerto
verde e erro vermelho; na fiel mono, desenho
preto sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o
fundo é preto e o padrão vai em blocos
coloridos, com o placar em letras de bloco. Na
SG6 o A/S é global na porta `$80` (sem mistura
de texto com blocos) e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware
real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2995`/`$2B73`, RG6 `$29B2`/`$2B90`, SG6
`$2CEE`/`$2ECC` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, padrão
mostrado e escondido, teclado O/P/A/Z movendo o
cursor, pausa, marcação de todas as células do
padrão com bônus, nível 2 com padrão maior,
erros até o fim do jogo e o mesmo pelo
joystick 1, com Q=baixo e fogo marcando) e gera
os previews PNG: **40/40 verificações em cada
uma das três versões** (CG6, RG6 fiel e SG6),
com os 6 previews conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública (pontos simétricos, sem
interação); o jogo de padrão/memória aqui é
adaptação declarada.

Preparado por Marcelo Coelho Silva.
