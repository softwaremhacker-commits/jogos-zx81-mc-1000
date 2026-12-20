# Arithmetic with a Smile — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 298 da frente ZX 81 - MC 1000. A conta aparece no
placar (soma, subtração ou multiplicação): pise, um de cada
vez, no cartão da dezena e depois no da unidade da resposta,
entre os 4 dos cantos, desviando dos borrões que perseguem.
Cada acerto recompensa com um sorriso — "SORRIA! +100".

## Origem e troca declarada

O cogitado reservado da sequência era **"The Bald Knight"**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Arithmetic with a Smile**, de **George Repicky**, type-in
  **ZX80/ZX81/TS1000**;
- revista ***SYNC***, volume 2, número 5, edição de
  **setembro/outubro de 1982**, página **55**;
- a descrição pública confirma: treino de aritmética
  elementar em que o computador recompensa a resposta certa
  com um sorriso.

Anti-duplicado: slug `arithmetic-with-a-smile`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidato
descartado: Moonshot/Moon Shot, de *Sinclair Programs* de
junho de 1983, p. 39, é coluna Spectrum no corpo da edição,
não ZX81. A pasta reservada `the-bald-knight/` foi renomeada
para `arithmetic-with-a-smile/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
contas próprias e as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 contas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** anda para esquerda/direita, **A/Z** para cima/baixo
  e **M** (ou fogo) lança um giz. No joystick 1, as direções
  e o fogo fazem o mesmo.
- A arena é 20×10 com muros. A conta da rodada aparece no
  placar (ex.: `7+5=?`): pise no **cartão** certo entre os 4
  dos cantos, primeiro a **dezena** e depois a **unidade**
  da resposta, por **+100** cada e um sorriso. Ao acertar a
  dezena, a conta do placar já a inclui (`7+5=1?`). Cartão
  errado custa uma vida. Na SG6, os dígitos dos cartões
  aparecem no placar na ordem dos cantos (esquerda-cima,
  direita-cima, esquerda-baixo, direita-baixo), pois os
  blocos não mostram o algarismo.
- As 8 contas próprias misturam soma, subtração e
  multiplicação (`X`), sempre com resposta de dois
  algarismos.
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
- **Cota:** 6 contas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, contas/cota, vidas e HP, além da
  conta e do giz restante.

## Adaptações declaradas

- A arena 20×10 com muros, as 8 contas próprias, a escolha
  da dezena e da unidade um a um entre 4 cartões (cartão
  errado custa vida), os borrões, o giz teleguiado, a
  borracha, níveis, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente; do original vêm o treino
  de aritmética elementar e o sorriso de recompensa pelo
  acerto.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/arithmetic-with-a-smile.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `arithmetic-with-a-smile.wav` / `arithmetic-with-a-smile.cas` | `arithmetic-with-a-smile-basic.wav` / `arithmetic-with-a-smile-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arithmetic-with-a-smile-mono.wav` / `arithmetic-with-a-smile-mono.cas` | `arithmetic-with-a-smile-mono-basic.wav` / `arithmetic-with-a-smile-mono-basic.cas` |
| SG6 em blocos | `arithmetic-with-a-smile-sg6.wav` / `arithmetic-with-a-smile-sg6.cas` | `arithmetic-with-a-smile-sg6-basic.wav` / `arithmetic-with-a-smile-sg6-basic.cas` |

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
| `arithmetic-with-a-smile` | `$3D7A` |
| `arithmetic-with-a-smile-basic` | `$3F58` |
| `arithmetic-with-a-smile-mono` | `$3D28` |
| `arithmetic-with-a-smile-mono-basic` | `$3F06` |
| `arithmetic-with-a-smile-sg6` | `$3C4F` |
| `arithmetic-with-a-smile-sg6-basic` | `$3E2D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que lê
  a grade e as posições do herói/cartões/borrões, mata com o
  giz, pega a borracha que cura, completa a cota de contas
  escolhendo os cartões certos pelo teclado e uma conta pelo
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
