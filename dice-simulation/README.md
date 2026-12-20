# Dice Simulation — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 286 da frente ZX 81 - MC 1000. Dois dados grandes
esperam ocultos atrás de interrogações: palpite a faixa da
soma, role e veja as faces — enquanto a ficha cruza a mesa
para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Dice Simulation**, programa para **ZX81 1K** de
  ***The ZX81 Pocket Book***, de **Trevor Toms**, **Phipps
  Associates**, **1981**, **pp. 86–87** (sumário na p. 86);
- o corpo da edição confere a mecânica: o programa **rola
  dois dados e mostra as faces**; depois de cada rolagem,
  basta apertar uma tecla para rolar de novo — pensado para
  jogos de tabuleiro, sem perder os dados debaixo da mesa.

Anti-duplicado: slug `dice-simulation`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. **Dice Game**, **Bar Dice** e **Another Dice Game**
já convertidos são outros títulos, de outras fontes. A pasta
reservada `the-fox-and-the-wolf/` foi renomeada para
`dice-simulation/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra **dois dados ocultos** (interrogação) e
  **quatro cartões de palpite**: **2 A 6** (soma baixa),
  **7 CERTO**, **8 A 12** (soma alta) e **DUPLA**. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  **rola os dados** e revela as faces. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **A dupla vence a faixa:** se os dois dados saírem iguais,
  só o palpite **DUPLA** conta como acerto, mesmo que a soma
  caia numa faixa.
- **Nível fácil:** 30 s por rodada. **Normal:** 25 s.
  **Difícil:** 20 s.
- Acertar vale **50** na faixa, **100** no sete e **120** na
  dupla, mais **25 por nível** e os **segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  soma (“ERA SOMA …”).
- A **ficha** cruza o topo de tempos em tempos (aviso “FICHA
  VEM!”); se atravessar a mesa antes da sua rolagem, rouba
  **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o palpite da
  rodada e o tempo com os acertos (`TEMPO 9 OK 0`).

## Adaptações declaradas

- Do original vêm os **dois dados rolados com as faces
  mostradas** e rolar de novo a cada tecla. O palpite da
  faixa da soma em quatro cartões (com a dupla vencendo a
  faixa), os dados ocultos até confirmar, a ficha que rouba
  tempo, o relógio por rodada, pontos, vidas, cota e bônus
  são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/dice-simulation.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dice-simulation.wav` / `dice-simulation.cas` | `dice-simulation-basic.wav` / `dice-simulation-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dice-simulation-mono.wav` / `dice-simulation-mono.cas` | `dice-simulation-mono-basic.wav` / `dice-simulation-mono-basic.cas` |
| SG6 em blocos | `dice-simulation-sg6.wav` / `dice-simulation-sg6.cas` | `dice-simulation-sg6-basic.wav` / `dice-simulation-sg6-basic.cas` |

Na CG6, mesa verde sobre fundo azul, dados amarelos com
interrogação e pontos vermelhos, ficha e cursor vermelhos.
Na RG6, dados pretos sobre fundo branco, com interrogação e
pontos brancos. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos e os cartões em
fonte de blocos 3×5.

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
| `dice-simulation` | `$3234` |
| `dice-simulation-basic` | `$3412` |
| `dice-simulation-mono` | `$3208` |
| `dice-simulation-mono-basic` | `$33E6` |
| `dice-simulation-sg6` | `$31EB` |
| `dice-simulation-sg6-basic` | `$33C9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a ficha cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
