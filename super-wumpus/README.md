# Super Wumpus — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 106 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Perfect Dark (reboot)**, shooter
da The Initiative/Crystal Dynamics para Windows e Xbox
Series X/S, cancelado em julho de 2025 nas descrições
públicas — não há edição ZX81 dele. O substituto é
**Super Wumpus**, clássico com edição ZX81 confirmada
em descrições públicas: Silversoft, 1981, ZX81 16K,
aventura com visão das salas vizinhas e parâmetros
ajustáveis (comida, flechas e desenho da caverna) antes
de caçar o Wumpus. Título e slug `super-wumpus`
conferidos com `grep -i` contra as pastas do repositório
(418 títulos) e contra o `CATALOGO-ZX81.md`: ausentes
dos dois (só consta Wumpus Adventure, já convertido,
jogo distinto da Carnell). Pasta reservada com `mkdir`
nesta sequência, sem colidir com as demais. Recriação
original a partir da descrição pública da mecânica, sem
ROM, código ou arte copiados.

## O jogo

Caverna de **10×7 salas**: as visitadas ficam marcadas
e as vizinhas aparecem como aberturas, o resto é
escuridão. Perto de perigo vêm os avisos clássicos —
**CHEIRO** (Wumpus na sala ao lado), **BRISA** (poço)
e **MORCEGO**. Poço mata, morcego teleporta para uma
sala segura e cada passo gasta **comida**. Para atirar,
mire e escolha a direção: a flecha voa em linha reta
por até **3 salas**; errar acorda o Wumpus, que se
move. Matar vale 500 + 2 por comida restante + 50 por
flecha restante e abre a caçada seguinte, com um poço
a mais. São 3 vidas; perde-se vida caindo no poço,
topando com o Wumpus, ficando sem comida ou sem
flechas. No título ajustam-se os parâmetros do
original: **A** flechas 3/5/8, **Z** comida 40/80/140
e **2** desenho da caverna NOVATO (2 poços, 1
morcego), ALEATORIO (3 poços, 2 morcegos) ou PRO
(4 poços, 3 morcegos e o Wumpus se move a cada
10 passos).

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **O/P** esquerda/direita, **I** sobe,
  **Q** desce, **M** mira (e a direção seguinte atira;
  M de novo cancela a mira). Começa com **M**, espaço
  ou ENTER.
- **Joystick 1**: direções andam, **fogo** mira e a
  direção seguinte atira; o **Q** da matriz é o baixo
  do joystick 1. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda, **A/Z/2** ajustam
  os parâmetros. **ENTER** pausa durante a partida e
  **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `super-wumpus.wav/.cas` | `super-wumpus-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `super-wumpus-mono.wav/.cas` | `super-wumpus-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `super-wumpus-sg6.wav/.cas` | `super-wumpus-sg6-basic.wav/.cas` |

Na colorida, caverna azul com salas visitadas verdes,
caçador amarelo e Wumpus/morcegos vermelhos; na fiel
mono, entidades pretas sobre fundo branco, como no
ZX81 (conferido no `preview-mono.png`); na SG6 o fundo
é preto e a cena vai em blocos coloridos. Na SG6 o A/S
é global na porta `$80` (sem mistura de texto com
blocos), o painel vai em letras de bloco e o
**EMU1000 não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3131`/`$330F`, RG6
`$3156`/`$3334`, SG6 `$32B2`/`$3490` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(parâmetros A/Z/2 valendo no jogo, ajuda, teclado
O/P/I/Q andando e parede sem gastar comida, mira e
tiro que erra gastando flecha, pausa, bot que replica
o rng/layout determinístico e caça o Wumpus sem tocar
perigos até matar e subir de nível, morcego
teleportando, poço matando, fim de jogo em três
quedas e o mesmo pelo joystick 1, com Q=baixo e fogo
mirando) e gera os previews PNG: **35/35 verificações
em cada uma das três versões** (CG6, RG6 fiel e SG6).
Precisa dos módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
