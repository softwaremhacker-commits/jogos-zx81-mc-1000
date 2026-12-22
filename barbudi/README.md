# Barbudi — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 310 da frente ZX 81 - MC 1000. Duas cartas giram
no feltro: pare cada uma no instante certo e some os
índices — 5 ou mais de 8 ganha a mão, menos de 4 ou 7
perde, o resto empata. O valor da mão cresce a cada mão;
quebre a banca antes de ficar sem fichas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Three Bulls”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Barbudi**, de **Tim Hartnell**, type-in **ZX81 1K**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, 1982), páginas **82–83**;
- o corpo do livro confere a mecânica: jogo de cartas
  baseado no jogo de dados Barbudi; o baralho só tem
  noves, dez, valetes, damas, reis e ases; o jogador tira
  duas cartas por mão, certas combinações ganham e outras
  perdem, o valor ganho ou perdido cresce conforme o jogo
  avança, e as fichas passam entre o jogador e a banca do
  ZX81 até uma das pilhas cair abaixo de 1.

Anti-duplicado: slug `barbudi`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres (Bar Dice, Blackjack e
Dice-Jack são outros jogos, já convertidos). A pasta
reservada `the-lion-and-the-three-bulls/` foi renomeada
para `barbudi/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 bancas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- As duas cartas giram em ciclo **9, T, J, Q, K, A**
  (índices 1 a 6; os naipes desenhados contam o índice).
  **M** (ou fogo) para a carta que está na tela — primeiro
  a da esquerda, depois a da direita. O fogo para a carta
  exibida, antes de ela avançar no quadro.
- **Soma dos índices:** **5 ou maior que 8 ganha** a mão,
  **menor que 4 ou 7 perde**, e **4, 6 ou 8 empata**
  (empate não move fichas e vale 5 pontos).
- O **valor da mão** é o número da mão, com teto de 12
  fichas, e passa da banca para você ao ganhar (20 mais
  10 por ficha em pontos) ou de você para a banca ao
  perder. Você começa cada banca com **30 fichas**.
- **Nível:** banca com **24/30/36 fichas** (30 é o valor
  do original), giro mais rápido e limite de **40/35/30
  mãos** por banca conforme o nível. Na SG6 o giro é mais
  lento, pois a tela de blocos redesenha mais devagar.
- **Meta:** zerar as fichas da banca quebra a banca
  (+300 pontos). Ficar sem fichas, ou sem mãos com a
  banca de pé, custa uma vida. São 3 vidas; na metade da
  cota ganha-se uma vida extra.
- **Cota:** 2 bancas (padrão) ou 3. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bancas/cota, vidas e mãos
  restantes (`T`); as linhas de informação mostram as
  fichas (`VOCE31 BANCA23`) e a mão (`MAO1 VALE1 A+A`), e
  a barra vermelha acompanha as suas fichas.

## Adaptações declaradas

- No original as cartas são sorteadas; aqui elas **giram
  e o jogador para cada uma**, habilidade de instante no
  lugar do sorteio puro — as combinações que ganham,
  perdem e empatam são as do type-in (soma 5 ou >8 ganha,
  <4 ou 7 perde, o resto empata).
- O valor da mão do original é metade do número da mão;
  aqui é o **número da mão, com teto de 12**, para a
  banca quebrar em partida curta.
- Níveis com banca de 24/30/36 fichas e giro mais rápido,
  limite de mãos por banca, cota de 2/3 bancas, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm o baralho só com
  9–A, as duas cartas por mão, as somas que ganham e
  perdem, o valor crescente e as fichas passando entre
  jogador e banca até uma pilha zerar.
- Controles do MC-1000 (M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/barbudi.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `barbudi.wav` / `barbudi.cas` | `barbudi-basic.wav` / `barbudi-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `barbudi-mono.wav` / `barbudi-mono.cas` | `barbudi-mono-basic.wav` / `barbudi-mono-basic.cas` |
| SG6 em blocos | `barbudi-sg6.wav` / `barbudi-sg6.cas` | `barbudi-sg6-basic.wav` / `barbudi-sg6-basic.cas` |

Na CG6, mesa azul, cartas e textos amarelos, fichas,
crupiê e barra vermelhos, feltro verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `barbudi` | `$3597` |
| `barbudi-basic` | `$3775` |
| `barbudi-mono` | `$34C2` |
| `barbudi-mono-basic` | `$36A0` |
| `barbudi-sg6` | `$353E` |
| `barbudi-sg6-basic` | `$371C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  para as cartas no A+A (soma 12, mão ganha), no T+A
  (soma 8, empate) e no 9+9 (soma 2, mão perdida), quebra
  a cota de 2 bancas pelo teclado e uma banca pelo
  joystick 1, além de pausa, cota 3 e derrota sem fichas
  no difícil:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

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
