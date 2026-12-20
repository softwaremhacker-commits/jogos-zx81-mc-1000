# Arithmetic Series Quiz — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 277 da frente ZX 81 - MC 1000. A série aparece no
placar sem os dois últimos números: descubra os dois próximos
termos e pise, um de cada vez, no cartão certo entre os 4 dos
cantos, desviando dos borrões que perseguem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Youth and the
Swallow”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Arithmetic Series Quiz**, type-in **ZX80/ZX81/TS1000**
  (autor não consta no índice nem na página do artigo
  consultado);
- revista ***SYNC***, volume 2, número 5, edição de
  **setembro/outubro de 1982**, página **56**;
- a descrição pública confirma: a série é impressa sem os
  dois últimos números, o jogador deve descobrir os dois
  próximos números e, se não acertar em duas tentativas, a
  resposta é dada. O programa cabia em 1K no ZX80 e exigia
  mais de 1K no ZX81.

Anti-duplicado: slug `arithmetic-series-quiz`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` (1.108 slugs),
incluindo variantes de grafia com e sem hífen — livres.
Candidatos descartados por o corpo da edição provar outra
coisa incluíram Weather Forecast de *Sinclair Programs* de
outubro de 1984 (no corpo é Weather Predictor, já
convertido), Wolf Attack, Harriet Dodges the Spiders, Trap,
Thirst e Tank Battle (Spectrum, maio de 1984), Shore Battery
e Harvester (Spectrum, junho de 1984) e Rolling Stone (no
corpo, Rolling Stones, já convertido). A pasta reservada
`the-youth-and-the-swallow/` foi renomeada para
`arithmetic-series-quiz/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada — nem as
séries do original: a mecânica foi recriada a partir do título
e da descrição pública, com séries próprias e as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 séries), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** anda para esquerda/direita, **A/Z** para cima/baixo
  e **M** (ou fogo) lança um giz. No joystick 1, as direções
  e o fogo fazem o mesmo.
- A arena é 20×10 com muros. A série da rodada aparece no
  placar (ex.: `1-3-5-1-3 G9`): descubra os **dois próximos
  termos** e pise no **cartão** certo entre os 4 dos cantos,
  um termo de cada vez, por **+100** cada. Ao acertar o
  primeiro, a série do placar desliza e já inclui esse termo
  para ajudar no segundo. Cartão errado custa uma vida. Na
  SG6, os dígitos dos cartões aparecem no placar na ordem dos
  cantos (esquerda-cima, direita-cima, esquerda-baixo,
  direita-baixo), pois os blocos não mostram o algarismo.
- As séries são curtas e de um algarismo (ciclos e padrões
  alternados, ex.: `9-7-5-9-7` → 5, 9).
- Os **borrões** (vermelhos) perseguem o herói. O contato
  tira HP conforme o nível e o borrão fica atordoado um
  tempo; HP zerado custa uma vida (a vida nova repõe o HP e
  dá +4 giz).
- O **giz** é um projétil teleguiado que persegue o borrão
  mais perto e o mata por **+50**; o giz é limitado (começa
  com 8).
- A **borracha** (verde) aparece de tempos em tempos:
  pegá-la cura **+8 HP** (até 30) e repõe **+2 giz**, por
  **+25** pontos.
- Níveis: fácil tem 2 borrões lentos, normal 3 e difícil 4
  rápidos, e o dano do contato cresce com o nível.
- **Cota:** 6 séries (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, séries/cota, vidas e HP, além da
  série e do giz restante.

## Adaptações declaradas

- A arena 20×10 com muros, as 8 séries próprias de um
  algarismo, a escolha dos dois próximos termos um a um entre
  4 cartões (cartão errado custa vida, em vez das duas
  tentativas com resposta dada do original), os borrões, o
  giz teleguiado, a borracha, níveis, vidas, cota, pontos e
  bônus são acréscimos do padrão da frente; do original vêm a
  série impressa sem os dois últimos números e o desafio de
  descobrir os dois próximos termos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/arithmetic-series-quiz.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `arithmetic-series-quiz.wav` / `arithmetic-series-quiz.cas` | `arithmetic-series-quiz-basic.wav` / `arithmetic-series-quiz-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arithmetic-series-quiz-mono.wav` / `arithmetic-series-quiz-mono.cas` | `arithmetic-series-quiz-mono-basic.wav` / `arithmetic-series-quiz-mono-basic.cas` |
| SG6 em blocos | `arithmetic-series-quiz-sg6.wav` / `arithmetic-series-quiz-sg6.cas` | `arithmetic-series-quiz-sg6-basic.wav` / `arithmetic-series-quiz-sg6-basic.cas` |

Na CG6, sala azul, herói e cartões amarelos, borrões
vermelhos e muros/borracha verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, herói/cartões/giz amarelos,
borrões vermelhos, muros azuis e borracha verde em blocos
sobre fundo preto, com o placar também em blocos.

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
| `arithmetic-series-quiz` | `$3D9D` |
| `arithmetic-series-quiz-basic` | `$3F7B` |
| `arithmetic-series-quiz-mono` | `$3D4B` |
| `arithmetic-series-quiz-mono-basic` | `$3F29` |
| `arithmetic-series-quiz-sg6` | `$3C72` |
| `arithmetic-series-quiz-sg6-basic` | `$3E50` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que lê
  a grade e as posições do herói/cartões/borrões, mata com o
  giz, pega a borracha que cura, completa a cota de séries
  escolhendo os cartões certos pelo teclado e uma série pelo
  joystick 1, além de cartão errado, combate até perder vida,
  pausa, cota 10 e derrota:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
