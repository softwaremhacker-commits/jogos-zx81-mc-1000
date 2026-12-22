# Gone Out, Bizzy, Back Soon — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 396 da frente ZX 81 - MC 1000. O capítulo de
sub-rotinas vira partida de leitura de fluxo: um programa
curto com **GOSUB**, **RETURN** e **STOP** aparece na
tela, a linha recém-executada fica marcada com **>** e o
jogador escolhe, entre quatro cartões, qual é a **próxima
linha executada** — seguir o GOSUB até a sub-rotina,
voltar pelo RETURN à linha seguinte à chamada e não cair
nas sub-rotinas depois do STOP.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goldsmith
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa/capítulo ZX81 confirmado ainda não convertido:

- **Gone Out, Bizzy, Back Soon**, capítulo **21** de
  **ZX81 BASIC Book**, de **Robin Norman** (Newnes,
  **1982**), páginas **70–72**;
- o corpo da edição confere a mecânica: o capítulo ensina
  sub-rotinas — **GOSUB n** vai à linha n, executa o que
  está lá e **RETURN** volta à linha seguinte ao GOSUB; o
  **STOP** cerca as sub-rotinas do programa principal para
  o fluxo não cair nelas; e o livro lista a ordem em que
  as linhas são executadas como exercício de leitura do
  programa. É essa ordem que a partida pergunta.

Anti-duplicado: slug `gone-out-bizzy-back-soon`, título e
fonte livro+capítulo+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e tudo
junto — livres (não há outro “bizzy”/“gone out”
convertido; *Useful Subroutines*, já convertido, é outro
capítulo de outro livro, sobre o destino do GOSUB).
Candidatos descartados na conferência por colisão de
variante: *Decision Maker Mark II* e *Simple Decision
Makers*/*Decision Maker*, *Number Crunching* e *Number
Cruncher*, *Lunar Landing* e *Lunar Lander*, *Jumping
Jack Rabbit* e *Jumping Jackrabbit*, *Rock Scissors
Paper* e *Scissors Paper Rock*, *Echochamber* e *Echo
Chamber*, *Number Guess* e *Guess the Number*. As irmãs
da 396 reivindicaram em paralelo outros substitutos
(`number-crunching` entre eles), sem colisão com este
título. A pasta reservada `cogitado-goldsmith-rat/` foi
renomeada para `gone-out-bizzy-back-soon/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do capítulo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra a listagem do programa (programa
  principal, `STOP` e sub-rotinas no fim), com a linha
  recém-executada marcada com **>** em destaque, e quatro
  cartões com números de linha. **O/P/A/Z** (ou as
  direções do joystick 1) move o cursor entre os cartões
  e **M** (ou fogo) marca a resposta. Erro ou tempo
  esgotado custa uma vida e mostra qual era a linha.
- **Nível:** fácil tem 1 sub-rotina e 25 s por rodada;
  normal tem 2 sub-rotinas chamadas em sequência e 20 s;
  difícil tem sub-rotina **aninhada** (a primeira chama a
  segunda) e 15 s. Os números das linhas variam a cada
  rodada.
- Acerto vale 100 pontos, mais 5 por segundo restante e
  10 por acerto da sequência. **Cota:** 6 acertos (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota, vidas e tempo
  restante da rodada.

## Adaptações declaradas

- O capítulo vira partida solo curta: programa sorteado
  por rodada (1 sub-rotina, 2 em sequência ou aninhada,
  conforme o nível), ponto do fluxo sorteado como linha
  executada, quatro cartões de próxima linha, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o GOSUB que sai para
  a sub-rotina, o RETURN que volta à linha seguinte à
  chamada, o STOP cercando as sub-rotinas e a pergunta
  pela ordem de execução das linhas.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/gone-out-bizzy-back-soon.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `gone-out-bizzy-back-soon.wav` / `gone-out-bizzy-back-soon.cas` | `gone-out-bizzy-back-soon-basic.wav` / `gone-out-bizzy-back-soon-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `gone-out-bizzy-back-soon-mono.wav` / `gone-out-bizzy-back-soon-mono.cas` | `gone-out-bizzy-back-soon-mono-basic.wav` / `gone-out-bizzy-back-soon-mono-basic.cas` |
| SG6 em blocos | `gone-out-bizzy-back-soon-sg6.wav` / `gone-out-bizzy-back-soon-sg6.cas` | `gone-out-bizzy-back-soon-sg6-basic.wav` / `gone-out-bizzy-back-soon-sg6-basic.cas` |

Na CG6, fundo azul, listagem e textos amarelos, linha
executada e destaques em vermelho. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (listagem,
  cartões e placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `gone-out-bizzy-back-soon` | `$2FED` |
| `gone-out-bizzy-back-soon-basic` | `$31CB` |
| `gone-out-bizzy-back-soon-mono` | `$3010` |
| `gone-out-bizzy-back-soon-mono-basic` | `$31EE` |
| `gone-out-bizzy-back-soon-sg6` | `$3119` |
| `gone-out-bizzy-back-soon-sg6-basic` | `$32F7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  move o cursor até o cartão certo e marca com M/fogo —
  fecha a cota de 6 pelo teclado, acerta pelo joystick 1
  (nível normal, 2 sub-rotinas) e perde as 3 vidas
  marcando o cartão errado, além de Q inerte, pausa, cota
  10 e níveis:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
