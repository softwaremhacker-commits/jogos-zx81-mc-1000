# The Logical Operators — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 584 da frente ZX 81 - MC 1000. Quiz sobre os
operadores lógicos AND, OR e NOT do BASIC Sinclair:
leia a pergunta e acerte o cartão com a resposta certa
antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Carsonmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um artigo ZX81
confirmado ainda não convertido:

- **The Logical Operators**, artigo com o programa de
  demonstração **Dots**, de Zardetto Aker, revista
  **SYNC**, volume 3, número 5, setembro/outubro de
  1983, páginas **76–79** (1K RAM);
- o corpo da edição confere a mecânica: AND tem
  prioridade sobre OR; `(125 AND falso)` vale 0 e o
  AND lê-se como “se”; sem exclusividade mútua, com
  N=10 a soma 100+150+200 dá GOTO 350; texto AND falso
  é a cadeia vazia; `(10 OR verdadeiro)` vale 1 e o OR
  lê-se como “se não”; NOT tem prioridade sobre AND e
  OR; em Dots, G para o programa e a caneta que sai por
  uma borda volta pela oposta. É material ZX81/TS1000,
  não Spectrum nem ZX80.

Anti-duplicado: slug `the-logical-operators`, título,
variantes com e sem hífen e fonte+edição+páginas foram
conferidos nos três catálogos, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas das
sequências 583 e 584 — livres. A pasta reservada
`cogitado-carsonmen-apprentice-rat/` foi renomeada para
`the-logical-operators/` imediatamente ao decidir o
substituto, como reserva contra colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do artigo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por pergunta), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com as 7
  perguntas e respostas, e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada traz uma das **7 perguntas** do artigo
  (AND antes do OR; AND falso vale 0; soma não
  exclusiva 350; texto AND falso é vazio; OR verdadeiro
  vale 1; NOT em primeiro lugar; em Dots, G para) e
  **4 cartões**; mova o cursor com **O/P/A/Z** (ou as
  direções do joystick 1) e confirme com **M** (ou
  fogo). Acerto vale 100 pontos mais bônus de tempo e
  de sequência; erro ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- O artigo virou quiz de 4 cartões sobre 7 perguntas,
  com níveis, cota 6/10, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo
  curta. Do artigo vêm a prioridade de AND e de NOT, os
  valores 0, 1, 350 e vazio das expressões lógicas e o
  G que para o Dots.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-logical-operators.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-logical-operators.wav` / `the-logical-operators.cas` | `the-logical-operators-basic.wav` / `the-logical-operators-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-logical-operators-mono.wav` / `the-logical-operators-mono.cas` | `the-logical-operators-mono-basic.wav` / `the-logical-operators-mono-basic.cas` |
| SG6 em blocos | `the-logical-operators-sg6.wav` / `the-logical-operators-sg6.cas` | `the-logical-operators-sg6-basic.wav` / `the-logical-operators-sg6-basic.cas` |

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
| `the-logical-operators` | `$3506` |
| `the-logical-operators-basic` | `$36E4` |
| `the-logical-operators-mono` | `$3529` |
| `the-logical-operators-mono-basic` | `$3707` |
| `the-logical-operators-sg6` | `$36AA` |
| `the-logical-operators-sg6-basic` | `$3888` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que joga pelo
  teclado até cumprir a cota de 6 (com vida extra na
  metade), testa pausa/R/T, cota 10, Q inerte, e pelo
  joystick 1 acerta e depois erra até perder as vidas:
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
