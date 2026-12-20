# ZX Stock Exchange — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 274 da frente ZX 81 - MC 1000. Jogo de bolsa:
você herda 10000 e negocia cinco ações (AAA a EEE) cujos
preços sobem e descem por tendências próprias; compre na
alta, venda antes da virada e bata a cota de lucro dentro
da temporada.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Two Soldiers
and the Robber”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **The ZX Stock Exchange**, de **Donald Burgio**;
- revista ***SYNC***, **v3 n5, setembro/outubro de 1983,
  pp. 96–99**;
- o corpo da edição foi conferido no arquivo
  Timex/Sinclair: herança de 10000 de um tio, cinco ações
  de três letras (AAA a EEE), preços gerados com tendências
  de curto e longo prazo, corretagem de 1 por cento sobre
  cada transação, desdobramentos aleatórios de ações,
  dividendos e média da bolsa com variação líquida; o
  programa é para ZX81/TS1000 — não é type-in de Spectrum
  nem de ZX80.

Anti-duplicado: slug `zx-stock-exchange`, título, autor e
fonte foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livre. O vizinho `stock-market`
(sequência 67) é outro jogo, de outra fonte, com oito
empresas e empréstimo bancário. A pasta reservada
`the-two-soldiers-and-the-robber/` foi renomeada para
`zx-stock-exchange/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (lucro de 3 ou 6 mil), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada ação ocupa duas fileiras da arena 20×10: a barra é o
  preço (verde em alta, vermelha em baixa, amarela estável)
  e os marcadores abaixo são os lotes em carteira. O cursor
  amarelo à esquerda marca a ação escolhida, e a linha de
  cima mostra sigla, preço, tendência e quantidade.
- **A/Z** escolhe a ação; **P** compra um lote de 10 ações
  e **O** vende um lote de 10, com corretagem de 1 por
  cento. No joystick 1, cima/baixo escolhe, direita compra
  e esquerda vende. Carteira máxima de 100 ações.
- O dia de pregão avança sozinho; **M** (ou fogo) avança o
  dia na hora, e segurar acelera o pregão. A cada dia os
  preços andam pela tendência de cada ação, que muda de
  tempos em tempos — sempre há ao menos uma ação em alta
  forte. Preço acima de 180 desdobra 2 por 1 (o dobro de
  ações pela metade do preço) e a cada 10 dias há
  dividendo de 2 por ação em carteira.
- Níveis: fácil dá 70 dias de temporada e alta mais forte;
  normal, 60 dias; difícil, 50 dias e preços mais
  voláteis.
- **Cota:** lucro de 3000 (padrão) ou 6000 sobre os 10000
  iniciais, dentro da temporada. Temporada vencida ou
  patrimônio abaixo de 6000 custa uma das 3 vidas e
  recomeça a temporada; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante. O placar é o lucro dividido por 10, mais
  os bônus.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, lucro em milhares/cota, vidas e
  dias restantes da temporada (`W` e a barra).

## Adaptações declaradas

- O pregão vira tempo real no padrão da frente: o dia
  avança sozinho ou com M/fogo, em vez de transações
  digitadas dia a dia; lotes fixos de 10 ações com O/P no
  lugar de quantidades digitadas.
- Cota de lucro, temporada com prazo, vidas, níveis,
  pontos e bônus são acréscimos do padrão da frente; o
  original é a simulação aberta, recomendada por ao menos
  10 dias de mercado.
- Preços iniciais, força das tendências, teto de carteira,
  desdobramento acima de 180 e dividendo de 2 por ação a
  cada 10 dias são valores desta conversão; herança de
  10000, cinco ações AAA–EEE, tendências, corretagem de
  1 por cento, desdobramentos e dividendos vêm da
  descrição pública.
- Controles do MC-1000 (A/Z, O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/zx-stock-exchange.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx-stock-exchange.wav` / `zx-stock-exchange.cas` | `zx-stock-exchange-basic.wav` / `zx-stock-exchange-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx-stock-exchange-mono.wav` / `zx-stock-exchange-mono.cas` | `zx-stock-exchange-mono-basic.wav` / `zx-stock-exchange-mono-basic.cas` |
| SG6 em blocos | `zx-stock-exchange-sg6.wav` / `zx-stock-exchange-sg6.cas` | `zx-stock-exchange-sg6-basic.wav` / `zx-stock-exchange-sg6-basic.cas` |

Na CG6, fundo azul, barras verdes em alta, vermelhas em
baixa e amarelas estáveis, carteira amarela. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, barras e
placar em blocos sobre fundo preto, carteira azul.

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
| `zx-stock-exchange` | `$3564` |
| `zx-stock-exchange-basic` | `$3742` |
| `zx-stock-exchange-mono` | `$3531` |
| `zx-stock-exchange-mono-basic` | `$370F` |
| `zx-stock-exchange-sg6` | `$35E1` |
| `zx-stock-exchange-sg6-basic` | `$37BF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  preços/tendências/carteira, compra a ação de maior
  tendência, vende na virada e bate a cota pelo teclado,
  além de temporada vencida, pausa, cota de 6 mil, compra
  e venda pelo joystick 1 e derrota:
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
