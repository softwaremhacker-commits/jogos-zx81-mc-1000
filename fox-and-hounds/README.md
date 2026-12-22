# Fox and Hounds — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 354 da frente ZX 81 - MC 1000. Você comanda os
quatro cães no tabuleiro 8×8: desça na diagonal, feche o
cerco e encurrale a raposa sem nenhuma casa de fuga —
antes que ela atravesse até a fileira de cima.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Monkey and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Fox and Hounds**, type-in **ZX81** de **David
  Glover**;
- revista ***ZX Computing***, edição de **abril/maio de
  1984**, página **91**;
- o corpo da edição confere o tabuleiro e os cães
  forçando a raposa (fragmentos legíveis do texto e da
  listagem com o tabuleiro 8×8), e o índice de type-ins
  da revista marca o programa como **[G/1/B]** — jogo,
  ZX81, BASIC —, não Spectrum nem ZX80.

Anti-duplicado: slug `fox-and-hounds`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. `Foxhunt`
e `Fox and Chicken` são outros jogos, já convertidos.
A pasta reservada `cogitado-monkey-dog/` foi renomeada
para `fox-and-hounds/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, do corpo da
edição e do jogo tradicional de tabuleiro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 partidas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P/A/Z** move o cursor pelo tabuleiro e **M** (ou
  fogo) pega um cão e solta na casa de destino. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Os **4 cães** (amarelos) começam na fileira de cima,
  nas casas escuras, e andam **na diagonal, só para
  baixo**, uma casa por vez. A **raposa** (vermelha) da
  CPU começa na fileira de baixo e anda na diagonal em
  qualquer sentido, uma casa por vez, depois de cada
  jogada sua. A coluna inicial da raposa muda a cada
  partida.
- **Vence a partida** quem deixar a raposa **sem nenhuma
  casa de fuga**. **Perde uma vida** se a raposa alcançar
  a **fileira de cima** ou se estourar o **limite de
  jogadas** da partida.
- **Níveis:** no fácil a raposa recua buscando o fundo do
  tabuleiro (limite de 45 jogadas); no normal ela sobe
  buscando casas de fuga (35); no difícil sobe com mais
  peso para fuga e distância dos cães (28).
- **Pontos:** 10 por avanço de cão, 30 ao deixar a
  raposa com uma só fuga, 150 mais 2 por jogada restante
  do limite ao encurralá-la.
- **Cota:** 2 partidas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, partidas/cota e vidas; as
  linhas de informação mostram as fugas restantes da
  raposa e os cães (`FUGAS 2 CAES 4`) e a jogada e o
  limite (`VEZ 6 LIM 45`).

## Adaptações declaradas

- O jogador fica sempre com os cães, como sugere o corpo
  da edição (“your hounds”); a raposa é da CPU, com três
  comportamentos por nível, coluna inicial variável,
  limite de jogadas, pontos, vidas, cota e bônus —
  acréscimos do padrão da frente para partida solo curta.
  Do original/tradicional vêm o tabuleiro 8×8, os 4 cães
  descendo na diagonal, a raposa livre na diagonal, a
  vitória por encurralamento e a fuga pela fileira
  oposta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/fox-and-hounds.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `fox-and-hounds.wav` / `fox-and-hounds.cas` | `fox-and-hounds-basic.wav` / `fox-and-hounds-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `fox-and-hounds-mono.wav` / `fox-and-hounds-mono.cas` | `fox-and-hounds-mono-basic.wav` / `fox-and-hounds-mono-basic.cas` |
| SG6 em blocos | `fox-and-hounds-sg6.wav` / `fox-and-hounds-sg6.cas` | `fox-and-hounds-sg6-basic.wav` / `fox-and-hounds-sg6-basic.cas` |

Na CG6, campo verde, casas pares azuis, cães e textos
amarelos, raposa e destaques vermelhos. Na RG6, desenhos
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
| `fox-and-hounds` | `$3983` |
| `fox-and-hounds-basic` | `$3B61` |
| `fox-and-hounds-mono` | `$38ED` |
| `fox-and-hounds-mono-basic` | `$3ACB` |
| `fox-and-hounds-sg6` | `$38CC` |
| `fox-and-hounds-sg6-basic` | `$3AAA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê o tabuleiro da memória e escolhe a jogada dos cães
  por busca minimax contra a raposa — encurrala a raposa
  e fecha a cota de 2 partidas pelo teclado (nível
  fácil) e uma partida pelo joystick 1 (nível normal),
  além de destino inválido, pausa, cota 3 e derrota por
  fuga da raposa até zerar as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
