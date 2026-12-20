# Maze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 293 da frente ZX 81 - MC 1000. Atravesse o
labirinto, pegue as 3 gemas para abrir a saída da direita
e escape antes que o relógio zere — com 2 guardas
perseguindo de perto pelo caminho mais curto.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mules and
the Robbers”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Maze**, de **Dominic Stocqueler**;
- revista ***Home Computing Weekly***, **nº 2**, de
  **15 de março de 1983**, páginas **26–27** (a lista de
  type-ins ZX81/ZX Spectrum da revista confere título,
  autor, edição, páginas e máquina ZX81).

Anti-duplicado: slug `maze`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia — livres (Maze of Death, Maze Dash,
Maze Escape, Mazer, Space Maze, Dragon Maze e demais
labirintos já convertidos são outros jogos; Diagono e
Climber, cogitados da Sinclair Programs de maio de 1983,
já estavam convertidos). A pasta reservada
`the-mules-and-the-robbers/` foi renomeada para `maze/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 saídas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** anda pelo labirinto 20×10 (ou direções do
  joystick 1). **M** (ou fogo) **grita**: os 2 guardas
  param atordoados por um tempo (+10 pontos), com espera
  entre gritos.
- As barras verticais do labirinto têm uma brecha cada, e
  brechas, pilares e posições das gemas mudam a cada
  rodada — sempre há caminho da entrada às gemas e à
  saída.
- Pegue as **3 gemas** (50 pontos cada) para abrir a
  **saída** na direita; sair fecha a rodada (+200 mais 2
  por segundo restante). Com a saída fechada, ela não
  deixa passar.
- Os **guardas** perseguem pelo caminho mais curto quando
  estão perto (distância de até 7 casas pelo labirinto);
  encostar num guarda acordado, ou o **relógio** zerar,
  custa uma vida e recomeça o labirinto. O relógio é de
  **90/75/60 segundos** conforme o nível, e o passo do
  guarda acelera nos níveis mais altos.
- **Cota:** 4 saídas (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, saídas/cota e vidas; as linhas
  de informação mostram labirinto e tempo (`LABIRINTO 1
  T89`) e gemas e estado da saída (`GEMA 1/3 FECHADA`).

## Adaptações declaradas

- Do type-in vêm o título e o tema de labirinto; a
  mecânica de partida curta é acréscimo do padrão da
  frente: grade 20×10 com barras e brechas variáveis, 3
  gemas que abrem a saída, 2 guardas com perseguição pelo
  caminho mais curto só de perto, grito que atordoa com
  espera, relógio por nível, cota 4/6, vidas, pontos e
  bônus.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/maze.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `maze.wav` / `maze.cas` | `maze-basic.wav` / `maze-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `maze-mono.wav` / `maze-mono.cas` | `maze-mono-basic.wav` / `maze-mono-basic.cas` |
| SG6 em blocos | `maze-sg6.wav` / `maze-sg6.cas` | `maze-sg6-basic.wav` / `maze-sg6-basic.cas` |

Na CG6, fundo azul, paredes vermelhas, jogador e gemas
amarelos, saída verde e guardas vermelhos (verdes quando
atordoados). Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `maze` | `$3A23` |
| `maze-basic` | `$3C01` |
| `maze-mono` | `$39C9` |
| `maze-mono-basic` | `$3BA7` |
| `maze-sg6` | `$3A18` |
| `maze-sg6-basic` | `$3BF6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  deriva paredes e gemas do número do labirinto, traça o
  caminho mais curto até cada gema e até a saída e grita
  quando um guarda se aproxima — fecha a cota de 4 saídas
  pelo teclado e uma saída pelo joystick 1, além de grito,
  pausa, cota 6 e derrota por captura:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.
