# String Sort — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 551 da frente ZX 81 - MC 1000. Quatro nomes
aparecem em cartões: acerte o que vem primeiro na
ordem alfabética antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Durhammen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **String Sort**, de **Graham Charlton**, type-in
  **ZX81** em *ZX Computing*, agosto/setembro de 1982,
  p. 36, na seção “String along with your friends”;
- o índice de type-ins da revista o classifica como
  utilitário ZX81 em BASIC (não Spectrum nem ZX80):
  ordena textos (strings) em ordem alfabética, ao lado
  do Telephone Directory da mesma seção. Os descartados
  por não serem ZX81 no corpo conferido incluem
  Tourist Trap (ZX80 na edição de verão de 1982 e
  Spectrum na de agosto/setembro de 1983), Snakes
  Alive in Outer Space e Colourthello (Spectrum).

Anti-duplicado: slug `string-sort`, título, variantes
com e sem hífen (`stringsort`) e fonte+edição+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da
sequência 551 (Rivergrovemen, Lakeoswegomen e
Westlinnmen Apprentice Rat) — livres. É distinto de
**Stringing Along with the ZX81** (SYNC) e de
**Sorting It Out**, já convertidos: título, autor e
fonte diferentes. A pasta reservada
`cogitado-durhammen-apprentice-rat/` foi renomeada
para `string-sort/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por rodada), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com um exemplo,
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle,
  sem misturar.
- Cada rodada mostra **4 nomes** em cartões; o cartão
  certo é o nome que vem **primeiro na ordem
  alfabética**. São 7 conjuntos: ANA/BRUNO/CARLA/DIEGO,
  MARIA/OTAVIO/PAULO/RENATA, ALBERTO/ALICE/AMANDA/ANDRE,
  CARLOS/CECILIA/CELSO/CESAR, FABIANA/FABIO/FLAVIA/FRED,
  GABRIEL/GERALDO/GILDO/GUSTAVO e ZELIA/ZENON/ZILDA/ZULEICA
  — nos conjuntos avançados as iniciais se repetem e é
  preciso comparar letra a letra (ALB vem antes de ALI).
  Mova o cursor com **O/P/A/Z** (ou as direções do
  joystick 1) e confirme com **M** (ou fogo). Acerto vale
  100 pontos mais bônus de tempo e de sequência; erro ou
  tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- O utilitário de ordenação virou quiz de 4 cartões
  sobre qual nome vem primeiro na ordem alfabética, com
  níveis, cota 6/10, vidas, pontos e bônus — acréscimos
  do padrão da frente para partida solo curta. Do
  original vêm a ordenação alfabética de textos e o
  tema de lista de nomes/telefones da seção.
- Os 7 conjuntos de nomes são novos, em português e sem
  acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/string-sort.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `string-sort.wav` / `string-sort.cas` | `string-sort-basic.wav` / `string-sort-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `string-sort-mono.wav` / `string-sort-mono.cas` | `string-sort-mono-basic.wav` / `string-sort-mono-basic.cas` |
| SG6 em blocos | `string-sort-sg6.wav` / `string-sort-sg6.cas` | `string-sort-sg6-basic.wav` / `string-sort-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `string-sort` | `$3004` |
| `string-sort-basic` | `$31E2` |
| `string-sort-mono` | `$3027` |
| `string-sort-mono-basic` | `$3205` |
| `string-sort-sg6` | `$31A8` |
| `string-sort-sg6-basic` | `$3386` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere os
  7 conjuntos de nomes, o cartão certo como o primeiro
  na ordem alfabética e os 4 cartões, joga pelo teclado
  até cumprir a cota de 6 (com vida extra na metade),
  testa pausa/R/T, cota 10, Q inerte, e pelo joystick 1
  acerta e depois erra até perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
