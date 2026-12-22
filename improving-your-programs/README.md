# Improving Your Programs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 446 da frente ZX 81 - MC 1000.
Melhorar o programa BASIC: tirar REM,
guardar constante em variável, usar
sub-rotina, FAST, corte percentual, nome
curto e matriz DIM. O jogador escolhe a
resposta certa entre quatro cartões, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Beginners Apprentice and the Rat”**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **Improving Your Programs**, capítulo
  **17**, página **157** de **Mastering Your
  Timex Sinclair 1000 Personal Computer**, de
  **Tim Hartnell e Dilwyn Jones** (Bantam
  Books, **1983**);
- é o capítulo sobre melhorar programas do
  ZX81/TS1000 — não type-in só de Spectrum
  nem de ZX80.

Anti-duplicado: slug `improving-your-programs`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres (converting-programs
e os demais capítulos do mesmo livro já
convertidos são outros títulos e outras
páginas).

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
  listagem BASIC: economia ao tirar N linhas
  REM de A bytes (N*A); poupança de guardar em
  variável um cálculo de custo C repetido K
  vezes ((K-1)*C); poupança de uma sub-rotina
  de trecho L repetido N vezes, com uma cópia
  e chamadas de 2 ((N-1)*L-2N); tempo novo em
  FAST, dado como 4 vezes o SLOW (T/4);
  tamanho novo após corte de X por cento de
  um programa de P bytes; poupança de trocar
  nome de L letras usado U vezes por nome de
  1 letra ((L-1)*U); e bytes de DIM A(N),
  dados como 5N+3.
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
  extras nas perguntas do FAST e da matriz.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo original ensina a melhorar
  programas; virou partida solo curta: quiz de
  4 cartões sobre REM, constante, sub-rotina,
  FAST, corte, nome curto e matriz, 7
  perguntas girando com valores sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Do capítulo vêm o tema e as
  técnicas; os fatores dados no enunciado
  (FAST 4 vezes, chamada de 2, DIM 5N+3) são
  premissas declaradas da pergunta.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/improving-your-programs.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `improving-your-programs.wav` / `.cas` | `improving-your-programs-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `improving-your-programs-mono.wav` / `.cas` | `improving-your-programs-mono-basic.wav` / `.cas` |
| SG6 em blocos | `improving-your-programs-sg6.wav` / `.cas` | `improving-your-programs-sg6-basic.wav` / `.cas` |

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
| `improving-your-programs` | `$34FE` |
| `improving-your-programs-basic` | `$36DC` |
| `improving-your-programs-mono` | `$3521` |
| `improving-your-programs-mono-basic` | `$36FF` |
| `improving-your-programs-sg6` | `$36A2` |
| `improving-your-programs-sg6-basic` | `$3880` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores, recalcula
  a resposta certa das regras, confere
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
