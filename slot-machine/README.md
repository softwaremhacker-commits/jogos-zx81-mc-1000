# Slot Machine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 115 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada: **Slot Machine** na
coletânea *1K Games*, **Artic Computing**,
ZX81 **1K** (11 jogos para o ZX81 sem
expansão, com Etch and Sketch, Slalom Ski,
Space Pirate, Car Crash, Maze etc.). A
descrição pública diz: você tem **10p** e
joga numa caça-níqueis a **1p por giro**,
tentando três números iguais (**10p**) ou
números somando sete (**5p**). Título
distinto de *Fruit Machine* (já convertido
neste conjunto, mecânica de frutas): este é
o caça-níqueis **numérico**. Slug
`slot-machine` conferido com `grep -i slot`
contra o `CATALOGO-ZX81.md` e contra o
`repo/`: ausente dos dois (só consta
`fruit-machine`). Recriação original a
partir da descrição pública, sem ROM,
código ou arte copiados.

**Adaptações declaradas:** créditos no lugar
de pence; aposta de **1, 2 ou 5** créditos
por giro, com a mesma tabela do original
escalada — **trinca paga 10× a aposta** e
**soma 7 paga 5×**; opções de saldo inicial
e giro rápido; rolos animados parando em
sequência. Sem saldo, a partida acaba.

## O jogo

Três rolos de números de 0 a 9. Aposte e
gire: trinca (três iguais) paga **10×** a
aposta e soma sete paga **5×**; o resto
perde a aposta. No título escolhem-se as
opções: **A** saldo inicial **10/25/50**
(o 10 é o do original), **Z** aposta inicial
**1/2/5** e **2** giro rápido **SIM/NAO**.
Durante a partida a aposta pode mudar entre
1, 2 e 5 antes de cada giro.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: **M**, espaço ou **ENTER** gira,
  **O/P** diminui/aumenta a aposta e **T**
  pausa (na pausa, ENTER volta e **T** sai
  para o título). Começa com M, espaço ou
  ENTER. O **Q** não é usado no teclado: é o
  baixo do joystick 1.
- **Joystick 1**: **fogo** gira e
  esquerda/direita mudam a aposta. Começa com
  fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `slot-machine.wav/.cas` | `slot-machine-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `slot-machine-mono.wav/.cas` | `slot-machine-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `slot-machine-sg6.wav/.cas` | `slot-machine-sg6-basic.wav/.cas` |

Na colorida, fundo azul, rolos amarelos com
números vermelhos; na fiel mono, desenho
preto sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o
fundo é preto e os números vão em blocos
vermelhos, com o placar em letras de bloco.
Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos) e o **EMU1000
não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado via AY com reg7 reescrito a
cada varredura e desenho incremental) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$2550`/`$272E`, RG6 `$256D`/`$274B`, SG6
`$2769`/`$2947` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, aposta
O/P, pausa, giros validados por consistência
— rolos de 0 a 9, prêmio pela tabela e
saldo = antes − aposta + prêmio — até ficar
sem saldo, sessão longa com saldo 50 até
sair prêmio, e o mesmo pelo joystick 1, com
fogo girando e Q não girando) e gera os
previews PNG: **35/35 verificações em cada
uma das três versões** (CG6, RG6 fiel e SG6),
com os 6 previews conferidos visualmente.
Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública (10p, 1p por giro, trinca
10p, soma sete 5p); aposta variável, opções e ritmo
são adaptações declaradas desta conversão.

Preparado por Marcelo Coelho Silva.
