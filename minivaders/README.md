# Minivaders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 385 da frente ZX 81 - MC 1000. Uma fileira de
minivaders marcha da direita para a esquerda sem parar,
girando nas bordas da tela e descendo uma linha a cada
volta completa: mover a base, atirar de baixo e abater a
fileira antes que ela alcance a linha da base.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Janitor and
the Rat"** (conto/fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Minivaders**, type-in **ZX81 1K**;
- publicado em ***49 Explosive Games for the ZX81***,
  edição de **Tim Hartnell** (**Interface, 1981**),
  **p. 61**;
- o corpo da edição traz o programa entre Jupiter Lander
  (p. 60) e Smugglers Bold (p. 62), descrevendo que os
  minivaders marcham da direita para a esquerda, que 5/8
  movem a base e 0 atira neles, e que o programa roda sem
  modificação num ZX80 de ROM nova ou num ZX81 de 1K — ou
  seja, há edição ZX81 confirmada.

Anti-duplicado: título, slug `minivaders` e variantes
`mini-vaders`/`mini vaders`, e fonte (livro + edição +
página) foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/` — livres (a única menção
anterior é como programa vizinho no README do Jupiter
Lander, sequência 384; outros jogos de invasores do
catálogo são títulos distintos, de outras fontes). A pasta
reservada `cogitado-janitor-rat/` foi renomeada para
`minivaders/` só após confirmar que o destino não existia;
nenhum outro conversor da sequência 385 reivindicou o
substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 abates), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A fileira marcha para a esquerda e gira nas bordas: quem
  sai pela esquerda reaparece na direita. A cada volta
  completa de 20 passos, a fileira desce uma linha. Se ela
  alcançar a linha da base, perde-se uma vida e vem uma
  fileira nova no topo.
- **O/P** (ou esquerda/direita do joystick) move a base;
  **M** (ou fogo) atira para cima, um tiro por vez. Mire
  com adiantamento: a fileira continua marchando enquanto
  o tiro sobe.
- Cada abate vale **10 pontos** (como no original). Limpar
  a fileira inteira vale **+50** e traz outra fileira.
- A fileira solta **bombas** que caem em linha reta: bomba
  na base custa uma vida. O relógio da fileira esgotado
  também custa vida.
- **Nível A:** fácil tem 8 minivaders, marcha lenta e
  bomba rara; normal acelera a marcha e a bomba; difícil
  tem 10 minivaders, marcha rápida e bomba frequente.
- **Cota:** 12 abates (padrão) ou 20. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, abates/cota e vidas; a linha de
  informação mostra quantos restam na fileira, o tempo, o
  número da fileira e os abates, e as barras INVA e COTA
  acompanham a fileira e a cota.

## Adaptações declaradas

- Do original vêm a fileira única marchando da direita
  para a esquerda, a base que se move embaixo e atira para
  cima, e os 10 pontos por abate.
- Acréscimos do padrão da frente para partida solo curta:
  giro nas bordas com descida a cada volta completa,
  bombas da fileira, fileira limpa valendo +50 com nova
  fileira, relógio da fileira, vidas, cota e bônus.
- Controles do MC-1000 (O/P, M ou joystick 1) no lugar das
  teclas 5/8/0 do ZX81.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/minivaders.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `minivaders.wav` / `minivaders.cas` | `minivaders-basic.wav` / `minivaders-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `minivaders-mono.wav` / `minivaders-mono.cas` | `minivaders-mono-basic.wav` / `minivaders-mono-basic.cas` |
| SG6 em blocos | `minivaders-sg6.wav` / `minivaders-sg6.cas` | `minivaders-sg6-basic.wav` / `minivaders-sg6-basic.cas` |

Na CG6, céu azul, minivaders e bombas vermelhos, base e
tiro amarelos, solo verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  (fileira, tiro, bomba, base) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `minivaders` | `$353C` |
| `minivaders-basic` | `$371A` |
| `minivaders-mono` | `$3517` |
| `minivaders-mono-basic` | `$36F5` |
| `minivaders-sg6` | `$31B2` |
| `minivaders-sg6-basic` | `$3390` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com caçador
  automático que lê a fileira e a base na grade, mira com
  adiantamento e atira — completa os 12 abates da cota
  pelo teclado (com vida extra na metade) e abate pelo
  joystick 1, além de fileira de 8/10 na grade, perda sem
  atirar, pausa, cota 20, difícil e derrota completa:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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

Preparado por Marcelo Coelho Silva.
