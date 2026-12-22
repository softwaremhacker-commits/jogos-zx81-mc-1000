# Neutrino Bomb — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 380 da frente ZX 81 - MC 1000. Um núcleo de
neutrino surge num dos bunkers da cidade e deriva de coluna
em coluna — alinhe o lançador, mire a fileira certa e dispare
o pulso antes que ele fuja.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Potter and the
Rat”** (fábula clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Neutrino Bomb**, de **Jerome K Laskowski**, type-in para
  **ZX81**;
- publicado na ***Sinclair Programs***, **março/abril de
  1983**, **p. 25**;
- a lista de type-ins ZX80/81 da revista registra o programa
  como computador **81** (ZX81, não Spectrum nem ZX80), gênero
  jogo, em BASIC, com o título do artigo **“Neutron Bomb”**.

Anti-duplicado: slug `neutrino-bomb`, título, variantes de
grafia (hífen/espaço/tudo junto), a variante `neutron-bomb` do
título do artigo e fonte+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/` —
livres. Candidatos descartados por colisão de variante ou de
irmão da sequência: Random Rectangles (reivindicado por um
irmão da 380; e já havia `rectangles/`), Random Barchart
(`bar-chart/` já convertido), Reaction Timer (`reaction/` já
convertido), Finding Factors of Numbers (`factors/` já
convertido) e Slug Slithers (variante do Slug Slither já
convertido). A pasta reservada `cogitado-potter-rat/` foi
renomeada para `neutrino-bomb/` só após confirmar que o destino
não existia e que nenhum irmão da sequência 380 reivindicava o
mesmo substituto (os irmãos fecharam com `random-rectangles/`,
`steam-power/` e `netherwallop-golf-course/`).

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título/descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (10 ou 15 núcleos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- O núcleo aparece num dos **20 bunkers** (4 fileiras × 5) e
  **deriva de coluna em coluna** dentro da fileira, rebatendo
  nas bordas, até fugir quando o tempo acaba. **O/P** move o
  lançador, **A/Z** mira a fileira (a moldura marca o bunker
  mirado e a tabela embaixo mostra o custo de cada fileira) e
  **M** (ou fogo) dispara o pulso. No joystick 1,
  esquerda/direita movem, cima/baixo miram a fileira e o fogo
  dispara.
- **Nível fácil:** o núcleo fica 8 s e deriva devagar.
  **Normal:** 5 s. **Difícil:** 3 s e deriva mais rápido.
- Cada pulso custa **10/25/50/100** pontos pela fileira mirada
  (1ª à 4ª); acertar o núcleo vale **200**. Começa-se com
  **1.000** pontos; ficar sem pontos custa uma vida.
- Errar a fileira ou a coluna só custa os pontos do pulso — o
  núcleo continua derivando até fugir. Se ele **fugir** sem ser
  atingido, custa uma vida.
- O **drone** cruza o topo da cidade de tempos em tempos
  (aviso “DRONE VEM!”); se atravessar antes do seu pulso, rouba
  **1 s** do tempo do núcleo. O satélite anda pelo topo.
- **Cota:** 10 núcleos (padrão) ou 15. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, núcleos/cota e vidas, o tempo do
  núcleo e a fileira mirada (`TEMPO 5 FILA 2`).

## Adaptações declaradas

- Do original vêm o título e o tema da bomba de neutrino; a
  cidade de 4 fileiras × 5 bunkers, o núcleo que deriva, o
  custo do pulso por fileira (10/25/50/100), o acerto de 200 e
  os 1.000 pontos iniciais são a recriação declarada da
  mecânica a partir do título/descrição pública, sem copiar
  listagem.
- A cota de 10/15 núcleos, as vidas, a vida extra na metade, o
  bônus, o drone que rouba tempo e o satélite são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/neutrino-bomb.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `neutrino-bomb.wav` / `neutrino-bomb.cas` | `neutrino-bomb-basic.wav` / `neutrino-bomb-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `neutrino-bomb-mono.wav` / `neutrino-bomb-mono.cas` | `neutrino-bomb-mono-basic.wav` / `neutrino-bomb-mono-basic.cas` |
| SG6 em blocos | `neutrino-bomb-sg6.wav` / `neutrino-bomb-sg6.cas` | `neutrino-bomb-sg6-basic.wav` / `neutrino-bomb-sg6-basic.cas` |

Na CG6, céu azul, bunkers amarelos e vermelhos por fileira,
núcleo amarelo e chão verde. Na RG6, cidade preta sobre fundo
branco, com núcleo, mira e lançador em branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `neutrino-bomb` | `$3584` |
| `neutrino-bomb-basic` | `$3762` |
| `neutrino-bomb-mono` | `$3544` |
| `neutrino-bomb-mono-basic` | `$3722` |
| `neutrino-bomb-sg6` | `$33C4` |
| `neutrino-bomb-sg6-basic` | `$35A2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  bunker do núcleo, espera o drone cruzar e roubar tempo,
  acerta, confere a deriva de coluna e erra a fileira de
  propósito, fecha a cota de 10 núcleos pelo teclado, deixa o
  núcleo fugir, além de pausa, cota 15, nível difícil e derrota
  pelo joystick 1:
  - CG6: **108/108**;
  - RG6: **109/109** (checagem extra preto sobre branco);
  - SG6: **108/108**.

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
