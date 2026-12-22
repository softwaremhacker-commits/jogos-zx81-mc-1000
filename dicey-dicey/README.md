# Dicey-Dicey — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 354 da frente ZX 81 - MC 1000. Vinte e um com
dados na mesa: trave a face girando no tempo certo e
feche a mão de exatamente 4 dados somando 21 exato —
nem mais, nem menos — enquanto o fiscal cruza o topo
para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Donkey and
the Dog"** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Dicey-Dicey** (seção "Twenty Ones"), de **Timothy
  Simpson**, type-in ZX81 em ***ZX Computing***,
  **outubro/novembro de 1985**, p. **114** — o índice de
  type-ins da revista o registra como jogo para ZX81 em
  BASIC, conferido no corpo do índice (não é Spectrum
  nem ZX80).

Anti-duplicado: slug `dicey-dicey`, variantes com e sem
hífen, título e fonte (revista + edição + página) foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres; é distinto dos jogos de dados
já convertidos (Dice-Jack, Dice Game, Bar Dice, Dice
Jack, Dice Simulation, Dice and Train, Another Dice
Game). A pasta reservada `cogitado-donkey-dog/` foi
renomeada para `dicey-dicey/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública (vinte e um com dados), com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 mãos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A **face do dado gira** no cartão **FACE** embaixo da
  mesa. **O/P** e **A/Z** alternam entre os cartões
  **TRAVA** e **TROCA** e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
  **TRAVA** soma a face que está girando. A mão tem
  **exatamente 4 dados** e só fecha com **21 exato**:
  passar de 21 estoura ("ESTOUROU") e fechar os 4 dados
  abaixo de 21 também custa uma vida. **TROCA** descarta
  a face atual e gira outra, com **2 trocas por mão**
  (só 1 no difícil).
- **Nível fácil:** face lenta e cartão **FALTA** mostrando
  quanto falta para 21, 30 s por mão. **Normal:** face
  média, cartão com a soma, 25 s. **Difícil:** face
  rápida, soma oculta ("SOMA ?") e só 1 troca, 20 s.
- Mão vencida vale **50 + 25 por nível + segundos
  restantes**. Estourar, fechar abaixo ou deixar o tempo
  acabar custa uma vida.
- O **fiscal** cruza o topo de tempos em tempos (aviso
  "FISCAL VEM!"); se chegar ao outro lado antes da mão
  fechar, rouba **5 s** do relógio.
- **Cota:** 6 mãos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, mãos/cota e vidas, o dado da
  vez (n/4), a soma, as trocas restantes e o tempo. Dois
  dados grandes ficam no centro da mesa, entre a pilha de
  dados e as fichas, com uma ficha passeando no topo.

## Adaptações declaradas

- Do original vêm o vinte e um com dados do título e da
  seção "Twenty Ones". Aqui a mão tem exatamente 4 dados
  e só fecha com 21 exato, a face gira na tela e o lance
  é travado no tempo certo, e o cartão TROCA descarta a
  face atual com trocas contadas — adaptações declaradas
  para dar habilidade e decisão ao lance.
- O fiscal que rouba tempo, o relógio por mão, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/dicey-dicey.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dicey-dicey.wav` / `dicey-dicey.cas` | `dicey-dicey-basic.wav` / `dicey-dicey-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dicey-dicey-mono.wav` / `dicey-dicey-mono.cas` | `dicey-dicey-mono-basic.wav` / `dicey-dicey-mono-basic.cas` |
| SG6 em blocos | `dicey-dicey-sg6.wav` / `dicey-dicey-sg6.cas` | `dicey-dicey-sg6-basic.wav` / `dicey-dicey-sg6-basic.cas` |

Na CG6, fundo azul, dados e cartões amarelos, fiscal e
detalhes vermelhos, mesa verde. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas, e a face girando redesenha só
  o cartão dela.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `dicey-dicey` | `$37C6` |
| `dicey-dicey-basic` | `$39A4` |
| `dicey-dicey-mono` | `$3755` |
| `dicey-dicey-mono-basic` | `$3933` |
| `dicey-dicey-sg6` | `$3759` |
| `dicey-dicey-sg6-basic` | `$3937` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a face girando e trava 6+6+6+3=21 para vencer as
  mãos, usa a troca, estoura com 6+6+6+6=24 de propósito,
  fecha mão curta com 1+1+1+1, espera o fiscal cruzar e
  roubar tempo, fecha a cota de 6 mãos pelo teclado,
  deixa o tempo esgotar, além de pausa, cota 10, nível
  difícil e derrota pelo joystick 1:
  - CG6: **112/112**;
  - RG6: **113/113** (checagem extra preto sobre branco);
  - SG6: **112/112**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
