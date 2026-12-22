# Expression Evaluation — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 562 da frente ZX 81 - MC 1000. O avaliador de
expressões da ROM de 8K do ZX81 vira quiz: diante de uma
pergunta sobre os endereços do avaliador, os segmentos
RND/PI/INKEY$ e as prioridades dos operadores, escolhe-se,
entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Sistersmen Apprentice
Rat"** (série Apprentice Rat). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de troca da frente, ele
foi substituído por um artigo ZX81 confirmado ainda não
convertido:

- **An Introduction to Expression Evaluation**, de **Ian
  Logan**, artigo **ZX81/TS1000**, revista ***SYNC***, **vol. 2
  nº 3**, **maio/junho de 1982**, **pp. 16-18**;
- o corpo da edição confere: é o estudo do "expression
  evaluator" da ROM de 8K do ZX80/81, em **0F55-111B** (ROM
  melhorada), com definições, prioridades dos operadores e os
  segmentos de RND (0F59), PI (0F8C) e INKEY$ (0F9D) — não é
  Spectrum nem só ZX80.

Anti-duplicado: slug `expression-evaluation`, título e fonte
revista+edição+página (SYNC, vol. 2 nº 3, mai/jun 1982,
pp. 16-18) foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes `expression`/`evaluation`
e as pastas paralelas da sequência 562 — livres. Candidatos
descartados: Space Warp (mesma edição, classificado só ZX80 no
índice) e Chase, Elimination, BOLEX, Arithmetic Series Quiz,
Degrees/Grads/Radians, Mouthful, Arithmetic with a Smile,
Block Transfers, Least Squares, Sweeper, Brick Buster, The ZX
Stock Exchange, Quick Draw, Extensions to Basic e Memory
Scrunching (já convertidos). A pasta reservada
`cogitado-sistersmen-apprentice-rat/` foi renomeada para
`expression-evaluation/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B**
  alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7
  perguntas e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre
  o artigo: **INICIO?** (avaliador começa em 0F55), **FIM?**
  (termina em 111B), **RND?** (segmento em 0F59), **PI?**
  (segmento em 0F8C), **INKEY$?** (segmento em 0F9D),
  **PRIOR X?** (prioridade da multiplicação é 8) e **2+4*3?**
  (vale 14, pois a multiplicação liga mais que a adição).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>`
  entre os **4 cartões** em 2×2, com a resposta embaralhada e
  distratores vizinhos do próprio tema (0ACF/111B/0F59,
  0F55/0F8C/0F9D, 0F8C/0F9D/0ACF, 0F59/0F9D/111B,
  0F59/0F8C/0F55, 6/10/16, 18/24/9); **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida, e a mensagem mostra o
  valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil
  10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por
  acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o "baixo"
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um artigo de estudo da ROM; virou partida solo
  curta: quiz de 4 cartões sobre as 7 perguntas do avaliador de
  expressões, com distratores vizinhos, níveis, tempo, vidas,
  cota, pontos e bônus do padrão da frente. Do original vêm o
  tema e o título; os fatos são os do artigo (avaliador em
  0F55-111B; RND em 0F59; PI em 0F8C; INKEY$ em 0F9D;
  prioridade de `*` é 8 e a de `+` é 6, logo 2+4*3 = 14). Na
  tela, o sinal de multiplicação aparece como `X`, pois a fonte
  do jogo não tem o glifo `*`.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/expression-evaluation.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `expression-evaluation.wav` / `.cas` | `expression-evaluation-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `expression-evaluation-mono.wav` / `.cas` | `expression-evaluation-mono-basic.wav` / `.cas` |
| SG6 em blocos | `expression-evaluation-sg6.wav` / `.cas` | `expression-evaluation-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `expression-evaluation` | `$3477` |
| `expression-evaluation-basic` | `$3655` |
| `expression-evaluation-mono` | `$349A` |
| `expression-evaluation-mono-basic` | `$3678` |
| `expression-evaluation-sg6` | `$361B` |
| `expression-evaluation-sg6-basic` | `$37F9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  pergunta da memória, confere a resposta certa do artigo,
  cartões distintos e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além de Q inerte, pausa,
  cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
