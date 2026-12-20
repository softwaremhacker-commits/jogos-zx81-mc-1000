# Gulp 2 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 90 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **R.E.P.O.** (semiwork, Windows/Steam
em 2025) — não há edição ZX81 dele. O substituto é
**Gulp 2** (Campbell Systems, 1982), confirmado para o
**ZX81**: clone de Pac-Man **sem power-ups**. Slug
`gulp-2` ausente dos 356 títulos do repositório (`gulp`
e `gulpman` são outros jogos) e reservado nesta
sequência. Recriação original, sem ROM, código ou arte
copiados.

## O jogo

O **comilão** percorre o labirinto comendo os **100
pontos** (10 pontos cada); limpar todos abre o nível
seguinte, espelhado e com fantasmas mais rápidos. Como
no original, **não há power-pellets**: os **fantasmas**
(2 a 4, conforme habilidade e nível) perseguem direto,
dispersam em ciclo e encostar neles custa uma vida — os
pontos já comidos permanecem. Adaptações declaradas:
labirinto próprio espelhado a cada nível, **fruta bônus**
que aparece aos 30 pontos e vale 100 por nível, **freio**
na tecla de fogo, bônus de tempo ao limpar, vida extra
aos 2000 pontos, 3 vidas por jogador, recorde, três
níveis de habilidade (tecla **A** no título gira 1–3;
muda número e velocidade dos fantasmas) e **dois
jogadores** alternando a cada vida perdida (tecla **2**
no título alterna 1/2 jogadores), cada um com seu nível
e sua contagem de pontos.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa;
  **O**/**P**/**A**/**Z** indicam a direção (o comilão
  segue andando) e **M** freia.
- **Joystick 1**: o **fogo** começa e freia;
  **esquerda/direita/sobe/desce** indicam a direção
  (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `gulp-2.wav/.cas` | `gulp-2-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `gulp-2-mono.wav/.cas` | `gulp-2-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `gulp-2-sg6.wav/.cas` | `gulp-2-sg6-basic.wav/.cas` |

Na colorida, o chão é amarelo, as paredes e os fantasmas
verdes, o comilão e os pontos vermelhos; na fiel mono,
entidades pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o chão é
amarelo, as paredes azuis e os fantasmas verdes. Na
SG6 o A/S é global na porta `$80` (sem mistura de
texto com blocos), o placar vai em letras de bloco
numa linha só e o **EMU1000 não renderiza SG6** — use
o MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental e movimento/fantasmas pelo relógio de ticks
para o ritmo ser o mesmo nas três versões) e confere
**BSS < $4000** (limite de 16 KB) nos seis: CG6
`$3A3E`/`$3C1C`, RG6 `$3A86`/`$3C64`, SG6
`$3A5B`/`$3C39` (gaming/BASIC). `tests/smoke_z80.py
<binário>` roda o mesmo roteiro em emulador Z80 genérico
nas três versões (nível e jogadores no título, ajuda, anda
nas quatro direções, freia, limpa o labirinto guiado por
Dijkstra — evitando os fantasmas — até o nível 2 pelo
teclado, fruta bônus, fim das 3 vidas sem pokes, e limpeza
completa pelo joystick, com Q=baixo) e gera os previews
PNG: **23/23 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.
