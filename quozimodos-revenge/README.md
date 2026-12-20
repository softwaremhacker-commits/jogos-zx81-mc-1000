# Quozimodo's Revenge — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 275 da frente ZX 81 - MC 1000. Jogo de plataforma
no telhado da catedral: a pobre Esmerelda está presa na torre
da direita; pule os poços, toque os sinos pendurados e chegue
a ela antes que o tempo acabe — e fuja do guarda que patrulha
o telhado.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Waggoner and
Hercules”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Quozimodo's Revenge**, de **Martin Johnson**, type-in
  ZX81 16K;
- revista ***Sinclair Programs***, edição de **junho de
  1985** (página não localizada no texto digitalizado);
- o corpo da edição foi conferido: “Poor Esmerelda is
  trapped. Can you save Esmerelda? The route is filled with
  dangerous pits which must be jumped and you must collect
  the bells hanging from the towers. Use keys 5 = left,
  8 = right and 0 to jump”, com o fecho “written for the
  16K ZX-81 by Martin Johnson of Bognor Regis” — não é
  type-in de Spectrum. Na listagem o nome aparece grafado
  “Quozimodo”.

Anti-duplicado: slug `quozimodos-revenge`, título, autor e
fonte foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes de grafia com e sem
hífen e as grafias quozimodo/quasimodo — livre. A pasta
reservada `the-waggoner-and-hercules/` foi renomeada para
`quozimodos-revenge/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 resgates), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** anda pelo telhado e **M** (ou fogo/cima) pula. No
  joystick 1, esquerda/direita e fogo/cima fazem o mesmo.
- O telhado tem **poços**: pisar num poço sem pular custa uma
  vida. Os **sinos** pendurados nas torres só são tocados no
  alto do pulo e valem **+25** cada.
- Com **2 sinos** tocados, chegar à **Esmerelda** na torre da
  direita resgata e vale **+100**; sem os sinos, ela não sai.
- O **guarda** patrulha o telhado rumo a você: o toque no chão
  custa uma vida, mas pular por cima dele vale **+10**.
- Cada resgate tem **tempo** (60/45/35 segundos do fácil ao
  difícil, e o guarda anda mais rápido nos níveis altos);
  o tempo esgotado também custa uma vida. Os desenhos dos
  poços e sinos mudam a cada resgate.
- **Cota:** 4 resgates (padrão) ou 6. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, resgates/cota, vidas, tempo (`T` e
  a barra) e sinos tocados (`SINOS n/2`).

## Adaptações declaradas

- O guarda patrulheiro, a exigência de 2 sinos para o resgate,
  os pontos (+25/+100/+10), os desenhos alternados de
  poços/sinos, níveis, vidas, cota e bônus são acréscimos do
  padrão da frente; o original é pular os poços, recolher os
  sinos das torres e salvar a Esmerelda dentro do tempo.
- Controles do MC-1000 (O/P, M ou joystick 1, no lugar das
  teclas 5/8/0 do ZX81).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/quozimodos-revenge.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `quozimodos-revenge.wav` / `quozimodos-revenge.cas` | `quozimodos-revenge-basic.wav` / `quozimodos-revenge-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `quozimodos-revenge-mono.wav` / `quozimodos-revenge-mono.cas` | `quozimodos-revenge-mono-basic.wav` / `quozimodos-revenge-mono-basic.cas` |
| SG6 em blocos | `quozimodos-revenge-sg6.wav` / `quozimodos-revenge-sg6.cas` | `quozimodos-revenge-sg6-basic.wav` / `quozimodos-revenge-sg6-basic.cas` |

Na CG6, céu azul, telhado verde, torres e Esmerelda vermelhas,
sinos e Quozimodo amarelos e guarda vermelho. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, telhado verde, torres
vermelhas e sinos amarelos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `quozimodos-revenge` | `$3074` |
| `quozimodos-revenge-basic` | `$3252` |
| `quozimodos-revenge-mono` | `$303E` |
| `quozimodos-revenge-mono-basic` | `$321C` |
| `quozimodos-revenge-sg6` | `$2F55` |
| `quozimodos-revenge-sg6-basic` | `$3133` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição/altura/sinos/poços/guarda, toca os sinos pulando,
  cruza os poços e cumpre a cota pelo teclado e um resgate
  pelo joystick 1, além de patrulha do guarda, queda no poço,
  pausa, cota 6 e derrota:
  - CG6: **81/81**;
  - RG6: **82/82** (checagem extra preto sobre branco);
  - SG6: **81/81**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.
