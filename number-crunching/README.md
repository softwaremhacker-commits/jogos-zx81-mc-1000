# Number Crunching — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 396 da frente ZX 81 - MC 1000. O capítulo de
triturar números do livro vira partida: a tela mostra
**A**, **B** e **C** e uma das duas fórmulas do capítulo
— **K = A×B/C** ou **K = (A+C)/(B+C−A)** — e o jogador
ajusta o palpite até o **K inteiro exato**, com pista de
maior/menor a cada erro.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Locksmith and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Number Crunching**, de **Tim Hartnell**, no livro
  **Making the Most of Your ZX81** (Reston, **1981**),
  páginas **22–25**;
- o corpo da edição confere a mecânica: o capítulo trata
  da habilidade fundamental do ZX81 de trabalhar com
  números; o programa *MATHS DEMONSTRATION* pede um
  número **A**, um segundo **B** e mais um **C**, calcula
  **K = A*B/C** e imprime “A multiplied by B, divided by
  C equals K”; em seguida o leitor muda as linhas para a
  forma **K = (A+C)/(B+C−A)**. O capítulo segue com o
  truque de dois jogadores (*Number Juggle*, já convertido
  em outra sequência) e com a pausa de jogo.

Anti-duplicado: slug `number-crunching`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen, com espaço e tudo junto — livres
(*Number Cruncher*, Sinclair Programs, julho de 1983,
p. 7, e *Dragon Crunch* são outros jogos, já convertidos;
o *Number Juggle* do mesmo capítulo também já foi
convertido, com outra mecânica). As irmãs da 396
reivindicaram `gone-out-bizzy-back-soon`, `pot-shot` e
`strictly-functional`, sem colisão com este título. A
pasta reservada `cogitado-locksmith-rat/` foi renomeada
para `number-crunching/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 contas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra `MATHS DEMO`, os valores `A=.. B=.. C=..`,
  a fórmula da rodada (`K=A X B / C` ou `K A+C / B+C-A`),
  o palpite atual (`K? 31 TENTA 0/8`, começando em 31), a
  pista, a faixa ainda possível (`FAIXA 2-99`) e uma régua
  com a posição do palpite. As fórmulas alternam a cada
  rodada e **A, B e C são sorteados de modo que K seja
  sempre inteiro exato**.
- **O/P** ajusta o palpite de 1 em 1, **A/Z** de 10 em 10
  (ou as direções do joystick 1: esquerda/direita ±1,
  cima/baixo ±10); **M** (ou fogo) confirma o palpite. Se
  é o K exato, acerto; se não, a pista responde **K
  MAIOR!** ou **K MENOR!** e a faixa aperta. Esgotar as
  tentativas ou o tempo custa uma vida e mostra qual era
  o K.
- **Nível:** fácil dá 8 tentativas e 30 s por rodada,
  normal 6 tentativas e 25 s, difícil 5 tentativas e
  20 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e
  10 por acerto da sequência. **Cota:** 6 contas (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T27 SEQ1`).

## Adaptações declaradas

- O capítulo (demonstração de cálculo com A, B, C e as
  duas formas de K) virou partida solo curta: A, B e C
  sorteados por rodada com K inteiro exato garantido pela
  construção, alternância das duas fórmulas, ajuste do
  palpite por teclas/joystick, confirmação com M/fogo,
  pista maior/menor, faixa que aperta, régua de posição,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm o
  *MATHS DEMONSTRATION*, as variáveis A, B, C e K e as
  duas fórmulas **K = A*B/C** e **K = (A+C)/(B+C−A)**.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente. Na tela, `X` faz as vezes do sinal de
  multiplicação e os parênteses da segunda fórmula são
  omitidos por falta de glifo na fonte de blocos.

## Versões e fitas

O mesmo fonte C (`src/number-crunching.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `number-crunching.wav` / `number-crunching.cas` | `number-crunching-basic.wav` / `number-crunching-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `number-crunching-mono.wav` / `number-crunching-mono.cas` | `number-crunching-mono-basic.wav` / `number-crunching-mono-basic.cas` |
| SG6 em blocos | `number-crunching-sg6.wav` / `number-crunching-sg6.cas` | `number-crunching-sg6-basic.wav` / `number-crunching-sg6-basic.cas` |

Na CG6, fundo azul, contas e textos amarelos, destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (conta,
  pista, faixa, régua e placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `number-crunching` | `$2C28` |
| `number-crunching-basic` | `$2E06` |
| `number-crunching-mono` | `$2C4B` |
| `number-crunching-mono-basic` | `$2E29` |
| `number-crunching-sg6` | `$2D50` |
| `number-crunching-sg6-basic` | `$2F2E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  ajusta o palpite (±1/±10) até o K exato e confirma com
  M/fogo — confere A, B, C e a fórmula da primeira rodada
  recomputando o K, fecha a cota de 6 pelo teclado,
  acerta pelo joystick 1 e perde as 3 vidas esgotando as
  tentativas com um valor errado, além de Q inerte, pausa,
  cota 10 e níveis:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.
