# Converting Programs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 411 da frente ZX 81 - MC 1000. Converter um
programa de outra máquina para o ZX81 é conferir limites e
comandos: PLOT, PRINT AT, RND, LEN e VAL viram perguntas
com quatro cartões de valor.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bricklayers
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título — é conto/fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Converting Programs**, seção de **Tim Hartnell** em
  ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, 1982), **pp. 110-112**;
- o sumário confere: Converting Programs p. 110, antes de
  Specifications p. 113, Character Set pp. 116-119 e
  Fitting the New ROM p. 120, já convertidos em outras
  páginas/seções — sem colisão de página/seção.

Anti-duplicado: slug `converting-programs`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes com e sem hífen,
com espaço e tudo junto — livres, e distinto de Conversion
Chart e Currency Converter já convertidos. As irmãs da 410
reivindicaram arrows-game, lunar-landing, fitting-the-new-rom
e character-set; as irmãs da 411 reivindicam em paralelo
outros substitutos, sem colisão com este. A pasta reservada
`cogitado-bricklayers-apprentice-rat/` foi renomeada para
`converting-programs/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título/descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 conversões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra a pista da conversão (PLOT máximo X/Y
  na grade 64×44, PRINT AT na tela 24×32, dado
  `INT(RND*6)+1`, `LEN` de CONVERTE, `VAL` somando) e
  **quatro cartões de valor**: um certo e três errados.
  **O/P** e **A/Z** movem o cursor e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- Nível fácil: 20 s por rodada e distratores longe;
  normal: 15 s; difícil: 10 s e distratores perto.
- Acertar vale pontos com o tempo restante e a sequência;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  valor certo (“ERA …”).
- **Cota:** 6 conversões (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- Perguntas, pistas e valores são próprios, em pt-BR sem
  acentos (7 tipos de conversão); do original vêm o tema de
  converter programas para o ZX81 e os limites/comandos da
  máquina. Relógio, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/converting-programs.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `converting-programs.wav` / `converting-programs.cas` | `converting-programs-basic.wav` / `converting-programs-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `converting-programs-mono.wav` / `converting-programs-mono.cas` | `converting-programs-mono-basic.wav` / `converting-programs-mono-basic.cas` |
| SG6 em blocos | `converting-programs-sg6.wav` / `converting-programs-sg6.cas` | `converting-programs-sg6-basic.wav` / `converting-programs-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaque vermelho.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `converting-programs` | `$329E` |
| `converting-programs-basic` | `$347C` |
| `converting-programs-mono` | `$32C1` |
| `converting-programs-mono-basic` | `$349F` |
| `converting-programs-sg6` | `$3442` |
| `converting-programs-sg6-basic` | `$3620` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, acerta e erra de propósito, fecha a
  cota de 6 pelo teclado, além de pausa, cota 10, nível e
  derrota pelo joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
