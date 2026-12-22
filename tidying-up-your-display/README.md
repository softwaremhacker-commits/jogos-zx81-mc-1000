# Tidying Up Your Display — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 547 da frente ZX 81 - MC 1000. A folha de razão
mostra três valores em dólares e centavos, alinhados pela
casa decimal: some a coluna e escolha o total certo entre
quatro cartões, sem tropeçar no vai-um.

## Origem e troca declarada

O cogitado reservado da sequência era **"Carltonmen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Tidying Up Your Display**, de **Nick Godwin**;
- revista ***SYNC***, vol. 3 n. 1, **janeiro/fevereiro de
  1983**, página **38**;
- o sumário/corpo da edição confere o tema: rotinas para
  imprimir, mostrar e somar séries de valores, pondo
  dólares e centavos em colunas ("Put dollars and cents in
  columns").

Anti-duplicado: slug `tidying-up-your-display`, título,
variantes (tidying/tidy-up) e fonte revista+edição+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/` — livres. Outros artigos da mesma
edição (Calculating the Days, A Loan Amortization Program,
As Easy as 2+2, INTERP, Multisave etc.) já foram
convertidos e não colidem com este. A pasta reservada
`cogitado-carltonmen-apprentice-rat/` foi renomeada para
`tidying-up-your-display/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 somas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A folha mostra **3 valores** em dólares e centavos e a
  linha da conta; **O/P** muda a coluna do cartão, **A/Z**
  muda a fileira e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- **Níveis:** fácil com valores até $19.95 e centavos de 5
  em 5 (45 s por soma); normal até $49.99 (60 s); difícil
  de $10.00 a $99.99 (75 s).
- Os cartões errados são erros de vai-um e de casa decimal
  (± $1.00, ± $0.10, ± $0.01, ± $0.90). Errar marca o
  cartão com X e gasta uma tentativa; **3 erros** ou o
  tempo esgotado custam uma vida e revelam a soma certa.
- Acertar vale 80 pontos mais o tempo restante, menos 20
  por tentativa gasta (mínimo 40).
- **Cota:** 6 somas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, somas/cota e vidas; as linhas de
  informação mostram a pergunta e tempo/tentativas.

## Adaptações declaradas

- As rotinas de impressão em colunas do original viraram
  uma partida curta de somar a coluna: valores sorteados,
  4 cartões, distratores de vai-um/casa decimal, níveis,
  tempo, tentativas, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm o tema
  (dólares e centavos alinhados em coluna) e a soma da
  série de valores.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente. Na SG6, a folha é larga, com os três valores em
  blocos e sem o cifrão, para caber na tela de blocos.

## Versões e fitas

O mesmo fonte C (`src/tidying-up-your-display.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tidying-up-your-display.wav` / `tidying-up-your-display.cas` | `tidying-up-your-display-basic.wav` / `tidying-up-your-display-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tidying-up-your-display-mono.wav` / `tidying-up-your-display-mono.cas` | `tidying-up-your-display-mono-basic.wav` / `tidying-up-your-display-mono-basic.cas` |
| SG6 em blocos | `tidying-up-your-display-sg6.wav` / `tidying-up-your-display-sg6.cas` | `tidying-up-your-display-sg6-basic.wav` / `tidying-up-your-display-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, folha
de razão vermelha e amarela com os valores alinhados,
cartões amarelos de moldura verde (vermelha no escolhido)
e textos vermelhos e amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `tidying-up-your-display` | `$339B` |
| `tidying-up-your-display-basic` | `$3579` |
| `tidying-up-your-display-mono` | `$33B4` |
| `tidying-up-your-display-mono-basic` | `$3592` |
| `tidying-up-your-display-sg6` | `$35B4` |
| `tidying-up-your-display-sg6-basic` | `$3792` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere as 3 linhas e a faixa de valores de cada nível,
  recalcula a soma certa, erra cartões de propósito,
  acerta pelo único cartão da soma, fecha a cota de 6 pelo
  teclado, joga uma rodada pelo joystick 1, acerta no
  difícil e perde as vidas errando cartões, além de cartão
  marcado, pausa, cota 10 e níveis:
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
