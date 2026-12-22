# Mark Up — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 334 da frente ZX 81 - MC 1000. A loja precisa do
preço de venda: dado o custo sem IVA, o código de margem, o
IVA e a quantidade, escolha entre os 4 cartões o preço total
certo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and His
Shadow”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Mark Up**, de **David Eddison**, type-in ZX81 1K da
  revista ***Sinclair Programs***, **setembro/outubro de
  1982**, página **32** (na mesma página de Lightning);
- é um utilitário de loja para o ZX81 sem expansão: entra o
  preço de custo sem IVA, um código de margem de 1 a 5
  (20, 25, 33, 50 ou 100 por cento — o código 5 é o
  “especialmente ganancioso” de 100 por cento), o IVA
  (zero ou 15 por cento) e a quantidade, e sai o preço de
  venda no varejo.

Anti-duplicado: slug `mark-up`, título e variantes `markup`
e `mark up` foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/` — livres, assim como a fonte
revista+edição+página. Candidatos descartados nas buscas:
Cover the Box (Sinclair Programs, jul/ago 1982, p. 42) é o
Shut the Box já convertido; o Fire Brigade do sumário da
mesma edição é o Fire Escape no corpo; Stopwatch
(mai/jun 1982, p. 32) é programa ZX80; e Alphabet Sort
(set/out 1982, p. 46) é o Alphabetical Sorting já
convertido. A pasta reservada `cogitado-ass-shadow/` foi
renomeada para `mark-up/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 vendas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra o **CUSTO** (sem IVA), as chances
  restantes, a linha do código (exemplo: `C5 +100 IVA0 Q3`
  — código 5, margem de 100 por cento, IVA zero, 3
  unidades), o tempo restante e os erros (E0/3 a E2/3). Os
  4 cartões de preço ficam em grade 2x2, com moldura
  vermelha no cartão escolhido. **O/P** muda a coluna,
  **A/Z** muda a fileira e **M** (ou fogo) confirma o
  cartão. No joystick 1, as direções e o fogo fazem o mesmo.
- A conta: preço unitário = custo com a margem do código,
  arredondado ao centavo; depois soma o IVA (0 ou 15 por
  cento), arredondando de novo; o total é o unitário vezes
  a quantidade. Exemplo da ajuda: custo 4.00, código 4
  (+50), IVA 0, quantidade 2 → preço 12.00. A margem do
  código 3 é um terço (+33 por cento).
- Os cartões errados são contas plausíveis: código de
  margem vizinho, IVA esquecido ou somado a mais,
  quantidade a menos ou a mais, ou o custo sem margem.
- **Níveis:** fácil, custo de 1.00 a 5.00, sem IVA,
  quantidade 1 a 3, com 45 segundos; normal, custo de 1.50
  a 9.00, IVA 0 ou 15, quantidade 1 a 5, com 60 segundos;
  difícil, custo de 4.00 a 12.00, IVA de 15 na maioria das
  vendas, quantidade 2 a 6, com 75 segundos.
- Cartão errado é marcado com **X** e gasta uma tentativa,
  com nova chance na mesma venda. Na **terceira errada**, ou
  quando o **tempo esgota**, o preço certo é revelado no
  quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 vendas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, vendas/cota e vidas.

## Adaptações declaradas

- Do original vêm os dados da conta: custo sem IVA, os cinco
  códigos de margem (20/25/33/50/100 por cento), o IVA de
  zero ou 15 por cento e a quantidade. A forma de jogo — o
  computador sorteia os dados em vez de o lojista digitá-los,
  resposta escolhida entre 4 cartões com contas erradas
  plausíveis, cartão errado marcado, tempo por venda,
  níveis, vidas, pontos e bônus — é acréscimo do padrão da
  frente para partida solo curta.
- Arredondamento ao centavo após a margem e após o IVA, e a
  margem do código 3 tratada como um terço exato.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/mark-up.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mark-up.wav` / `mark-up.cas` | `mark-up-basic.wav` / `mark-up-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mark-up-mono.wav` / `mark-up-mono.cas` | `mark-up-mono-basic.wav` / `mark-up-mono-basic.cas` |
| SG6 em blocos | `mark-up-sg6.wav` / `mark-up-sg6.cas` | `mark-up-sg6-basic.wav` / `mark-up-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, cartões
amarelos de moldura verde (vermelha no escolhido) e textos
vermelhos e amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `mark-up` | `$3561` |
| `mark-up-basic` | `$373F` |
| `mark-up-mono` | `$357A` |
| `mark-up-mono-basic` | `$3758` |
| `mark-up-sg6` | `$363C` |
| `mark-up-sg6-basic` | `$381A` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere custo, código, margem, IVA e quantidade, recalcula
  o preço certo, erra cartões de propósito, acerta pelo
  único cartão do preço, fecha a cota de 6 pelo teclado,
  joga uma rodada pelo joystick 1, acerta no difícil e perde
  as vidas errando cartões, além de cartão marcado, pausa,
  cota 10 e níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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
