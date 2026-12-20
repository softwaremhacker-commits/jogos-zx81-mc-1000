# Blockade Runner — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 107 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Everwild**, o jogo de aventura da
Rare para Windows e Xbox Series X/S, cancelado em 2025 —
nas descrições públicas não há edição ZX81 dele. O
substituto é **Blockade Runner**, com edição ZX81
confirmada (Paul Gillett, ZX81 16K: levar quatro naves
de suprimentos de volta à Terra furando um bloqueio de
minas e asteroides, atirando do cone da nave). Slug
`blockade-runner` e título "Blockade Runner" ausentes
dos 422 títulos do repositório e do catálogo (conferido
com `grep -i` no título e no slug) e reservado nesta
sequência, sem colisão com `baby-maths`, `breakout-3`
e `lap-record`, os demais títulos dela. Recriação original a partir da descrição
pública, sem ROM, código, arte ou texto copiados.

## O jogo

Do **cone da nave**, as **minas** vêm ao seu encontro
crescendo na tela — uma em três mira a sua posição.
Mova a **mira/nave** e **atire** nas minas perto da
mira ou **desvie**: mina que passa vale **10 pontos**,
destruída vale **50**, e bater custa **1 do casco**
(3 no normal). Atravessar o **setor** entrega **1 nave
de suprimentos** (+200 pontos e +1 de casco); entregar
as **4 naves** salva a Terra. No título, **A** gira a
**velocidade de aproximação de 1 a 3** e **2** alterna
**normal/treino** (treino: casco 9 e setor mais curto).

Adaptações declaradas: casco com reparo por entrega,
setor por distância, mira livre, modo treino e recorde.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** começa e atira; **O/P** move para
  os lados; **I** sobe; **Q** desce; **R** recomeça o
  setor (custa 1 de casco).
- **Joystick 1**: o **fogo** começa e atira;
  **esquerda/direita** move para os lados; **cima**
  sobe; **baixo** (o **Q** da matriz) desce.
- No título, **H** mostra a ajuda, **A** gira a
  velocidade e **2** alterna normal/treino. **T**
  volta ao título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `blockade-runner.wav/.cas` | `blockade-runner-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `blockade-runner-mono.wav/.cas` | `blockade-runner-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `blockade-runner-sg6.wav/.cas` | `blockade-runner-sg6-basic.wav/.cas` |

Na colorida, espaço azul, nave e estrelas amarelas,
minas vermelhas e Terra verde; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena
em blocos coloridos. Na SG6 o A/S é global na porta
`$80` (sem mistura de texto com blocos), o painel vai
em letras de bloco e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2A00`/`$2BDE`, RG6
`$2A23`/`$2C01`, SG6 `$2B2B`/`$2D09` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(velocidade e normal/treino no título, ajuda,
movimento nos quatro sentidos e tiro no teclado, bot
que lê as minas da memória e destrói duas, colisão
mantendo os pontos, recomeço com R, e o mesmo pelo
joystick, com Q=baixo descendo, cima subindo e o fogo
destruindo uma mina, colisões levando ao fim de jogo)
e gera os previews PNG: **30/30 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
