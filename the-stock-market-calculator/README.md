# The Stock Market Calculator — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 552 da frente ZX 81 - MC 1000. A bolsa abriu:
dadas as ações e os preços da planilha sorteada, escolha
entre os 4 cartões o valor certo em dólares — lucro
líquido, custo líquido ou débito do covered write.

## Origem e troca declarada

O cogitado reservado da sequência era **“Auroramen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um clássico ainda não convertido:

- **The Stock Market Calculator**, de **Robert E. Davis
  Jr.**, cassete **ZX81** 16K (8K ROM, 16K RAM) da
  **Softsync**, **1982**, resenhado na revista ***SYNC***,
  vol. 3, nº 1, **janeiro/fevereiro de 1983**, **pp. 96-98**;
- o corpo da edição confere a mecânica: pacote de análise
  de investimentos em dois programas; o primeiro com as
  planilhas **Net Price Worksheet** (preços líquidos de
  compra e venda com a corretagem), **Profit/Loss** (o
  resultado final da operação) e **Covered Writes**
  (cobertura com opções de compra, um contrato cobrindo
  100 ações, só lotes redondos); o segundo repete a Net
  Price e acrescenta a **Write Unwrapper**.

Anti-duplicado: slug `the-stock-market-calculator`, título
e variantes (sem o “the”) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres, assim
como a fonte revista+edição+páginas. **The ZX Stock
Exchange**, **Stock Market**, **Stock Control** e **Stocks
and Shares** são outros programas, já convertidos. A pasta
reservada `cogitado-auroramen-apprentice-rat/` foi renomeada
para `the-stock-market-calculator/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 planilhas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O quadro mostra as **ACOES**, as chances restantes, a
  linha de dados da planilha (exemplo: `COMPRA 26 VENDA
  31`), o tempo restante e os erros (E0/3 a E2/3), com o
  gráfico de barras da bolsa no centro. Os 4 cartões de
  valor ficam em grade 2x2, com moldura vermelha no cartão
  escolhido. **O/P** muda a coluna, **A/Z** muda a fileira
  e **M** (ou fogo) confirma o cartão. No joystick 1, as
  direções e o fogo fazem o mesmo.
- As três planilhas se revezam, com corretagem de 1%
  declarada: **lucro líquido** = N x (venda - compra)
  menos 1% da compra e 1% da venda; **custo líquido** =
  N x preço mais 1%; **débito do covered write** = N x
  (preço - prêmio da call), um contrato por 100 ações.
  Exemplo da ajuda: 100 ações, compra 23, venda 27 →
  bruto 400, corretagem 50, lucro **350 DOL**.
- Os cartões errados são contas plausíveis: sem
  corretagem, corretagem de um lado só, prêmio somado em
  vez de subtraído, lote vizinho, ou dez por cento a mais
  ou a menos.
- **Níveis:** fácil, 100 ações, com 45 segundos; normal,
  100 a 300 ações, com 60 segundos; difícil, 100 a 400
  ações e preços maiores, com 75 segundos.
- Cartão errado é marcado com **X** e gasta uma tentativa,
  com nova chance na mesma planilha. Na **terceira errada**,
  ou quando o **tempo esgota**, o valor certo é revelado no
  quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 planilhas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, planilhas/cota e vidas.

## Adaptações declaradas

- Do original vêm as três planilhas e os dados da conta:
  ações em lotes redondos de 100, preços de compra e venda,
  prêmio da call e a corretagem embutida nos preços
  líquidos. A corretagem fixa de 1% nos dois lados e o
  débito total do covered write são a simplificação da
  oficina do jogo; a resenha já notava que a corretagem do
  original era uma aproximação das tabelas das corretoras.
- A forma de jogo — o computador sorteia planilha e dados
  em vez de o usuário digitá-los, resposta escolhida entre
  4 cartões com contas erradas plausíveis, cartão errado
  marcado, tempo por planilha, níveis, vidas, pontos e
  bônus — é acréscimo do padrão da frente para partida
  solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-stock-market-calculator.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-stock-market-calculator.wav` / `the-stock-market-calculator.cas` | `the-stock-market-calculator-basic.wav` / `the-stock-market-calculator-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-stock-market-calculator-mono.wav` / `the-stock-market-calculator-mono.cas` | `the-stock-market-calculator-mono-basic.wav` / `the-stock-market-calculator-mono-basic.cas` |
| SG6 em blocos | `the-stock-market-calculator-sg6.wav` / `the-stock-market-calculator-sg6.cas` | `the-stock-market-calculator-sg6-basic.wav` / `the-stock-market-calculator-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos,
gráfico de barras verde e vermelho, cartões amarelos de
moldura verde (vermelha no escolhido) e textos vermelhos
e amarelos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-stock-market-calculator` | `$372A` |
| `the-stock-market-calculator-basic` | `$3908` |
| `the-stock-market-calculator-mono` | `$3743` |
| `the-stock-market-calculator-mono-basic` | `$3921` |
| `the-stock-market-calculator-sg6` | `$3805` |
| `the-stock-market-calculator-sg6-basic` | `$39E3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere lotes, tipo da planilha, preços e ações,
  recalcula o valor certo das três contas, erra cartões de
  propósito, acerta pelo único cartão do valor, fecha a
  cota de 6 pelo teclado, joga uma rodada pelo joystick 1,
  acerta no difícil e perde as vidas errando cartões, além
  de cartão marcado, pausa, cota 10 e níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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
- Pasta completa com 40 itens.
