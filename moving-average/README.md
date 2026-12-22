# Moving Average — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 378 da frente ZX 81 - MC 1000. As vendas de
cada mês chegam em barras e a janela dos últimos meses
desliza: o mês novo entra, o mais antigo sai. Escolha
entre quatro cartões a média móvel exata da janela,
antes que o tempo esgote.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tailor and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Moving Average**, programa **ZX81 1K** número **5**
  do Apêndice 3 (*Programs for the ZX81*) de ***ZX81
  BASIC Book***, de **Robin Norman**;
- editora **Newnes Microcomputer Books**, **1982**,
  página **126**;
- o corpo do livro confere a mecânica: a entrada é uma
  série contínua de números, por exemplo vendas mensais;
  o programa toma os **N números mais recentes** (N
  escolhido pelo usuário) e calcula a **média** e o
  **desvio padrão**, deslizando a janela a cada número
  novo que entra.

Anti-duplicado: slug `moving-average`, título e fonte
livro+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com/sem hífen e tudo junto — livres.
*Cricket Averages*, *Bar Chart* e *Purchase/Sales Ledger*,
já convertidos, são outros programas; *Sales Chart*
(programa 4 do mesmo livro) é outro título. A pasta
reservada `cogitado-tailor-rat/` foi renomeada para
`moving-average/` só após confirmar que o destino não
existia e que as pastas irmãs da sequência 378 não
haviam reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- As **barras** mostram as vendas dos últimos meses da
  janela e a linha `M 35 14 29` repete os valores. A
  linha `? 20 23 29 26` mostra os **quatro cartões** de
  média; o cartão selecionado muda de cor (na RG6 ganha
  miolo branco) e a barra verde é o relógio.
- **O/P** (ou esquerda/direita do joystick 1) escolhe o
  cartão e **M** (ou fogo) confirma. Cartão igual à
  média exata da janela acerta: **100 pontos** mais o
  tempo restante dividido por 10. Errar, ou deixar o
  tempo esgotar, custa **uma vida** e revela a média
  (`ERA 26!`).
- A cada rodada um **mês novo entra** e o mais antigo
  sai da janela — a média móvel desliza de verdade. Os
  valores são gerados com média sempre inteira.
- **Nível (A):** janela de **3/4/5 meses** e tempo de
  **18/14/10 segundos** por média (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; os
  blocos da base marcam o progresso na cota.

## Adaptações declaradas

- O original era uma calculadora de média móvel e desvio
  padrão sobre números digitados, sem pontuação. As
  vendas mensais sorteadas, as barras, os quatro cartões,
  o relógio, os níveis, as vidas, a cota de 6/10 acertos,
  os pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta.
- O desvio padrão do original vira a **faixa das barras**
  e o marcador da média entre elas; a pergunta do jogo é
  só a média, sempre inteira por construção.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/moving-average.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `moving-average.wav` / `moving-average.cas` | `moving-average-basic.wav` / `moving-average-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `moving-average-mono.wav` / `moving-average-mono.cas` | `moving-average-mono-basic.wav` / `moving-average-mono-basic.cas` |
| SG6 em blocos | `moving-average-sg6.wav` / `moving-average-sg6.cas` | `moving-average-sg6-basic.wav` / `moving-average-sg6-basic.cas` |

Na CG6, fundo azul, barras amarelas com topo vermelho,
cartões verdes e o selecionado amarelo, textos amarelos
e vermelhos. Na RG6, desenhos pretos sobre fundo branco.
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
| `moving-average` | `$3529` |
| `moving-average-basic` | `$3707` |
| `moving-average-mono` | `$34DF` |
| `moving-average-mono-basic` | `$36BD` |
| `moving-average-sg6` | `$3564` |
| `moving-average-sg6-basic` | `$3742` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê os meses da janela, calcula a média, move o cursor
  até o cartão certo e confirma — fecha a cota de 6 pelo
  teclado e acerta pelo joystick 1, além de erro que
  custa vida, Q inerte, pausa, cota 10 e derrota por
  tempo esgotado:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
