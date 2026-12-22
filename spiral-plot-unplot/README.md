# Spiral Plot/Unplot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 389 da frente ZX 81 - MC 1000. A plotagem
vira partida em duas fases: primeiro **PLOT** — a pena
traça a **espiral inteira** em pontinhos — e depois
**UNPLOT** — a pena apaga **toda a pintura**, como o
programa original fazia com `PLOT` e `UNPLOT`. Pintura
fora da espiral é **mancha** vermelha e trava a fase:
a espiral só fecha sem nenhuma mancha, e 6 manchas —
ou o tempo esgotado — custam uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Thatcher
and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título —
só o conto. Pela regra de troca da frente, ele foi
substituído por um programa ZX81/TS1000 confirmado
ainda não convertido:

- **Spiral Plot/Unplot**, programa curto de **Tony
  Baker** no livro **Getting Acquainted With Your
  ZX81**, de Tim Hartnell (Creative Computing Press,
  **1982**), página **6**, na seção *Serious
  Applications*;
- o corpo da edição confere a mecânica: são programas
  curtos para demonstrar a capacidade de plotagem do
  ZX81 em modo SLOW, e o Spiral Plot/Unplot plota uma
  espiral com `PLOT` (laço `D=1`) e depois a apaga com
  `UNPLOT` (laço `D=2`) percorrendo o caminho inverso.

Anti-duplicado: slug `spiral-plot-unplot`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
as variantes `spiralplotunplot`, `spiral-plot` e
`unplot` — livres (*Overlapping Spirals* e *Square
Spiral* são outros programas já convertidos; *Sine
Curves* e *Sine/Cos*, da mesma seção do livro, também
são outros programas). A pasta reservada
`cogitado-thatcher-rat/` foi renomeada para
`spiral-plot-unplot/` só após confirmar que o destino
não existia e que as pastas irmãs da sequência 389
reivindicavam outros títulos (*high-flyer*, *racer* e
*sine-cos*).

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 7 espirais), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **tela de desenho 14×9** mostra a espiral em
  pontinhos. A pena começa no **centro**, **apagando**.
  **O/P/A/Z** (ou o joystick 1) move a pena; **D** põe no
  modo **desenha**, **R** volta ao modo **apaga** e **M**
  (ou fogo) **alterna** o modo — trocar de modo não pinta
  a célula atual; o rastro é ao mover. Desenhando, a pena
  pinta cada célula em que entra; apagando, apaga cada
  célula em que entra, inclusive pintura certa.
- **Fase PLOT:** pinte todas as células da espiral sem
  deixar mancha; ao fechar, ganha **50 pontos** e começa
  a **fase UNPLOT**, com a pena já em modo apaga: apague
  toda a pintura, também sem mancha. A espiral fecha
  valendo **100 pontos** mais o tempo restante. Célula
  certa pintada vale **10 pontos** na primeira vez e
  apagada no UNPLOT vale **5**, uma vez só por célula.
  **6 manchas** ao mesmo tempo, ou o **tempo esgotado**,
  custam **uma vida**: as manchas são limpas, a fase e a
  pintura certa ficam e o tempo recomeça.
- **Nível (A):** espiral de 2/2,5/3 voltas (cerca de
  44/48/62 células na primeira rodada) e tempo por
  espiral de 180/150/120 segundos (fácil/normal/difícil),
  para as duas fases juntas. O **giro inicial** da
  espiral avança um quarto de volta a cada rodada, então
  a ponta muda de lugar.
- **Cota:** 4 espirais (padrão) ou 7. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, espirais/cota e vidas; as
  linhas de informação mostram número da espiral, fase
  (`PLOT`/`UNPLOT`), tempo, quantas células faltam na
  fase e quantas manchas há.

## Adaptações declaradas

- O original era uma demonstração gráfica sem jogador: o
  computador plotava a espiral e depois a apagava com
  `UNPLOT` no caminho inverso. A pena que traça e apaga,
  os modos desenha/apaga, as manchas com limite de 6, o
  tempo por espiral, os níveis de voltas, o giro a cada
  rodada, as vidas, a cota de 4/7 espirais, os pontos e
  os bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm a espiral plotada
  e depois apagada com `UNPLOT`, aqui em células na tela
  14×9, com a fase UNPLOT livre para apagar em qualquer
  ordem.
- Na SG6 a tela vai em blocos (pontinho = espiral, bloco
  amarelo = pintado, vermelho = mancha, moldura azul =
  pena) e o placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/spiral-plot-unplot.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spiral-plot-unplot.wav` / `spiral-plot-unplot.cas` | `spiral-plot-unplot-basic.wav` / `spiral-plot-unplot-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spiral-plot-unplot-mono.wav` / `spiral-plot-unplot-mono.cas` | `spiral-plot-unplot-mono-basic.wav` / `spiral-plot-unplot-mono-basic.cas` |
| SG6 em blocos | `spiral-plot-unplot-sg6.wav` / `spiral-plot-unplot-sg6.cas` | `spiral-plot-unplot-sg6-basic.wav` / `spiral-plot-unplot-sg6-basic.cas` |

Na CG6, tela azul com espiral em pontinhos amarelos,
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
| `spiral-plot-unplot` | `$3392` |
| `spiral-plot-unplot-basic` | `$3570` |
| `spiral-plot-unplot-mono` | `$349D` |
| `spiral-plot-unplot-mono-basic` | `$367B` |
| `spiral-plot-unplot-sg6` | `$3457` |
| `spiral-plot-unplot-sg6-basic` | `$3635` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  espiral, pintura, fase e pena da memória e faz PLOT e
  UNPLOT célula a célula alternando desenha/apaga —
  mancha proposital fora da espiral com D e limpeza com
  R, cota de 4 espirais pelo teclado com vida extra na
  metade, pausa, cota 7, espiral pelo joystick 1 e
  derrota por manchas:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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
