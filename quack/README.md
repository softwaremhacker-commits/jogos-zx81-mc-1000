# Quack! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 106 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Judas**, o FPS narrativo da Ghost
Story Games anunciado para 2027 em PlayStation 5, Xbox
Series X/S e PC — nas descrições públicas não há edição
ZX81 dele. O substituto é **Quack!**, com edição ZX81
confirmada (Bob's Stuff, 2014, ZX81 16K: o pato bate as
asas entre os vãos de canos sem fim, no estilo do fenômeno
dos pássaros de celular daquele ano). Slug `quack` e título
"Quack!" ausentes dos 418 títulos do repositório e do
catálogo (conferido com `grep -i` no título e no slug) e
reservado nesta sequência, sem colisão com `cave-war` e
`squash`, os demais títulos dela. Recriação original a
partir da descrição pública, sem ROM, código, arte ou texto
copiados.

## O jogo

A **gravidade** puxa o pato para baixo sem parar: **bater
as asas** sobe, soltar cai. Os **canos** vêm da direita com
um vão em altura sorteada; cada cano passado vale **1
ponto**, com **medalha** a cada 10 (bronze, prata, ouro e
platina) e **vida extra** a cada 20. Bater num cano ou no
chão custa uma das **3 vidas** e o voo recomeça com os
pontos mantidos. No título, **A** gira a **velocidade
inicial de 1 a 3** e **2** alterna **normal/treino**
(treino: 9 vidas e vão maior); a velocidade sobe mais 1
depois de 15 canos.

Adaptações declaradas: vidas com recomeço, medalhas, mover
o pato para os lados, mergulho, modo treino e recorde.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e bate as
  asas; **I** também bate; **O/P** move o pato para os
  lados; **Q** mergulha; **R** recomeça o voo (custa uma
  vida).
- **Joystick 1**: o **fogo** começa e bate as asas;
  **cima** também bate; **esquerda/direita** move o pato;
  **baixo** (o **Q** da matriz) mergulha.
- No título, **H** mostra a ajuda, **A** gira a velocidade
  inicial e **2** alterna normal/treino. **T** volta ao
  título durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `quack.wav/.cas` | `quack-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `quack-mono.wav/.cas` | `quack-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `quack-sg6.wav/.cas` | `quack-sg6-basic.wav/.cas` |

Na colorida, céu azul, pato e nuvens amarelos, canos
verdes e chão vermelho; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto com a cena em
blocos coloridos. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos), o painel vai em letras
de bloco e o **EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$2CF1`/`$2ECF`, RG6
`$2D14`/`$2EF2`, SG6 `$2DD5`/`$2FB3` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(velocidade inicial e normal/treino no título, ajuda,
asa, movimento e mergulho no teclado, bot que lê os
canos da memória e passa dois canos, morte mantendo os
pontos, recomeço com R, e o mesmo pelo joystick, com
Q=baixo mergulhando, fogo e cima batendo as asas e o
bot passando um cano, quedas levando ao fim de jogo) e
gera os previews PNG: **32/32 verificações nas três
versões**. Precisa dos módulos Python `z80` e `pillow`
(venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
