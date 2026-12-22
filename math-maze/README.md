# Math Maze — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 317 da frente ZX 81 - MC 1000. No labirinto, pegue
fichas numeradas somando exatamente o alvo para abrir a saída
à direita — passar do alvo custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The River and the
Sea”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Math Maze**, type-in para o **ZX81** na ***Sinclair User***
  nº **7**, **outubro de 1982**, **p. 30** (seção Program
  Printout, pp. 27–34; autor não consta no índice da revista).

Anti-duplicado: slug `math-maze`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. **Baby Maths**, **Mathspeed** e **Junior Maths** já
convertidos são outros títulos, de outras fontes. Candidato
descartado por colisão: **Link Four** (Sinclair User, novembro
de 1982, p. 43) é o Connect Four já convertido. A pasta
reservada `cogitado-river-sea/` foi renomeada para
`math-maze/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da fonte pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 labirintos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Você entra pela esquerda de um **labirinto 20×10** (três
  desenhos que se alternam) com **fichas numeradas** espalhadas
  e a **saída fechada** à direita. **O/P** e **A/Z** andam;
  no joystick 1, as direções fazem o mesmo.
- O placar mostra **ALVO** e **SOMA**: pegue fichas somando
  **exatamente o alvo** e a saída abre (“SAIDA ABERTA!”);
  saia por ela para vencer o labirinto. **Passar do alvo**
  custa uma vida, assim como deixar o **tempo** acabar.
- **M** (ou fogo) **zera a soma** e devolve todas as fichas,
  custando 10 pontos — a saída para quando a combinação
  travou.
- **Nível fácil:** alvo de 3 fichas de 2–6, 7 fichas no total,
  45 s. **Normal:** 3 fichas de 3–9, 8 no total, 35 s.
  **Difícil:** 4 fichas de 4–9, 9 no total, 25 s. As fichas
  a mais são iscas; sempre existe combinação exata.
- Ficha vale **10 × valor**; sair vale **100 + 25 por nível +
  segundos restantes**.
- **Cota:** 4 labirintos (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.

## Adaptações declaradas

- Do original vêm o título e o tema (labirinto de matemática
  para o ZX81); o desenho do labirinto, as fichas numeradas, a
  soma exata que abre a saída, o zerar a soma com M/fogo, o
  tempo por labirinto, pontos, vidas e cota são a recriação
  declarada desta conversão, no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/math-maze.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `math-maze.wav` / `math-maze.cas` | `math-maze-basic.wav` / `math-maze-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `math-maze-mono.wav` / `math-maze-mono.cas` | `math-maze-mono-basic.wav` / `math-maze-mono-basic.cas` |
| SG6 em blocos | `math-maze-sg6.wav` / `math-maze-sg6.cas` | `math-maze-sg6-basic.wav` / `math-maze-sg6-basic.cas` |

Na CG6, fundo azul, paredes e saída aberta verdes, fichas
amarelas com o número em azul, jogador e saída fechada
vermelhos. Na RG6, desenhos pretos sobre fundo branco, com o
número da ficha em branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e o
número da ficha em fonte de blocos 3×3.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `math-maze` | `$3914` |
| `math-maze-basic` | `$3AF2` |
| `math-maze-mono` | `$38E2` |
| `math-maze-mono-basic` | `$3AC0` |
| `math-maze-sg6` | `$393A` |
| `math-maze-sg6-basic` | `$3B18` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e as fichas, calcula a combinação exata, pega uma
  ficha e zera a soma com M, resolve os 4 labirintos da cota
  pelo teclado (com passar do alvo custando vida no caminho),
  deixa o tempo esgotar, além de pausa, cota 6, nível difícil
  e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
