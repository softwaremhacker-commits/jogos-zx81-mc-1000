# Swarm-Storm — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 302 da frente ZX 81 - MC 1000. A tempestade do
enxame desce em colunas sobre a sua nave: atire nos 12
invasores de cada enxame, desvie das bombas, apanhe os
cristais que caem e gaste-os em pulso para limpar a bomba
a caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Eagle and the
Jackdaw”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Swarm-Storm**, de **Tim Hartnell**, em *Getting
  Acquainted With Your ZX81* (Creative Computing Press,
  1982), capítulo **Arcade Games** (pp. 59–62; página exata
  não localizada no OCR do sumário, que lista o título entre
  Star-Burst e Racer 1 & 2).

Anti-duplicado: slug `swarm-storm`, título e fonte
livro+capítulo foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres, e distinto de Swarm, já
convertido. Candidatos descartados por já convertidos ou
variantes: Derby Day, Code-Breaker, Zombies, Fruit
Machine, Draughts, Echo Chamber, Moon Lander e Rock
Scissors Paper. Baker's Dozen e Hiding in 3-D foram
assumidos por outros conversores da própria sequência
302 — a colisão de slug com Hiding in 3-D fez este
conversor abandonar esse substituto e a pasta reservada
`the-eagle-and-the-jackdaw/`, conforme o brief;
`swarm-storm/` foi criada após confirmar o destino livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e do capítulo
arcade do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 enxames), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move a nave na base e **M** (ou fogo) atira para
  cima. O enxame desce em colunas, seis invasores por vez,
  repostos no topo até completar os **12 abates** que
  limpam o enxame (+50 pontos por abate).
- Os invasores soltam **bombas**: bomba na nave, ou
  invasor que pousa na base, custa uma vida e recomeça o
  enxame.
- Abates às vezes derrubam um **cristal**: apanhá-lo com a
  nave vale +25 pontos e +1 cristal. **A** (cima no
  joystick) gasta um cristal em **pulso**, que apaga a
  bomba em queda (+10 pontos). Começa cada enxame com 1
  cristal.
- O **nível** muda o ritmo de descida do enxame (mais
  rápido no difícil). Limpar o enxame vale 500 pontos mais
  10 por vida restante.
- **Cota:** 2 enxames (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, enxames/cota e vidas; as linhas
  de informação mostram abates do enxame (`ENXAME 0/12`) e
  cristais para o pulso (`A PULSO C1`).

## Adaptações declaradas

- Do título e do capítulo arcade vêm o enxame em
  tempestade e a nave que o enfrenta; colunas de descida,
  12 abates por enxame, bombas, cristais, pulso, níveis,
  cota de 2/3 enxames, vidas, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P, A pulso, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/swarm-storm.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `swarm-storm.wav` / `swarm-storm.cas` | `swarm-storm-basic.wav` / `swarm-storm-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `swarm-storm-mono.wav` / `swarm-storm-mono.cas` | `swarm-storm-mono-basic.wav` / `swarm-storm-mono-basic.cas` |
| SG6 em blocos | `swarm-storm-sg6.wav` / `swarm-storm-sg6.cas` | `swarm-storm-sg6-basic.wav` / `swarm-storm-sg6-basic.cas` |

Na CG6, céu azul, invasores e tiro amarelos, nave e textos
vermelhos e amarelos, asas verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `swarm-storm` | `$3401` |
| `swarm-storm-basic` | `$35DF` |
| `swarm-storm-mono` | `$33A1` |
| `swarm-storm-mono-basic` | `$357F` |
| `swarm-storm-sg6` | `$3494` |
| `swarm-storm-sg6-basic` | `$3672` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  mira no invasor vivo mais baixo, desvia de bomba com
  pulso ou movimento e limpa a cota de 2 enxames pelo
  teclado e um enxame pelo joystick 1, além de pulso,
  pausa, cota 3 e derrota por bomba/pouso:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa com
  40 itens.
