# ZX81 Fast Load — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 579 da frente ZX 81 - MC 1000. Na bancada, a fita
fica entre a pilha de fitas e o gravador enquanto você escolhe
o baud certo da carga — e o ruído cruza o topo para roubar seu
tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Clatskaniemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico/type-in ZX81
confirmado ainda não convertido:

- **ZX81 Fast Load**, utilitário ZX81 de **Ian Deaville**;
- revista ***ZX Computing***, **fevereiro/março de 1986**,
  **p. 78** (índice de type-ins da revista: utilitário, ZX81,
  BASIC e código de máquina).

Anti-duplicado: título, slug `zx81-fast-load` (com e sem
hífen), autor e fonte+edição+página foram conferidos nos três
catálogos da frente, em `repo/` e em todas as pastas
`sequencia-*/` das três faixas — livres. O **Fast Load Save**
da Musamy é outro produto; **Mini Bingo**, **Monster Pit**,
**Weather Report** e **Resistor**, já convertidos, não colidem
com este título nem com esta fonte. Candidatos descartados por
colisão ou armadilha de corpo de edição incluíram Tourist Trap
(ZX80 na ZX Computing de verão de 1982; Spectrum na de
agosto/setembro de 1983), Forty-Niner, Micromouse,
Three-Dimensional Cubes, Air Raid, Pit with Monsters/Monster
Pit, Pontoons/Pontoon, Weather Records/Weather Report e
Resistor Colour Code/Resistor. A pasta reservada
`cogitado-clatskaniemen-apprentice-rat/` foi renomeada para
`zx81-fast-load/` logo ao decidir o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública do
utilitário de carga rápida, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 cargas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada carga mostra uma **fita** no centro, entre a pilha de
  fitas e o gravador, com o **cabeçote** voando entre os dois,
  e **quatro cartões de baud** embaixo: 300, 600, 1200 e 2400.
  **O/P** e **A/Z** movem o cursor entre os cartões e **M**
  (ou fogo) confirma. No joystick 1, as direções e o fogo
  fazem o mesmo.
- A regra: escolher o **menor baud que cumpre o prazo sem
  passar do teto da fita** — fita **BOA** aguenta até 2400,
  **MEDIA** até 1200, **GASTA** até 600 e **RUIM** só 300. O
  tempo de carga é o tamanho em KB vezes 8, dividido pelo baud
  em milhares de bits por segundo, em segundos aproximados.
- **Nível fácil:** só a qualidade da fita (escolher o teto),
  30 s por carga. **Normal:** tamanho e prazo (16K em 2 min
  pede 1200; 2K em 1 min, só 300), 25 s. **Difícil:** os dois
  juntos, com o **selo de qualidade piscando** na fita, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  baud certo (“ERA …”).
- O **ruído** cruza o topo de tempos em tempos (aviso “RUIDO
  VEM!”); se chegar ao gravador antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 6 cargas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, cargas/cota e vidas, o cenário da
  carga e o tempo com as cargas (`TEMPO 25 CARGA 2`).

## Adaptações declaradas

- O utilitário de carga rápida vira jogo de bancada: cenários,
  fitas e tetos de baud são próprios, em pt-BR sem acentos
  (6 cenários por nível, 18 no total); os quatro cartões são
  sempre os bauds 300/600/1200/2400 em posições sorteadas.
- O ruído que rouba tempo, o relógio por carga, pontos, vidas,
  cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/zx81-fast-load.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx81-fast-load.wav` / `zx81-fast-load.cas` | `zx81-fast-load-basic.wav` / `zx81-fast-load-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx81-fast-load-mono.wav` / `zx81-fast-load-mono.cas` | `zx81-fast-load-mono-basic.wav` / `zx81-fast-load-mono-basic.cas` |
| SG6 em blocos | `zx81-fast-load-sg6.wav` / `zx81-fast-load-sg6.cas` | `zx81-fast-load-sg6-basic.wav` / `zx81-fast-load-sg6-basic.cas` |

Na CG6, fundo azul, fita/gravador amarelos, pilha e chão
verdes, ruído e cursor vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os cartões
em fonte de blocos 3×5.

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
| `zx81-fast-load` | `$3624` |
| `zx81-fast-load-basic` | `$3802` |
| `zx81-fast-load-mono` | `$35B3` |
| `zx81-fast-load-mono-basic` | `$3791` |
| `zx81-fast-load-sg6` | `$35B7` |
| `zx81-fast-load-sg6-basic` | `$3795` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o ruído cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 cargas pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
