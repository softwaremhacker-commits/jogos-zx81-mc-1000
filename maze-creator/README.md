# Maze Creator — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 363 da frente ZX 81 - MC 1000. Crie o labirinto:
pinte o caminho de peças que liga a porta ao queijo e veja
o rato andar por ele.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Maze Creator**, type-in **ZX81**, de **Nick Godwin**;
- revista ***Home Computing Weekly***, **nº 36**, de **8 a
  14 de novembro de 1983**, páginas **60–62**;
- o índice de type-ins da revista classifica o programa como
  **ZX81** — ou seja, é ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `maze-creator`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. É título e
fonte distintos de **Maze**, **Mazeman**, **Mazer** e dos
demais labirintos já convertidos. A pasta reservada
`cogitado-goat-mouse/` foi renomeada para `maze-creator/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 labirintos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- A arena é uma grade **20×8**: a **porta** com o rato fica à
  esquerda e o **queijo** à direita, separados por três
  **barreiras de rocha** com passagem, cuja posição muda a
  cada labirinto, mais rochas soltas.
- **O/P** e **A/Z** movem o cursor (no joystick 1, as
  direções); **M** (ou fogo) **pinta** uma peça de caminho
  na casa do cursor, ou **apaga** a peça que já estiver lá,
  devolvendo-a ao orçamento. Rocha, porta e queijo não
  pintam.
- As peças são limitadas: **38/34/30** conforme o nível, e
  há um relógio de **50/42/35 segundos**. O nível também muda
  o número de rochas soltas.
- Assim que o caminho pintado **liga a porta ao queijo**, o
  rato anda sozinho por ele: labirinto criado e vencido.
  Os **pedaços de queijo** que estiverem no caminho valem
  **25 pontos** cada.
- Cada labirinto vale **100 mais 2 por segundo restante** e
  **5 por peça que sobrar** — caminho enxuto paga mais.
  Ficar sem tempo custa uma vida.
- **Cota:** 4 labirintos (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, labirintos/cota e vidas; as linhas
  de informação mostram o labirinto em curso, o relógio, as
  peças restantes e os pedaços apanhados.

## Adaptações declaradas

- Do original aproveitam-se o título e a ideia de criar um
  labirinto, compatível com um type-in da época. A conversão
  acrescenta o jogo completo do padrão da frente para
  partida solo curta: grade 20×8 com porta, queijo e
  barreiras de rocha com passagem rotativa, cursor que
  pinta/apaga peças dentro de um orçamento, ligação
  verificada por busca em largura, rato que percorre o
  caminho criado, pedaços de queijo de 25 pontos, cota de
  4/6 labirintos, relógio e peças por nível, vidas, pontos
  e bônus.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/maze-creator.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `maze-creator.wav` / `maze-creator.cas` | `maze-creator-basic.wav` / `maze-creator-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `maze-creator-mono.wav` / `maze-creator-mono.cas` | `maze-creator-mono-basic.wav` / `maze-creator-mono-basic.cas` |
| SG6 em blocos | `maze-creator-sg6.wav` / `maze-creator-sg6.cas` | `maze-creator-sg6-basic.wav` / `maze-creator-sg6-basic.cas` |

Na CG6, fundo azul, caminho, rato e textos amarelos, queijo,
pedaços, cursor e informações vermelhos, rochas e porta
verdes. Na RG6, desenhos pretos sobre fundo branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×8
  (cursor, caminho, rato, rochas, queijo) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `maze-creator` | `$3B49` |
| `maze-creator-basic` | `$3D27` |
| `maze-creator-mono` | `$3B1B` |
| `maze-creator-mono-basic` | `$3CF9` |
| `maze-creator-sg6` | `$3BAE` |
| `maze-creator-sg6-basic` | `$3D8C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê as
  rochas da grade, planeja a rota por busca em largura e
  pinta o caminho casa a casa, testa pintar/apagar, cursor
  nas quatro direções, fecha a cota de 4 pelo teclado,
  completa um labirinto pelo joystick 1, além de pausa,
  cota 6 e derrota por relógio no nível difícil:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
