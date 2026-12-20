# Mayday — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 105 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Star Wars Zero Company**, a tática
por turnos da Bit Reactor lançada em 2026 para PC,
PlayStation 5 e Xbox Series X/S — nas descrições públicas
não há edição ZX81 dele. O substituto é **Mayday**,
clássico com edição ZX81 (cassete Sinclair Games 4, 1981,
ZX81 16K: "você reduziu a área de busca a 343 quilômetros
cúbicos do espaço profundo"). Slug `mayday` e título
"Mayday" ausentes dos 414 títulos do repositório e do
catálogo (conferido com `grep -i` no título e no slug) e
reservado nesta sequência, sem colisão com os demais
títulos dela. Recriação original a partir da descrição
pública, sem ROM, código, arte ou texto copiados.

## O jogo

A nave perdida está numa célula oculta do **cubo 7×7×7
(343)**. Você move a **sonda** nas três dimensões e sonda
com o sonar: cada ping custa **3 de oxigênio** e diz a
**faixa da distância** (perto/médio/longe/muito longe) e
se **esquentou ou esfriou** desde o ping anterior; os
pings ficam marcados na camada, com a distância. Pingar
na célula exata **resgata** a nave: **500 + 10 por
oxigênio restante**. Pingar num **asteroide** custa 6 a
mais e o revela. São **5 missões**, com oxigênio caindo e
asteroides subindo; limpar a quinta vence. Vida extra a
cada 2000 pontos, **3 vidas**. No título, **A** gira a
**missão inicial de 1 a 5** e **2** alterna
**normal/treino** (treino: 9 vidas, oxigênio em dobro e
distância exata no sonar).

Adaptações declaradas: sonda, sonar por faixas com
quente/frio, oxigênio por ping, asteroides, missões,
pontuação, recorde e modo treino.

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e sonda;
  **O/P** esquerda/direita, **I** sobe, **Q** desce;
  **A/Z** sobe/desce de camada; **R** recomeça a missão
  (custa uma vida).
- **Joystick 1**: o **fogo** começa; **esquerda/direita**
  andam, **cima** sobe e **baixo** (o **Q** da matriz)
  desce; **toque no fogo** sonda e **fogo+cima/baixo**
  muda de camada.
- No título, **H** mostra a ajuda, **A** gira a missão
  inicial e **2** alterna normal/treino. **T** volta ao
  título durante a partida.

Segurar a direção repete o passo.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `mayday.wav/.cas` | `mayday-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `mayday-mono.wav/.cas` | `mayday-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `mayday-sg6.wav/.cas` | `mayday-sg6-basic.wav/.cas` |

Na colorida, fundo azul, sonda verde, nave e pings
amarelos e asteroides vermelhos; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81 (conferido no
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
16 KB) nos seis: CG6 `$2CD7`/`$2EB5`, RG6
`$2CFB`/`$2ED9`, SG6 `$2E04`/`$2FE2` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(missão inicial 1–5 e normal/treino no título, ajuda,
ping custando 3 de oxigênio e medindo a distância,
movimento nas três dimensões, bot que lê a nave da
memória e resgata pelo teclado, ping em asteroide
custando 9 e revelando, recomeço com R custando vida,
e o mesmo pelo joystick, com Q=baixo descendo,
fogo+cima/baixo mudando de camada sem ping, toque no
fogo sondando e resgatando, oxigênio esgotado custando
vida e recomeços levando ao fim de jogo) e gera os
previews PNG: **29/29 verificações nas três versões**. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
