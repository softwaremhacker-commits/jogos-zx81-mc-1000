# Random Rectangles — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 380 da frente ZX 81 - MC 1000. O retângulo
aleatório vira partida: o **contorno** de um retângulo de
tamanho e posição sorteados aparece em pontinhos e a sua
pena precisa **traçar o perímetro inteiro**, voltando ao
canto inicial, deixando rastro no modo desenha e apagando
no modo apaga. Pintura fora do contorno é **mancha**
vermelha: o retângulo só fecha sem nenhuma mancha, e 6
manchas — ou o tempo esgotado — custam uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Weaver and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Random Rectangles**, programa **ZX81 1K** número **1**
  do Apêndice 3 (*Programs for the ZX81*) de ***ZX81
  BASIC Book***, de **Robin Norman**, editora **Newnes
  Microcomputer Books**, **1982**, página **122**;
- o corpo do livro confere a mecânica: o programa usa
  cerca de **2/3 da tela** para desenhar uma **série
  ilimitada de retângulos de tamanho e posição
  aleatórios**, só o contorno, a partir dos cantos
  opostos sorteados.

Anti-duplicado: slug `random-rectangles`, título e fonte
livro+programa+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `randomrectangles` e `random rectangle` —
livres. *Bar Chart* (ZX Computing) e o *Random Bar Chart*
(programa 3 do mesmo livro) são outros programas. A pasta
reservada `cogitado-weaver-rat/` foi renomeada para
`random-rectangles/` só após confirmar que o destino não
existia e que as pastas irmãs da sequência 380 ainda
estavam com os nomes de cogitado, sem reivindicar o
título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 7 retângulos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **tela de desenho 14×9** (cerca de 2/3 da tela, como
  no original) mostra o contorno do retângulo sorteado em
  pontinhos. A pena começa no **canto superior esquerdo**
  do retângulo, **apagando**. **O/P/A/Z** (ou o joystick
  1) move a pena; **D** põe no modo **desenha**, **R**
  volta ao modo **apaga** e **M** (ou fogo) **alterna** o
  modo — trocar de modo não pinta a célula atual; o
  rastro é ao mover, então é preciso dar a volta e
  **voltar ao canto** para fechar o traço. Desenhando, a
  pena pinta cada célula em que entra; apagando, apaga
  cada célula em que entra, inclusive pintura certa.
- Célula do contorno pintada vale **10 pontos** na
  primeira vez. Pintura fora do contorno — inclusive no
  interior do retângulo — é **mancha** (vermelha na
  CG6/SG6, emoldurada com ponto na RG6). O retângulo
  fecha quando **todo o perímetro está pintado e não
  sobra mancha**, valendo **100 pontos** mais o tempo
  restante. **6 manchas** ao mesmo tempo, ou o **tempo
  esgotado**, custam **uma vida**: as manchas são limpas,
  a pintura certa fica e o tempo recomeça.
- **Nível (A):** tamanho sorteado do retângulo de
  5–8×3–5 / 7–11×4–7 / 9–13×6–8 células e tempo por
  retângulo de 120/90/60 segundos
  (fácil/normal/difícil), sempre em posição aleatória
  dentro da tela de desenho.
- **Cota:** 4 retângulos (padrão) ou 7. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, retângulos/cota e vidas; a
  linha de informação mostra número e tamanho do
  retângulo (largura×altura), tempo, quantas células
  faltam e quantas manchas há.

## Adaptações declaradas

- O original era uma demonstração gráfica sem jogador: o
  computador desenhava retângulos aleatórios sem parar.
  A pena que traça o contorno, os modos desenha/apaga, as
  manchas com limite de 6, o tempo por retângulo, os
  níveis de tamanho, as vidas, a cota de 4/7 retângulos,
  os pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm a tela de
  desenho ocupando cerca de 2/3 da tela e o retângulo de
  tamanho e posição aleatórios desenhado só pelo
  contorno.
- Na SG6 a tela vai em blocos (pontinho = contorno, bloco
  amarelo = pintado, vermelho = mancha, moldura azul =
  pena) e o placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/random-rectangles.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `random-rectangles.wav` / `random-rectangles.cas` | `random-rectangles-basic.wav` / `random-rectangles-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `random-rectangles-mono.wav` / `random-rectangles-mono.cas` | `random-rectangles-mono-basic.wav` / `random-rectangles-mono-basic.cas` |
| SG6 em blocos | `random-rectangles-sg6.wav` / `random-rectangles-sg6.cas` | `random-rectangles-sg6-basic.wav` / `random-rectangles-sg6-basic.cas` |

Na CG6, tela azul com contorno em pontinhos amarelos,
pintura amarela, mancha vermelha e pena emoldurada de
vermelho. Na RG6, pontinhos e pintura pretos sobre fundo
branco, mancha emoldurada com ponto. Na SG6, a tela em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da tela
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `random-rectangles` | `$3035` |
| `random-rectangles-basic` | `$3213` |
| `random-rectangles-mono` | `$3140` |
| `random-rectangles-mono-basic` | `$331E` |
| `random-rectangles-sg6` | `$30FA` |
| `random-rectangles-sg6-basic` | `$32D8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  contorno, pintura e pena da memória e traça os
  retângulos célula a célula alternando desenha/apaga —
  mancha proposital no interior com D e limpeza com R,
  cota de 4 retângulos pelo teclado com vida extra na
  metade, pausa, cota 7, retângulo pelo joystick 1 e
  derrota por manchas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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
