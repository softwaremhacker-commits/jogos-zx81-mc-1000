# Spearman's Rank — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 335 da frente ZX 81 - MC 1000. A tela mostra a
sequência R2, os postos do segundo conjunto para os postos
1..n do primeiro: escolha entre os 4 cartões o coeficiente
de correlação de postos de Spearman (R) dessa tabela.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass Carrying
the Image”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ainda não convertido:

- **Spearman's Rank**, de **Ian Holwill**, type-in ZX81
  16K da revista ***Sinclair Programs***,
  **janeiro/fevereiro de 1983**, página **37**;
- o programa calcula o coeficiente de correlação de postos
  de Spearman para até 14 pares de valores, imprime a
  tabela de postos dos dois conjuntos e lê o resultado
  como correlação perfeita, boa ou fraca, positiva ou
  negativa (o autor relata o cuidado com o arredondamento
  para o valor sair com duas casas decimais).

Anti-duplicado: slug `spearmans-rank`, título e variantes
com/sem hífen foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/` — livres, assim como a fonte
revista+edição+página. Candidatos descartados nas buscas,
conferidos no corpo das edições: Cover the Box (Sinclair
Programs, jul/ago 1982, p. 42) é o Shut the Box já
convertido; o Fire Brigade do sumário da mesma edição é o
Fire Escape no corpo; Stopwatch (mai/jun 1982, p. 32) é
programa ZX80; Paintpad, Clearance e Amaze (set/out 1982)
são Spectrum no corpo; e Alphabet Sort é o Alphabetical
Sorting já convertido. A pasta reservada
`cogitado-ass-image/` foi renomeada para `spearmans-rank/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O quadro mostra o número de **PARES**, as chances
  restantes, a linha da sequência (exemplo: `R2 6 3 1 4 2
  5` — para R1 = 1 2 3 4 5 6, os postos do segundo
  conjunto são 6, 3, 1, 4, 2 e 5), o tempo restante e os
  erros (E0/3 a E2/3). Os 4 cartões de coeficiente ficam
  em grade 2x2, com moldura vermelha no cartão escolhido.
  **O/P** muda a coluna, **A/Z** muda a fileira e **M** (ou
  fogo) confirma o cartão. No joystick 1, as direções e o
  fogo fazem o mesmo.
- A leitura: ordem igual nos dois conjuntos dá **R =
  1.00** (correlação perfeita positiva); ordem exatamente
  inversa dá **R = -1.00**; sequência embaralhada fica
  perto de **0**. Quanto mais a sequência R2 acompanha
  1..n, maior o R; quanto mais ela inverte, mais negativo.
  O valor exato é o coeficiente de Spearman,
  R = 1 − 6·Σd²/(n·(n²−1)), com d a diferença de postos de
  cada par, arredondado a duas casas — como no original.
- Os cartões errados são leituras plausíveis: sinal
  trocado, desvios de 0.30 e 0.55, zero e os extremos
  perfeitos 1.00 e -1.00.
- **Níveis:** fácil, 5 pares, com 60 segundos; normal, 6
  pares, com 50 segundos; difícil, 7 pares, com 40
  segundos. As sequências nascem da ordem igual ou inversa
  com poucas trocas, ou embaralhadas, para o R ser
  estimável pela leitura da tabela.
- Cartão errado é marcado com **X** e gasta uma tentativa,
  com nova chance na mesma rodada. Na **terceira errada**,
  ou quando o **tempo esgota**, o R certo é revelado no
  quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do original vêm o coeficiente de Spearman, a tabela de
  postos dos dois conjuntos, o valor com duas casas
  decimais e a leitura perfeita/boa/fraca positiva ou
  negativa. A forma de jogo — o computador sorteia a
  sequência R2 em vez de o usuário digitar os pares,
  resposta escolhida entre 4 cartões com leituras erradas
  plausíveis, cartão errado marcado, tempo por rodada,
  níveis, vidas, pontos e bônus — é acréscimo do padrão da
  frente para partida solo curta.
- A tabela é apresentada já ordenada pelo primeiro
  conjunto (R1 = 1..n), restando só a sequência R2 na
  tela; n vai de 5 a 7 conforme o nível, dentro do teto de
  14 pares do original.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/spearmans-rank.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spearmans-rank.wav` / `spearmans-rank.cas` | `spearmans-rank-basic.wav` / `spearmans-rank-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spearmans-rank-mono.wav` / `spearmans-rank-mono.cas` | `spearmans-rank-mono-basic.wav` / `spearmans-rank-mono-basic.cas` |
| SG6 em blocos | `spearmans-rank-sg6.wav` / `spearmans-rank-sg6.cas` | `spearmans-rank-sg6-basic.wav` / `spearmans-rank-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos,
cartões amarelos de moldura verde (vermelha no escolhido) e
textos vermelhos e amarelos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `spearmans-rank` | `$36E6` |
| `spearmans-rank-basic` | `$38C4` |
| `spearmans-rank-mono` | `$36FF` |
| `spearmans-rank-mono-basic` | `$38DD` |
| `spearmans-rank-sg6` | `$37C1` |
| `spearmans-rank-sg6-basic` | `$399F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere pares e sequência R2 (permutação e soma de d²),
  recalcula o coeficiente de Spearman, erra cartões de
  propósito, acerta pelo único cartão do R, fecha a cota
  de 6 pelo teclado, joga uma rodada pelo joystick 1,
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
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
