# Tax Shelter Time Bomb — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 357 da frente ZX 81 - MC 1000. A bomba rola
na rua rumo ao fisco enquanto você calcula quando o
abrigo fiscal deixa de cobrir a renda — e um fiscal
cruza o topo para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dove and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por
um clássico ZX81 confirmado ainda não convertido:

- **Tax Shelter Time Bomb**, de **David Lipman**,
  type-in **ZX81/TS1000** na ***SYNC***, **vol. 4, nº 1,
  janeiro/fevereiro de 1984**, **p. 29** (sumário da
  edição: “29 Tax Shelter Time Bomb … Lipman — When do
  the taxes begin?”; índice do Timex/Sinclair Computers
  confirma ZX81/TS1000, type-in);
- a descrição pública do programa confere a mecânica:
  ele calcula o ponto em que um investimento com abrigo
  fiscal passa a gerar renda tributável — quando
  começam os impostos.

Anti-duplicado: slug `tax-shelter-time-bomb`, título e
fonte (revista+edição+página) foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e
sem hífen — livres (Brick Buster e Highway Robbery,
da mesma revista, já convertidos, são outros jogos).
A pasta reservada `cogitado-dove-dog/` foi renomeada
para `tax-shelter-time-bomb/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O modelo é simples e está na ajuda: no **ano 1** vale
  o **escudo inicial** (dedução, em destaque `ESC …`),
  que **cai um valor fixo todo ano** (`CAI …` na linha
  do tempo) contra uma **renda fixa** (`RENDA …`).
  Tributa no **primeiro ano em que o escudo fica menor
  que a renda**. Exemplo: escudo 1300, cai 200 e renda
  800 dão escudos 1300, 1100, 900, 700 — tributa no
  ano 4, com 100 de renda tributável.
- Cada pergunta tem **quatro cartões** com a resposta:
  uma certa e três de valores vizinhos. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou
  fogo) confirma. No joystick 1, as direções e o fogo
  fazem o mesmo.
- **Nível fácil:** só **em que ano** tributa, 30 s por
  pergunta. **Normal:** alterna o ano e a **renda
  tributável** nesse ano (renda − escudo do ano), 25 s.
  **Difícil:** alterna renda tributável, **imposto**
  nesse ano a uma alíquota mostrada (`ALIQ … IMPOSTO?`,
  10, 20 ou 30 por cento da renda tributável) e o ano,
  com valores maiores, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra
  a resposta certa (“ERA …”).
- O **fiscal** cruza o topo de tempos em tempos (aviso
  “FISCAL VEM!”); se chegar ao fisco antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o tipo da
  pergunta (“EM QUE ANO?”, “RENDA TRIBUTAVEL”, “ALIQ …
  IMPOSTO?”) e o tempo com a queda anual
  (`TEMPO 25 CAI 200`).

## Adaptações declaradas

- Do original vêm o título e a pergunta central: o ponto
  em que o abrigo fiscal passa a gerar renda tributável.
  O utilitário financeiro virou jogo com um modelo
  simplificado e declarado na ajuda (escudo inicial caindo
  um valor fixo por ano contra renda fixa; ano 1 com o
  escudo inicial): a bomba rolando rumo ao fisco, os
  quatro cartões (erradas de valores vizinhos da
  resposta), os três níveis (ano, renda tributável e
  imposto a uma alíquota), o fiscal que rouba tempo, o
  relógio por pergunta, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente. Os valores são inteiros
  e sem moeda desenhada.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/tax-shelter-time-bomb.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tax-shelter-time-bomb.wav` / `tax-shelter-time-bomb.cas` | `tax-shelter-time-bomb-basic.wav` / `tax-shelter-time-bomb-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tax-shelter-time-bomb-mono.wav` / `tax-shelter-time-bomb-mono.cas` | `tax-shelter-time-bomb-mono-basic.wav` / `tax-shelter-time-bomb-mono-basic.cas` |
| SG6 em blocos | `tax-shelter-time-bomb-sg6.wav` / `tax-shelter-time-bomb-sg6.cas` | `tax-shelter-time-bomb-sg6-basic.wav` / `tax-shelter-time-bomb-sg6-basic.cas` |

Na CG6, céu azul, bomba e fiscal vermelhos, abrigo e rua
verdes, fisco e textos amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5; na SG6 o escudo, a queda,
a renda e o tipo da pergunta (`ANO?`/`TRIB`/`IMP…`) vão
nas linhas de informação em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `tax-shelter-time-bomb` | `$366E` |
| `tax-shelter-time-bomb-basic` | `$384C` |
| `tax-shelter-time-bomb-mono` | `$35FD` |
| `tax-shelter-time-bomb-mono-basic` | `$37DB` |
| `tax-shelter-time-bomb-sg6` | `$34D0` |
| `tax-shelter-time-bomb-sg6-basic` | `$36AE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`. Na CG6 e na RG6, escudo 1300,
  queda 200 e renda 800 dão o ano 4 no cartão certo.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a conta do ano em que
  tributa (escudo do ano menor que a renda e o do ano
  anterior maior ou igual), espera o fiscal cruzar e
  roubar tempo, acerta e erra de propósito, fecha a cota
  de 6 acertos pelo teclado, deixa o tempo esgotar, além
  de pausa, cota 10, nível difícil e derrota pelo
  joystick 1:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre branco);
  - SG6: **104/104**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
