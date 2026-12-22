# The Jungle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 381 da frente ZX 81 - MC 1000. Na selva, você
expande seu acampamento casa a casa disputando território
com a CPU: quem terminar a rodada com mais casas vence,
frutas dão jogada extra e a onça, ao cruzar a tela, entrega
uma casa extra à CPU.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Fisherman and
the Rat"** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **The Jungle**, de **Kevin Wright**, type-in **ZX81**;
- publicado na ***ZX Computing***, **dezembro de 1986**,
  **p. 79**;
- o índice de type-ins da revista classifica a entrada como
  jogo ZX81 em BASIC (`[G/1/B]`, em que 1 = ZX81, distinto
  de 0 = ZX80 e S = Spectrum), e o corpo da edição traz o
  programa na seção do ZX81 como jogo de tabuleiro de
  estratégia de Kevin Wright — ou seja, há edição ZX81
  confirmada.

Anti-duplicado: slugs `jungle` e `the-jungle`, título e
fonte (revista + edição + página) foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/` —
livres (**Jungle of Death**, de outra fonte, é jogo
distinto). Candidatos descartados na conferência: **Cover
the Box** é baseado em Shut the Box, já convertido;
**Ol' Faithful**, **Tourist Trap** e **Shift** são ZX80;
**Paintpad**, **Clearance**, **Generate**, **Cube Rotate** e
**Colourthello** são Spectrum; **Alphabet Sort**,
**Anagrams**, **Currency Conversion**, **Fireman**,
**Helicopter** e outros colidem com já convertidos ou têm a
página já reivindicada. A pasta reservada
`cogitado-fisherman-rat/` foi renomeada para `the-jungle/`
só após confirmar que o destino não existia; nenhum outro
conversor da sequência 381 reivindicou o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição de
jogo de tabuleiro de estratégia, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 rodadas vencidas), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada é um tabuleiro de selva 8×6 cortado por rios,
  numa de seis trilhas (Rio, Mata, Lago, Serra, Vale, Ilha).
  Seu acampamento (amarelo) começa à esquerda com 3 casas; o
  da CPU (vermelho), à direita com 2. Um macaco cruza o alto
  da tela.
- **O/P** e **A/Z** movem o cursor e **M** (ou fogo) ocupa a
  casa: só vale casa livre ou fruta vizinha, na horizontal
  ou vertical, do seu território. Casa comum vale **10
  pontos**; **fruta** vale **30** e dá **jogada extra** (a
  CPU não se move). Ocupar casa inválida conta erro, sem
  perder vida.
- A CPU expande o território dela a cada jogada sua, com
  preferência por frutas e por bloquear suas saídas. A
  **onça** cruza o alto de tempos em tempos e, ao chegar,
  entrega uma casa extra à CPU.
- A rodada termina quando não há casas livres, quando você
  não tem casa alcançável ou quando o tempo acaba — aí a
  CPU ocupa tudo o que ainda alcança. Vence a rodada quem
  tiver mais casas; empate ou derrota custa uma vida.
  Vencer vale **50 + 25 por nível + segundos restantes + 5
  por casa de diferença**.
- **Nível A:** fácil tem 75 s e a CPU se move a cada 2
  ocupações suas; normal, 60 s e a CPU se move a cada
  ocupação; difícil, 45 s, a CPU se move sempre e ainda
  ganha uma ocupação extra a cada 4 ocupações suas.
- **Cota:** 2 rodadas vencidas (padrão) ou 3. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, rodadas/cota e vidas; as barras
  VOCE e CPU comparam os territórios.

## Adaptações declaradas

- Do original vêm o título, a selva e o tabuleiro de
  estratégia; a disputa territorial casa a casa contra a
  CPU, rios, frutas com jogada extra, macaco, onça que
  ajuda a CPU, trilhas, níveis, vidas, pontos, cota e bônus
  são acréscimos do padrão da frente para partida solo
  curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-jungle.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-jungle.wav` / `the-jungle.cas` | `the-jungle-basic.wav` / `the-jungle-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-jungle-mono.wav` / `the-jungle-mono.cas` | `the-jungle-mono-basic.wav` / `the-jungle-mono-basic.cas` |
| SG6 em blocos | `the-jungle-sg6.wav` / `the-jungle-sg6.cas` | `the-jungle-sg6-basic.wav` / `the-jungle-sg6-basic.cas` |

Na CG6, céu azul, árvores e muros verdes, seu acampamento e
as frutas amarelos, CPU, cursor e onça vermelhos, rios
azuis. Na RG6, desenhos pretos sobre fundo branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto (selva
preta, muros verdes, seu campo e frutas amarelos, CPU e
onça vermelhos, rios azuis), com o placar também em blocos.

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
| `the-jungle` | `$39FE` |
| `the-jungle-basic` | `$3BDC` |
| `the-jungle-mono` | `$39BF` |
| `the-jungle-mono-basic` | `$3B9D` |
| `the-jungle-sg6` | `$385E` |
| `the-jungle-sg6-basic` | `$3A3C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  tabuleiro da grade e ocupa casas vizinhas ao próprio
  território — vence as 2 rodadas da cota pelo teclado,
  ocupa casas pelo joystick 1 e perde por tempo esgotado,
  além de onça entregando casa à CPU, ocupação inválida
  contando erro, pausa, cota 3, difícil e derrota completa:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
- Pasta completa com 40 itens.

Preparado por Marcelo Coelho Silva.
