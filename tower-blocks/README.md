# Tower Blocks — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 574 da frente ZX 81 - MC 1000. O avião cruza o
topo da cidade e desce uma linha a cada passagem: a única
chance de sobreviver é arrasar os prédios até o chão com as
bombas — senão o avião bate num deles e cai.

## Origem e troca declarada

O cogitado reservado da sequência era **“Selmamen Apprentice
Rat”**. Não foi localizada edição ZX81/TS1000 confirmada
desse título. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Tower Blocks**, type-in **ZX81** de **Russell Wooberry**;
- revista ***Home Computing Weekly***, n. 94, **8 a 14 de
  janeiro de 1985**, página **26**;
- o corpo da edição confere a mecânica: é um “ZX81 PROGRAM”
  em que “a única chance de sobrevivência é arrasar aqueles
  prédios até o chão — senão o seu avião bate e você morre”,
  com o título de chamada “Bomb those skyscrapers!”. O título
  **Tower Blocks** é o do índice de type-ins da revista (a
  listagem não trazia título próprio).

Anti-duplicado: slug `tower-blocks`, variantes com/sem hífen,
título e fonte revista+edição+página foram conferidos nos
três catálogos (principal, faixa B e faixa C), em `repo/` e
em todas as pastas `sequencia-*/` — livres. Candidatos
descartados no caminho: Nichomachus/Nicomachus e Widget
(SYNC, já convertidos), Four in a Row (ZX Computing,
agosto/setembro de 1982, p. 106 — mesmo jogo de Line Four e
Connect Four, já convertidos), Mars Landing e Seek (ZX
Computing, agosto/setembro de 1982, p. 64 — são de ZX80),
Colourthello (idem, p. 75 — é de Spectrum), Asteroid Storm
(mesma página de Asteroid Adventure, já convertido) e ZX
Bingo (mesma página de Mini Bingo, já convertido). A pasta
reservada `cogitado-selmamen-apprentice-rat/` foi renomeada
para `tower-blocks/` logo ao decidir o substituto, e as
pastas das sequências 573/574 foram reconferidas antes de
finalizar, sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 cidades), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O avião voa sozinho da esquerda para a direita e **desce
  uma linha a cada passagem**. **M** (ou fogo) solta a bomba,
  que cai reta e derruba o **bloco do topo** do prédio
  atingido. Só uma bomba cai por vez. **O/P** (ou
  esquerda/direita no joystick) freia/acelera o voo por
  alguns instantes.
- Bater num prédio ou no chão, ou deixar o tempo da cidade
  acabar (120/95/75 segundos conforme o nível), custa uma
  vida e uma cidade nova é sorteada.
- Pontos: **10** por bloco derrubado, **50** por prédio
  arrasado, **200** por cidade inteira no chão.
- **Cota:** 2 cidades (padrão) ou 3, com 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300, mais 100 por vida restante e 2 por segundo que
  sobrar. Cada cidade seguinte nasce com prédios um bloco
  mais altos (até o teto da grade).
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cidades/cota e vidas; as linhas
  de informação mostram cidades, tempo, prédios de pé e
  blocos restantes.

## Adaptações declaradas

- A cidade virou uma grade 20×10 com 10 prédios de alturas
  sorteadas; o avião desce uma linha por passagem e a bomba
  derruba um bloco por vez — a forma jogável do “arrasar os
  prédios até o chão ou bater” do original.
- Cota de 2/3 cidades, tempo por cidade, níveis, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm o avião, os prédios, as
  bombas e a batida como derrota.
- Controles do MC-1000 (M, O/P ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/tower-blocks.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tower-blocks.wav` / `tower-blocks.cas` | `tower-blocks-basic.wav` / `tower-blocks-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tower-blocks-mono.wav` / `tower-blocks-mono.cas` | `tower-blocks-mono-basic.wav` / `tower-blocks-mono-basic.cas` |
| SG6 em blocos | `tower-blocks-sg6.wav` / `tower-blocks-sg6.cas` | `tower-blocks-sg6-basic.wav` / `tower-blocks-sg6-basic.cas` |

Na CG6, céu azul, avião, bomba e textos amarelos, prédios
vermelhos com topo verde e chão vermelho. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `tower-blocks` | `$2EE8` |
| `tower-blocks-basic` | `$30C6` |
| `tower-blocks-mono` | `$2E9B` |
| `tower-blocks-mono-basic` | `$3079` |
| `tower-blocks-sg6` | `$2F1C` |
| `tower-blocks-sg6-basic` | `$30FA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  bombardeiro que lê avião e grade e solta a bomba sobre
  cada prédio ainda de pé — fecha a cota de 2 cidades pelo
  teclado e arrasa uma pelo joystick 1, além de pausa, cota
  3 e derrota sem soltar bomba nenhuma, até o avião bater:
  - CG6: **78/78**;
  - RG6: **79/79** (checagem extra preto sobre branco);
  - SG6: **78/78**.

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
