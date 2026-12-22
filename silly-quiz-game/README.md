# Silly Quiz Game — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 562 da frente ZX 81 - MC 1000. Quiz de perguntas:
cada pergunta tem 4 cartões de resposta e só um traz a
palavra-chave certa — escolha o cartão que bate.

## Origem e troca declarada

O cogitado reservado da sequência era **“Redmondmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — é conto/fábula clássica, sem jogo
ZX81 nas buscas. Pela regra de troca da frente, ele foi
substituído por um programa ZX81 ainda não convertido:

- **Silly Quiz Game**, de **Trevor Toms**, programa ZX81 16K
  do livro ***The ZX81 Pocket Book***, Phipps Associates,
  **1981**, capítulo 2 “Searching for Strings”, páginas
  **11–13**;
- no corpo do livro, o quiz ilustra a rotina de busca de
  string (INSTR): a resposta vale se contiver a palavra-chave
  esperada, e o placar conta acertos sobre o total de
  perguntas.

Anti-duplicado: slug `silly-quiz-game`, título e variantes
`silly quiz`/`quiz` foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/` — livres; os outros jogos “quiz” já
convertidos (Arithmetic Series Quiz, Educational Quiz,
Family Quiz, Multiplication Quiz) são títulos distintos.
Candidatos descartados nas buscas: Space Shootdown,
Pinning the Tail on a Donkey (já convertido como Pin the
Tail) e Tunnels & Trolls Character Generator, do mesmo
livro, já convertidos; Clearance, Paintpad e Cave Conflict
são Spectrum no corpo das edições; Ol' Faithful é ZX80.
A pasta reservada `cogitado-redmondmen-apprentice-rat/` foi
renomeada para `silly-quiz-game/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo do livro, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra o número da pergunta, as chances
  restantes, a pergunta, o tempo restante e os erros
  (E0/3 a E2/3). Os 4 cartões de resposta ficam em grade
  2x2, com moldura vermelha no cartão escolhido. **O/P**
  muda a coluna, **A/Z** muda a fileira e **M** (ou fogo)
  confirma o cartão. No joystick 1, as direções e o fogo
  fazem o mesmo.
- Só um cartão traz a palavra-chave certa; os outros três
  são respostas plausíveis para a mesma pergunta.
- **Níveis:** fácil, 60 segundos por pergunta; normal, 45
  segundos; difícil, 30 segundos. O banco tem 24 perguntas
  novas em português, sorteadas sem repetir a anterior.
- Cartão que não bate é marcado com **X** e gasta uma
  tentativa, com nova chance na mesma pergunta. Na
  **terceira errada**, ou quando o **tempo esgota**, a
  palavra certa é revelada no quadro e custa uma vida.
- **Pontos:** acertar vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do original vem o quiz cuja resposta vale pela
  palavra-chave contida nela e o placar de acertos. A forma
  de jogo — resposta escolhida entre 4 cartões em vez de
  digitada, perguntas novas em português, cartão errado
  marcado, tempo por pergunta, níveis, vidas, pontos e
  bônus — é acréscimo do padrão da frente para partida solo
  curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/silly-quiz-game.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `silly-quiz-game.wav` / `silly-quiz-game.cas` | `silly-quiz-game-basic.wav` / `silly-quiz-game-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `silly-quiz-game-mono.wav` / `silly-quiz-game-mono.cas` | `silly-quiz-game-mono-basic.wav` / `silly-quiz-game-mono-basic.cas` |
| SG6 em blocos | `silly-quiz-game-sg6.wav` / `silly-quiz-game-sg6.cas` | `silly-quiz-game-sg6-basic.wav` / `silly-quiz-game-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, cartões
amarelos de moldura verde (vermelha no escolhido) e textos
vermelhos e amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `silly-quiz-game` | `$33C8` |
| `silly-quiz-game-basic` | `$35A6` |
| `silly-quiz-game-mono` | `$33E4` |
| `silly-quiz-game-mono-basic` | `$35C2` |
| `silly-quiz-game-sg6` | `$34A6` |
| `silly-quiz-game-sg6-basic` | `$3684` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere a pergunta e o único cartão certo, erra cartões de
  propósito, fecha a cota de 6 pelo teclado, joga uma rodada
  pelo joystick 1, acerta no difícil e perde as vidas
  errando cartões, além de cartão marcado, pausa, cota 10 e
  níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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
