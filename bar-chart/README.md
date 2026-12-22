# Bar Chart — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 347 da frente ZX 81 - MC 1000. Você é o
grafista da repartição: ajuste a altura de cada barra
até o topo encostar no marcador do gráfico-modelo e
confira o gráfico inteiro antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crab and
the Fish”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Bar Chart**, de **Norman Brooks**, type-in para
  **ZX81** (utilitário em BASIC);
- publicado na ***ZX Computing***, **junho/julho de
  1984**, **p. 146**, na seção *Bar Charts Revisited*,
  conforme o índice de type-ins da revista (código
  U/1/B: utilitário, ZX81, BASIC). O corpo da edição
  confirma o programa ZX81: exibir a informação em
  gráfico de barras, com título, rótulos de colunas,
  escala Y com mínimo e máximo e o exemplo do consumo
  de eletricidade por trimestres.

Anti-duplicado: slug `bar-chart` (e as variantes
`barchart`/`bar-charts`), título, autor e fonte
(revista+edição+página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
A pasta reservada `cogitado-crab-fish/` foi renomeada
para `bar-chart/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 gráficos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada é um gráfico de um tema (luz, água, gás,
  telefone, livros, chuva, vendas). As **barras** começam
  na altura 1 e o **marcador** amarelo sobre cada coluna
  mostra a altura do modelo.
- **O/P** escolhe a barra (a escolhida fica vermelha na
  CG6, com seta por cima); **A** sobe e **Z** desce a
  altura. No joystick 1, esquerda/direita escolhem e
  cima/baixo ajustam.
- **M** (ou fogo) **confere** o gráfico: se todas as
  barras estiverem na altura do marcador, o gráfico
  vale **100 + 25 por nível + segundos restantes**.
  Conferir sem nenhum erro antes vale ainda a
  **estrela de +50**.
- Conferir com barra errada conta um erro e aponta a
  primeira barra errada; **3 erros** custam uma vida,
  assim como deixar o tempo acabar.
- **Nível fácil:** 4 barras, alturas até 5, 45 s.
  **Normal:** 5 barras até 7, 40 s. **Difícil:** 6
  barras até 7, 35 s.
- **Cota:** 6 gráficos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, gráficos/cota e vidas, o tema,
  o tempo e os erros (“T 43 ERRO 0/3”) e mensagens
  (“PLOTE O GRAFICO!”, “BARRA 2 ERRADA!”).

## Adaptações declaradas

- Do título e da descrição vêm o gráfico de barras com
  escala, rótulos e temas de consumo; o resto é desenho
  próprio: o utilitário de plotagem vira jogo de ajustar
  alturas até o marcador, com temas rotativos, estrela
  de conferir sem erro, limite de 3 erros, relógio por
  gráfico, pontos, vidas, cota e bônus, acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/bar-chart.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bar-chart.wav` / `bar-chart.cas` | `bar-chart-basic.wav` / `bar-chart-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bar-chart-mono.wav` / `bar-chart-mono.cas` | `bar-chart-mono-basic.wav` / `bar-chart-mono-basic.cas` |
| SG6 em blocos | `bar-chart-sg6.wav` / `bar-chart-sg6.cas` | `bar-chart-sg6-basic.wav` / `bar-chart-sg6-basic.cas` |

Na CG6, fundo azul, barras verdes, barra escolhida e
textos vermelhos, marcadores, eixo e estrela amarelos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bar-chart` | `$3396` |
| `bar-chart-basic` | `$3574` |
| `bar-chart-mono` | `$3318` |
| `bar-chart-mono-basic` | `$34F6` |
| `bar-chart-sg6` | `$31C0` |
| `bar-chart-sg6-basic` | `$339E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê barra escolhida, alturas e alturas-alvo, plota os
  6 gráficos da cota pelo teclado, confere errado 3
  vezes e perde vida, além de pausa, cota 10, nível
  difícil, gráfico e derrota pelo joystick 1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
