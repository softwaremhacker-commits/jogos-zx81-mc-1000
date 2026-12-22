# Snake Trap — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 354 da frente ZX 81 - MC 1000. Cobra contra
cobra no jardim: coma as maçãs para crescer e fechar a
armadilha — ou deixe a cobra rival sem saída — sem bater
no muro, nas pedras, no próprio corpo ou na rival.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Snake and the
Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Snake Trap**, de **Pete Cooke**, type-in para **ZX81**;
- publicado na ***ZX Computing*** de **junho/julho de
  1984**, **p. 129** (o índice de type-ins da revista lista
  Snake Trap, Pete Cooke, Jun/Jul'84 p.129, jogo ZX81 em
  BASIC; o corpo da edição foi conferido: “chase game” com
  a cobra do jogador contra a cobra do computador, comida,
  muros e escolha de nível);
- distinto de **Snake**, **Snakebite**, **Snake Bytes** e
  **Snakes and Ladders**, já convertidos nesta frente —
  título, autor e fonte são outros.

Anti-duplicado: slug `snake-trap`, título e fonte
(revista + edição + página) foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen (`snaketrap`) — livres.
A pasta reservada `cogitado-snake-cat/` foi renomeada para
`snake-trap/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 armadilhas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- No jardim de 20×10, a cobra anda sozinha: **O/P** e
  **A/Z** (ou o joystick 1) viram a cabeça, sem ré, e **M**
  (ou o fogo) faz correr mais enquanto segurado.
- **Maçã** vale 10 e cresce 1; **ovo dourado** vale 30 e
  cresce 2. Comer o alvo de maçãs da rodada fecha a
  armadilha: 100 pontos mais os segundos restantes.
- A **cobra rival** anda sozinha, vira ao bater (com um
  toque de acaso), também come e cresce. Se ela ficar
  **sem saída**, a armadilha fecha com 100 pontos mais os
  segundos restantes.
- Bater no muro, em pedra, no próprio corpo ou na rival
  custa uma vida e o jardim recomeça. Se o tempo acabar, a
  **maior cobra** vence a rodada; se não for a sua, custa
  uma vida.
- **Nível fácil:** alvo de 5 maçãs, rival de tamanho 8,
  90 s por jardim. **Normal:** 7 maçãs, rival 11, 75 s.
  **Difícil:** 9 maçãs, rival 14, 60 s — e o passo das
  cobras é mais rápido a cada nível. A cada jardim as
  pedras mudam de desenho.
- **Cota:** 3 armadilhas (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, armadilhas/cota e vidas, o
  jardim da vez e o tempo, e embaixo maçãs que faltam,
  tamanhos das duas cobras e maçãs comidas.

## Adaptações declaradas

- Do original vêm o duelo de cobras, a comida, os muros e
  o nível; o jardim com pedras, o ovo dourado, o alvo de
  maçãs como forma de fechar a armadilha, o bônus por
  deixar a rival sem saída, o desempate por tamanho no
  tempo esgotado e o correr com M são recriação desta
  conversão, declarados como adaptação.
- São acréscimos do padrão da frente: níveis com alvo,
  tamanho da rival e tempo próprios, pontos, vidas, cota
  e bônus.
- Controles do MC-1000 (O/P/A/Z + M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/snake-trap.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `snake-trap.wav` / `snake-trap.cas` | `snake-trap-basic.wav` / `snake-trap-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `snake-trap-mono.wav` / `snake-trap-mono.cas` | `snake-trap-mono-basic.wav` / `snake-trap-mono-basic.cas` |
| SG6 em blocos | `snake-trap-sg6.wav` / `snake-trap-sg6.cas` | `snake-trap-sg6-basic.wav` / `snake-trap-sg6-basic.cas` |

Na CG6, jardim verde, cobra do jogador amarela, rival e
maçã vermelhas, muro e pedras azuis. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células que podem mudar
  (cabeças, caudas e comida) são redesenhadas a cada
  quadro.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `snake-trap` | `$3DAD` |
| `snake-trap-basic` | `$3F8B` |
| `snake-trap-mono` | `$3DA1` |
| `snake-trap-mono-basic` | `$3F7F` |
| `snake-trap-sg6` | `$3BC7` |
| `snake-trap-sg6-basic` | `$3DA5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade e as posições, busca a comida por BFS desviando
  das duas cobras, come maçã, bate e perde vida, fecha a
  cota de 3 armadilhas pelo teclado, confere cota 5,
  pausa, nível difícil e derrota pelo joystick 1 batendo
  até zerar as vidas:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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
