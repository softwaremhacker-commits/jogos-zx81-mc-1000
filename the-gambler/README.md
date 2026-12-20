# The Gambler — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 101 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Slay the Spire 2**, roguelike
deckbuilder da Mega Crit em acesso antecipado no Steam
para Windows, macOS e Linux (2026 nas descrições
públicas) — não há edição ZX81 dele. O substituto é
**The Gambler**, jogo de cassino para ZX81/TS1000 da
Timex Computer Corporation (1982, listagem pública de
jogos do ZX81; descrição pública da Timex: blackjack
com double-down e bônus de seis cartas, mais
caça-níquel animado com jackpot). Título e slug
`the-gambler` conferidos com `grep -i` contra todas as
pastas do repositório e contra o `CATALOGO-ZX81.md`:
ausentes dos dois (só o falso positivo `broodslayer`).
Pasta reservada com `mkdir` nesta sequência, sem
colidir com as demais pastas. Recriação original a
partir de descrições públicas, sem ROM, código ou arte
copiados.

## O jogo

Você entra no cassino com **banca de 500** e **24
rodadas** para bater a meta do nível (1.500 / 2.000 /
3.000, tecla **A** no título); quebrar a banca encerra
na hora. A cada rodada escolha o jogo e a aposta
(**10/25/50/100**):

- **Blackjack**: pedir, parar ou **dobrar** na primeira
  decisão (uma carta e para). Blackjack paga **3:2**,
  a banca para no 17, e **seis cartas sem estourar**
  pagam bônus de 3× a aposta.
- **Caça-níquel**: três rolos animados de uma linha;
  qualquer par devolve 2×, trincas pagam de 3× (limão)
  a **100× no jackpot 777**, passando por cereja,
  trevo, sol, sino e BAR.

Adaptações declaradas: banca/meta/rodadas e tabela de
prêmios são desta conversão (o caça-níquel original é
descrito com mais combinações de linha), baralho
infinito sorteado a cada carta, nível da meta na tecla
**A** e **dois jogadores** na tecla **2**, alternando a
partida inteira.

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **A/Z** movem o cursor (jogo e ação do
  blackjack), **O/P** mudam a aposta, **M** (ou
  espaço/ENTER) confirma.
- **Joystick 1**: direções movem o cursor e a aposta —
  **baixo** (o **Q** da matriz) desce o cursor — e o
  **fogo** confirma.
- No título, **H** mostra a ajuda, **A** gira o nível
  e **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `the-gambler.wav/.cas` | `the-gambler-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `the-gambler-mono.wav/.cas` | `the-gambler-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `the-gambler-sg6.wav/.cas` | `the-gambler-sg6-basic.wav/.cas` |

Na colorida, mesa verde com cartas amarelas e naipes
vermelhos/azuis; na fiel mono, entidades pretas sobre
fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto e a cena
vai em blocos coloridos. Na SG6 o A/S é global na
porta `$80` (sem mistura de texto com blocos), o
painel vai em letras de bloco e o **EMU1000 não
renderiza SG6** — use o MAME4droid ou hardware real
para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$36A0`/`$387E`, RG6
`$3729`/`$3907`, SG6 `$3944`/`$3B22` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, aposta e cursor, bot sem
pokes jogando a partida inteira de 24 rodadas —
blackjack com dobra e caça-níquel — pelo teclado e
pelo joystick, com Q=baixo descendo o cursor) e gera
os previews PNG: **23/23 verificações na CG6 e na SG6
e 24/24 na RG6** (a extra confere o preto sobre
branco), com partida completa do bot nos dois
controles nas três versões. Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
