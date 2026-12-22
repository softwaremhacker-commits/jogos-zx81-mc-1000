# Purchase/Sales Ledger — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 350 da frente ZX 81 - MC 1000. O livro-caixa
roda na rua da loja rumo ao caixa enquanto você fecha o
mês — saldo inicial, compras e vendas — e um fiscal
cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mule and
the Horse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Purchase/Sales Ledger**, de **Neil Streeter**,
  type-in **ZX81** (doméstico/comercial) na
  ***ZX Computing*** **nº 5, fevereiro/março de 1983**,
  **pp. 81–83**;
- a descrição pública do programa confere a mecânica:
  um livro de compras e vendas para o pequeno negócio,
  escrito pelo autor em vez de comprar um pacote
  comercial de contabilidade.

Anti-duplicado: slug `purchase-sales-ledger`, título e
fonte (revista+edição+página) foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres
(os pacotes comerciais “Purchase Ledger” e “Sales
Ledger” de Spectrum são outros programas). A pasta
reservada `cogitado-mule-horse/` foi renomeada para
`purchase-sales-ledger/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada pergunta mostra o **saldo inicial** grande no
  centro (`INI …`), as **compras** embaixo e as
  **vendas** na linha do tempo, com o livro-caixa rodando
  para o caixa e **quatro cartões** com a resposta: uma
  certa e três de valores vizinhos. **O/P** e **A/Z**
  movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Nível fácil:** só o **saldo final** (inicial −
  compras + vendas), valores redondos de 100, 30 s por
  pergunta. **Normal:** alterna saldo final e **lucro**
  (vendas − compras), valores de 50, 25 s. **Difícil:**
  lucro, **movimento total** (compras + vendas) e saldo
  final, valores quebrados de 25, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra
  a resposta certa (“ERA …”).
- O **fiscal** cruza o topo de tempos em tempos (aviso
  “FISCAL VEM!”); se chegar ao caixa antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o tipo da
  pergunta (“SALDO FINAL?”, “LUCRO DO MES?”,
  “MOVIMENTO TOTAL?”) e o tempo com as vendas
  (`T9 VENDAS 1200`).

## Adaptações declaradas

- Do original vêm o título e o tema: o livro de compras
  e vendas do pequeno negócio. O utilitário contábil
  virou jogo: o livro-caixa na rua rumo ao caixa, os
  quatro cartões (erradas de valores vizinhos da
  resposta), os três níveis (saldo final, lucro e
  movimento total), o fiscal que rouba tempo, o relógio
  por pergunta, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente. Os valores são
  inteiros e sem moeda desenhada; as vendas sempre
  superam as compras, para lucro e saldo positivos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/purchase-sales-ledger.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `purchase-sales-ledger.wav` / `purchase-sales-ledger.cas` | `purchase-sales-ledger-basic.wav` / `purchase-sales-ledger-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `purchase-sales-ledger-mono.wav` / `purchase-sales-ledger-mono.cas` | `purchase-sales-ledger-mono-basic.wav` / `purchase-sales-ledger-mono-basic.cas` |
| SG6 em blocos | `purchase-sales-ledger-sg6.wav` / `purchase-sales-ledger-sg6.cas` | `purchase-sales-ledger-sg6-basic.wav` / `purchase-sales-ledger-sg6-basic.cas` |

Na CG6, céu azul, livro-caixa e cursor vermelhos, loja e
rua verdes, caixa e textos amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
os cartões em fonte de blocos 3×5; na SG6 o saldo
inicial, as compras, as vendas e o tipo da pergunta
(`SALD`/`LUCR`/`MOVI`) vão nas linhas de informação em
blocos.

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
| `purchase-sales-ledger` | `$356D` |
| `purchase-sales-ledger-basic` | `$374B` |
| `purchase-sales-ledger-mono` | `$34FF` |
| `purchase-sales-ledger-mono-basic` | `$36DD` |
| `purchase-sales-ledger-sg6` | `$3459` |
| `purchase-sales-ledger-sg6-basic` | `$3637` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`. Na CG6, saldo inicial 1200,
  compras 700 e vendas 1200 dão o saldo final 1700 no
  cartão certo.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o fiscal cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  acertos pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick
  1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
