# Soccboss — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 373 da frente ZX 81 - MC 1000. Você é o técnico do
United, sob ameaça de demissão: compre e venda passes para
montar um time forte sem esvaziar o caixa e atinja a meta de
pontos da temporada.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Shepherd and the
Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Soccboss**, de **Graham Mitchell**, type-in **ZX81 1K** da
  seção **1K Corral**;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1983**, página **26**;
- o corpo da edição confere: a seção é a de jogos 1K para
  ZX81 (“1K ZX81 Games”), e o programa é dirigir um clube de
  futebol sob ameaça de demissão — o United enfrenta Wolves,
  QPR, Villa, Leeds e Spurs, com compra/venda de passe pelo
  valor, caixa, pontos e avaliação do técnico.

Anti-duplicado: slug `soccboss`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `socc boss`, `socc-boss`, `soccer boss` e
`soccerboss` — livres (existem apenas os jogos distintos
Soccer ZX81 e Star Soccer). A mesma página 26 da edição já
rendeu Catch a Star, Electronic Fence e Lucky Dice, programas
distintos da seção 1K. A pasta reservada
`cogitado-shepherd-rat/` foi renomeada para `soccboss/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 títulos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe a ação (**COMPRA**, **VENDE**, **JOGA**),
  **A/Z** escolhe o valor do passe (10, 20, 30, 40 ou 50) e
  **M** (ou fogo) executa. No joystick 1, as direções e o
  fogo fazem o mesmo. A linha de mensagem mostra a ação e o
  valor (`COMPRA $50`) ou o próximo adversário
  (`JOGA WOLVES`).
- Começa com **caixa de 100** e **força do time 20** (mínimo
  10, máximo 40). Comprar um passe de 10–50 soma **1–5 de
  força** e debita o valor do caixa; vender tira 1–5 de
  força e devolve o valor.
- **Temporada de 10 jogos** contra Wolves, QPR, Villa, Leeds
  e Spurs, em duas voltas. A força do adversário entra no
  placar de cada jogo: time bem mais forte vence, time bem
  mais fraco não vence. Vitória vale **3 pontos** na liga,
  empate **1**. A bilheteria entra no caixa a cada jogo
  (mais bônus por vitória) e os salários saem.
- **Meta da temporada:** 14/17/20 pontos conforme o nível,
  com adversários mais fortes no difícil. Atingir a meta
  fecha um **título** (+500 mais 10 por ponto da liga); não
  atingir custa uma vida — a demissão.
- **Cota:** 2 títulos (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, títulos/cota e vidas; as linhas de
  informação mostram o confronto (`UNITED X QPR`) e caixa,
  força e pontos/meta (`CX35 F30 P3/14`).

## Adaptações declaradas

- Do original vêm o técnico sob ameaça de demissão, o United
  contra Wolves, QPR, Villa, Leeds e Spurs e a compra/venda
  de passe pelo valor com caixa e pontos. A temporada de 10
  jogos, caixa inicial de 100, força de 10–40, passe somando
  1–5 de força, bilheteria e salários, meta de pontos por
  nível, cota de títulos, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/soccboss.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `soccboss.wav` / `soccboss.cas` | `soccboss-basic.wav` / `soccboss-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `soccboss-mono.wav` / `soccboss-mono.cas` | `soccboss-mono-basic.wav` / `soccboss-mono-basic.cas` |
| SG6 em blocos | `soccboss-sg6.wav` / `soccboss-sg6.cas` | `soccboss-sg6-basic.wav` / `soccboss-sg6-basic.cas` |

Na CG6, gramado verde, linhas, gols e textos amarelos,
arquibancada vermelha e jogadores azuis. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `soccboss` | `$34BA` |
| `soccboss-basic` | `$3698` |
| `soccboss-mono` | `$3452` |
| `soccboss-mono-basic` | `$3630` |
| `soccboss-sg6` | `$341B` |
| `soccboss-sg6-basic` | `$35F9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto técnico
  que lê caixa/força/pontos, compra passes até força 35 e
  joga a temporada — fecha a cota de 2 títulos pelo teclado
  e um título pelo joystick 1, além de compra/venda de passe
  de 10, jogo contra o Wolves com bilheteria, pausa, cota 3
  e derrota vendendo todo o time e perdendo as temporadas:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
