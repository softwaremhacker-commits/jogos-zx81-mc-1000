# Grass Snake — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 357 da frente ZX 81 - MC 1000. A cobra da grama
caça gafanhotos que saltam pelo campo, foge do falcão e só
depois entra na toca.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Grasshopper and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Grass Snake**, de **I R Mathias**, type-in para **ZX81**
  (1K) na ***ZX Computing***, **fevereiro/março de 1984**,
  **p. 105**, na seção **The 1K Corral** (o índice de type-ins
  da revista registra “Grass Snake, IR Mathias, Feb/Mar'84
  p.105” como jogo ZX81 BASIC; o 1K Corral é a seção de
  programas ZX81 de 1K, não Spectrum nem ZX80).

Anti-duplicado: slug `grass-snake`, título e fonte (revista +
edição + página) foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen (`grasssnake`) — livres. As cobras já
convertidas (Snake Trap, Snake e afins) são outros títulos e
outras fontes. A pasta reservada `cogitado-grasshopper-dog/`
foi renomeada para `grass-snake/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 tocas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A **cobra** parte do canto inferior esquerdo do campo de
  grama 20×10. **O/P** e **A/Z** rastejam (no joystick 1, as
  direções). Ela deixa um **rastro de grama achatada** por
  onde passa; cruzar o próprio rastro enrola a cobra e custa
  **10 pontos**.
- Os **gafanhotos** saltam pela grama a cada 2 s. Comer
  **2 (fácil), 3 (normal) ou 4 (difícil)** gafanhotos abre a
  **toca** no canto superior direito — antes disso ela recusa
  a entrada (“COME ANTES!”). Cada gafanhoto vale **50 pontos**
  e **+3 s de fôlego**. As **pedras** bloqueiam o caminho (há
  sempre uma rota garantida).
- O **falcão** persegue a cobra passo a passo, apaga o rastro
  por onde passa e quebra pedra que o bloqueie; se pegar a
  cobra, custa uma vida. **M** (ou fogo) usa o **mergulho na
  grama alta** — 3 por rodada — que apaga o rastro ao redor
  da cobra, cega o falcão por 2 s e vale 25 pontos.
- O **fôlego** drena com o tempo; se acabar, custa uma vida.
  **Nível fácil:** 12 pedras, falcão a cada 24 quadros, 90 s
  de fôlego, 2 gafanhotos. **Normal:** 18 pedras, 19 quadros,
  75 s, 3 gafanhotos. **Difícil:** 24 pedras, 15 quadros,
  60 s, 4 gafanhotos.
- Entrar na toca fecha a rodada e vale **300 + 5 por segundo
  de fôlego** restante. **Cota:** 3 tocas (padrão) ou 5. São
  3 vidas; na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, tocas/cota e vidas, o fôlego, a
  distância do falcão, os mergulhos e os gafanhotos comidos
  sobre os necessários.

## Adaptações declaradas

- Do original de 1K ficou o tema da cobra na grama; a
  adaptação de jogo declarada acrescenta gafanhotos que
  saltam e precisam ser comidos antes de a toca abrir, pedras
  bloqueando com rota garantida, rastro de grama achatada com
  penalidade ao cruzar, falcão perseguidor que apaga o rastro
  e quebra pedra, mergulho limitado que o cega, fôlego
  drenando, pontos, vidas, cota e bônus — acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/grass-snake.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `grass-snake.wav` / `grass-snake.cas` | `grass-snake-basic.wav` / `grass-snake-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `grass-snake-mono.wav` / `grass-snake-mono.cas` | `grass-snake-mono-basic.wav` / `grass-snake-mono-basic.cas` |
| SG6 em blocos | `grass-snake-sg6.wav` / `grass-snake-sg6.cas` | `grass-snake-sg6-basic.wav` / `grass-snake-sg6-basic.cas` |

Na CG6, campo verde, texto e gafanhotos amarelos, cobra e
falcão vermelhos, pedras e toca azuis. Na RG6, desenho preto
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas do campo 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `grass-snake` | `$3C52` |
| `grass-snake-basic` | `$3E30` |
| `grass-snake-mono` | `$3BEA` |
| `grass-snake-mono-basic` | `$3DC8` |
| `grass-snake-sg6` | `$3B2F` |
| `grass-snake-sg6-basic` | `$3D0D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto BFS que
  caça os gafanhotos antes da toca, usa o mergulho, fecha a
  cota de 3 tocas pelo teclado, pausa/recomeça/título, cota 5,
  nível normal e derrota pelo joystick 1:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
