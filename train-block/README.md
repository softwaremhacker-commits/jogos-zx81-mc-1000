# Train Block — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 321 da frente ZX 81 - MC 1000. O trem vem da
esquerda numa das quatro linhas: alinhe o para-choque da
direita com a linha dele e aperte o botão com o trem já
perto para pará-lo. Se três trens passarem, acabou.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Tree and the
Reed”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Train Block**, de **Ian Johnston** (Newmarket, Suffolk);
- revista ***Sinclair Programs***, edição de
  **julho/agosto de 1982**, página **14**;
- o corpo da edição confere a mecânica: um trem atravessa a
  tela da esquerda para a direita chegando em alturas
  variadas, e o objetivo é bloqueá-lo com um grande
  para-choque no lado direito da tela, movido para cima e
  para baixo (Q/A no original); quando o trem se aproxima do
  para-choque, é preciso apertar P para pará-lo; cada trem
  bloqueado soma um ao placar mostrado no para-choque, e o
  jogo termina quando três trens passam pelo para-choque.

Anti-duplicado: slug `train-block`, título, variantes com e
sem hífen e a fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/` —
livres (Train Race, já convertido, é outro jogo). Candidatos
descartados no corpo da mesma edição: Rainbow é de Spectrum;
Fire Brigade do sumário é Fire Escape no corpo, já convertido;
Cover the Box é o Shut the Box já convertido; Word Puzzler e
Memory Test são parecidos demais com já convertidos. A pasta
reservada `cogitado-tree-reed/` foi renomeada para
`train-block/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 trens parados), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **A/Z** sobe e desce o para-choque entre as **4 linhas**
  (no joystick 1, cima/baixo fazem o mesmo). **M** (ou fogo)
  para o trem — mas só com o trem já perto, da coluna 12 em
  diante, e com o para-choque alinhado na linha dele.
- Apertar cedo demais ou na linha errada só mostra o aviso
  (`CEDO DEMAIS!` / `LINHA ERRADA!`) e o trem continua vindo.
  Trem que passa do para-choque custa **1 das 3 vidas** — os
  três trens do original.
- Cada trem parado vale **100 pontos mais 5 por coluna**
  percorrida: parar no último instante vale mais. A velocidade
  é pelo nível (passo de 16/12/9 quadros por coluna) e sobe um
  ponto a cada 5 trens parados, até o passo mínimo de 5.
- **Cota:** 12 trens parados (padrão) ou 20. Na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, trens parados/cota e vidas; as
  linhas de informação mostram a linha do para-choque e a do
  trem (`LINHA 2 TREM 2`) e o passo atual (`PASSO 16 COTA 12`).

## Adaptações declaradas

- As alturas variadas do original viraram **4 linhas** com
  trilhos, sinais e nuvens; o para-choque sobe e desce com
  **A/Z** (o Q do original é o “baixo” do joystick 1 no
  MC-1000, por isso fica inerte no teclado) e o **P** de parar
  virou **M/fogo**, com a exigência declarada de o trem estar
  da coluna 12 em diante.
- Cota de 12/20 trens, níveis de velocidade que sobem a cada
  5 trens, pontos por coluna, vida extra na metade e bônus —
  acréscimos do padrão da frente para partida solo curta. Do
  original vêm o trem da esquerda em alturas variadas, o
  para-choque à direita que sobe e desce, o botão de parar com
  o trem perto, o placar de trens bloqueados e o fim quando
  três trens passam.
- Controles do MC-1000 (A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/train-block.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `train-block.wav` / `train-block.cas` | `train-block-basic.wav` / `train-block-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `train-block-mono.wav` / `train-block-mono.cas` | `train-block-mono-basic.wav` / `train-block-mono-basic.cas` |
| SG6 em blocos | `train-block-sg6.wav` / `train-block-sg6.cas` | `train-block-sg6-basic.wav` / `train-block-sg6-basic.cas` |

Na CG6, céu azul, trem e textos de informação vermelhos,
trilhos verdes, para-choque, sinais, nuvens e textos amarelos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos e os trilhos vermelhos para não brigarem de cor com o
trem no mesmo byte semigráfico.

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
| `train-block` | `$2D40` |
| `train-block-basic` | `$2F1E` |
| `train-block-mono` | `$2CFF` |
| `train-block-mono-basic` | `$2EDD` |
| `train-block-sg6` | `$2D27` |
| `train-block-sg6-basic` | `$2F05` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que alinha
  o para-choque na linha do trem e aperta o botão com ele
  perto — fecha a cota de 12 trens pelo teclado e para 2 pelo
  joystick 1, além de fogo cedo, linha errada, pausa, cota 20
  e derrota com três trens passando:
  - CG6: **82/82**;
  - RG6: **83/83** (checagem extra preto sobre branco);
  - SG6: **82/82**.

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
