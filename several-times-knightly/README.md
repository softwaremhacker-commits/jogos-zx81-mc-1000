# Several Times Knightly — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 308 da frente ZX 81 - MC 1000. Duas espécies
nos cantos de um quadrado 3×3: troque os A pelos B
saltando como cavalo de xadrez para as casas vazias.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lark and Her
Young Ones”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Several Times Knightly**, de **Ian Stewart e Robin
  Jones**, type-in **ZX81**;
- livro ***Computer Puzzles for Spectrum & ZX81***
  (**Shiva Publishing, 1982**), capítulo **14**, página
  **39**;
- o corpo da edição confere a mecânica: duas espécies de
  animal ocupam os cantos de um quadrado 3×3 — os A em
  cima, os B embaixo — e a tarefa é trocar os A pelos B;
  qualquer animal pode saltar para um espaço vazio com um
  movimento de cavalo do xadrez (dois passos para um lado
  e um em ângulo reto).

Anti-duplicado: slug `several-times-knightly`, título e
fonte livro+capítulo+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia `severaltimesknightly` e
`several times knightly` — livres. `knights-tour` já
convertido é outro jogo (o passeio do cavalo visitando
casas), não esta troca de espécies; os capítulos vizinhos
do mesmo livro já convertidos (Ecological Chain, cap. 12;
Beasts on the Steps, cap. 15) também são outros puzzles.
A pasta reservada `the-lark-and-her-young-ones/` foi
renomeada para `several-times-knightly/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 trocas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** anda com o cursor para esquerda/direita e
  **A/Z** para cima/baixo no quadrado 3×3. **M** (ou fogo)
  pega o animal sob o cursor — os pontos marcam os
  destinos vazios alcançáveis por salto de cavalo — e
  **M** de novo sobre um destino solta o animal lá.
  Pegar outro animal troca a seleção; **M** sobre o mesmo
  animal solta sem saltar. No joystick 1, as direções e o
  fogo fazem o mesmo.
- Salto que não é de cavalo, casa ocupada ou pegar casa
  vazia é **recusado sem gastar salto**. O centro do
  quadrado é bloqueado. A troca fecha quando os dois A
  estão nos cantos de onde os B saíram e os dois B nos
  cantos de onde os A saíram.
- O **mínimo é 16 saltos**. O nível muda o limite:
  **fácil 40, normal 30, difícil 22 saltos**. Estourar o
  limite custa uma vida e recomeça a rodada. A orientação
  gira a cada rodada: A em cima, à esquerda, embaixo, à
  direita.
- Canto certo novo no recorde da rodada vale **25
  pontos**. Completar a troca vale **300 pontos**, mais
  **5 por salto** que sobrou do limite.
- **Cota:** 2 trocas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, trocas/cota e vidas; as linhas
  de informação mostram cantos certos, rodada e
  saltos/limite.

## Adaptações declaradas

- Cursor O/P/A/Z com M/fogo pegando e soltando o animal,
  pontos de destino e recusa sem gastar salto são o padrão
  de controle da frente.
- Níveis com limite de saltos, orientação girando a cada
  rodada, cota de trocas, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm o quadrado 3×3, as duas espécies nos
  cantos, o centro fora de jogo e o salto de cavalo para
  casa vazia até trocar A e B de lugar.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/several-times-knightly.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `several-times-knightly.wav` / `several-times-knightly.cas` | `several-times-knightly-basic.wav` / `several-times-knightly-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `several-times-knightly-mono.wav` / `several-times-knightly-mono.cas` | `several-times-knightly-mono-basic.wav` / `several-times-knightly-mono-basic.cas` |
| SG6 em blocos | `several-times-knightly-sg6.wav` / `several-times-knightly-sg6.cas` | `several-times-knightly-sg6-basic.wav` / `several-times-knightly-sg6-basic.cas` |

Na CG6, fundo azul, A vermelhos, B verdes, centro
amarelo e casas vazias emolduradas em vermelho, com a
letra de cada espécie. Na RG6, A pretos e B brancos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: ao andar com o cursor, pegar ou
  saltar, só as casas afetadas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `several-times-knightly` | `$2F15` |
| `several-times-knightly-basic` | `$30F3` |
| `several-times-knightly-mono` | `$2F1F` |
| `several-times-knightly-mono-basic` | `$30FD` |
| `several-times-knightly-sg6` | `$2F4A` |
| `several-times-knightly-sg6-basic` | `$3128` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  executa a troca no mínimo de 16 saltos pelo teclado
  (duas rodadas, com a orientação girando, fechando a cota
  de 2) e pelo joystick 1, além de pegar casa vazia e
  salto errado recusados sem gastar salto, pausa, cota 3
  e derrota estourando o limite de saltos no difícil:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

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
