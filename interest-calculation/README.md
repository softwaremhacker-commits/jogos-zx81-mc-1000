# Interest Calculation — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 311 da frente ZX 81 - MC 1000. O banco mostra o
capital, a taxa anual e o prazo: ajuste o palpite do total
final com juros compostos — juro sobre juro, ano a ano — e
confirme antes que o cofre feche.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion in Love”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
distinta confirmada desse título — só a fábula; o substituto
anterior do mesmo cogitado, Letter Krazy, já consta do
catálogo e não foi repetido. Pela regra de troca da frente,
ele foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Interest Calculation**, type-in **ZX81**;
- revista ***Sinclair User***, edição de **agosto de 1982**,
  página **37** (sumário da edição: todos os programas para
  ZX81, salvo indicação contrária; autor não localizado no
  sumário).

Anti-duplicado: slug `interest-calculation`, título, variantes
`interest`/`compound interest` e a fonte revista+edição+página
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Space Shuttle e o Shuttle da mesma
edição são outros programas. A pasta reservada
`the-lion-in-love/` foi renomeada para `interest-calculation/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A linha de informação mostra **CAP** (capital), **T** (taxa
  anual) e os **anos**; a outra mostra o **palpite** e a
  tentativa (T1/3 a T3/3). **O/P** muda o palpite de 10 em
  10, **A/Z** de 100 em 100 (o marcador anda pelo gráfico de
  barras ano a ano) e **M** (ou fogo) confirma: a moeda corre
  até o palpite. No joystick 1, as direções e o fogo fazem o
  mesmo.
- O total certo é o capital com **juros compostos**: a cada
  ano soma-se a taxa sobre o saldo, arredondando o resultado
  final à dezena (exemplo da ajuda: 100 à taxa 10 por 2 anos
  vira 110, depois 121).
- **Níveis:** fácil, capital de 100 a 500, taxa 5 ou 10, 2 a
  3 anos e tolerância de 50; normal, capital de 200 a 800,
  taxa 10 ou 15, 3 a 4 anos e tolerância de 30; difícil,
  capital de 500 a 1000, taxa 15 ou 20, 4 a 5 anos e
  tolerância de 10.
- Errar devolve **BAIXO DEMAIS!** ou **ALTO DEMAIS!** e uma
  nova chance no mesmo capital. Na **terceira errada**, o
  cofre fecha sobre o total certo, a resposta é mostrada e
  custa uma vida.
- **Pontos:** acerto vale 120 menos o erro, menos 25 por
  tentativa extra (mínimo 40).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do título vêm o cálculo de juros sobre capital, taxa e
  prazo; a forma de jogo — palpite ajustável de 50 a 3000 em
  vez de resposta digitada, três chances com dica baixo/alto,
  tolerância por nível, gráfico de barras ano a ano, banco,
  moeda, cofre, pontos, vidas, níveis, cota e bônus — é
  acréscimo do padrão da frente para partida solo curta.
- O total certo usa juros compostos com truncamento anual em
  inteiros e arredondamento final à dezena, para o palpite em
  passos de 10 poder acertar em cheio; a combinação
  capital+taxa+anos não se repete em rodadas seguidas.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/interest-calculation.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `interest-calculation.wav` / `interest-calculation.cas` | `interest-calculation-basic.wav` / `interest-calculation-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `interest-calculation-mono.wav` / `interest-calculation-mono.cas` | `interest-calculation-mono-basic.wav` / `interest-calculation-mono-basic.cas` |
| SG6 em blocos | `interest-calculation-sg6.wav` / `interest-calculation-sg6.cas` | `interest-calculation-sg6-basic.wav` / `interest-calculation-sg6-basic.cas` |

Na CG6, céu azul, banco e moeda amarelos com telhado e
marcador vermelhos, barras verdes do saldo ano a ano. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só o marcador, a moeda, as barras e
  as linhas de informação alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `interest-calculation` | `$3067` |
| `interest-calculation-basic` | `$3245` |
| `interest-calculation-mono` | `$308B` |
| `interest-calculation-mono-basic` | `$3269` |
| `interest-calculation-sg6` | `$3143` |
| `interest-calculation-sg6-basic` | `$3321` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  capital, taxa e anos, calcula os juros compostos, ajusta o
  palpite e confirma — erra baixo e alto antes de acertar na
  terceira, fecha a cota de 6 pelo teclado e acerta pelo
  joystick 1, além de limite do palpite, pausa, cota 10,
  níveis e derrota por três cofres fechados:
  - CG6: **109/109**;
  - RG6: **110/110** (checagem extra preto sobre branco);
  - SG6: **109/109**.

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
