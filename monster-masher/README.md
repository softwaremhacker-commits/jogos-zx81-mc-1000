# Monster Masher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 558 da frente ZX 81 - MC 1000. Herói de martelo
defende a vila dos monstros que avançam da direita: esmague
antes que passem da cerca, sem deixar o fôlego acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Corvallismen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por um jogo
ZX81/TS1000 confirmado ainda não convertido:

- **Monster Masher**, jogo da fita **2K Games Pack**,
  **Softsync, 1982**, para **TS1000 sem expansão** (2K): seis
  jogos numa fita, todos em gráficos de blocos e cabendo sem
  RAM pack;
- a descrição pública da fita só traz o título deste jogo (os
  outros cinco são Copter Patrol, Astrowalk e Killer Whale,
  já convertidos na frente, e Dragon Slayer e Star Blaster,
  livres e não usados aqui).

Anti-duplicado: slug `monster-masher`, título e variantes
(`monstermasher`, Monster Mash) e a fonte fita+edição foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da 558 — livres
(Starblasters, já convertido, é outro jogo). A pasta reservada
`cogitado-corvallismen-apprentice-rat/` foi renomeada para
`monster-masher/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 esmagados), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o herói na arena 20×10 (ou direções do
  joystick 1); **M** (ou fogo) golpeia com o martelo e esmaga
  o monstro mais perto a até 2 casas na horizontal e 1 na
  vertical. Cada esmagado vale **50 pontos** e repõe fôlego;
  um monstro novo entra pela direita.
- Os monstros avançam para a esquerda, rumo à vila. Monstro
  que passa da cerca, encosta no herói ou fôlego zerado custa
  uma vida. O **fôlego** (40) drena sempre e só repõe
  esmagando (+8, até o teto).
- **Nível:** fácil/normal/difícil muda a velocidade dos
  monstros e do dreno do fôlego; no difícil são **4 monstros**
  em campo (3 nos demais).
- **Cota:** 6 esmagados (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, esmagados/cota e vidas; as linhas de
  informação mostram esmagados e fôlego/quedas.

## Adaptações declaradas

- Da descrição pública vêm só o título e o contexto da fita
  (TS1000 sem expansão, gráficos de blocos). A vila à esquerda,
  a cerca, o martelo com alcance de 2 casas, o fôlego que
  drena e repõe ao esmagar, os 3/4 monstros em campo, a cota
  de 6/10, os níveis, as vidas, os pontos e o bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/monster-masher.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `monster-masher.wav` / `monster-masher.cas` | `monster-masher-basic.wav` / `monster-masher-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `monster-masher-mono.wav` / `monster-masher-mono.cas` | `monster-masher-mono-basic.wav` / `monster-masher-mono-basic.cas` |
| SG6 em blocos | `monster-masher-sg6.wav` / `monster-masher-sg6.cas` | `monster-masher-sg6-basic.wav` / `monster-masher-sg6-basic.cas` |

Na CG6, campo azul, monstros e chão verdes, herói e textos
amarelos, telhados e tronco vermelhos, cerca amarela. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: a cena 20×10 só é redesenhada quando
  algo muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `monster-masher` | `$2F85` |
| `monster-masher-basic` | `$3163` |
| `monster-masher-mono` | `$2FAC` |
| `monster-masher-mono-basic` | `$318A` |
| `monster-masher-sg6` | `$2F0C` |
| `monster-masher-sg6-basic` | `$30EA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto esmagador
  que lê herói/monstros, encosta a 2 casas e golpeia — fecha a
  cota de 6 pelo teclado e esmaga pelo joystick 1, além de
  fôlego drenando, Q inerte, pausa, cota 10 e derrota por
  vidas zeradas:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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
