# Loops — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 445 da frente ZX 81 - MC 1000.
Os laços FOR/NEXT do capítulo: soma de 1 a N,
STEP 2, quadrado final, laço aninhado, contagem
com STEP -1, soma dos pares e acumulador +3.
O jogador escolhe a resposta certa entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Professionals Apprentice and the Rat”**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **Loops**, capítulo **9**, página **59** de
  **Mastering Your Timex Sinclair 1000
  Personal Computer**, de **Tim Hartnell e
  Dilwyn Jones** (Bantam Books, **1983**),
  com as seções FOR/NEXT Loops (p. 59),
  Nested Loops (p. 61) e STEP (p. 63);
- é o capítulo que apresenta os laços
  FOR/NEXT do ZX81/TS1000 — não type-in só
  de Spectrum nem de ZX80.

Anti-duplicado: slug `loops`, título e fonte
livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen — livres (for-next, de Making the
Most of Your ZX81, Reston 1981, e
loops-within-loops, de ZX81 BASIC Book,
Newnes 1982, são outros títulos e outras
fontes; gloops/glooper são outros jogos).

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
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40), no estilo de
  listagem BASIC: a soma de 1 até N (FOR I=1
  TO N, R=SOMA I); quantas vezes roda o FOR
  I=A TO B STEP 2; o quadrado final (R=IXI
  com I=N); o laço aninhado FOR I/FOR J
  (A×B vezes); quantas vezes roda a contagem
  FOR I=N TO 1 STEP -1; a soma dos pares
  (FOR I=2 TO N STEP 2); e o acumulador
  R=R+3 ao fim de N voltas. Na tela, a fonte
  3×5 não tem “*”: o quadrado vai como IXI.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas da contagem e do
  acumulador. **Cota:** 6 acertos (padrão) ou
  10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original ensina os laços; virou
  partida solo curta: quiz de 4 cartões sobre
  soma, STEP, quadrado, aninhado, contagem,
  pares e acumulador, 7 perguntas girando com
  valores sorteados, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do capítulo
  vêm o tema e o FOR/NEXT/STEP.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/loops.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `loops.wav` / `.cas` | `loops-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `loops-mono.wav` / `.cas` | `loops-mono-basic.wav` / `.cas` |
| SG6 em blocos | `loops-sg6.wav` / `.cas` | `loops-sg6-basic.wav` / `.cas` |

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
| `loops` | `$3409` |
| `loops-basic` | `$35E7` |
| `loops-mono` | `$342C` |
| `loops-mono-basic` | `$360A` |
| `loops-sg6` | `$35AD` |
| `loops-sg6-basic` | `$378B` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores, recalcula
  a resposta certa do FOR/NEXT, confere
  distratores distintos e na faixa, move o
  cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e
  um acerto pelo joystick 1, além de Q inerte,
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
