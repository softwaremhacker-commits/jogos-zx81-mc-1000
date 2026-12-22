# What is an adventure game? — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 423 da frente ZX 81 - MC 1000. O que
é um jogo de aventura? Uma história em que o
jogador é o herói, parte em jornada por terra
desconhecida, sobrevive a perigos e volta com
tesouros, dando ordens ao computador e lendo
as cenas em texto. O jogador escolhe a resposta
certa entre quatro cartões, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Saints Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **What is an adventure game?**, capítulo de
  **Write Your Own Adventure Programs for Your
  Microcomputer**, de **Jenny Tyler** e
  **Les Howarth**, **Usborne**, **1983**,
  páginas **4–5**;
- o sumário e o corpo do livro foram conferidos:
  o livro traz a versão ZX81 (Timex 1000) de
  Haunted House nas páginas 39–45, e o capítulo
  define a aventura como história em que o
  jogador é o herói, em jornada por terra
  desconhecida, com o objetivo de sobreviver
  aos perigos e voltar com tesouros, dando
  instruções ao computador diante das
  descrições da tela; a aventura original não
  usava gráficos, valendo a imaginação do
  jogador, e o programa é como um banco de
  dados.

Anti-duplicado: slug `what-is-an-adventure-game`,
título e fonte livro+ano+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. Os
capítulos vizinhos do mesmo livro já convertidos
(Where to Start, Drawing a Grid, Hiding the
Treasures, Debugging Your Adventure, Useful
Objects, The Master Plan, Answers to Puzzles,
Getting into the Program) não foram reusados.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com o enunciado no quadro (linhas
  10–40): na história o jogador é o `HEROI`,
  volte com tesouros (`OURO`), você dá ao micro
  uma `ORDEM`, a cena vem descrita em `TEXTO`,
  o monstro vive na sua `MENTE`, o programa é
  banco de `DADOS` e sobreviva ao `RISCO`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores do próprio tema; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas da mente e do risco.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um capítulo que define o jogo de
  aventura em BASIC (com versão ZX81 do jogo de
  exemplo no mesmo livro); virou partida solo
  curta: quiz de 4 cartões sobre o capítulo, 7
  perguntas girando, distratores, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o tema e as
  regras perguntadas (jogador herói, tesouros,
  instruções ao computador, descrições em texto,
  imaginação sem gráficos, programa como banco
  de dados e perigos da jornada).
- As respostas foram abreviadas para caber no
  quadro e nos cartões (`HEROI`, `OURO`,
  `ORDEM`, `TEXTO`, `MENTE`, `DADOS`, `RISCO`).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/what-is-an-adventure-game.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `what-is-an-adventure-game.wav` / `.cas` | `what-is-an-adventure-game-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `what-is-an-adventure-game-mono.wav` / `.cas` | `what-is-an-adventure-game-mono-basic.wav` / `.cas` |
| SG6 em blocos | `what-is-an-adventure-game-sg6.wav` / `.cas` | `what-is-an-adventure-game-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `what-is-an-adventure-game` | `$2FB9` |
| `what-is-an-adventure-game-basic` | `$3197` |
| `what-is-an-adventure-game-mono` | `$2FDC` |
| `what-is-an-adventure-game-mono-basic` | `$31BA` |
| `what-is-an-adventure-game-sg6` | `$315D` |
| `what-is-an-adventure-game-sg6-basic` | `$333B` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, confere
  que o cartão certo é a resposta do capítulo,
  move o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo teclado e um
  acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
