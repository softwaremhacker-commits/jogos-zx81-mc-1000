# Arrays — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 394 da frente ZX 81 - MC 1000. A matriz do
livro, `DIM A(5,6)`, vira partida: a grade de **5 linhas
por 6 colunas** (30 elementos, de `A(1,1)` a `A(5,6)`)
pede um elemento por rodada, e o jogador leva o cursor
até ele e marca — lembrando que `A(3,4)` não é `A(4,3)`.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mercer and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Arrays**, de **Tim Hartnell**, no livro **Making the
  Most of Your ZX81** (Reston, **1981**), páginas
  **47–52**;
- o corpo da edição confere a mecânica: o `DIM A(15)` com
  a lista `A(1)` a `A(15)`, a matriz multidimensional
  `DIM A(5,6)` com elementos `A(1,1)`, `A(1,2)` etc.,
  `A(3,4)` diferente de `A(4,3)`, o programa `DIM A(10)`
  com `A(J) = 2*J` (de `A(1) = 2` a `A(10) = 20`) e o erro
  de subscrito fora da faixa ao pedir elemento além do
  dimensionado.

Anti-duplicado: slug `arrays`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`array` e com espaço — livres. Candidatos descartados na
conferência: *Simple Decision Makers* e *Strings and
Ladders* (reivindicados por irmãs da mesma sequência 394),
*Slot/Fruit Machines* (colide com `slot-machine` e
`fruit-machine`), *Decision Maker — Mark II* (variante do
`decision-maker` já convertido), *Number Crunching*
(vizinho do `number-cruncher`), *Lunar Landing* (vizinho
do `lunar-lander`) e *High Noon at the Old Intergalactic*
(vizinho do `high-noon`). As irmãs da 394 reivindicaram
`simple-decision-makers`, `magic-roundabout` e
`high-noon-at-the-old-intergalactic`, sem colisão com
este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo. Os programas de caça do
capítulo (*Dim Spider*, *Dimmer Spider*, *Pesky Piksy*)
não foram usados — *Pesky Piksy* já foi convertido na
sequência 390.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra `DIM A 5X6`, o elemento pedido
  (`ACHE A-5-6`, isto é, linha 5, coluna 6 — a fonte de
  tela não tem parênteses nem vírgula, daí os hífens), o
  cabeçalho de colunas 1–6 e a grade de 5 linhas com o
  cursor `X`, que começa em `A(1,1)` a cada rodada.
- **O/P** move o cursor para esquerda/direita, **A/Z**
  para cima/baixo (ou as direções do joystick 1); **M**
  (ou fogo) marca o elemento. Acerta se o cursor está no
  elemento pedido; erro ou tempo esgotado custa uma vida
  e mostra qual era o elemento.
- **Nível:** fácil dá 20 s por rodada, normal 15 s,
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e
  10 por acerto da sequência. **Cota:** 6 acertos (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A matriz `DIM A(5,6)` do livro virou partida solo curta:
  elemento alvo sorteado por rodada, cursor móvel na
  grade 5×6, marcação com M/fogo, níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do padrão da frente.
  Do original vêm o dimensionamento 5×6, os 30 elementos
  `A(1,1)` a `A(5,6)` e a distinção linha×coluna
  (`A(3,4)` ≠ `A(4,3)`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente; parênteses e vírgula dos subscritos viram hífens
  na tela (`A-5-6`), pois a fonte de tela não os tem.

## Versões e fitas

O mesmo fonte C (`src/arrays.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `arrays.wav` / `arrays.cas` | `arrays-basic.wav` / `arrays-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arrays-mono.wav` / `arrays-mono.cas` | `arrays-mono-basic.wav` / `arrays-mono-basic.cas` |
| SG6 em blocos | `arrays-sg6.wav` / `arrays-sg6.cas` | `arrays-sg6-basic.wav` / `arrays-sg6-basic.cas` |

Na CG6, fundo azul, grade e textos amarelos, destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só a grade, o cursor e as linhas
  alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `arrays` | `$298D` |
| `arrays-basic` | `$2B6B` |
| `arrays-mono` | `$29B0` |
| `arrays-mono-basic` | `$2B8E` |
| `arrays-sg6` | `$2AB3` |
| `arrays-sg6-basic` | `$2C91` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  move o cursor célula a célula até o elemento alvo (ou
  até uma célula vizinha errada, para a derrota) e marca
  com M/fogo — fecha a cota de 6 pelo teclado, acerta pelo
  joystick 1 e perde as 3 vidas marcando fora do alvo,
  além de Q inerte, pausa, cota 10 e níveis:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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
