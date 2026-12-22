# Monkey Puzzle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 306 da frente ZX 81 - MC 1000. Astronautas
naufragos num asteroide, um macaco e um monte de cocos:
a noite cada astronauta dá um coco ao macaco e leva
metade do resto. Quantos cocos havia no monte para
sobrar o número pedido de manhã?

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hunter and
the Woodman”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Monkey Puzzle**, de **Ian Stewart e Robin Jones**,
  type-in ZX81 em ***Computer Puzzles for Spectrum &
  ZX81*** (Shiva, 1982), capítulo 11, página 30;
- o corpo da edição confere a mecânica: cinco astronautas
  naufragos num asteroide cujo único habitante é o macaco
  Knees, com cocos de sobra; a noite cada um acorda, dá
  um coco ao macaco (o monte não divide exato), leva
  metade do resto, e de manhã sobra muito pouco — o
  programa confere o palpite do monte inicial rodando a
  noite passo a passo.

Anti-duplicado: slug `monkey-puzzle`, título e fonte
livro+capítulo+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Monkey Kong,
da sequência 103, é outro jogo). O primeiro substituto
cogitado, Bishops Blatant (capítulo 8 do mesmo livro), já
estava reivindicado por outro conversor da mesma
sequência e foi abandonado. A pasta reservada
`the-hunter-and-the-woodman/` foi renomeada para
`monkey-puzzle/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 montes), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** ajusta o palpite de −1/+1 e **A/Z** de +10/−10
  (no joystick 1, esquerda/direita e cima/baixo fazem o
  mesmo); **M** (ou fogo) confirma e a noite roda na tela,
  astronauta a astronauta, com o monte encolhendo.
- Cada astronauta dá **1 coco ao macaco** e leva **metade
  do resto**. Se o resto não divide (“NAO DIVIDE!”), se
  sobra pouco (“MUITO POUCO!”) ou demais (“MUITOS
  COCOS!”), o palpite falha e a pista fica na tela para
  ajustar o próximo. Passo novo vencido na noite vale
  20 pontos.
- **Nível:** fácil 3 astronautas, palpite até 63 e 5
  tentativas por monte; normal 4 astronautas, até 127 e
  4 tentativas; difícil 5 astronautas (como no original),
  até 255 e 4 tentativas. A sobra pedida de manhã roda
  1, 2, 3, 1… a cada monte.
- Monte certo vale 300 mais 50 por tentativa restante.
  Gastar as tentativas custa uma vida. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, montes/cota e vidas; as linhas
  de informação mostram astronautas e sobra da manhã
  (`ASTRO 3 MANHA 1`) e palpite/tentativas ou o monte
  durante a noite (`MONTE 15 A0/3`).

## Adaptações declaradas

- No original são sempre 5 astronautas e a sobra final é
  fixa; aqui o nível varia astronautas, teto do palpite e
  tentativas, e a sobra da manhã roda 1/2/3 — acréscimos
  do padrão da frente para partida solo curta, com níveis,
  vidas, pontos, cota e bônus. Do original vêm o
  asteroide, o macaco, o monte de cocos, o coco do macaco
  a cada visita, a metade levada por cada astronauta e a
  conferência do palpite rodando a noite.
- O palpite digitado do original virou ajuste por
  O/P+A/Z ou joystick 1, com a noite animada na tela.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/monkey-puzzle.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `monkey-puzzle.wav` / `monkey-puzzle.cas` | `monkey-puzzle-basic.wav` / `monkey-puzzle-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `monkey-puzzle-mono.wav` / `monkey-puzzle-mono.cas` | `monkey-puzzle-mono-basic.wav` / `monkey-puzzle-mono-basic.cas` |
| SG6 em blocos | `monkey-puzzle-sg6.wav` / `monkey-puzzle-sg6.cas` | `monkey-puzzle-sg6-basic.wav` / `monkey-puzzle-sg6-basic.cas` |

Na CG6, céu azul, estrelas, lua, macaco, astronautas e
textos amarelos, cocos e astronauta da vez vermelhos,
palmeira e solo verdes. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `monkey-puzzle` | `$34A2` |
| `monkey-puzzle-basic` | `$3680` |
| `monkey-puzzle-mono` | `$3402` |
| `monkey-puzzle-mono-basic` | `$35E0` |
| `monkey-puzzle-sg6` | `$3325` |
| `monkey-puzzle-sg6-basic` | `$3503` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  resolve o monte pela conta inversa (dobrar e somar 1
  por astronauta a partir da sobra da manhã) — fecha a
  cota de 2 montes pelo teclado e um monte pelo joystick
  1, além de palpite par que não divide, palpite grande
  demais, limite do monte, pausa, cota 3 e derrota por
  tentativas:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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
