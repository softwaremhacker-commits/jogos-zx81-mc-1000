# Flash Counting — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 579 da frente ZX 81 - MC 1000. Quadrados piscam
na tela e somem num instante: estime quantos eram, sem
contar um a um, e feche a rodada com taxa de acerto de
80% ou mais.

## Origem e troca declarada

O cogitado reservado da sequência era **“Rainiermen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente,
ele foi substituído por um type-in ZX81 confirmado ainda
não convertido:

- **Flash Counting**, de **Dave Lawrence**, type-in
  **ZX81** na seção Open Forum da revista ***Popular
  Computing Weekly***, edição de **27 de maio de 1982**,
  página **16**;
- o corpo da edição confere a mecânica: o programa
  mostra um número aleatório de quadrados pretos na
  metade de cima da tela, em padrão aleatório; depois de
  poucos momentos eles são removidos e o jogador estima
  quantos foram mostrados; a cada tentativa o computador
  dá o número correto e, após 10 tentativas, mostra a
  taxa de sucesso — iniciante mira cerca de 80%, quem já
  praticou chega a 95%.

Anti-duplicado: slug `flash-counting`, título e variantes
com e sem hífen e fonte revista+edição+página foram
conferidos nos três catálogos, em `repo/` e em todas as
pastas `sequencia-*/` das três faixas — livres.
Candidatos descartados por já convertidos ou por não
serem ZX81 no corpo da edição: Diagono, Slug Slither,
Fruit Collector, Resistor, Mini Bingo (o mesmo
type-in do “ZX Bingo”), Weather Report, Chase, Space
Taxi e BOLEX (já convertidos) e House of Horrors (o
corpo da SYNC mostra que é de ZX80). A pasta reservada
`cogitado-rainiermen-apprentice-rat/` foi renomeada para
`flash-counting/` logo ao decidir o substituto, após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 rodadas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Os quadrados aparecem espalhados numa grade de 20×8 e
  somem logo em seguida. Ajuste o **chute** com **O/P**
  (de 1 em 1) e **A/Z** (de 10 em 10) e confirme com
  **M** (ou fogo). No joystick 1, as direções e o fogo
  fazem o mesmo. A barra vermelha embaixo acompanha o
  chute e as linhas de informação mostram o flash
  (`FLASH 3/10`), a taxa até aqui, o chute e o erro
  acumulado.
- **Níveis (A):** fácil, 8–25 quadrados com exposição
  mais longa; normal, 15–45; difícil, 30–70 com
  exposição curta. O chute começa no meio da faixa.
- **Pontos por flash:** exato vale 100, erro de 1 vale
  70, erro de até 3 vale 40, erro de até 6 vale 15 e
  erro maior não pontua. A taxa de cada flash é
  100 menos o erro percentual; ao confirmar, a tela
  mostra quantos eram (`ERAM 23 TAXA 96`).
- **Rodada:** 10 flashes, como no original. Taxa média
  de **80% ou mais** vence a rodada (+200 mais a taxa);
  abaixo disso, custa uma vida. São 3 vidas; na metade
  da cota ganha-se uma vida extra.
- **Cota:** 2 rodadas vencidas (padrão) ou 3. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, rodadas/cota e vidas.

## Adaptações declaradas

- Os quadrados pretos da metade de cima da tela do
  ZX81 viraram quadrados coloridos numa grade de 20×8,
  com faixas de quantidade e tempos de exposição por
  nível, chute ajustável por teclas/joystick em vez de
  digitar o número, barra do chute, pontos por
  proximidade, rodadas vencidas pela taxa de 80%,
  cota de 2/3 rodadas, vidas e bônus — acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm o flash de quadrados em número e padrão
  aleatórios, a estimativa sem contar um a um, o número
  certo a cada tentativa, as 10 tentativas e a taxa de
  sucesso com a meta de 80%.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/flash-counting.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `flash-counting.wav` / `flash-counting.cas` | `flash-counting-basic.wav` / `flash-counting-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `flash-counting-mono.wav` / `flash-counting-mono.cas` | `flash-counting-mono-basic.wav` / `flash-counting-mono-basic.cas` |
| SG6 em blocos | `flash-counting-sg6.wav` / `flash-counting-sg6.cas` | `flash-counting-sg6-basic.wav` / `flash-counting-sg6-basic.cas` |

Na CG6, fundo azul, quadrados e textos amarelos, barra
do chute e destaques vermelhos. Na RG6, desenhos pretos
sobre fundo branco, como os quadrados pretos do
original. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `flash-counting` | `$3044` |
| `flash-counting-basic` | `$3222` |
| `flash-counting-mono` | `$2FEC` |
| `flash-counting-mono-basic` | `$31CA` |
| `flash-counting-sg6` | `$301B` |
| `flash-counting-sg6-basic` | `$31F9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o alvo, ajusta o chute pelas teclas e confirma —
  chute exato e erro de 1, duas rodadas vencidas pelo
  teclado fechando a cota, uma rodada pelo joystick 1,
  pausa, cota 3 e derrota por taxa abaixo de 80:
  - CG6: **81/81**;
  - RG6: **82/82** (checagem extra preto sobre branco);
  - SG6: **81/81**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
