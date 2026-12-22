# Sales Chart — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 378 da frente ZX 81 - MC 1000. O gráfico de
barras mostra as vendas de porcas e parafusos em cinco
anos (77 a 81), com valores de 10 a 20 e escala de 0 a
20: leia as barras do ano perguntado e responda num dos
quatro cartões. Cartão errado, ou tempo esgotado, custa
uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cobbler and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Sales Chart**, programa **ZX81 1K** número **4** do
  Apêndice 3 (*Programs for the ZX81*) de ***ZX81 BASIC
  Book***, de **Robin Norman**;
- editora **Newnes Microcomputer Books**, **1982**,
  página **125**;
- o corpo do livro confere a mecânica: gráfico de barras
  de demonstração das vendas de **porcas e parafusos nos
  últimos cinco anos**, valores sorteados de **10 a 20**,
  com escala de **0 a 20**.

Anti-duplicado: slug `sales-chart`, título e fonte
livro+programa+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `saleschart` e `sales chart` — livres.
*Purchase/Sales Ledger* e *Bar Chart*, já convertidos, são
outros jogos. *Moving Average*, cogitado antes nesta
sequência, foi reivindicado por uma pasta irmã da 378 e
abandonado. A pasta reservada `cogitado-cobbler-rat/` foi
renomeada para `sales-chart/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 gráficos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada gráfico tem **cinco anos** (77–81), cada um com a
  barra das **porcas** (a primeira) e a dos **parafusos**
  (a segunda), na escala **0–20** desenhada embaixo. A
  pergunta indica o ano e o que responder: porcas,
  parafusos, o **total** do ano ou a **diferença** entre
  os dois. **O/P** (ou o joystick 1) move entre os quatro
  cartões e **M** (ou fogo) **confirma**.
- Responder certo vale **100 pontos** mais o tempo
  restante dividido por 10 e sorteia um gráfico novo.
  Cartão errado, ou deixar o **tempo esgotar**, custa
  **uma vida**.
- **Nível (A):** fácil pergunta só porcas/parafusos com
  60 segundos por gráfico; normal acrescenta o total, com
  45 segundos; difícil acrescenta a diferença, com 30
  segundos.
- **Cota:** 6 gráficos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, gráficos/cota e vidas.

## Adaptações declaradas

- O original só desenhava o gráfico de demonstração, sem
  pergunta nem pontuação. A pergunta com quatro cartões, o
  erro que custa vida, o tempo por gráfico, os níveis, as
  vidas, a cota de 6/10 gráficos, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm os cinco anos, porcas e parafusos,
  valores de 10 a 20 e a escala de 0 a 20.
- Na SG6 a cor é por célula de blocos 2×3, então cada ano
  ocupa uma faixa de três linhas com uma cor só (amarelo e
  verde alternados) e a barra dos parafusos vai listrada
  para se distinguir da das porcas; anos, escala e cartões
  usam dígitos de bloco 3×3 e o placar também vai em
  blocos.
- Controles do MC-1000 (O/P + M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/sales-chart.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sales-chart.wav` / `sales-chart.cas` | `sales-chart-basic.wav` / `sales-chart-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sales-chart-mono.wav` / `sales-chart-mono.cas` | `sales-chart-mono-basic.wav` / `sales-chart-mono-basic.cas` |
| SG6 em blocos | `sales-chart-sg6.wav` / `sales-chart-sg6.cas` | `sales-chart-sg6-basic.wav` / `sales-chart-sg6-basic.cas` |

Na CG6, fundo azul, barras das porcas amarelas e dos
parafusos verdes, pergunta e cursor em vermelho. Na RG6,
barras pretas sobre fundo branco, com a dos parafusos
pontilhada de branco. Na SG6, o gráfico em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só o cartão do cursor, o cartão do
  acerto/erro e as linhas de informação alteradas são
  redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sales-chart` | `$2EF1` |
| `sales-chart-basic` | `$30CF` |
| `sales-chart-mono` | `$2F4E` |
| `sales-chart-mono-basic` | `$312C` |
| `sales-chart-sg6` | `$31EB` |
| `sales-chart-sg6-basic` | `$33C9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  os valores do gráfico, a pergunta e os cartões da
  memória, confere a resposta contra o gráfico e responde
  com M/fogo — erro proposital, cota de 6 gráficos pelo
  teclado com vida extra na metade, pausa, cota 10,
  resposta pelo joystick 1 e derrota por erros:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
- Pasta completa com 40 itens.
