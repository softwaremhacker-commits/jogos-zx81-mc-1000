# Breakout 3 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 107 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Contraband (Avalanche)**, jogo
de contrabando cooperativo da Avalanche Studios com a
Xbox Game Studios, anunciado em 2021 para Xbox
Series X/S e Windows e com o desenvolvimento ativo
encerrado nas descrições públicas — não há edição
ZX81 dele. (O **Avalanche** do ZX81, da Revival
Studios, é outro jogo e já foi convertido neste
conjunto.) O substituto é **Breakout 3**, clássico
com edição ZX81 confirmada em descrições públicas:
Axis Software, 1982, três versões de Breakout numa
fita só, com a raquete no lado esquerdo da tela (e
não embaixo, como no arcade), tijolos à direita,
3 vidas, escolha de uma ou duas raquetes paralelas
e três tipos de jogo. Título e slug `breakout-3`
conferidos com `grep -i` contra as pastas do
repositório (422 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois (só constam
Breakout e Double Breakout, já convertidos, jogos
distintos). Pasta reservada com `mkdir` nesta
sequência, sem colidir com as demais. Recriação
original a partir da descrição pública da mecânica,
sem ROM, código ou arte copiados.

## O jogo

A(s) raquete(s) fica(m) na **vertical, à esquerda**;
a parede de **40 tijolos** (5 colunas × 8 linhas)
fica à direita. A bola sai da raquete, quebra um
tijolo por vez (10 a 30 pontos, mais caro perto da
parede do fundo) e volta: se passar da raquete,
perde-se uma das **3 vidas**. Limpar a parede vale
100 pontos e abre o nível seguinte. O ângulo de
saída depende de onde a bola bate na raquete. No
título escolhem-se as opções do original: **A** tipo
de jogo — **PRATICA** (bola em ritmo constante),
**PROGRESSIVO** (a bola acelera a cada rebatida e
ao remover uma coluna inteira de tijolos) ou
**ACELERACAO** (acelera a cada 10º tijolo e ao
limpar a parede); **Z** uma ou **duas raquetes**
paralelas; **2** velocidade da raquete de **1 a 4**
(vale no jogo de prática).

## Controles

Quem começa escolhe o controle — não misture no meio
do jogo:

- **Teclado**: **I** sobe a raquete, **Q** desce,
  **M** lança a bola do saque. Começa com **M**,
  espaço ou ENTER.
- **Joystick 1**: cima/baixo movem a raquete (o **Q**
  da matriz é o baixo do joystick 1) e o **fogo**
  lança a bola. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções. **ENTER** pausa durante a
  partida e **T** volta ao título.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `breakout-3.wav/.cas` | `breakout-3-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `breakout-3-mono.wav/.cas` | `breakout-3-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `breakout-3-sg6.wav/.cas` | `breakout-3-sg6-basic.wav/.cas` |

Na colorida, campo azul, tijolos vermelhos, amarelos
e verdes por coluna, raquete e bola amarelas; na
fiel mono, entidades pretas sobre fundo branco, como
no ZX81 (conferido no `preview-mono.png`); na SG6 o
fundo é preto e a cena vai em blocos coloridos. Na
SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o painel vai em letras de bloco e
o **EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2B0D`/`$2CEB`, RG6
`$2B30`/`$2D0E`, SG6 `$2C90`/`$2E6E` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado I/Q
movendo a raquete, M lançando, bot que segue a bola
lendo as posições até quebrar tijolo e rebater,
prática sem acelerar, progressivo acelerando na
rebatida, aceleração com duas raquetes sem acelerar
cedo, pausa, bot que foge da bola e perde as 3 vidas
até o fim do jogo e o mesmo pelo joystick 1, com
Q=baixo e fogo lançando) e gera os previews PNG:
**35/35 verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6). Precisa dos módulos Python
`z80` e `pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
