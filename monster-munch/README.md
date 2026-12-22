# Monster Munch — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 560 da frente ZX 81 - MC 1000. Você é o humano
(H) numa grade 10×10 de pontos e o monstro (M) persegue
você a cada passo: fuja nas oito direções, coma pontos e
sobreviva à meta de passos para fechar cada fuga.

## Origem e troca declarada

O cogitado reservado da sequência era **“Hoodrivermen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — é conto/fábula clássica. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Monster Munch**, type-in **ZX81 (mais de 1K)** de
  **Tim Hartnell**;
- revista ***Sinclair User***, edição de **maio de 1982**
  (nº 2), páginas **34–35**;
- o corpo da edição confere a mecânica: há duas versões;
  o jogador é o H inverso e foge do monstro, o M inverso,
  numa grade 10×10 de pontos, movendo-se nas oito direções
  (N, S, E, W e diagonais); o monstro persegue a cada
  passo e a fuga é impossível para sempre; a segunda
  versão é mais elaborada no desenho e tem placar por
  passo sobrevivido.

Anti-duplicado: slug `monster-munch`, título e fonte
revista+edição+página foram conferidos nos catálogos
(principal, faixa B e faixa C), em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes de grafia —
livres. *Monster Muncher*, já convertido, é outro jogo.
Candidatos descartados nesta sequência: ZX Bingo (é o
Mini Bingo já convertido, mesma fonte/página), Engulf
(ZX80 no corpo da Sinclair User de maio/1982) e, na
Sinclair Programs de maio/1984, Convict, Wolf Attack,
Tree Snake, Weights e Thirst (todos Spectrum no corpo da
edição, apesar do sumário). A pasta reservada
`cogitado-hoodrivermen-apprentice-rat/` foi renomeada para
`monster-munch/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 fugas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move para esquerda/direita e **A/Z** para
  cima/baixo; combinando duas teclas (ou inclinando o
  joystick 1 na diagonal) o humano anda na diagonal, como
  no original. **M** (ou fogo) espera um passo no lugar.
- Cada passo vale **1 ponto**; pisar num ponto da grade
  come o ponto e vale **+5**. Depois do seu passo, o
  monstro anda em sua direção. Se ele alcançar você,
  perde uma vida.
- **Meta por fuga:** sobreviver a **20/30/40 passos**
  conforme o nível, mais 5 passos a cada fuga já fechada.
  Fechar a fuga vale 100 pontos mais 2 por ponto comido.
- **Nível:** no fácil o monstro anda a cada 2 passos; no
  normal, um eixo por passo; no difícil, na diagonal a
  cada passo, como no original. Se você ficar parado, o
  monstro anda sozinho de tempos em tempos — não dá para
  esperar para sempre.
- **Cota:** 2 fugas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; as linhas
  de informação mostram passos/meta e distância do
  monstro/pontos comidos.

## Adaptações declaradas

- O original é uma perseguição sem fim, com placar por
  passo na segunda versão. Para a partida solo curta do
  padrão da frente, entraram a meta de passos por fuga
  (20/30/40 por nível, +5 por fuga), a cota de 2/3 fugas,
  o ponto da grade valendo 5, os três ritmos do monstro
  por nível, o monstro andando sozinho com o jogador
  parado, níveis, vidas, vida extra na metade, bônus e
  pontos. Do original vêm o humano H, o monstro M, a
  grade 10×10 de pontos, o movimento nas oito direções, a
  perseguição a cada passo e o placar por sobrevivência.
- Controles do MC-1000 (O/P/A/Z combináveis, M ou
  joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/monster-munch.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `monster-munch.wav` / `monster-munch.cas` | `monster-munch-basic.wav` / `monster-munch-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `monster-munch-mono.wav` / `monster-munch-mono.cas` | `monster-munch-mono-basic.wav` / `monster-munch-mono-basic.cas` |
| SG6 em blocos | `monster-munch-sg6.wav` / `monster-munch-sg6.cas` | `monster-munch-sg6-basic.wav` / `monster-munch-sg6-basic.cas` |

Na CG6, fundo azul, humano e pontos amarelos, monstro e
paredes vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `monster-munch` | `$307D` |
| `monster-munch-basic` | `$325B` |
| `monster-munch-mono` | `$3038` |
| `monster-munch-mono-basic` | `$3216` |
| `monster-munch-sg6` | `$30BF` |
| `monster-munch-sg6-basic` | `$329D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  as posições do humano e do monstro, simula o passo do
  monstro e foge na direção que maximiza a distância —
  fecha a cota de 2 fugas pelo teclado (fácil), uma fuga
  pelo joystick 1 (normal) e depois corre para o monstro
  até zerar as vidas, além de nível/cota, ajuda, Q inerte,
  ponto comido, meta crescente, pausa e derrota:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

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
