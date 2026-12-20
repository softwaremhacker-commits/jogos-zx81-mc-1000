# Lose Your Shirt — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 274 da frente ZX 81 - MC 1000. Poquer de 5 cartas
contra o computador: aposte, troque até 3 cartas, aposte de
novo e mostre a mão — vença a cota de mãos antes de perder a
banca e a camisa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Trumpeter Taken
Prisoner”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Lose Your Shirt!**, de **Steven Weston**;
- revista ***Sinclair Programs***, edição de **fevereiro de
  1985**, página **56**;
- o corpo da edição foi conferido: versão computadorizada do
  poquer para o **ZX81 16K**, em que o computador distribui 5
  cartas para o jogador e 5 para si, o jogador aposta após ver
  as cartas, troca cartas e valem as combinações usuais
  (pares, sequência, flush etc.). Não é type-in de Spectrum —
  a descrição diz expressamente “written for the 16K ZX-81 by
  Steven Weston”.

Anti-duplicado: slug `lose-your-shirt`, título, autor e fonte
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livre (o `poker` da sequência 21 é outro jogo, de outra
fonte; na mesma edição de fevereiro de 1985, Marbles, de Katy
Cameron, foi evitado por colidir com o `marbles` já
convertido). A pasta reservada
`the-trumpeter-taken-prisoner/` foi renomeada para
`lose-your-shirt/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 mãos vencidas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Banca inicial de **100**, ante de **5** por mão. Na fase de
  aposta, **O/P** escolhem o valor (0, 5, 10, 20 ou 40) e
  **M** (ou fogo) confirma; o computador paga ou corre
  conforme a força da mão dele e o nível — se correr, você
  leva o pote.
- Na troca, **O/P** movem o cursor, **M** marca/desmarca até
  **3 cartas** e **Z** (baixo no joystick) confirma a troca.
- Segunda aposta e showdown: as cartas do computador são
  reveladas e a melhor mão leva o pote (par, dois pares,
  trinca, sequência, flush, full house, quadra, straight
  flush, com desempate por valores). Com mão forte, o
  computador pode aumentar +10 na aposta final.
- Banca zerada custa uma vida e repõe 50. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, mãos vencidas/cota, vidas, banca,
  número da mão, pote e aposta escolhida; a barra acompanha a
  banca.

## Adaptações declaradas

- Apostas fechadas (0/5/10/20/40) antes e depois da troca, em
  vez do valor livre digitado do original; o computador paga,
  corre ou aumenta por força de mão e nível, sem a rodada
  completa de raises do poquer de mesa.
- Cota de mãos vencidas, vidas, níveis, pontos e bônus são
  acréscimos do padrão da frente; o original é a partida de
  poquer contra o computador com banca e apostas.
- Controles do MC-1000 (O/P, M, Z ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/lose-your-shirt.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `lose-your-shirt.wav` / `lose-your-shirt.cas` | `lose-your-shirt-basic.wav` / `lose-your-shirt-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `lose-your-shirt-mono.wav` / `lose-your-shirt-mono.cas` | `lose-your-shirt-mono-basic.wav` / `lose-your-shirt-mono-basic.cas` |
| SG6 em blocos | `lose-your-shirt-sg6.wav` / `lose-your-shirt-sg6.cas` | `lose-your-shirt-sg6-basic.wav` / `lose-your-shirt-sg6-basic.cas` |

Na CG6, feltro verde, cartas amarelas com naipes vermelhos e
azuis e versos azuis. Na RG6, cartas pretas sobre fundo
branco. Na SG6, cartas amarelas em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as cartas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `lose-your-shirt` | `$3977` |
| `lose-your-shirt-basic` | `$3B55` |
| `lose-your-shirt-mono` | `$3970` |
| `lose-your-shirt-mono-basic` | `$3B4E` |
| `lose-your-shirt-sg6` | `$399F` |
| `lose-your-shirt-sg6-basic` | `$3B7D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que aposta
  o máximo para fazer o computador correr e vencer a cota pelo
  teclado e uma mão pelo joystick 1, além de pausa, cota 10 e
  derrota drenando a banca com troca das melhores cartas:
  - CG6: **81/81**;
  - RG6: **82/82** (checagem extra preto sobre branco);
  - SG6: **81/81**.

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
